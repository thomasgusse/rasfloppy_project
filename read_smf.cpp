#include <iostream>
#include <stdint.h>
#include <stdio.h>
#include <cmath>
#include <cstdlib>
#include "read_smf.h"

static uint16_t read16(FILE* file, bool big_endian = false) {
    uint8_t bytes[2]; fread(bytes, 1, 2, file);
    if(big_endian == false) {
        return bytes[1] << 8u | bytes[0];
    } else {
        return bytes[0] << 8u | bytes[1];
    }
}

static uint32_t read_variable_length(FILE* file) {
    uint32_t value;
    uint8_t byte_buffer;

    fread(&byte_buffer, 1, 1, file);
    value = byte_buffer & 127;

    while (byte_buffer >> 7 == 1) {
        // il faut continuer de lire
        fread(&byte_buffer, 1, 1, file);
        value = (value << 7) | (byte_buffer & 127);
    }
    return value;
}


void path_to_music(const char *path, music *result) {
    result->size_note = 0;
    result->notes = nullptr;
    if (path == nullptr) {
        std::cerr << "Chemin MIDI manquant." << std::endl;
        return ;
    }

    FILE *file = fopen(path, "rb");
    if (file == nullptr) {
        std::cerr << "Impossible d'ouvrir le fichier MIDI : " << path << std::endl;
        return ;
    }

    uint8_t MThd[4]; fread(MThd, 1, 4, file);

    uint32_t header_length = read16(file, true) << 16 | read16(file, true);

    std::cout << "MThd = " << MThd << std::endl
              << "header_length = " << header_length << std::endl;

    uint16_t format = read16(file, true);
    uint16_t ntrks = read16(file, true);
    uint16_t division = read16(file, true);
    // Définition du tempo afin de supprimer l'ancien
    uint32_t tempo = 500000;

    std::cout << "Format = " << format << std::endl
              << "Number of tracks = " << ntrks << std::endl
              << "Division = " << division << std::endl;
    
    
    for (uint16_t itrck = 0; itrck < ntrks; itrck++) {
        uint64_t elapsed_us = 0;
        uint64_t start_us = 0;
        // Lecture des tracks
        uint8_t MTrk[4]; fread(MTrk, 1, 4, file);
        uint32_t length = read16(file, true) << 16 | read16(file, true);

        std::cout << "MTrk = " << MTrk << std::endl
                  << "length = " << length << std::endl;
        
        bool EndOfTrack = false;
        note_struct current = {0.0, 0};
        while (!EndOfTrack) {
            // Une track est composée d'événements, cette boucle permet de tous les lire

            // Un événement commence par un delta (v_time) qui est le temps à attendre depuis le dernier événement
            uint32_t v_time = read_variable_length(file);
            // Nous ajoutons donc le v_time (caster en uint64_t) que nous devons multiplier par le tempo puis diviser par la division
            elapsed_us += (uint64_t)(v_time) * tempo / division;
            
            uint8_t event; fread(&event, 1, 1, file);
            // L'octet event peut concerner différents channel
            // Je ne traite pas tous les cas, mais ça suffit pour l'exemple
            // Si ça ne suffit pas, chercher "midi event"
            // (On pourrait utiliser un switch case)
            if (event == 0xff) {
                // meta_event
                uint8_t meta_type; fread(&meta_type, 1, 1, file);
                uint32_t v_length = read_variable_length(file);

                if (meta_type == 0x51) {
                    // Tempo, sur 3 octets
                    uint8_t data_buffer[3]; fread(data_buffer, 1, 3, file);
                    tempo = (data_buffer[0] << 16) | (data_buffer[1] << 8) | data_buffer[2];

                    std::cout << "Tempo = " << tempo << "µs" << std::endl;
                } else if (meta_type == 0x2f) {
                    // Fin du track
                    EndOfTrack = true;
                } else {
                    // On ignore l'event
                    fseek(file, v_length, SEEK_CUR);
                }

            } else if (event == 0xf0 || event == 0xf7) {
                // Je n'ai pas compris cet événement mais il n'y en a pas dans l'exemple
                std::cerr << "Sysex event non supporté";
                fclose(file);
                return ;

            } else if (event == 0x80) {
                // Note off
                uint8_t note; fread(&note, 1, 1, file);
                uint8_t velocity; fread(&velocity, 1, 1, file);

                std::cout << "delta : " << v_time << ", note_off : " << (int)note << ", velocité : " << (int)velocity << std::endl;
                current.duration = (unsigned int)(elapsed_us-start_us);
                // Nous réallouns de l'espace pour le tableau afin qu'il puisse accueillir une nouvelle valeur
                note_struct *new_result = (note_struct *)(std::realloc(result->notes, (result->size_note+1)*sizeof(note_struct)));
                if (new_result == nullptr) {
                    // Si impossible de réallouer de la mémoire nous arrêtons le processus
                    std::cerr << "Allocation mémoire impossible." << std::endl;
                    fclose(file);
                    return;
                }

                result->notes = new_result;
                result->notes[result->size_note++] = current;
            } else if (event == 0x90) {
                // Note on
                start_us = elapsed_us;
                uint8_t note; fread(&note, 1, 1, file);
                // We have the formula to transform a note stored in the file into a frequency : 440 × 2^((note − 69) / 12)
                current.frequency = 440.0 * std::pow(2.0, ((int)(note) - 69) / 12.0);
                uint8_t velocity; fread(&velocity, 1, 1, file);

                std::cout << "delta : " << v_time << ", note_on  : " << (int)note << ", velocité : " << (int)velocity << std::endl;
            } 
        }
    }

    fclose(file);
}
