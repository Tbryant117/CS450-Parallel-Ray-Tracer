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
    public:
        float min[3] = {1, 1, 1};
        float max[3] = {1, 1, 1};
        
        AABB();
        AABB(float *min, float *max) {
            v3_copy(this->min, min);
            v3_copy(this->max, max);
        }
    
        void reset();
    
        void includePoint(float *point);
        void includePoint(float x, float y, float z);
        void includeTri(Triangle &tri, std::vector<float> &vertices);
    
        void includeBounds(AABB &bounds);
    
        void calculateCenter(float *dst);
        void calculateDiag(float *dst);
        float surfaceArea();
        float volume();
        float axisSize(int axis);
};

bool vertexOverBoundsCenterAxis(float *vertex, AABB &bounds, int axis);

#endif