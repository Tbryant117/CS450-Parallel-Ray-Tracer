#ifndef BVH_H
#define BVH_H

#include <vector>
#include <stdio.h>
#include <string>
#include "AABB.h"
#include "scene.h"

class BVHTriangle {
    private:
        void calculateCentroid(std::vector<float> *vertices);
    public:
        Triangle *tri;
        float centroid[3];

        BVHTriangle(Triangle *n_tri, std::vector<float> *vertices);
        ~BVHTriangle();
};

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

class BVH {
    private:
        BVHNode *root;

        void splitNode(BVHNode &node, int depth, std::vector<float> *vertices);
    public:
        int BVH_MAX_CONSTRUCTION_ITER = 3;

        BVH(std::vector<float> *vertices, std::vector<Triangle> &triangles);
        ~BVH();

        void printTree();
};

#endif