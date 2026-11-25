#ifndef BVH_H
#define BVH_H

#include <vector>
#include <stdio.h>
#include <string>
#include <stack>
#include <algorithm>
#include "AABB.h"
#include "scene.h"

/*
Wrapper Class for Triangle data, used for calculating the centroid
of each triangle, used for BVH splitting
*/
struct BVHTriangle {
    BVHTriangle(AABB bounds, Triangle *t, unsigned int i) : bounds(bounds), tri(t), index(i) {
        centroid[0] = (bounds.min[0] + bounds.max[0]) / 2;
        centroid[1] = (bounds.min[1] + bounds.max[1]) / 2;
        centroid[2] = (bounds.min[2] + bounds.max[2]) / 2;
    }

    BVHTriangle() {
        bounds.reset();
        centroid[0] = std::numeric_limits<float>::infinity();
        centroid[1] = std::numeric_limits<float>::infinity();
        centroid[2] = std::numeric_limits<float>::infinity();
    }

    AABB bounds;
    Triangle *tri;
    unsigned int index;
    float centroid[3];
};

/*
Node class for the BVH tree
*/
struct BVHNode { // 36 Bytes
    AABB bounds;
    uint32_t numTriangles = 0;
    uint32_t triangleIndex = 0;
    uint32_t childIndex = 0;

    BVHNode() {
        bounds.reset();
    }
    BVHNode(AABB b, uint32_t nt, uint32_t ti, uint32_t ci) : bounds(b), numTriangles(nt), triangleIndex(ti), childIndex(ci) {}
};

/*
BVH class handling tree structure of BVHNode
Note: BVH is created on object creation, this may be changed in the future
*/
class BVH {
    private:
        struct BVHSplitInfo {
            unsigned int splitAxis;
            float splitVal;
        };

        std::vector<float> *vertices;
        std::vector<BVHTriangle> bvhTriangles;
        std::vector<BVHNode> nodes;

        void splitNodeIter();
        void splitNodeRecursive(unsigned int node_i, unsigned int depth);
        BVH::BVHSplitInfo determineSplit(BVHNode &node);

        void printInOrderTraversal(uint32_t currentNode_i, const std::string &prefix, bool isRight, bool isLeft);

    public:
        unsigned int BVH_MAX_CONSTRUCTION_ITER = 12;
        unsigned int BVH_MIN_TRI_IN_BOUNDS = 10;

        BVH(std::vector<float> *vertices, std::vector<Triangle> &triangles);
        
        void printTree();
        void closestHit(float *ro, float *rd, float *t, int *triIndex);
        bool anyHit(float *ro, float *rd, float maxDist, int triIndex);
        float *vertexAtIndex(int index);
};

#endif