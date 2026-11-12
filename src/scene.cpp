#include "scene.h"

float intersectTriangle(float *rayOrigin, float *rayDirection, float *v0, float *v1, float *v2)
{
    float edge1[3];
    float edge2[3];

    v3_from_points(edge1, v0, v1);
    v3_from_points(edge2, v0, v2);

    float rayCrossEdge2[3];

    // scalar triple product of edge1, rayDirection, edge2 -> edge1 dot (rayDirection x edge2)
    // basically determainant of system of equations to solve for intersection pt
    v3_cross_product(rayCrossEdge2, rayDirection, edge2);
    float det = v3_dot_product(edge1, rayCrossEdge2);

    // if determinant is near zero, ray is parallel to triangle plane
    if (float_eq(det, 0.0f, TOLERANCE)) 
        return INFINITY;
    
    float wkgVec[3];
    v3_from_points(wkgVec, v0, rayOrigin);

    // Cramer's rule, need u / det, v / det, t / det

    // u is det of system with edge1 replaced by wkgVec, so wkgVec dot (rayDirection x edge2)
    float u = v3_dot_product(wkgVec, rayCrossEdge2) / det;

    // u must be between 0 and 1 or point lies outside triangle
    if (u < 0.0f || u > 1.0f) return INFINITY;
    
    // v is det of system with edge2 replaced by wkgVec, so rayDirection dot (wkgVec2 x edge1)
    float wkgVec2[3];
    v3_cross_product(wkgVec2, wkgVec, edge1);

    float v = v3_dot_product(rayDirection, wkgVec2) / det;

    // v must be between 0 and 1 and u + v must be <= 1 or point lies outside triangle
    if (v < 0.0f || u + v > 1.0f) return INFINITY;

    // t is det of system with edge1 and edge2 replaced by wkgVec, so edge2 dot (wkgVec x wkgVec2)
    float t = v3_dot_product(edge2, wkgVec2) / det;

    if (t <= 0.0f) return INFINITY;

    return t;
}

void getTriangleNormal(float *dst, float *v0, float *v1, float *v2)
{
    float edge1[3];
    float edge2[3];

    v3_from_points(edge1, v0, v1);
    v3_from_points(edge2, v0, v2);

    v3_cross_product(dst, edge1, edge2);
    v3_normalize(dst, dst);
}

void Light::print()
{
    printf("Position:\n\tX:%.2f\n\tY:%.2f\n\tZ:%2.f", position[0], position[1], position[2]);
}