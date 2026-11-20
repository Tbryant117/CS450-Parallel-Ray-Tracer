#ifndef SCENE_H
#define SCENE_H
#include <math.h>
#include <stdio.h>
#include <vector>
#include "v3math.h"
#include "color.h"
#include "ppm.h"


float intersectTriangle(float *rayOrigin, float *rayDirection, float *v0, float *v1, float *v2);
void getTriangleNormal(float *dst, float *v0, float *v1, float *v2);

class BVH;

class Triangle {
    public:
        int v0, v1, v2;
        int materialIndex;

        Triangle(int vert0, int vert1, int vert2, int matIndex) : v0(vert0), v1(vert1), v2(vert2), materialIndex(matIndex) { }
};



class Material
{
    public:
        Color diff;
        Color spec;
        float reflection;

        Material(const Color color_diff,
                 const Color color_spec,
                 const float reflect)
            : diff(color_diff), spec(color_spec), reflection(reflect){ }
};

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

class Scene
{
    public:
        float viewWidth, viewHeight;
        std::vector<Light *> lights;
        std::vector<Material> materials;
        std::vector<float> vertices;
        std::vector<Triangle> triangles;
        BVH *bvhTree;

        Scene() : viewWidth(0.0f), viewHeight(0.0f), bvhTree(NULL){ }
};

#endif