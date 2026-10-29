#ifndef RAYCAST_H
#define RAYCAST_H

#include "scene.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <vector>
#include <math.h>
#include <stdint.h>
#include "ppm.h"
#include "color.h"

#define MAX_OBJECTS 128
#define SCENE_ORIGIN {0.0f, 0.0f, 0.0f}
#define CHANNELS 3
#define DEFAULT_SHININESS 20
#define MAX_RECURSION 5
#define OUT_FILE_PATH "./output/"

inline constexpr Color BACKGROUND_COLOR{0.0f, 0.0f, 0.0f};



Color directShade(
    SceneObject *intersectObj,
    float *intersectPt,
    float *rd,
    Color lightColor,
    float *lightVec);

Color shade(
    std::vector<SceneObject *> &sceneObjects,
    std::vector<Light *> &lights,
    SceneObject *intersectObj,
    float *intersectPt,
    float *rd,
    int level
);

void castRay(
    float *ro,
    float *rd,
    std::vector<SceneObject *> &sceneObjects,
    float *t,
    SceneObject *&intersectObj);

bool checkShadow(
    std::vector<SceneObject *> &sceneObjects,
    SceneObject *intersectObj,
    float *intersectPt,
    float *lightVec,
    float lightDistance
);

void parseScene(
    char *filename, 
    std::vector<SceneObject *> &sceneObjects,
    std::vector<Light *> &lights, 
    float *viewWidth, 
    float *viewHeight 
);
bool str_eq(const char *s1, const char *s2);

#endif