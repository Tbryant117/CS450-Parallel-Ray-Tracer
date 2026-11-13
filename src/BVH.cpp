#include "BVH.h"

/*
BVHTriangle Class
*/

void BVHTriangle::calculateCentroid(std::vector<float> *vertices) {
    float *v0 = &(vertices->at(tri->v0 * 3));
    float *v1 = &(vertices->at(tri->v1 * 3));
    float *v2 = &(vertices->at(tri->v2 * 3));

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
    std::vector<BVHTriangle *> triangles{};
    leftChild = nullptr;
    rightChild = nullptr;
}

BVHNode::BVHNode(AABB *bounds, std::vector<BVHTriangle *> &triangles) {
    this->bounds = bounds;
    this->triangles = triangles;
    leftChild = nullptr;
    rightChild = nullptr;
    printf("Creating new BVHNode with bounds from (%.3f, %.3f, %.3f) to (%.3f, %.3f, %.3f)\n",
        bounds->min[0], bounds->min[1], bounds->min[2], bounds->max[0], bounds->max[1], bounds->max[2]);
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

int calcDepth(BVHNode *node) {
    if(node == nullptr) {return 0;}
    return 1 + std::max(calcDepth(node->leftChild), calcDepth(node->rightChild));
}

/*
BVH Class
*/

BVH::BVH(std::vector<float> *vertices, std::vector<Triangle> &triangles) {
    root = nullptr;
    
    if(vertices->size() == 0) {return;}
    
    // Fit Bounds to Vertices
    AABB *bounds = new AABB();
    float x, y, z;
    for(unsigned int vert_i = 0; vert_i < vertices->size(); vert_i += 3) {
        x = vertices->at(vert_i);
        y = vertices->at(vert_i + 1);
        z = vertices->at(vert_i + 2);
        bounds->includePoint(x, y, z);
    }

    
    // Create BVHT array
    std::vector<BVHTriangle *> bvhtris;
    for(auto& triangle : triangles) {
        BVHTriangle *newtri = new BVHTriangle(&triangle, vertices);
        bvhtris.push_back(newtri);
    }
    
    // Create tree split
    root = new BVHNode(bounds, bvhtris);
    splitNode(*root, 0, vertices);
}

BVH::~BVH() {
    if(root != nullptr) {delete root;}
}

void BVH::splitNode(BVHNode &node, int depth, std::vector<float> *vertices) {
    if(depth == BVH_MAX_CONSTRUCTION_ITER) { return; }
    
    node.leftChild = new BVHNode();
    node.rightChild = new BVHNode();

    // Calculate axis to separate Bounding Box over
    float s_xaxis = calcBoundsAxisSize(*node.bounds, 0);
    float s_yaxis = calcBoundsAxisSize(*node.bounds, 1);
    float s_zaxis = calcBoundsAxisSize(*node.bounds, 2);
    int axis = s_xaxis > std::fmax(s_yaxis, s_zaxis) ? 0 : s_yaxis > s_zaxis ? 1 : 2;
    
    for(auto triangle : node.triangles) {
        bool boundRight = vertexOverBoundsCenterAxis(triangle->centroid, *node.bounds, axis);
        BVHNode *child = boundRight ? node.rightChild : node.leftChild;
        child->triangles.push_back(triangle);
        child->bounds->includeTri(triangle->tri, vertices);
    }
    
    if(node.leftChild->triangles.size() >= 1) {
        splitNode(*node.leftChild, depth + 1, vertices);
    } else {
        return;
    }

    if(node.rightChild->triangles.size() >= 1) {
        splitNode(*node.rightChild, depth + 1, vertices);
    } else {
        return;
    }
}

void printInOrderTraversal(BVHNode *currNode, const std::string &prefix, bool isRight, bool isLeft) {
    if(currNode == nullptr) {return;}
    printInOrderTraversal(currNode->leftChild, prefix + (isLeft ? "                      " : "|                     "), false, true);

    printf("%s", prefix.c_str());
    printf("---{%-+4.2f,%-+4.2f,%-+4.2f}-{%-+4.2f,%-+4.2f,%-+4.2f}\n",
        currNode->bounds->min[0], currNode->bounds->min[1], currNode->bounds->min[2],
        currNode->bounds->max[0], currNode->bounds->max[1], currNode->bounds->max[2]);
    
    printInOrderTraversal(currNode->rightChild, prefix + (isRight ? "                      " : "|                     "), true, false);
}

void BVH::printTree() {
    if(root == nullptr) {
        printf("Root of BVH tree is null, cannot print\n");
    }

    std::string prefix = "                          ";
    printInOrderTraversal(root->leftChild, prefix, false, true);
    printf("ROOT---{%-+4.2f,%-+4.2f,%-+4.2f}-{%-+4.2f,%-+4.2f,%-+4.2f}\n",
        root->bounds->min[0], root->bounds->min[1], root->bounds->min[2],
        root->bounds->max[0], root->bounds->max[1], root->bounds->max[2]);
    printInOrderTraversal(root->rightChild, prefix, true, false);


}