#pragma once
#include "bscore/bstobjectarena.h"

struct BSTObjectArenaHeapAlloc;
template <class T, class U> class AStarNode;

template <class T, class U, int V>
class AStarNodeHeap {
public:
    typedef AStarNode<T, U> AStarNodeType;
    AStarNodeHeap();
    ~AStarNodeHeap();
    AStarNode<T, U> * AllocateNode(const T & arNodeData);
    AStarNode<T, U> * AllocateNode();
    void DeallocateNode(AStarNode<T, U> *);
private:
    BSTObjectArena<AStarNode<T, U>, BSTObjectArenaHeapAlloc, 512> Arena;
};
