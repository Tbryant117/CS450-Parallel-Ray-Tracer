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
#include "sceneParser.h"
#include "BVH.h"
#include <sys/time.h>

#define MAX_OBJECTS 128
#define SCENE_ORIGIN {0.0f, 0.0f, 0.0f}
#define CHANNELS 3
#define DEFAULT_SHININESS 20
#define MAX_RECURSION 5
#define OUT_FILE_PATH "./output/"

inline constexpr Color BACKGROUND_COLOR{0.0f, 0.0f, 0.0f};



Color directShade(
    Scene *scene,
    int intersectObjIndex,
    float *intersectPt,
    float *rd,
    Color lightColor,
    float *lightVec);

Color shade(
    Scene *scene,
    int intersectObjIndex,
    float *intersectPt,
    float *rd,
    int level);

/*void castRay(
    float *ro,
    float *rd,
    std::vector<SceneObject *> &sceneObjects,
    float *t,
    SceneObject *&intersectObj);*/
void castRay(
    float *ro,
    float *rd,
    Scene *scene,
    BVH *bvhTree,
    int *intersectObjIndex,
    float *t);

bool checkShadow(
    Scene *scene,
    int intersectObjIndex,
    float *intersectPt,
    float *lightVec,
    float lightDistance);

bool str_eq(const char *s1, const char *s2);

float *vertexAtIndex(Scene *scene, int index);

static void renderPixel(
    int imgX,
    int imgY,
    int imgWidth,
    int imgHeight,
    float viewWidth,
    float viewHeight,
    float *ro,
    Scene *scene,
    BVH *bvhTree,
    uint8_t *pixmap);

static void renderImage(
    int imgWidth,
    int imgHeight,
    float viewWidth,
    float viewHeight,
    float *ro,
    Scene *scene,
    BVH *bvhTree,
    uint8_t *pixmap);

#endif