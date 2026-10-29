#include "ppm.h"

void ppmRead(char *ppmFilename, uint8_t **pixmap, ppmMetadata *ppmMetadata) {

    FILE *inFile = fopen(ppmFilename, "r");

    // only parse if file open was success
    if (inFile != NULL) {

        int width = -1;
        int height = -1;

        // run through magic number and first line after
        fscanf(inFile, "P3\n%*[^\n]\n");

        // grab width/height
        fscanf(inFile, " %d %d\n", &width, &height);

        // run through max value
        fscanf(inFile, " %*d\n");

        ppmMetadata->height = height;
        ppmMetadata->width = width;

        *pixmap = (uint8_t*) malloc(width * height * ppmMetadata->channels * sizeof(uint8_t));

        // load working pixel map
        for (int i = 0; i < width * height * ppmMetadata->channels; i++) {
            fscanf(inFile, "%hhu", &((*pixmap)[i]));
        }

        fclose(inFile);
    } else {
        printf("\nERROR IN OPEN PPM\n");
        perror("\tfopen");
        printf("\tcwd: ");
        char cwd[512];
        if (getcwd(cwd, sizeof(cwd))) puts(cwd);
        printf("\tfilename='%s'\n", ppmFilename);
    }


}

void ppmWrite(char *ppmFilename, uint8_t *pixmap, ppmMetadata *ppmMetadata) {

    FILE *outFile = fopen(ppmFilename, "w");

    // only write if file open was success
    if (outFile != NULL) {
        int width = ppmMetadata->width;
        int height = ppmMetadata->height;

        // write metadata, magic num is P3, max value is 255
        fprintf(outFile, "P3\n# This is a Comment\n%d %d\n255\n", width, height);

        // write byte data
        for (int i = 0; i < width * height * ppmMetadata->channels; i++) {
            fprintf(outFile, "%d\n", pixmap[i]);
        }

        fclose(outFile);
    }
}

