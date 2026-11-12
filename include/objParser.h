#ifndef OBJ_PARSER_H
#define OBJ_PARSER_H
#include <string>
#include <assert.h>
#include "scene.h"

void parseObjFile(
    char *filename,
    int materialIndex,
    const float *scale,
    const float *translation,
    std::vector<float> &vertices,
    std::vector<Triangle> &triangles);


#endif