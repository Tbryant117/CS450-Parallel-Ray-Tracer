#include "scene.h"

void Sphere::print()
{
    printf("Sphere");
    printf("\n\tCenter: %.2f %.2f %.2f", center[0], center[1], center[2]);
    printf("\n\tDiffuse Color: ");
    diff.print();
    printf("\n\tRadius: %.2f\n", radius);
    printf("\n\tTexture Metadata: w:%d h:%d\n", textureInfo.width, textureInfo.height);
}

float Sphere::intersect(float *rayOrigin, float *rayDirection)
{
    // compute B, C for quadratic, A is 1 as rayDirection is normalized
    float wkgVec[3];

    v3_from_points(wkgVec, center, rayOrigin);

    float b = 2 * v3_dot_product(rayDirection, wkgVec);

    float c = v3_dot_product(wkgVec, wkgVec) - (radius * radius);

    float discriminant = b * b - 4.0f * c;

    // if imaginary discriminant, no intersection
    if (discriminant < 0.0f)
        return INFINITY;

    // find smaller root
    float t0 = (-b - sqrt(discriminant)) / 2.0f;

    // if smaller root is positive, return
    if (t0 > 0)
        return t0;

    // otherwise, return the larger one
    float t1 = (-b + sqrt(discriminant)) / 2.0f;
    if (t1 > 0)
        return t1;

    // no positive root (object behind camera)
    return INFINITY;
}

void Sphere::getNormal(float *dst, float *pt)
{
    v3_from_points(dst, center, pt);
    v3_normalize(dst, dst);
}

Color Sphere::getColor(float *intersectPt) {
    if (textureData)
    {
        float D[3];
        v3_from_points(D, center, intersectPt);
        v3_normalize(D,D);

        float phi = atan2f(D[2], D[0]);
        float theta = acosf(D[1]);

        float u = (phi / (2 * M_PI)) + 0.5f;
        float v = theta / M_PI;

        int x = u * (textureInfo.width - 1);
        int y = v * (textureInfo.height - 1);

        int pixmapIndex = ((y * textureInfo.width) + x) * textureInfo.channels;

        float r = textureData[pixmapIndex] / 255.0f;
        float g = textureData[pixmapIndex + 1] / 255.0f;
        float b = textureData[pixmapIndex +2] / 255.0f;

        return {r, g, b};
    }
    else
    {
        return diff;
    }
}

void Plane::print()
{
    printf("\nPlane");
    printf("\n\tPosition: %.2f %.2f %.2f", position[0], position[1], position[2]);
    printf("\n\tDiffuse Color:");
    diff.print();
    printf("\n\tNormal: %.2f %.2f %.2f\n", normal[0], normal[1], normal[2]);
}

float Plane::intersect(float *rayOrigin, float *rayDirection)
{
    // compute Vd
    float vd = v3_dot_product(rayDirection, normal);

    if (float_eq(vd, 0.0f, TOLERANCE))
        return INFINITY;

    // compute V0
    float wkgVec[3];

    v3_from_points(wkgVec, rayOrigin, position);

    float v0 = v3_dot_product(wkgVec, normal);

    float t = v0 / vd;

    if (t <= 0.0f)
        return INFINITY;

    return t;
}

void Plane::getNormal(float *dst, float *pt)
{
    v3_copy(dst, normal);
    v3_normalize(dst, dst);
}

void Triangle::print()
{
    printf("\nTriangle");
    printf("\n\tVetices: (%.2f %.2f %.2f), (%.2f %.2f %.2f), (%.2f %.2f %.2f)",
           v0[0], v0[1], v0[2],
           v1[0], v1[1], v1[2],
           v2[0], v2[1], v2[2]);
    printf("\n\tDiffuse Color: ");
    diff.print();
}

// Möller-Trumbore ray-triangle intersection algorithm 
// From paper: O + tD = (1-u-v)V0 + uV1 + vV2 : O ray origin, D ray direction, V0, V1, V2 triangle vertices
float Triangle::intersect(float *rayOrigin, float *rayDirection)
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

void Triangle::getNormal(float *dst, float *pt)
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