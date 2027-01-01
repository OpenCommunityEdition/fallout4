#pragma once
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstbtree.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/astarnodeheap.h"
#include "bspathfinding/astarqueue.h"
#include "bssystem/bstsmartpointer.h"

struct BSTObjectArenaHeapAlloc;
template <class T, class U, int V> class AStarNodeHeap;
template <class T, class U> class AStarNode;
template <class T, class U> struct CopyConstructNodeHelper;
template <class T, class U> struct DefaultConstructNodeHelper;

enum CREATE_ASTARNODE_RESULT {
    ASTAR_CREATED_NEW_NODE,
    ASTAR_MUST_SET_LINKDATA,
    ASTAR_OLD_COST_IS_BETTER,
};

class AStarSearchBase : public BSIntrusiveRefCounted {
};

template <class T, class U, int V>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry : protected BSTTuple<unsigned __int64, AStarNode<T, U> *> {
        typedef BSTTuple<unsigned __int64, AStarNode<T, U> *> MyBase;
        MapEntry(const typename AStarSearch<T, U, V>::MapEntry & aRhs);
        MapEntry(unsigned __int64, AStarNode<T, U> *);
        MapEntry();
        typename AStarSearch<T, U, V>::MapEntry & operator=(typename AStarSearch<T, U, V>::MapEntry && aRhs);
        const typename AStarSearch<T, U, V>::MapEntry & operator=(const typename AStarSearch<T, U, V>::MapEntry & aRhs);
        void Set(unsigned __int64 aKey, AStarNode<T, U> * apValue);
        void SetKey(unsigned __int64);
        void SetValue(AStarNode<T, U> * apValue);
        unsigned __int64 QKey() const;
        AStarNode<T, U> * QValue() const;
    };
    typedef AStarNode<T, U> AStarNodeType;
    typedef BSTBTree<unsigned __int64, AStarNode<T, U> *, typename AStarSearch<T, U, V>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarMap;
    typedef BSTSmallArray<AStarNode<T, U> *, V> ConnectionArray;
    virtual ~AStarSearch();
protected:
    virtual bool GetNodeConnections(const AStarNode<T, U> *, BSTSmallArray<AStarNode<T, U> *, V> &) = 0;
    virtual bool IsGoalNode(const AStarNode<T, U> *) = 0;
public:
    AStarSearch();
    void ClearSearchData();
    AStarNode<T, U> * AddStartNode(unsigned __int64 aiKey, const T & aNodeData, float afCost, float afHeuristic);
    AStarNode<T, U> * AddStartNode(unsigned __int64 aiKey, const T & aNodeData, float afHeuristic);
    void AddNode(AStarNode<T, U> * apNode);
    AStarNode<T, U> * AddNode(unsigned __int64 aiKey, const T & aNodeData, float afCost, float afHeuristic);
    AStarNode<T, U> * AddGoalNode(const T & aNodeData, float afCost, float afHeuristic);
    void SetMaxFitness(float afMaxFitness);
    AStarNode<T, U> * BuildNodePath();
    void BuildPathStart();
    bool BuildPathStep();
    AStarNode<T, U> * QBestAStarNode() const;
    AStarNode<T, U> * QStartNode();
    const AStarNode<T, U> * QStartNode() const;
    AStarNodeHeap<T, U, 512> * QAStarNodeBuffer();
    BSTBTree<unsigned __int64, AStarNode<T, U> *, typename AStarSearch<T, U, V>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> * QAStarNodeMap();
    AStarNode<T, U> * QLastAStarNodeSearched() const;
    void ClearSearchNodes();
    bool QSearchStarted() const;
    bool QSearchFinished() const;
protected:
    AStarNode<T, U> * GetAStarNode(unsigned __int64 aiKey);
    const AStarNode<T, U> * GetAStarNode(unsigned __int64 aiKey) const;
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const T & arNodeData, AStarNode<T, U> *& arpRetNode);
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, AStarNode<T, U> *& arpRetNode);
    void SetSearchTime(float afTime);
    bool CheckSearchTimer() const;
private:
    AStarNodeHeap<T, U, 512> NodeHeap;
    BSTBTree<unsigned __int64, AStarNode<T, U> *, typename AStarSearch<T, U, V>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<T, U> SearchQueue;
    AStarNode<T, U> * pBestNodeSoFar;
    AStarNode<T, U> * pLastSearchedNode;
    AStarNode<T, U> * pStartAStarNode;
    BSPrecisionTimer SearchTimer;
public:
    BSTSmallArray<AStarNode<T, U> *, V> ConnectedNodes;
    bool bIsRunningInTasklet;
};

template <class T, class U>
struct DefaultConstructNodeHelper {
private:
    DefaultConstructNodeHelper(const DefaultConstructNodeHelper<T, U> & arHeap);
public:
    DefaultConstructNodeHelper(AStarNodeHeap<T, U, 512> & arHeap);
    AStarNode<T, U> * Create() const;
private:
    const DefaultConstructNodeHelper<T, U> & operator=(const DefaultConstructNodeHelper<T, U> &);
    AStarNodeHeap<T, U, 512> & rHeap;
};

template <class T, class U>
struct CopyConstructNodeHelper {
private:
    CopyConstructNodeHelper(const CopyConstructNodeHelper<T, U> &);
public:
    CopyConstructNodeHelper(AStarNodeHeap<T, U, 512> & arHeap, const T & arNodeData);
    AStarNode<T, U> * Create() const;
private:
    const CopyConstructNodeHelper<T, U> & operator=(const CopyConstructNodeHelper<T, U> &);
    AStarNodeHeap<T, U, 512> & rHeap;
    const T & rNodeData;
};
