#pragma once
#include "bscore/bstobjectarena.h"
#include "bspathfinding/astarnode.h"

// The memory of the nodes of a search.
template <class T, class U, int iNodesPerPage>
class AStarNodeHeap {
public:
    typedef AStarNode<T, U> AStarNodeType;

    AStarNodeHeap() {}
    ~AStarNodeHeap() {}

    AStarNode<T, U> *AllocateNode() { return Arena.Allocate(); }
    AStarNode<T, U> *AllocateNode(const T &arNodeData) { return Arena.Allocate(arNodeData); }
    void DeallocateNode(AStarNode<T, U> *);

private:
    BSTObjectArena<AStarNode<T, U>, BSTObjectArenaHeapAlloc, iNodesPerPage> Arena;
};
