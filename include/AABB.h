#ifndef AABB_H
#define AABB_H

/*
Implements Axis-Alligned Bounding Box class structure,
used for BVH construction and intersect traversal
*/

#include <cmath>
#include <limits>
#include "v3math.h"
#include "scene.h"

class AABB {
    private:
        void calculateCenter();
        void calculateDiag();
    public:
        float min[3] = {1, 1, 1};
        float max[3] = {1, 1, 1};
        float center[3] = {0, 0, 0};
        float diag[3] = {0, 0, 0};

        AABB();
        ~AABB();

        void includePoint(float *point);
        void includePoint(float x, float y, float z);
        void includeTri(Triangle *tri, std::vector<float> *vertices);
        
};

float calcSurfArea(AABB &bounds);
float calcVolume(AABB &bounds);
float calcBoundsAxisSize(AABB &bounds, int axis);
bool vertexOverBoundsCenterAxis(float *vertex, AABB &bounds, int axis);

#endif