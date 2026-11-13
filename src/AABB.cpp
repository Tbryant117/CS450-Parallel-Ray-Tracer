#include "AABB.h"

/*
BoundingBox Instance Methods
*/

AABB::AABB() {
    v3_scale(max, -std::numeric_limits<float>::infinity());
    v3_scale(min, std::numeric_limits<float>::infinity());
}

AABB::~AABB() {}

void AABB::calculateCenter() {
    v3_add(center, min, max);
    v3_scale(center, 0.5);
}

void AABB::calculateDiag() {
    v3_subtract(diag, max, min);
}

void AABB::includePoint(float *point) {
    v3_max(max, max, point);
    v3_min(min, min, point);
    calculateCenter();
    calculateDiag();
}

void AABB::includePoint(float x, float y, float z) {
    float tempP[3] = {x, y, z};
    v3_max(max, max, tempP);
    v3_min(min, min, tempP);
    calculateCenter();
    calculateDiag();
}

void AABB::includeTri(Triangle *tri, std::vector<float> *vertices) {
    includePoint(&vertices->at(tri->v0 * 3));
    includePoint(&vertices->at(tri->v1 * 3));
    includePoint(&vertices->at(tri->v2 * 3));
}

/*
Static Methods
*/

float calcSurfArea(AABB &bounds) {
    return 2 * (bounds.diag[0] * bounds.diag[1] + bounds.diag[1] * bounds.diag[2] + bounds.diag[1] * bounds.diag[2]);
}

float calcVolume(AABB &bounds) {
    return bounds.diag[0] * bounds.diag[1] * bounds.diag[2];
}

float calcBoundsAxisSize(AABB &bounds, int axis) {
    return bounds.max[axis] - bounds.min[axis];
}

// Checks to see if a vertex falls on the positive side of a bound's center
// axis. For example, if a point is over the center x axis of the bounds,
// its x value must be greater than the x value of the bound's center.
// Axis values: [x: 0, y: 1, z: 2]
bool vertexOverBoundsCenterAxis(float *vertex, AABB &bounds, int axis) {
    return vertex[axis] > bounds.center[axis];
}