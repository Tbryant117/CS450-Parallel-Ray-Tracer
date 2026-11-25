#include "BVH.h"

void updateCentroid(BVHTriangle *data) {
    data->centroid[0] = (data->bounds.min[0] + data->bounds.max[0]) / 2;
    data->centroid[1] = (data->bounds.min[1] + data->bounds.max[1]) / 2;
    data->centroid[2] = (data->bounds.min[2] + data->bounds.max[2]) / 2;
}

/*
BVH Class
*/

BVH::BVH(std::vector<float> *verts, std::vector<Triangle> &triangles) {
    if(verts->size() == 0 || triangles.size() == 0) {return;}

    this->vertices = verts;

    nodes.reserve(std::pow(2, BVH_MAX_CONSTRUCTION_ITER));

    // Add root node
    nodes.push_back(BVHNode{});
    BVHNode *root = &nodes[0];
    root->triangleIndex = 0;

    // Generate BVHTriangle vector and fill root bounds
    float *p0, *p1, *p2;
    unsigned int currIndex = 0;
    for(auto &tri : triangles) {
        bvhTriangles.push_back(BVHTriangle{});
        BVHTriangle *currTri = &bvhTriangles[currIndex];
        currTri->index = currIndex;
        currTri->tri = &tri;

        p0 = vertexAtIndex(tri.v0);
        p1 = vertexAtIndex(tri.v1);
        p2 = vertexAtIndex(tri.v2);
        
        currTri->bounds.includePoint(p0);
        currTri->bounds.includePoint(p1);
        currTri->bounds.includePoint(p2);
        
        root->bounds.includeBounds(currTri->bounds);
        
        updateCentroid(currTri);

        root->numTriangles++;
        currIndex++;
    }
    
    // Recursive loop
    if(root->numTriangles > BVH_MIN_TRI_IN_BOUNDS) {
        // splitNodeRecursive(0, 0);
        splitNodeIter();
    }
}

void BVH::splitNodeIter() {
    std::stack<uint32_t> wkgStack;
    uint32_t node_i;
    BVHNode *node;

    wkgStack.push(0);
    
    while(wkgStack.size() != 0) {
        node_i = wkgStack.top();
        wkgStack.pop();

        node = &nodes[node_i];

        BVHNode leftChild, rightChild;
    
        leftChild.triangleIndex = node->triangleIndex;
        rightChild.triangleIndex = node->triangleIndex;
    
        BVHSplitInfo splitInfo = determineSplit(*node);
    
        for(uint32_t prim_i = node->triangleIndex; prim_i < node->triangleIndex + node->numTriangles; prim_i++) {
            bool boundLeft = bvhTriangles[prim_i].centroid[splitInfo.splitAxis] > splitInfo.splitVal;
            BVHNode *child = boundLeft ? &leftChild : &rightChild;
            child->bounds.includeBounds(bvhTriangles[prim_i].bounds);
            child->numTriangles++;

            if(boundLeft) {
                uint32_t swap_i = child->triangleIndex + child->numTriangles - 1;
                std::iter_swap(bvhTriangles.begin() + prim_i, bvhTriangles.begin() + swap_i);
                rightChild.triangleIndex++;
            }
        }

        if (rightChild.numTriangles > BVH_MIN_TRI_IN_BOUNDS && leftChild.numTriangles > BVH_MIN_TRI_IN_BOUNDS) {
            uint32_t nextIndex = nodes.size();
            node->childIndex = nextIndex;
            nodes.push_back(leftChild);
            nodes.push_back(rightChild);
            wkgStack.push(nextIndex + 1);
            wkgStack.push(nextIndex);
        }
    }
}

void BVH::splitNodeRecursive(unsigned int node_i, unsigned int depth) {
    // evaluate for heuristics (TODO) and escape
    if(depth == BVH_MAX_CONSTRUCTION_ITER) {
        return;
    }

    BVHNode *node = &nodes[node_i];

    BVHNode leftChild, rightChild;
    
    leftChild.triangleIndex = node->triangleIndex;
    rightChild.triangleIndex = node->triangleIndex;
    
    BVHSplitInfo splitInfo = determineSplit(*node);
    
    for(uint32_t prim_i = node->triangleIndex; prim_i < node->triangleIndex + node->numTriangles; prim_i++) {
        bool boundLeft = bvhTriangles[prim_i].centroid[splitInfo.splitAxis] > splitInfo.splitVal;
        BVHNode *child = boundLeft ? &leftChild : &rightChild;
        child->bounds.includeBounds(bvhTriangles[prim_i].bounds);
        child->numTriangles++;

        if(boundLeft) {
            uint32_t swap_i = child->triangleIndex + child->numTriangles - 1;
            std::iter_swap(bvhTriangles.begin() + prim_i, bvhTriangles.begin() + swap_i);
            rightChild.triangleIndex++;
        }
    }

    if (rightChild.numTriangles > BVH_MIN_TRI_IN_BOUNDS && leftChild.numTriangles > BVH_MIN_TRI_IN_BOUNDS) {
        uint32_t nextIndex = nodes.size();
        node->childIndex = nextIndex;
        nodes.push_back(leftChild);
        nodes.push_back(rightChild);
        splitNodeRecursive(nextIndex, depth + 1);
        splitNodeRecursive(nextIndex + 1, depth + 1);
    }
}

BVH::BVHSplitInfo BVH::determineSplit(BVHNode &node) {
    float x = node.bounds.axisSize(0);
    float y = node.bounds.axisSize(1);
    float z = node.bounds.axisSize(2);
    unsigned int axis = x > std::fmax(y, z) ? 0 : y > z ? 1 : 2;

    float value = (node.bounds.min[axis] + node.bounds.max[axis]) / 2;

    return BVHSplitInfo{axis, value};
}

void BVH::printInOrderTraversal(uint32_t currentNode_i, const std::string &prefix, bool isRight, bool isLeft) {
    BVHNode &node = nodes[currentNode_i];
    
    uint32_t leftChild_i = node.childIndex, rightChild_i = node.childIndex + 1;
    
    if(node.childIndex != 0) {
        printInOrderTraversal(leftChild_i, prefix + (isLeft ? "          " : "|         "), false, true);
    }

    printf("%s", prefix.c_str());
    printf("---{Tris: %-7u}\n", node.numTriangles);
    
    if(node.childIndex != 0) {
        printInOrderTraversal(rightChild_i, prefix + (isRight ? "          " : "|         "), true, false);
    }
}

void BVH::printTree() {
    if(nodes.size() == 0) {
        printf("Root of BVH tree is null, cannot print\n");
        return;
    }

    std::string prefix = "              ";
    
    BVHNode &root = nodes[0];

    if(root.childIndex != 0) {
        printInOrderTraversal(root.childIndex, prefix, false, true);
    }

    printf("ROOT---{Tris: %-7u}\n", root.numTriangles);

    if(root.childIndex != 0) {
        printInOrderTraversal(root.childIndex + 1, prefix, true, false);
    }
}

void BVH::closestHit(float *ro, float *rd, float *t, int *triIndex) {
    // guard against traversing null tree
    if(nodes.size() == 0) {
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
    wkgStack.push(&nodes[0]);

    
    while (wkgStack.size() != 0) {
        wkgNode = wkgStack.top();
        wkgStack.pop();

        // check each axis of AABB
        if (rd[0] >= 0) {
            tMin[0] = ((wkgNode->bounds.min)[0] - ro[0]) * rdInverse[0];
            tMax[0] = ((wkgNode->bounds.max)[0] - ro[0]) * rdInverse[0];
        } else {
            tMin[0] = ((wkgNode->bounds.max)[0] - ro[0]) * rdInverse[0];
            tMax[0] = ((wkgNode->bounds.min)[0] - ro[0]) * rdInverse[0];
        }

        if (rd[1] >= 0) {
            tMin[1] = ((wkgNode->bounds.min)[1] - ro[1]) * rdInverse[1];
            tMax[1] = ((wkgNode->bounds.max)[1] - ro[1]) * rdInverse[1];
        } else {
            tMin[1] = ((wkgNode->bounds.max)[1] - ro[1]) * rdInverse[1];
            tMax[1] = ((wkgNode->bounds.min)[1] - ro[1]) * rdInverse[1];
        }

        if ((tMin[0] > tMax[1]) || (tMin[1] > tMax[0])) {
            continue;
        }

        if (tMin[1] > tMin[0])
            tMin[0] = tMin[1];

        if (tMax[1] < tMax[0])
            tMax[0] = tMax[1];

        if (rd[2] >= 0) {
            tMin[2] = ((wkgNode->bounds.min)[2] - ro[2]) * rdInverse[2];
            tMax[2] = ((wkgNode->bounds.max)[2] - ro[2]) * rdInverse[2];
        } else {
            tMin[2] = ((wkgNode->bounds.max)[2] - ro[2]) * rdInverse[2];
            tMax[2] = ((wkgNode->bounds.min)[2] - ro[2]) * rdInverse[2];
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
            if (wkgNode->childIndex == 0) {
                for(unsigned int prim_i = wkgNode->triangleIndex; prim_i < wkgNode->triangleIndex + wkgNode->numTriangles; prim_i++) {
                    BVHTriangle &triangle = bvhTriangles[prim_i];
                    float wkgT = intersectTriangle(ro, rd, vertexAtIndex(triangle.tri->v0),
                                                           vertexAtIndex(triangle.tri->v1),
                                                           vertexAtIndex(triangle.tri->v2));
                    if (wkgT < bestT) {
                        bestT = wkgT;
                        bestIdx = triangle.index;
                    }
                }
            } else {
                wkgStack.push(&nodes[wkgNode->childIndex]);
                wkgStack.push(&nodes[wkgNode->childIndex + 1]);
            }
        }

    }

    *t = bestT;
    *triIndex = bestIdx;
}

bool BVH::anyHit(float *ro, float *rd, float maxDist, int triIndex) {
    if(nodes.size() == 0)
        return false;
    float bestT = maxDist;
    std::stack<BVHNode *> wkgStack;
    BVHNode *wkgNode;

    float tMin[3] = {-INFINITY, -INFINITY, -INFINITY};
    float tMax[3] = {INFINITY, INFINITY, INFINITY};
    float rdInverse[3] = {1 / rd[0], 1 / rd[1], 1 / rd[2]};

    // push root on to stack
    wkgStack.push(&nodes[0]);

    
    while (wkgStack.size() != 0) {
        wkgNode = wkgStack.top();
        wkgStack.pop();

        // check each axis of AABB
        if (rd[0] >= 0) {
            tMin[0] = ((wkgNode->bounds.min)[0] - ro[0]) * rdInverse[0];
            tMax[0] = ((wkgNode->bounds.max)[0] - ro[0]) * rdInverse[0];
        } else {
            tMin[0] = ((wkgNode->bounds.max)[0] - ro[0]) * rdInverse[0];
            tMax[0] = ((wkgNode->bounds.min)[0] - ro[0]) * rdInverse[0];
        }

        if (rd[1] >= 0) {
            tMin[1] = ((wkgNode->bounds.min)[1] - ro[1]) * rdInverse[1];
            tMax[1] = ((wkgNode->bounds.max)[1] - ro[1]) * rdInverse[1];
        } else {
            tMin[1] = ((wkgNode->bounds.max)[1] - ro[1]) * rdInverse[1];
            tMax[1] = ((wkgNode->bounds.min)[1] - ro[1]) * rdInverse[1];
        }

        if ((tMin[0] > tMax[1]) || (tMin[1] > tMax[0])) {
            continue;
        }

        if (tMin[1] > tMin[0])
            tMin[0] = tMin[1];

        if (tMax[1] < tMax[0])
            tMax[0] = tMax[1];

        if (rd[2] >= 0) {
            tMin[2] = ((wkgNode->bounds.min)[2] - ro[2]) * rdInverse[2];
            tMax[2] = ((wkgNode->bounds.max)[2] - ro[2]) * rdInverse[2];
        } else {
            tMin[2] = ((wkgNode->bounds.max)[2] - ro[2]) * rdInverse[2];
            tMax[2] = ((wkgNode->bounds.min)[2] - ro[2]) * rdInverse[2];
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
            if (wkgNode->childIndex == 0) {
                for(unsigned int prim_i = wkgNode->triangleIndex; prim_i < wkgNode->triangleIndex + wkgNode->numTriangles; prim_i++) {
                    BVHTriangle &triangle = bvhTriangles[prim_i];
                    // skip to avoid self-intersection
                    if (triangle.index == triIndex)
                        continue;
                    float wkgT = intersectTriangle(ro, rd, vertexAtIndex(triangle.tri->v0),
                                                           vertexAtIndex(triangle.tri->v1),
                                                           vertexAtIndex(bvhTriangles[prim_i].tri->v2));
                    if (wkgT < bestT) {
                        return true;
                    }
                }
            } else {
                wkgStack.push(&nodes[wkgNode->childIndex]);
                wkgStack.push(&nodes[wkgNode->childIndex + 1]);
            }
        }

    }

    return false;
}

float *BVH::vertexAtIndex(int index)
{
    
    return &(*vertices)[index * 3];
    
    
}