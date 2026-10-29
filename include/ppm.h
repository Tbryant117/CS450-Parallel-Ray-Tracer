#ifndef PPM_H
#define PPM_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

struct ppmMetadata {
    int width;
    int height;
    const int channels = 3; // rgb data
};

void ppmRead(char *ppmFilename, uint8_t **pixmap, ppmMetadata *ppmMetadata);

void ppmWrite(char *ppmFilename, uint8_t *pixmap, ppmMetadata *ppmMetadata);
#endif