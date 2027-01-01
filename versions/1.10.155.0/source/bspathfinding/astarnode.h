#pragma once
#include <float.h>
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bspathfinding\\AStarNode.h"

template <class T, class U>
class AStarQueue;
template <class T, class U, int iConnections>
class AStarSearch;

// A place that an A* search has reached. T says what place it is, U how the search came there from the parent.
template <class T, class U>
class AStarNode {
    friend class AStarQueue<T, U>;
    template <class T2, class U2, int iConnections>
    friend class AStarSearch;

public:
    typedef T NodeType;
    typedef U NodeLinkType;

private:
    AStarNode(const AStarNode<T, U> &arNodeData);

public:
    AStarNode() : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}

    AStarNode(const T &arNodeData)
        : fCost(0.0f), fHeuristic(0.0f), NodeData(arNodeData), iKey(0), pParentAStarNode(nullptr), ppPrevNode(nullptr),
                pNextNode(nullptr) {}

    ~AStarNode() {}

    AStarNode<T, U> *QParentNode() const { return pParentAStarNode; }
    void SetParentNode(AStarNode<T, U> *apNode) { pParentAStarNode = apNode; }

    T &QNodeData() { return NodeData; }
    const T &QNodeData() const { return NodeData; }
    void SetNodeData(const T &aNodeData) { NodeData = aNodeData; }

    U &QParentLink() { return ParentLink; }
    const U &QParentLink() const { return ParentLink; }
    void SetParentLink(const U &aLink) { ParentLink = aLink; }

    float QCost() const { return fCost; }

    void SetCost(float afCost) {
        BSASSERT(199, !_isnan(afCost) && _finite(afCost), "AstarSearch - Bad node cost");
        fCost = afCost;
    }

    float QHeuristic() const { return fHeuristic; }

    void SetHeuristic(float afHeuristic) {
        BSASSERT(214, !_isnan(afHeuristic) && _finite(afHeuristic), "AstarSearch - Bad node heuristic");
        fHeuristic = afHeuristic;
    }

    float QFitness() const { return fCost + fHeuristic; }
    unsigned __int64 QKey() const { return iKey; }

private:
    const AStarNode<T, U> &operator=(const AStarNode<T, U> &);

    float fCost;
    float fHeuristic;
    T NodeData;
    U ParentLink;
    unsigned __int64 iKey;
    AStarNode<T, U> *pParentAStarNode;
    AStarNode<T, U> **ppPrevNode;
    AStarNode<T, U> *pNextNode;
};
