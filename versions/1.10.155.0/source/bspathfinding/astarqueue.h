#pragma once
#include <string.h>
#include "bspathfinding/astarnode.h"

// The nodes that a search has still to visit, in buckets by fitness. Each bucket is a sorted list.
template <class T, class U>
class AStarQueue {
public:
    typedef AStarNode<T, U> AStarNodeType;

    AStarQueue() : fMaxFitness(-1.0f) { memset(Buckets, 0, sizeof(Buckets)); }
    ~AStarQueue() {}

    void SetMaxFitness(float afMaxFitness) { fMaxFitness = afMaxFitness; }

    void AddNode(AStarNode<T, U> *apNode) {
        unsigned int iBucket = GetBucketForNode(apNode);
        AStarNode<T, U> **ppCurrent = &Buckets[iBucket];

        while (*ppCurrent && (*ppCurrent)->QFitness() < apNode->QFitness())
            ppCurrent = &(*ppCurrent)->pNextNode;

        if (*ppCurrent)
            (*ppCurrent)->ppPrevNode = &apNode->pNextNode;
        apNode->pNextNode = *ppCurrent;
        apNode->ppPrevNode = ppCurrent;
        *ppCurrent = apNode;
    }

    // Takes the node of the lowest fitness out.
    AStarNode<T, U> *PopFront() {
        AStarNode<T, U> *pRet = nullptr;

        for (unsigned int i = 0; i < 20; i++) {
            AStarNode<T, U> *&rpBucket = Buckets[i];
            if (rpBucket) {
                pRet = rpBucket;
                if (pRet->pNextNode) {
                    pRet->pNextNode->ppPrevNode = &rpBucket;
                    rpBucket = rpBucket->pNextNode;
                } else {
                    rpBucket = nullptr;
                }
                pRet->ppPrevNode = nullptr;
                pRet->pNextNode = nullptr;
                break;
            }
        }

        return pRet;
    }

    void RemoveNode(AStarNode<T, U> *apNode) {
        if (apNode->ppPrevNode)
            *apNode->ppPrevNode = apNode->pNextNode;

        if (apNode->pNextNode)
            apNode->pNextNode->ppPrevNode = apNode->ppPrevNode;

        apNode->ppPrevNode = nullptr;
        apNode->pNextNode = nullptr;
    }

    void Clear() { memset(Buckets, 0, sizeof(Buckets)); }
    void CheckList();

    unsigned int GetBucketForNode(AStarNode<T, U> *apNode) {
        float fNodeFitness = apNode->QFitness();
        if (fNodeFitness >= fMaxFitness)
            return 19;
        else
            return (unsigned int)(fNodeFitness * 19.0f / fMaxFitness);
    }

private:
    float fMaxFitness;
    AStarNode<T, U> *Buckets[20];
};
