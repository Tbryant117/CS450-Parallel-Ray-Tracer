#include "objParser.h"


void parseObjFile(
    char *filename,
    int materialIndex,
    const float *scale,
    const float *translation,
    std::vector<float> &vertices,
    std::vector<Triangle> &triangles) {

    // open file
    FILE *inFile = fopen(filename, "r");
    char line[256];
    int numVertices = vertices.size() / 3; // flat float array, so divide by 3 to get number of vertices

    assert(inFile != NULL);

    // read file line by line
    while (fgets(line, sizeof(line), inFile)) {
        
        float wkgVertex[3];
        int wkgFace[3];

        // check vertex
        if (line[0] == 'v' && line[1] == ' ') {
            // parse vertex and add to vertices vector
            sscanf(line, "v %f %f %f", &wkgVertex[0], &wkgVertex[1], &wkgVertex[2]);

            vertices.push_back(wkgVertex[0] * scale[0] + translation[0]);
            vertices.push_back(wkgVertex[1] * scale[1] + translation[1]);
            vertices.push_back(wkgVertex[2] * scale[2] + translation[2]);
        }
        // otherwise check face
        else if (line[0] == 'f' && line[1] == ' ') {
            // parse face and add to faces vector
            sscanf(line, "f %d %d %d", &wkgFace[0], &wkgFace[1], &wkgFace[2]);
            // offset by 1 because obj files are 1-indexed and add current number of vertices to each index
            triangles.push_back({wkgFace[0] - 1 + numVertices, wkgFace[1] - 1 + numVertices, wkgFace[2] - 1 + numVertices, materialIndex});
        }
        // otherwise ignore line
    }

    // close file
    fclose(inFile);
}
