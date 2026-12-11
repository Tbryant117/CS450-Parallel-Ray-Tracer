#include "AABB.h"

/*
BoundingBox Instance Methods
*/

void AABB::calculateCenter(float *dst) {
    v3_add(dst, min, max);
    v3_scale(dst, 0.5);
}

void AABB::calculateDiag(float *dst) {
    v3_subtract(dst, max, min);
}

void AABB::reset() {
    float one[3] = {1, 1, 1};
    v3_copy(min, one);
    v3_copy(max, one);

    v3_scale(min, std::numeric_limits<float>::infinity());
    v3_scale(max, -std::numeric_limits<float>::infinity());
}

AABB::AABB() {
    v3_scale(max, -std::numeric_limits<float>::infinity());
    v3_scale(min, std::numeric_limits<float>::infinity());
}

void AABB::includePoint(float *point) {
    v3_max(max, max, point);
    v3_min(min, min, point);
}

void AABB::includePoint(float x, float y, float z) {
    float tempP[3] = {x, y, z};
    v3_max(max, max, tempP);
    v3_min(min, min, tempP);
}

void AABB::includeTri(Triangle &tri, std::vector<float> &vertices) {
    includePoint(&vertices.at(tri.v0 * 3));
    includePoint(&vertices.at(tri.v1 * 3));
    includePoint(&vertices.at(tri.v2 * 3));
}

void AABB::includeBounds(AABB &bounds) {
    v3_max(max, max, bounds.max);
    v3_min(min, min, bounds.min);
}

float AABB::surfaceArea() {
    float diag[3];
    calculateDiag(diag);
    return 2 * (diag[0] * diag[1] + diag[1] * diag[2] + diag[0] * diag[2]);
}

float AABB::volume() {
    float diag[3];
    calculateDiag(diag);
    return diag[0] * diag[1] * diag[2];
}

float AABB::axisSize(int axis) {
    return max[axis] - min[axis];
}

// Checks to see if a vertex falls on the positive side of a bound's center
// axis. For example, if a point is over the center x axis of the bounds,
// its x value must be greater than the x value of the bound's center.
// Axis values: [x: 0, y: 1, z: 2]
bool vertexOverBoundsCenterAxis(float *vertex, AABB &bounds, int axis) {
    float center[3];
    bounds.calculateCenter(center);

    return vertex[axis] > center[axis];
}