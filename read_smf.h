#ifndef READ_SMF_H
#define READ_SMF_H

#include <stddef.h>

typedef struct {
    double frequency;
    unsigned int duration;
} note_struct;

typedef struct {
    size_t size_note;
    note_struct *notes;
} music;

#ifdef __cplusplus
extern "C" {
#endif

void path_to_music(const char * path, music *result);


#ifdef __cplusplus
}
#endif

#endif
