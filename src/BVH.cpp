#include "BVH.h"

/*
BVHTriangle Class
*/

void BVHTriangle::calculateCentroid(std::vector<float> *vertices) {
    float *v0 = &vertices->at(tri->v0 * 3);
    float *v1 = &vertices->at(tri->v1 * 3);
    float *v2 = &vertices->at(tri->v2 * 3);

    centroid[0] = (v0[0] + v1[0] + v2[0]) / 3;
    centroid[1] = (v0[1] + v1[1] + v2[1]) / 3;
    centroid[2] = (v0[2] + v1[2] + v2[2]) / 3;
}

BVHTriangle::BVHTriangle(Triangle *n_tri, std::vector<float> *vertices) {
    tri = n_tri;
    calculateCentroid(vertices);
}

BVHTriangle::~BVHTriangle() {}

/*
BVHNode Class
*/

BVHNode::BVHNode() {
    bounds = new AABB();
    leftChild = nullptr;
    rightChild = nullptr;
}

BVHNode::BVHNode(AABB *bounds, std::vector<BVHTriangle *> *triangles) {
    this->bounds = bounds;
    this->triangles = triangles;
    leftChild = nullptr;
    rightChild = nullptr;
}

BVHNode::~BVHNode() {
    if(leftChild != nullptr) {
        delete leftChild;
    }

    if(rightChild != nullptr) {
        delete rightChild;
    }

    delete bounds;
}

/*
BVH Class
*/

BVH::BVH(std::vector<float> *vertices, std::vector<Triangle> *triangles) {
    root = nullptr;
    
    if(vertices->size() == 0) {return;}

    AABB *bounds = new AABB();
    
    for(auto vertex : *vertices) {
        bounds->includePoint(&vertex);
    }

    printf("Min Bounds: %.3f, %.3f, %.3f\n", bounds->min[0], bounds->min[1], bounds->min[2]);
    printf("Max Bounds: %.3f, %.3f, %.3f\n", bounds->max[0], bounds->max[1], bounds->max[2]);

    std::vector<BVHTriangle *> bvhtris;
    
    for(auto triangle : *triangles) {
        BVHTriangle *newtri = new BVHTriangle(&triangle, vertices);
        bvhtris.push_back(newtri);
    }
    
    root = new BVHNode(bounds, &bvhtris);
    splitNode(*root, 0, vertices);
}

BVH::~BVH() {
    if(root != nullptr) {delete root;}
}

void BVH::splitNode(BVHNode &node, int depth, std::vector<float> *vertices) {
    if(vertices->size() == 0) {printf("No vertices\n"); return;}
    if(depth == BVH_MAX_CONSTRUCTION_ITER) { return; }
    
    node.leftChild = new BVHNode();
    node.rightChild = new BVHNode();
    
    for(auto triangle : *node.triangles) {
        bool boundRight = vertexOverBoundsCenterAxis(triangle->centroid, *node.bounds, 0);
        BVHNode *child = boundRight ? node.rightChild : node.leftChild;
        child->triangles->push_back(triangle);
        child->bounds->includeTri(triangle->tri, vertices);
    }
    
    splitNode(*node.leftChild, depth + 1, vertices);
    splitNode(*node.rightChild, depth + 1, vertices);
}