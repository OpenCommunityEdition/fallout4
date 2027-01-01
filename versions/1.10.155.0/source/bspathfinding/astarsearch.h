#pragma once
#include <float.h>
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/astarnodeheap.h"
#include "bspathfinding/astarqueue.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#if defined(BS_ALT_ASTARSEARCH)   // some objects found this header by another path
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSPathfinding/AStarSearch.h"
#elif defined(BS_ALT2_ASTARSEARCH)
#define BS_FILE "g:\\_f4\\code\\gamesln\\bspathfinding\\AStarSearch.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSPathFinding/AStarSearch.h"
#endif

namespace BSPathManagerUtils {
bool QIsTaskletThread();
}

template <class T, class U>
struct CopyConstructNodeHelper;
template <class T, class U>
struct DefaultConstructNodeHelper;

enum CREATE_ASTARNODE_RESULT {
    ASTAR_CREATED_NEW_NODE,
    ASTAR_MUST_SET_LINKDATA,
    ASTAR_OLD_COST_IS_BETTER,
};

class AStarSearchBase : public BSIntrusiveRefCounted {};

// An A* search over nodes of T joined by links of U. A derived class knows the connections of a node and which node is the goal.
template <class T, class U, int iConnections>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry : protected BSTTuple<unsigned __int64, AStarNode<T, U> *> {
        typedef BSTTuple<unsigned __int64, AStarNode<T, U> *> MyBase;

        MapEntry() {}
        MapEntry(unsigned __int64 aKey, AStarNode<T, U> *apValue) : MyBase(aKey, apValue) {}
        MapEntry(const MapEntry &aRhs) : MyBase(aRhs) {}

        const MapEntry &operator=(const MapEntry &aRhs) {
            MyBase::Set(aRhs);
            return *this;
        }

        MapEntry &operator=(MapEntry &&aRhs) {
            MyBase::Set(aRhs);
            return *this;
        }

        void Set(unsigned __int64 aKey, AStarNode<T, U> *apValue) {
            this->First = aKey;
            this->Second = apValue;
        }

        void SetKey(unsigned __int64 aKey) { this->First = aKey; }
        void SetValue(AStarNode<T, U> *apValue) { this->Second = apValue; }
        unsigned __int64 QKey() const { return this->First; }
        AStarNode<T, U> *QValue() const { return this->Second; }
    };

    typedef AStarNode<T, U> AStarNodeType;
    typedef BSTBTree<unsigned __int64, AStarNode<T, U> *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarMap;
    typedef BSTSmallArray<AStarNode<T, U> *, iConnections> ConnectionArray;

    AStarSearch() : pBestNodeSoFar(nullptr), pLastSearchedNode(nullptr), pStartAStarNode(nullptr), bIsRunningInTasklet(false) {}
    virtual ~AStarSearch() {}

protected:
    virtual bool GetNodeConnections(const AStarNode<T, U> *, ConnectionArray &) = 0;
    virtual bool IsGoalNode(const AStarNode<T, U> *) = 0;

public:
    void ClearSearchData() {
        AStarNodeMap.Clear(false);
        SearchQueue.Clear();
        pBestNodeSoFar = nullptr;
        pLastSearchedNode = nullptr;
        pStartAStarNode = nullptr;
    }

    AStarNode<T, U> *AddStartNode(unsigned __int64 aiKey, const T &aNodeData, float afCost, float afHeuristic) {
        AStarNode<T, U> *pAStarNode = AddNode(aiKey, aNodeData, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pAStarNode;
        return pAStarNode;
    }

    AStarNode<T, U> *AddStartNode(unsigned __int64 aiKey, const T &aNodeData, float afHeuristic) {
        return AddStartNode(aiKey, aNodeData, 0.0f, afHeuristic);
    }

    // Returns nullptr if the search already knows a way to the node that costs no more.
    AStarNode<T, U> *AddNode(unsigned __int64 aiKey, const T &aNodeData, float afCost, float afHeuristic) {
        AStarNode<T, U> *pAStarNode = nullptr;
        switch (GetOrCreateAStarNode(aiKey, afCost, aNodeData, pAStarNode)) {
        case ASTAR_CREATED_NEW_NODE:
            pAStarNode->SetHeuristic(afHeuristic);
            SearchQueue.AddNode(pAStarNode);
            break;
        case ASTAR_MUST_SET_LINKDATA:
            break;
        case ASTAR_OLD_COST_IS_BETTER:
            return nullptr;
        default:
            BSASSERT(356, false, "AstarSearch - Unknown return value from GetOrCreateAStarNode");
            return nullptr;
        }
        return pAStarNode;
    }

    AStarNode<T, U> *AddGoalNode(const T &aNodeData, float afCost, float afHeuristic) {
        AStarNode<T, U> *pNode = NodeHeap.AllocateNode(aNodeData);
        pNode->SetCost(afCost);
        pNode->SetHeuristic(afHeuristic);
        SearchQueue.AddNode(pNode);
        return pNode;
    }

    void AddNode(AStarNode<T, U> *apNode) { SearchQueue.AddNode(apNode); }

    void SetMaxFitness(float afMaxFitness) { SearchQueue.SetMaxFitness(afMaxFitness); }

    // Returns whether the search came to the goal. If not, the arrays get the best path on request.
    template <class Allocator>
    bool Search(BSTArray<T, Allocator> &aReturnArray, BSTArray<U, Allocator> &aReturnLinkArray, bool abReturnBestPathIfFailed) {
        bIsRunningInTasklet = BSPathManagerUtils::QIsTaskletThread();

        AStarNode<T, U> *pBestNode;
        bool bRetValue;
        AStarNode<T, U> *pSolutionNode = BuildNodePath();
        if (pSolutionNode) {
            pBestNode = pSolutionNode;
            bRetValue = true;
        } else if (abReturnBestPathIfFailed) {
            pBestNode = pBestNodeSoFar;
            bRetValue = false;
        } else {
            return false;
        }

        if (pBestNode && QSearchFinished())
            GetPathToNode(pBestNode, aReturnArray, aReturnLinkArray);
        return bRetValue;
    }

    template <class Allocator>
    void GetPathToNode(const AStarNode<T, U> *apFinalNode, BSTArray<T, Allocator> &arReturnArray, BSTArray<U,
                       Allocator> &arReturnLinkArray) {
        if (apFinalNode) {
            arReturnArray.Clear();
            arReturnLinkArray.Clear();
            AllocateSufficient(arReturnArray, 32);
            AllocateSufficient(arReturnLinkArray, 32);

            const AStarNode<T, U> *pCurrent = apFinalNode;
            while (pCurrent->QParentNode()) {
                arReturnArray.Add(pCurrent->QNodeData());
                arReturnLinkArray.Add(pCurrent->QParentLink());
                pCurrent = pCurrent->QParentNode();
            }
            arReturnArray.Add(pCurrent->QNodeData());
            BSASSERT(469, arReturnLinkArray.QSize() == arReturnArray.QSize() - 1, "node/link array size mismatch");

            Reverse(arReturnArray);
            Reverse(arReturnLinkArray);
        }
#ifdef BETAVERSION
        else
            BSCoreMessage::Warning("AstarSearch - Attempting to get path to goal when we don't have a goal node yet");
#endif
    }

    AStarNode<T, U> *BuildNodePath() {
        BuildPathStart();

        bool bResult = false;
        while (!bResult && !QSearchFinished() && !CheckSearchTimer())
            bResult = BuildPathStep();

        return bResult ? pBestNodeSoFar : nullptr;
    }

    void BuildPathStart() {
        if (!QSearchStarted()) {
            pLastSearchedNode = SearchQueue.PopFront();
            BSASSERT(510, pLastSearchedNode,
                     "AstarSearch - We should have at least one node in the queue to begin searching (a start node)");
            pBestNodeSoFar = pLastSearchedNode;
        }
    }

    // Visits one node. Returns true when it is the goal.
    bool BuildPathStep() {
        if (IsGoalNode(pLastSearchedNode)) {
            pBestNodeSoFar = pLastSearchedNode;
            pLastSearchedNode = nullptr;
            return true;
        }

        ConnectedNodes.Clear();
        GetNodeConnections(pLastSearchedNode, ConnectedNodes);

        for (unsigned int i = 0; i < ConnectedNodes.QSize(); i++) {
            AStarNode<T, U> *pConnectedNode = ConnectedNodes[i];
            float fCost = pConnectedNode->QCost();
            BSASSERT(550, !_isnan(fCost) && _finite(fCost), "AstarSearch - Bad node cost");
            float fHeuristic = pConnectedNode->QHeuristic();
            BSASSERT(555, !_isnan(fHeuristic) && _finite(fHeuristic), "AstarSearch - Bad node heuristic");

            SearchQueue.RemoveNode(pConnectedNode);

            if (pLastSearchedNode->QCost() > fCost) {
                BSASSERT(563, false,
                         "AstarSearch - New cost for node is less than previous cost. This means the heuristic is not admissible, "
                         "Check Warnings file");
#ifdef BETAVERSION
                BSCoreMessage::Warning("AstarSearch - New cost (%f) for node is less than previous cost (%f). "
                                       "This means the heuristic is not admissible",
                                       pConnectedNode->QCost(), pLastSearchedNode->QCost());
#endif
                pConnectedNode->SetCost(pLastSearchedNode->QCost());
            }

            if (pLastSearchedNode->QParentNode() == pConnectedNode) {
                BSASSERT(578, false, "AstarSearch - Infinite loop detected. Was the heuristic not admissible?");
                pLastSearchedNode = nullptr;
                break;
            }

            pConnectedNode->SetParentNode(pLastSearchedNode);
            SearchQueue.AddNode(pConnectedNode);

            if (fHeuristic < pBestNodeSoFar->QHeuristic())
                pBestNodeSoFar = pConnectedNode;
        }

        pLastSearchedNode = SearchQueue.PopFront();
        return false;
    }

    AStarNode<T, U> *QBestAStarNode() const { return pBestNodeSoFar; }
    AStarNode<T, U> *QStartNode() { return pStartAStarNode; }
    const AStarNode<T, U> *QStartNode() const { return pStartAStarNode; }
    AStarNodeHeap<T, U, 512> *QAStarNodeBuffer() { return &NodeHeap; }
    AStarMap *QAStarNodeMap() { return &AStarNodeMap; }
    AStarNode<T, U> *QLastAStarNodeSearched() const { return pLastSearchedNode; }

    void ClearSearchNodes() {
        SearchQueue.Clear();
        AStarNodeMap.Clear(false);
    }

    bool QSearchStarted() const { return pLastSearchedNode != nullptr; }
    bool QSearchFinished() const { return pLastSearchedNode == nullptr; }

protected:
    AStarNode<T, U> *GetAStarNode(unsigned __int64 aiKey) {
        AStarNode<T, U> *pRetNode = nullptr;
        AStarNodeMap.GetAt(aiKey, pRetNode);
        return pRetNode;
    }

    const AStarNode<T, U> *GetAStarNode(unsigned __int64 aiKey) const {
        AStarNode<T, U> *pRetNode = nullptr;
        AStarNodeMap.GetAt(aiKey, pRetNode);
        return pRetNode;
    }

private:
    // Finds the node of a key, or has the helper make it. The cost is set unless the old one is as good.
    template <class NodeHelper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const NodeHelper &arHelper,
                                                 AStarNode<T, U> *&arpRetNode) {
        CREATE_ASTARNODE_RESULT eResult;
        if (AStarNodeMap.GetAt(aiKey, arpRetNode)) {
            if (afCost >= arpRetNode->QCost()) {
                eResult = ASTAR_OLD_COST_IS_BETTER;
            } else {
                SearchQueue.RemoveNode(arpRetNode);
                arpRetNode->SetCost(afCost);
                eResult = ASTAR_MUST_SET_LINKDATA;
            }
        } else {
            arpRetNode = arHelper.Create();
            arpRetNode->iKey = aiKey;
            arpRetNode->SetCost(afCost);
            AStarNodeMap.SetAt(aiKey, arpRetNode);
            eResult = ASTAR_CREATED_NEW_NODE;
        }
        return eResult;
    }

protected:
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const T &arNodeData, AStarNode<T, U> *&arpRetNode) {
        CopyConstructNodeHelper<T, U> constructNodeHelper(NodeHeap, arNodeData);
        return GetOrCreateAStarNode<CopyConstructNodeHelper<T, U> >(aiKey, afCost, constructNodeHelper, arpRetNode);
    }

    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, AStarNode<T, U> *&arpRetNode) {
        DefaultConstructNodeHelper<T, U> constructNodeHelper(NodeHeap);
        return GetOrCreateAStarNode<DefaultConstructNodeHelper<T, U> >(aiKey, afCost, constructNodeHelper, arpRetNode);
    }

    // No limit for a time of FLT_MAX.
    void SetSearchTime(float afTime) {
        if (afTime < FLT_MAX)
            SearchTimer.Reset(afTime);
        else
            SearchTimer.Clear();
    }

    bool CheckSearchTimer() const { return SearchTimer.IsSet() && SearchTimer.Check(); }

private:
    AStarNodeHeap<T, U, 512> NodeHeap;
    AStarMap AStarNodeMap;
    AStarQueue<T, U> SearchQueue;
    AStarNode<T, U> *pBestNodeSoFar;
    AStarNode<T, U> *pLastSearchedNode;
    AStarNode<T, U> *pStartAStarNode;
    BSPrecisionTimer SearchTimer;

public:
    ConnectionArray ConnectedNodes;
    bool bIsRunningInTasklet;
};

template <class T, class U>
struct DefaultConstructNodeHelper {
private:
    DefaultConstructNodeHelper(const DefaultConstructNodeHelper<T, U> &arHeap);

public:
    DefaultConstructNodeHelper(AStarNodeHeap<T, U, 512> &arHeap) : rHeap(arHeap) {}
    AStarNode<T, U> *Create() const { return rHeap.AllocateNode(); }

private:
    const DefaultConstructNodeHelper<T, U> &operator=(const DefaultConstructNodeHelper<T, U> &);

    AStarNodeHeap<T, U, 512> &rHeap;
};

template <class T, class U>
struct CopyConstructNodeHelper {
private:
    CopyConstructNodeHelper(const CopyConstructNodeHelper<T, U> &);

public:
    CopyConstructNodeHelper(AStarNodeHeap<T, U, 512> &arHeap, const T &arNodeData) : rHeap(arHeap), rNodeData(arNodeData) {}
    AStarNode<T, U> *Create() const { return rHeap.AllocateNode(rNodeData); }

private:
    const CopyConstructNodeHelper<T, U> &operator=(const CopyConstructNodeHelper<T, U> &);

    AStarNodeHeap<T, U, 512> &rHeap;
    const T &rNodeData;
};
