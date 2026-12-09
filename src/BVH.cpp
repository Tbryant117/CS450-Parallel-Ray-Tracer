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

BVHTriangle::BVHTriangle(Triangle *n_tri, std::vector<float> *vertices, int idx) {
    tri = n_tri;
    index = idx;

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

BVH::BVH(std::vector<float> *verts, std::vector<Triangle> &triangles) {
    root = nullptr;
    vertices = verts;
    
    if(verts->size() == 0) {return;}
    
    // Fit Bounds to Vertices
    AABB *bounds = new AABB();
    float x, y, z;
    for(unsigned int vert_i = 0; vert_i < verts->size(); vert_i += 3) {
        x = verts->at(vert_i);
        y = verts->at(vert_i + 1);
        z = verts->at(vert_i + 2);
        bounds->includePoint(x, y, z);
    }

    
    // Create BVHT array
    for(unsigned int i = 0; i < triangles.size(); i++) {
        bvhTriangles.push_back(new BVHTriangle(&(triangles[i]), verts, i));
    }
    
    // Create tree split
    root = new BVHNode(bounds, bvhTriangles);
    splitNode(*root, 0, verts);
}

BVH::~BVH() {
    delete root;
    for(auto tri : bvhTriangles) {
        delete tri;
    }
}

void BVH::splitNode(BVHNode &node, int depth, std::vector<float> *vertices) {
    // evaluate for heuristics (TODO) and escape
    if(depth == BVH_MAX_CONSTRUCTION_ITER || (unsigned int)node.triangles.size() <= BVH_MIN_TRI_IN_BOUNDS) {
        return;
    }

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
    if (node.leftChild->triangles.empty() || node.rightChild->triangles.empty()) {
        // split failed, undo it and keep node as leaf
        delete node.leftChild;
        delete node.rightChild;
        node.leftChild = nullptr;
        node.rightChild =nullptr;
        return;
    }

    std::vector<BVHTriangle *>().swap(node.triangles);

    splitNode(*node.leftChild, depth + 1, vertices);
    splitNode(*node.rightChild, depth + 1, vertices);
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
        return;
    }

    std::string prefix = "                          ";
    printInOrderTraversal(root->leftChild, prefix, false, true);
    printf("ROOT---{%-+4.2f,%-+4.2f,%-+4.2f}-{%-+4.2f,%-+4.2f,%-+4.2f}\n",
        root->bounds->min[0], root->bounds->min[1], root->bounds->min[2],
        root->bounds->max[0], root->bounds->max[1], root->bounds->max[2]);
    printInOrderTraversal(root->rightChild, prefix, true, false);
}

void BVH::closestHit(float *ro, float *rd, float *t, int *triIndex) {
    // guard against traversing null tree
    if(root == nullptr) {
        *t = INFINITY; 
        *triIndex = -1; 
        return; 
    }

    float bestT = INFINITY;
    int bestIdx = -1;
    std::stack<BVHNode *> wkgStack;
    BVHNode *wkgNode;

    float tMin[3] = {-INFINITY, -INFINITY, -INFINITY};
    float tMax[3] = {INFINITY, INFINITY, INFINITY};
    float rdInverse[3] = {1 / rd[0], 1 / rd[1], 1 / rd[2]};

    // push root on to stack
    wkgStack.push(root);

    
    while (wkgStack.size() != 0) {
        wkgNode = wkgStack.top();
        wkgStack.pop();

        // check each axis of AABB
        if (rd[0] >= 0) {
            tMin[0] = ((wkgNode->bounds->min)[0] - ro[0]) * rdInverse[0];
            tMax[0] = ((wkgNode->bounds->max)[0] - ro[0]) * rdInverse[0];
        } else {
            tMin[0] = ((wkgNode->bounds->max)[0] - ro[0]) * rdInverse[0];
            tMax[0] = ((wkgNode->bounds->min)[0] - ro[0]) * rdInverse[0];
        }

        if (rd[1] >= 0) {
            tMin[1] = ((wkgNode->bounds->min)[1] - ro[1]) * rdInverse[1];
            tMax[1] = ((wkgNode->bounds->max)[1] - ro[1]) * rdInverse[1];
        } else {
            tMin[1] = ((wkgNode->bounds->max)[1] - ro[1]) * rdInverse[1];
            tMax[1] = ((wkgNode->bounds->min)[1] - ro[1]) * rdInverse[1];
        }

        if ((tMin[0] > tMax[1]) || (tMin[1] > tMax[0])) {
            continue;
        }

        if (tMin[1] > tMin[0])
            tMin[0] = tMin[1];

        if (tMax[1] < tMax[0])
            tMax[0] = tMax[1];

        if (rd[2] >= 0) {
            tMin[2] = ((wkgNode->bounds->min)[2] - ro[2]) * rdInverse[2];
            tMax[2] = ((wkgNode->bounds->max)[2] - ro[2]) * rdInverse[2];
        } else {
            tMin[2] = ((wkgNode->bounds->max)[2] - ro[2]) * rdInverse[2];
            tMax[2] = ((wkgNode->bounds->min)[2] - ro[2]) * rdInverse[2];
        }

        if ((tMin[0] > tMax[2]) || (tMin[2] > tMax[0])) {
            continue;
        }

        if (tMin[2] > tMin[0])
            tMin[0] = tMin[2];
        if (tMax[2] < tMax[0])
            tMax[0] = tMax[2];

        if ((tMin[0] < bestT) && (tMax[0] > 0)) {
            // check leaf
            if ((wkgNode->leftChild == NULL) && (wkgNode->rightChild == NULL)) {
                for(auto triangle : wkgNode->triangles) {
                    float wkgT = intersectTriangle(ro, rd, vertexAtIndex(triangle->tri->v0),
                                                           vertexAtIndex(triangle->tri->v1),
                                                           vertexAtIndex(triangle->tri->v2));
                    if (wkgT < bestT) {
                        bestT = wkgT;
                        bestIdx = triangle->index;
                    }
                }
            } else {
                wkgStack.push(wkgNode->rightChild);
                wkgStack.push(wkgNode->leftChild);
            }
        }

    }

    *t = bestT;
    *triIndex = bestIdx;
}

bool BVH::anyHit(float *ro, float *rd, float maxDist, int triIndex) {
    if(root == nullptr)
        return false;
    float bestT = maxDist;
    int bestIdx = -1;
    std::stack<BVHNode *> wkgStack;
    BVHNode *wkgNode;

    float tMin[3] = {-INFINITY, -INFINITY, -INFINITY};
    float tMax[3] = {INFINITY, INFINITY, INFINITY};
    float rdInverse[3] = {1 / rd[0], 1 / rd[1], 1 / rd[2]};

    // push root on to stack
    wkgStack.push(root);

    
    while (wkgStack.size() != 0) {
        wkgNode = wkgStack.top();
        wkgStack.pop();

        // check each axis of AABB
        if (rd[0] >= 0) {
            tMin[0] = ((wkgNode->bounds->min)[0] - ro[0]) * rdInverse[0];
            tMax[0] = ((wkgNode->bounds->max)[0] - ro[0]) * rdInverse[0];
        } else {
            tMin[0] = ((wkgNode->bounds->max)[0] - ro[0]) * rdInverse[0];
            tMax[0] = ((wkgNode->bounds->min)[0] - ro[0]) * rdInverse[0];
        }

        if (rd[1] >= 0) {
            tMin[1] = ((wkgNode->bounds->min)[1] - ro[1]) * rdInverse[1];
            tMax[1] = ((wkgNode->bounds->max)[1] - ro[1]) * rdInverse[1];
        } else {
            tMin[1] = ((wkgNode->bounds->max)[1] - ro[1]) * rdInverse[1];
            tMax[1] = ((wkgNode->bounds->min)[1] - ro[1]) * rdInverse[1];
        }

        if ((tMin[0] > tMax[1]) || (tMin[1] > tMax[0])) {
            continue;
        }

        if (tMin[1] > tMin[0])
            tMin[0] = tMin[1];

        if (tMax[1] < tMax[0])
            tMax[0] = tMax[1];

        if (rd[2] >= 0) {
            tMin[2] = ((wkgNode->bounds->min)[2] - ro[2]) * rdInverse[2];
            tMax[2] = ((wkgNode->bounds->max)[2] - ro[2]) * rdInverse[2];
        } else {
            tMin[2] = ((wkgNode->bounds->max)[2] - ro[2]) * rdInverse[2];
            tMax[2] = ((wkgNode->bounds->min)[2] - ro[2]) * rdInverse[2];
        }

        if ((tMin[0] > tMax[2]) || (tMin[2] > tMax[0])) {
            continue;
        }

        if (tMin[2] > tMin[0])
            tMin[0] = tMin[2];
        if (tMax[2] < tMax[0])
            tMax[0] = tMax[2];

        if ((tMin[0] < bestT) && (tMax[0] > 0)) {
            // check leaf
            if ((wkgNode->leftChild == NULL) && (wkgNode->rightChild == NULL)) {
                for(auto triangle : wkgNode->triangles) {
                    // skip to avoid self-intersection
                    if (triangle->index == triIndex)
                        continue;
                    float wkgT = intersectTriangle(ro, rd, vertexAtIndex(triangle->tri->v0),
                                                           vertexAtIndex(triangle->tri->v1),
                                                           vertexAtIndex(triangle->tri->v2));
                    if (wkgT < bestT) {
                        return true;
                    }
                }
            } else {
                wkgStack.push(wkgNode->rightChild);
                wkgStack.push(wkgNode->leftChild);
            }
        }

    }
    return false;
}

float *BVH::vertexAtIndex(int index)
{
    return &(*vertices)[index * 3];
}