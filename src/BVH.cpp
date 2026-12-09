#include "BVH.h"
#include <cstddef>
#include <chrono>

void updateCentroid(BVHTriangle *data) {
    data->centroid[0] = (data->bounds.min[0] + data->bounds.max[0]) / 2;
    data->centroid[1] = (data->bounds.min[1] + data->bounds.max[1]) / 2;
    data->centroid[2] = (data->bounds.min[2] + data->bounds.max[2]) / 2;
}

/*
BVH Class
*/

BVH::BVH(std::vector<float> *verts, std::vector<Triangle> &triangles) {
    const auto constructionStart = std::chrono::steady_clock::now();
    if(verts->size() == 0 || triangles.size() == 0) {return;}

    this->vertices = verts;

    // preallocating the max num of nodes in the tree (binary), using max depth
    size_t maxNodes = 0;
    size_t levelNodes = 1;
    for(uint32_t level = 0; level <= BVH_MAX_CONSTRUCTION_ITER; level++) {
        if(levelNodes > SIZE_MAX - maxNodes) {
            maxNodes = SIZE_MAX;
            break;
        }
        maxNodes += levelNodes;
        if(levelNodes > SIZE_MAX / 2) {
            levelNodes = SIZE_MAX;
        } else {
            levelNodes *= 2;
        }
    }
    nodes.reserve(maxNodes);
    bvhTriangles.resize(triangles.size());

    // Add root node
    nodes.push_back(BVHNode{});
    BVHNode *root = &nodes[0];
    root->triangleIndex = 0;

    const auto boundsStart = std::chrono::steady_clock::now();
    // Creates per-triangle bounds independently, then merge thread-local root bounds.
#pragma omp parallel
    {
        AABB threadBounds;

#pragma omp for schedule(static)
        for (std::ptrdiff_t triIndex = 0;
             triIndex < static_cast<std::ptrdiff_t>(triangles.size());
             triIndex++) {
            Triangle &tri = triangles[static_cast<std::size_t>(triIndex)];
            BVHTriangle &currTri = bvhTriangles[static_cast<std::size_t>(triIndex)];
            currTri.index = static_cast<uint32_t>(triIndex);
            currTri.tri = &tri;

            currTri.bounds.includePoint(vertexAtIndex(tri.v0));
            currTri.bounds.includePoint(vertexAtIndex(tri.v1));
            currTri.bounds.includePoint(vertexAtIndex(tri.v2));
            updateCentroid(&currTri);

            threadBounds.includeBounds(currTri.bounds);
        }

#pragma omp critical
        root->bounds.includeBounds(threadBounds);
    }
    root->numTriangles = static_cast<uint32_t>(triangles.size());

    const double boundsElapsed = std::chrono::duration<double>(
        std::chrono::steady_clock::now() - boundsStart).count();

    const auto splitStart = std::chrono::steady_clock::now();

    // Recursive function
    if(root->numTriangles > BVH_MIN_TRI_IN_BOUNDS) {
        // splitNodesRecursive(0, 0);
        splitNodesIter();
        // splitNodesParallel();
    }

    const double splitElapsed = std::chrono::duration<double>(
        std::chrono::steady_clock::now() - splitStart).count();
    const double constructionElapsed = std::chrono::duration<double>(
        std::chrono::steady_clock::now() - constructionStart).count();

    printf("BVH triangle bounds: %.4f s\n", boundsElapsed);
    printf("BVH tree split: %.4f s\n", splitElapsed);
    printf("BVH total construction: %.4fs\n", constructionElapsed);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Sequential Implementations of BVH Construction
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void BVH::splitNodesIter() {
    std::stack<std::pair<uint32_t, uint8_t>> wkgStack;
    std::pair<uint32_t, uint8_t> wkgPair;
    uint32_t node_i;
    uint8_t depth;
    BVHNode *node;

    wkgStack.push({0, 0});
    
    while(wkgStack.size() != 0) {
        wkgPair= wkgStack.top();
        wkgStack.pop();
        node_i = wkgPair.first;
        depth = wkgPair.second;

        if(depth < BVH_MAX_CONSTRUCTION_ITER) {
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
                wkgStack.push({nextIndex + 1, depth + 1});
                wkgStack.push({nextIndex, depth + 1});
            }
        }
    }
}

void BVH::splitNodesRecursive(uint32_t node_i, uint8_t depth) {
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
        splitNodesRecursive(nextIndex, depth + 1);
        splitNodesRecursive(nextIndex + 1, depth + 1);
    }
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Parallel Implementation of BVH Construction
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

struct BVH::BVHTaskQueue{
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    bool running = true;
    uint8_t workingThreads = 0;
    std::queue<std::pair<uint32_t, uint8_t>> taskQueue;

    BVHTaskQueue() {
        pthread_mutex_init(&mutex, NULL);
        pthread_cond_init(&cond, NULL);
    }
};

struct BVH::BVHThreadArgs {
    uint8_t tid;
    BVH *instance;
    pthread_mutex_t *nodesMutex;
    BVHTaskQueue *queue;
};

void BVH::splitNodesParallel() {
    uint8_t numThreads = 10;

    BVHTaskQueue queue;
    pthread_t workerThreads[numThreads];

    pthread_mutex_t nodesMutex;

    pthread_mutex_init(&nodesMutex, NULL);

    for(uint8_t worker_i = 0; worker_i < numThreads; worker_i++) {
        BVHThreadArgs *args = (BVHThreadArgs *)malloc(sizeof(BVHThreadArgs));
        args->instance = this;
        args->tid = worker_i + 1;
        args->queue = &queue;
        args->nodesMutex = &nodesMutex;
        if(pthread_create(&workerThreads[worker_i], NULL, &BVHWorkerStaticEntry, (void *)args) != 0) {
            printf("Failed to create thread %d\n", worker_i);
            exit(1);
        }
    }

    pthread_mutex_lock(&queue.mutex);
    queue.taskQueue.push({0, 0});
    pthread_cond_broadcast(&queue.cond);
    pthread_mutex_unlock(&queue.mutex);

    for(uint8_t worker_i = 0; worker_i < numThreads; worker_i++) {
        if(pthread_join(workerThreads[worker_i], NULL) != 0) {
            printf("Failed to join thread %d\n", worker_i);
            exit(1);
        }
    }

    pthread_mutex_destroy(&queue.mutex);
    pthread_cond_destroy(&queue.cond);
    pthread_mutex_destroy(&nodesMutex);
}

void *BVH::BVHWorkerStaticEntry(void *args) {
    BVHThreadArgs *arg = static_cast<BVHThreadArgs*>(args);

    BVH *instance = arg->instance;
    uint8_t tid = arg->tid;
    BVHTaskQueue *queue = arg->queue;
    pthread_mutex_t *nodesMutex = arg->nodesMutex;

    free(args);

    instance->BVHWorkerFunc(tid, queue, nodesMutex);
    return nullptr;
}

void BVH::BVHWorkerFunc(uint8_t tid, BVHTaskQueue *queue, pthread_mutex_t *nodesMutex) {
    // printf("[Thread %d] Starting Thread\n", tid);
    while(true) {
        pthread_mutex_lock(&queue->mutex);

        // printf("[Thread %d] Waiting for Task\n", tid);
        // Busy wait while task queue is tempty, as long as queue is running and there are active threads
        while(queue->taskQueue.size() == 0 && !(!queue->running && queue->workingThreads == 0)) {
            pthread_cond_wait(&queue->cond, &queue->mutex);
        }

        // Exit the loop if there are no tasks, the task pool is not running, and there are no threads waiting to execute
        if(queue->taskQueue.size() == 0 && !queue->running && queue->workingThreads == 0) {
            // printf("[Thread %d] Exiting\n", tid);
            pthread_mutex_unlock(&queue->mutex);
            break;
        }

        // grab first task in queue
        std::pair<uint32_t, uint8_t> working_node = queue->taskQueue.front();
        uint32_t node_i = working_node.first;
        uint8_t depth = working_node.second;
        queue->taskQueue.pop();
        queue->workingThreads++;

        // printf("[Thread %d] Grabbed Task at node index %d with depth %u\n", tid, node_i, depth);
        pthread_mutex_unlock(&queue->mutex);

        if(depth >= BVH_MAX_CONSTRUCTION_ITER) {
            pthread_mutex_lock(&queue->mutex);
            queue->workingThreads--;
            if(queue->taskQueue.size() == 0 && !queue->running && queue->workingThreads == 0) {
                pthread_cond_broadcast(&queue->cond);
            } else if(queue->taskQueue.size() == 0 && queue->workingThreads == 0) {
                queue->running = false;
                pthread_cond_broadcast(&queue->cond);
            }
            pthread_mutex_unlock(&queue->mutex);
            continue;
        }
        
        pthread_mutex_lock(nodesMutex);
        BVHNode node = nodes[node_i];
        pthread_mutex_unlock(nodesMutex);

        BVHNode leftChild{}, rightChild{};
    
        leftChild.triangleIndex = node.triangleIndex;
        rightChild.triangleIndex = node.triangleIndex;
    
        BVHSplitInfo splitInfo = determineSplit(node);

        for(uint32_t prim_i = node.triangleIndex; prim_i < node.triangleIndex + node.numTriangles; prim_i++) {
            // if(prim_i > bvhTriangles.size()) {fprintf(stderr, "Primitive out of bounds (NT: %d, TI: %d) {NI: %d,D: %d}\n", bvhTriangles.size(), prim_i, node_i, depth); break;}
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
            pthread_mutex_lock(nodesMutex);
            uint32_t nextIndex = nodes.size();
            nodes[node_i].childIndex = nextIndex;
            nodes.push_back(leftChild);
            nodes.push_back(rightChild);
            pthread_mutex_unlock(nodesMutex);

            if(depth < BVH_MAX_CONSTRUCTION_ITER) {
                uint8_t newDepth = depth + 1;
                pthread_mutex_lock(&queue->mutex);
                queue->taskQueue.push({nextIndex, newDepth});
                // printf("[Thread %d] Pushing node %d onto the queue with depth %u\n", tid, nextIndex, newDepth);
                queue->taskQueue.push({nextIndex + 1, newDepth});
                // printf("[Thread %d] Pushing node %d onto the queue with depth %u\n", tid, nextIndex + 1, newDepth);
                pthread_cond_broadcast(&queue->cond);
                pthread_mutex_unlock(&queue->mutex);
            }
        }
        
        // Make thread idle
        pthread_mutex_lock(&queue->mutex);
        queue->workingThreads--;

        // If this is the last working process, broadcast to every thread so they can exit
        if(queue->taskQueue.size() == 0 && !queue->running && queue->workingThreads == 0) {
            pthread_cond_broadcast(&queue->cond);
        } else if(queue->taskQueue.size() == 0 && queue->workingThreads == 0) {
            queue->running = false;
            pthread_cond_broadcast(&queue->cond);
        }

        pthread_mutex_unlock(&queue->mutex);
    }
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// BVH Helper Methods
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

BVH::BVHSplitInfo BVH::determineSplit(BVHNode &node) {
    float x = node.bounds.axisSize(0);
    float y = node.bounds.axisSize(1);
    float z = node.bounds.axisSize(2);
    unsigned int axis = x > std::fmax(y, z) ? 0 : y > z ? 1 : 2;

    float value = (node.bounds.min[axis] + node.bounds.max[axis]) / 2;

    return BVHSplitInfo{axis, value};
}

void BVH::printInOrderTraversal(uint32_t node_i, const std::string &prefix, bool isRight, bool isLeft) {
    BVHNode &node = nodes[node_i];
    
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
                    if (triIndex >= 0 && triangle.index == static_cast<uint32_t>(triIndex))
                        continue;
                    float wkgT = intersectTriangle(ro, rd, vertexAtIndex(triangle.tri->v0),
                                                           vertexAtIndex(triangle.tri->v1),
                                                           vertexAtIndex(triangle.tri->v2));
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