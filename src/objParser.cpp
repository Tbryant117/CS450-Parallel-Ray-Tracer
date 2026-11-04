#include "objParser.h"


void parseObjFile(char *filename, Mesh *mesh) {

    // open file
    FILE *inFile = fopen(filename, "r");

    assert(inFile != NULL);

    // read file line by line
    while (!feof(inFile)) {
        char wkgStr[64];
        float wkgVertex[3];
        int wkgFace[3];

        fscanf(inFile, "%s ", wkgStr);

        // check vertex
        if (wkgStr[0] == 'v') {
            // parse vertex and add to mesh->vertices
            fscanf(inFile, "%f %f %f ", &wkgVertex[0], &wkgVertex[1], &wkgVertex[2]);
            mesh->vertices.push_back(wkgVertex[0]);
            mesh->vertices.push_back(wkgVertex[1]);
            mesh->vertices.push_back(wkgVertex[2]);
        }
        // otherwise check face
        else if (wkgStr[0] == 'f') {
            // parse face and add to mesh->faces
            fscanf(inFile, "%d %d %d ", &wkgFace[0], &wkgFace[1], &wkgFace[2]);
            mesh->faces.push_back(wkgFace[0]);
            mesh->faces.push_back(wkgFace[1]);
            mesh->faces.push_back(wkgFace[2]);
        }
        // otherwise ignore line
    }

    // close file
    fclose(inFile);
    return true;
}