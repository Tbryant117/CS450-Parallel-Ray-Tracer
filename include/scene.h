#ifndef SCENE_H
#define SCENE_H
#include <math.h>
#include <stdio.h>
#include "v3math.h"
#include "color.h"
#include "ppm.h"
// #include "raycast.h"

class Light
{
private:
    float position[3];
    Color color;
    float direction[3];

    float rad_coeff[3];
    float theta;
    float angular_a0;

public:
    Light(const float *pos,
          const Color c,
          const float *d,
          const float *r_coeff,
          const float t,
          const float ang_a0)
        : theta(t), angular_a0(ang_a0)
    {
        position[0] = pos[0];
        position[1] = pos[1];
        position[2] = pos[2];

        color = c;

        direction[0] = d[0];
        direction[1] = d[1];
        direction[2] = d[2];

        rad_coeff[0] = r_coeff[0];
        rad_coeff[1] = r_coeff[1];
        rad_coeff[2] = r_coeff[2];
    }

    float *getPosition() { return position; }
    Color getColor() { return color; }
    float *getDirection() { return direction; }

    float *getRadialCoeff() { return rad_coeff; }
    float getRadA0() { return rad_coeff[0]; }
    float getRadA1() { return rad_coeff[1]; }
    float getRadA2() { return rad_coeff[2]; }

    float getTheta() { return theta * (M_PI / 180.0); }
    float getAngularA0() { return angular_a0; }

    void print();
};

class SceneObject
{
protected:
    Color diff;
    Color spec;
    float reflection;

public:
    SceneObject(const Color color_diff,
                const Color color_spec,
                const float reflect)
        : diff(color_diff), spec(color_spec), reflection(reflect){ }

    virtual ~SceneObject() {};

    virtual Color getColor(float *intersectPt) = 0;
    Color getSpec() { return spec; }

    float reflectivity() const { return reflection; }

    virtual float intersect(float *rayOrigin, float *rayDirection) = 0;
    virtual void print() = 0;

    virtual void getNormal(float *dst, float *pt) = 0;
};

class Sphere : public SceneObject
{
private:
    float radius;
    float center[3];
    uint8_t *textureData;
    ppmMetadata textureInfo;

public:
    Sphere(const Color diff,
           const Color spec,
           const float reflection,
           const float *c,
           float radius,
           char *textureFilename)
        : SceneObject(diff, spec, reflection), radius(radius)
    {
        center[0] = c[0];
        center[1] = c[1];
        center[2] = c[2];

        
        ppmRead(textureFilename, &textureData, &textureInfo);
    }

    Sphere(const Color diff,
           const Color spec,
           const float reflection,
           const float *c,
           float radius)
        : SceneObject(diff, spec, reflection), radius(radius)
    {
        center[0] = c[0];
        center[1] = c[1];
        center[2] = c[2];
    }

    ~Sphere() {
        free(textureData);
    }

    float getRadius() const { return radius; }

    float *getCenter() { return center; }

    void getNormal(float *dst, float *pt);

    float intersect(float *rayOrigin, float *rayDirection);

    Color getColor(float *intersectPt);

    void print();
};

class Plane : public SceneObject
{
private:
    float normal[3];
    float position[3];

public:
    Plane(const Color diff,
          const Color spec,
          float reflection,
          const float *pos,
          const float *n)
        : SceneObject(diff, spec, reflection)
    {
        position[0] = pos[0];
        position[1] = pos[1];
        position[2] = pos[2];

        normal[0] = n[0];
        normal[1] = n[1];
        normal[2] = n[2];
    }
    ~Plane() {}

    void getNormal(float *dst, float *pt);

    float *getPosition() { return position; }

    float intersect(float *rayOrigin, float *rayDirection);
    void print();

    Color getColor(float *intersectPt) { return diff; }
};

class Triangle : public SceneObject
{
private:
    float v0[3];
    float v1[3];
    float v2[3];

public:
    Triangle(const Color diff,
             const Color spec,
             const float reflection,
             const float *vert0,
             const float *vert1,
             const float *vert2)
        : SceneObject(diff, spec, reflection)
    {
        v0[0] = vert0[0];
        v0[1] = vert0[1];
        v0[2] = vert0[2];

        v1[0] = vert1[0];
        v1[1] = vert1[1];
        v1[2] = vert1[2];

        v2[0] = vert2[0];
        v2[1] = vert2[1];
        v2[2] = vert2[2];
    }

    ~Triangle() {};

    float *getV0() { return v0; }
    float *getV1() { return v1; }
    float *getV2() { return v2; }

    float intersect(float *rayOrigin, float *rayDirection);
    void getNormal(float *dst, float *pt);
    Color getColor(float *intersectPt) { return diff; }

    void print();
};
#endif