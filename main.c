#include <stdio.h>
#include <unistd.h>
#include <wiringPi.h>
#include "floppy_driver.h"
#include "read_smf.h"


int main() {
    

    init_driver();
    printf("Floppy drive initialized\n");
    music test= {0, NULL};;
    path_to_music("ashley.mid",&test);
    
    while (1) {
        for (size_t i = 0; i < test.size_note; i++) {
            play_note(test.notes[i].frequency);
            delayMicroseconds(test.notes[i].duration);
        }
    }
    

    return 0;
}