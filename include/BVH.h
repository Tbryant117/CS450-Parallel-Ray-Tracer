#ifndef BVH_H
#define BVH_H

#include <vector>
#include <stdio.h>
#include <string>
#include <stack>
#include "AABB.h"
#include "scene.h"

/*
Wrapper Class for Triangle data, used for calculating the centroid
of each triangle, used for BVH splitting
*/
class BVHTriangle {
    private:
        void calculateCentroid(std::vector<float> *vertices);
    public:
        Triangle *tri;
        int index;
        float centroid[3];

        BVHTriangle(Triangle *n_tri, std::vector<float> *vertices, int idx);
        ~BVHTriangle();
};

/*
Node class for the BVH tree
*/
class BVHNode {
    public:
        AABB *bounds;
        std::vector<BVHTriangle *> triangles;
        BVHNode *leftChild;
        BVHNode *rightChild;

        BVHNode();
        BVHNode(AABB *bounds, std::vector<BVHTriangle *> &triangles);
        ~BVHNode();
};

int calcDepth(BVHNode *node);
float nodeCost(BVHNode *node);

/*
BVH class handling tree structure of BVHNode
Note: BVH is created on object creation, this may be changed in the future
*/
class BVH {
    private:
        BVHNode *root;
        std::vector<float> *vertices;
        std::vector<BVHTriangle *> bvhTriangles;

        void splitNode(BVHNode &node, int depth, std::vector<float> *vertices);
    public:
        int BVH_MAX_CONSTRUCTION_ITER = 12;
        unsigned int BVH_MIN_TRI_IN_BOUNDS = 20;

        BVH(std::vector<float> *vertices, std::vector<Triangle> &triangles);
        ~BVH();

        void printTree();
        void closestHit(float *ro, float *rd, float *t, int *triIndex);
        bool anyHit(float *ro, float *rd, float maxDist, int triIndex);
        float *vertexAtIndex(int index);
};

#endif