#pragma once
#include <float.h>
#include <type_traits>
#include "bscore/bsassert.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmesh.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "shared/misc/xgamesetting.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\CombatPathBuilder.inl"

class CombatPathingGoalPolicyStandard;
template <class T, class U> class CombatNavmeshSearchTunnel;

extern SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost;
extern SettingT<GameSettingCollection> fCombatPathingLocationCenterOffsetMult;
extern SettingT<GameSettingCollection> fCombatPathingPreferredAreaCostMult;
#ifdef BETAVERSION
extern SettingT<INISettingCollection> bDebugCombatPathingSystem;
#endif

namespace CombatPathBuilderUtilities {

// The goal of the standard policy is known from the start. The others have to search for it, which takes the open builder.
template <class GoalPolicy>
struct BuilderSelector {
    typedef typename std::conditional<std::is_base_of<CombatPathingGoalPolicyStandard, GoalPolicy>::value, CombatPathBuilderStandard,
                                      CombatPathBuilderOpen>::type Builder;
};

// The policy for another path of the same request: GoalPolicy::RepathPolicy, or the standard one, as the goal is known then.
template <class GoalPolicy>
struct RepathPolicySelector {
    template <class T> static typename T::RepathPolicy *Select(typename T::RepathPolicy *);
    template <class T> static CombatPathingGoalPolicyStandard *Select(...);
    typedef typename std::remove_pointer<decltype(Select<GoalPolicy>(0))>::type Policy;
};

// The policy for building a path again: GoalPolicy::RebuildPolicy, or the same one.
template <class GoalPolicy>
struct RebuildPolicySelector {
    template <class T> static typename T::RebuildPolicy *Select(typename T::RebuildPolicy *);
    template <class T> static T *Select(...);
    typedef typename std::remove_pointer<decltype(Select<GoalPolicy>(0))>::type Policy;
};

template <class Request, class GoalPolicy, class SearchPolicy>
CombatPathBuilder *CreateBuilder(Request *apRequest, const BSTSmartPointer<BSPathingSolution> &arspSolution) {
    typedef CombatPathBuilderT<typename BuilderSelector<GoalPolicy>::Builder, GoalPolicy, SearchPolicy> Builder;
    return new Builder(BSTSmartPointer<Request>(apRequest), arspSolution);
}

template <class Request>
CombatPathBuilder *CreateBuilder(Request *apRequest, const BSTSmartPointer<BSPathingSolution> &arspSolution) {
    typedef typename Request::GoalPolicy GoalPolicy;
    typedef typename Request::SearchPolicy SearchPolicy;
    if (apRequest->QRepathing())
        return CreateBuilder<Request, typename RepathPolicySelector<GoalPolicy>::Policy, SearchPolicy>(apRequest, arspSolution);
    if (apRequest->QRebuilding())
        return CreateBuilder<Request, typename RebuildPolicySelector<GoalPolicy>::Policy, SearchPolicy>(apRequest, arspSolution);
    return CreateBuilder<Request, GoalPolicy, SearchPolicy>(apRequest, arspSolution);
}

template <class GoalPolicy>
unsigned int GetBuilderType() {
    return BuilderSelector<GoalPolicy>::Builder::GetClassType();
}

template <class Request>
unsigned int GetBuilderType(Request *apRequest) {
    typedef typename Request::GoalPolicy GoalPolicy;
    if (apRequest->QRepathing())
        return GetBuilderType<typename RepathPolicySelector<GoalPolicy>::Policy>();
    if (apRequest->QRebuilding())
        return GetBuilderType<typename RebuildPolicySelector<GoalPolicy>::Policy>();
    return GetBuilderType<GoalPolicy>();
}

}  // namespace CombatPathBuilderUtilities

template <class T, class U, class V>
CombatNavmeshSearch *CombatPathBuilderT<T, U, V>::CreateNavmeshSearch() {
    CombatNavmeshSearch *psearch = 0;
    switch (this->spRequest->QSearchType()) {
    case CombatPathingRequest::SEARCH_NORMAL:
        psearch = new CombatNavmeshSearchT<U, V>(this, this->spRequest);
        break;
    case CombatPathingRequest::SEARCH_TUNNEL:
    case CombatPathingRequest::SEARCH_TUNNEL_RESTRICTED:
    case CombatPathingRequest::SEARCH_TUNNEL_EXIT:
        psearch = new CombatNavmeshSearchTunnel<U, V>(this, this->spRequest);
        break;
    default:
        BSASSERT(172, false, "Invalid search type in CombatPathBuilderT::CreateSearch");
        break;
    }
    return psearch;
}

inline CombatNavmeshSearchNode CombatNavmeshSearch::CreateSearchNode(const BSFastNavmeshTriLocation &arSearchNode, float afDistance,
                                                                     unsigned short ausUserData, unsigned char aucGoalIndex,
                                                                     CombatFlagsT<char> aFlags) {
    return CombatNavmeshSearchNode::CreateNode(
        arSearchNode, afDistance, ausUserData, aucGoalIndex,
        aFlags | (spRequest->CheckLocationPreferred(arSearchNode.Location) ? CombatNavmeshSearchNode::PREFERRED : 0));
}

template <class T, class U>
CombatNavmeshSearchT<T, U>::CombatNavmeshSearchT(CombatPathBuilder *apBuilder, const BSTSmartPointer<CombatPathingRequest> &arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!spRequest->SetupSearch(this))
        eState = FAILED;
    T::Setup(this);
    U::Setup(this);
}

template <class T, class U>
CombatNavmeshSearch::Node *CombatNavmeshSearchT<T, U>::AddStartNode(const BSFastNavmeshTriLocation &arStartNode, float afCost) {
    CombatNavmeshSearchNode node = CreateSearchNode(arStartNode, 0.0f, 0, 0, 0);
    return AStarSearch::AddStartNode(U::GetNodeKey(node), node, afCost, T::GetHeuristic(node));
}

template <class T, class U>
void CombatNavmeshSearchT<T, U>::AddStartNodes(const BSScrapArray<BSFastNavmeshTriLocation> &arStartNodeArray) {
    for (const BSFastNavmeshTriLocation &rstartNode : arStartNodeArray)
        AddStartNode(rstartNode, 0.0f);
}

template <class T, class U>
CombatNavmeshSearch::Node *CombatNavmeshSearchT<T, U>::AddNode(const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink,
        Node *apParentNode, float afCostMult) {
    const CombatNavmeshSearchNode &parentNode = apParentNode->QNodeData();
    float fcost = U::CalculateCost(parentNode, arNode, arLink, (parentNode.Location - arNode.Location).Length());
    BSClamp(fcost, 0.0f, fCombatPathingAddNodeMaxCost.Float());
    fcost = apParentNode->QCost() + fcost * afCostMult;
    unsigned int uikey = U::GetNodeKey(arNode);
    Node *pnode = AStarSearch::AddNode(uikey, arNode, fcost, T::GetHeuristic(arNode));
    if (pnode) {
        pnode->SetParentNode(apParentNode);
        pnode->SetParentLink(arLink);
    }
    return pnode;
}

template <class T, class U>
CombatNavmeshSearch::Node *CombatNavmeshSearchT<T, U>::AddGoalNode(Node &arNode, const NiPoint3 &arLocation, unsigned short ausUserData) {
    CombatNavmeshSearchNode goalNode =
        CreateSearchNode(arNode.QNodeData(), arNode.QNodeData().QDistance(), ausUserData, arNode.QNodeData().QGoalIndex(),
                         arNode.QNodeData().QFlags() | (CombatNavmeshSearchNode::PROCESSED | CombatNavmeshSearchNode::GOAL));
    goalNode.Location = arLocation;

    float fgoalHeuristic = T::GetGoalHeuristic(goalNode) *
                           (arNode.QNodeData().QFlag(CombatNavmeshSearchNode::PREFERRED) ? fCombatPathingPreferredAreaCostMult.Float() : 1.0f);
    Node *pgoalNode = 0;
    if (fgoalHeuristic < NI_INFINITY) {
        Node &previousNode = arNode.QParentNode() ? *arNode.QParentNode() : arNode;
        float fdistance = (goalNode.Location - previousNode.QNodeData().Location).Length();
        float fgoalCost = U::CalculateCost(previousNode.QNodeData(), goalNode, BSFastNavmeshEdgeHandle(), fdistance);
        if (fgoalCost < NI_INFINITY) {
            goalNode.SetDistance(previousNode.QNodeData().QDistance() + fdistance);
            goalNode.IncrementGoalIndex();
            pgoalNode = AStarSearch::AddGoalNode(goalNode, previousNode.QCost() + fgoalCost, fgoalHeuristic);
            pgoalNode->SetParentNode(&previousNode);
            pgoalNode->SetParentLink(arNode.QParentLink());
#ifdef BETAVERSION
            if (bDebugCombatPathingSystem.Bool() && spRequest->QDebugData())
                spRequest->QDebugData()->AddNode(*pgoalNode, CombatPathingGoalPolicy::POTENTIAL_GOAL);
#endif
        }
    }
    return pgoalNode;
}

template <class T, class U>
CombatNavmeshSearch::STATE CombatNavmeshSearchT<T, U>::Search() {
    if (eState != FAILED) {
        STATE eresult = FAILED;
        SetupSearch();
        if (StartSearch()) {
            if (AStarSearch::Search(NodeArray, LinkArray, spRequest->GetAllowIncompletePath()))
                eresult = FINISHED;
            else
                eresult = QSearchFinished() ? CombatNavmeshSearch::FAILED : CombatNavmeshSearch::NONE;

            if (eresult == FAILED && pAlternateGoalNode) {
                GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                eresult = FINISHED;
            }

            if (eresult == FINISHED && !NodeArray.QEmpty()) {
                // There is no edge to cross when the path stays in one triangle.
                if (NodeArray.QSize() == 2 &&
                    static_cast<BSFastNavmeshTriHandle>(NodeArray.GetFirst()) == static_cast<BSFastNavmeshTriHandle>(NodeArray.GetLast()))
                    LinkArray.Clear();

                NiPoint3 goalLocation;
                if (T::GetGoalLocation(goalLocation)) {
                    if (NodeArray.QSize() == 1)
                        NodeArray.Add(NodeArray[0]);
                    if (spRequest->CheckGoalLocation(goalLocation, CombatNavmeshSearch::QBuilder().GetGoalRadius()))
                        NodeArray[NodeArray.QSize() - 1].Location = goalLocation;
                    else
                        eresult = FAILED;
                }
            }
        }
        eState = eresult;
    }

    if (eState != CombatNavmeshSearch::NONE)
        FinishSearch();
    return eState;
}

template <class T, class U>
bool CombatNavmeshSearchT<T, U>::StartSearch() {
    bool bresult = QSearchStarted();
    if (!bresult && spRequest->StartSearch(this)) {
        T::StartSearch(this);
        U::StartSearch(this);
        bresult = true;
    }
    return bresult;
}

template <class T, class U>
void CombatNavmeshSearchT<T, U>::FinishSearch() {
    if (!spRequest->FinishSearch(this))
        eState = FAILED;
    T::FinishSearch(this);
    U::FinishSearch(this);
}

template <class T, class U>
bool CombatNavmeshSearchT<T, U>::GetNodeConnections(const Node *apNode, BSTSmallArray<Node *, 3> &arNodes) {
    BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > nodeArray(3);
    if (!QCurrentNode().QNodeData().QFlag(CombatNavmeshSearchNode::PROCESSED) && !U::GetNodeConnections(apNode, nodeArray)) {
        BSFastNavmeshTriHandle hparentTriangle =
            apNode->QParentNode() ? BSFastNavmeshTriHandle(apNode->QParentNode()->QNodeData()) : BSFastNavmeshTriHandle(0, USHRT_MAX);
        for (unsigned int i = 0; i < 3; ++i) {
            BSFastNavmeshEdgeHandle hedge(apNode->QNodeData(), i);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            if (!BSNavmesh::GetMatchingEdge(hedge, hmatchingEdge))
                continue;

            BSFastNavmeshTriHandle hmatchingTriangle(hmatchingEdge);
            if (hparentTriangle == hmatchingTriangle || IsInArray(U::QBuilder().QBadLinkArray(), hedge) ||
                !U::CanCrossEdge(hedge, hmatchingEdge))
                continue;

            // The point of the edge that is closest to the node, moved some way to the center of the next triangle
            NiPoint3 edgeVertexArray[2];
            hmatchingEdge.pNavMesh->GetEdgeVertices(hmatchingEdge.usTriangle, hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                                                    &edgeVertexArray[1]);
            NiPoint3 vec = edgeVertexArray[1] - edgeVertexArray[0];
            float fvecSquaredLength = BSMAX(vec.SqrLength(), 0.0001f);
            float fdot = BSLimit((apNode->QNodeData().Location - edgeVertexArray[0]).Dot(vec) / fvecSquaredLength, 0.0f, 1.0f);
            NiPoint3 location = edgeVertexArray[0] + vec * fdot;
            location += (BSNavmesh::GetCenter(hmatchingTriangle) - location) * fCombatPathingLocationCenterOffsetMult.Float();
            if (spRequest->CheckLocation(location)) {
                nodeArray.Add(CreateSearchNode(BSFastNavmeshTriLocation(hmatchingTriangle, location), 0.0f, 0, 0, 0), hedge);
            }
        }
    }

    for (unsigned int i = 0; i < nodeArray.QSize(); ++i) {
        Node *pnode = CreateNode(apNode, nodeArray[i].First, nodeArray[i].Second);
        if (pnode)
            arNodes.Add(pnode);
    }
    QCurrentNode().QNodeData().SetFlag(CombatNavmeshSearchNode::PROCESSED, true);
    return true;
}

template <class T, class U>
bool CombatNavmeshSearchT<T, U>::IsGoalNode(const Node *apNode) {
    CombatPathingGoalPolicy::RESULT eresult = static_cast<CombatPathingGoalPolicy::RESULT>(T::IsGoal(apNode->QNodeData()));
    if (eresult == CombatPathingGoalPolicy::WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (eresult == CombatPathingGoalPolicy::ALTERNATE_GOAL) {
        pAlternateGoalNode = apNode;
    } else if (eresult == CombatPathingGoalPolicy::POTENTIAL_GOAL) {
        // Only some policies have a heuristic for the goal itself: the node goes back to the queue with that.
        Node &goalNode = QCurrentNode();
        float fgoalHeuristic = T::GetGoalHeuristic(goalNode.QNodeData());
        if (fgoalHeuristic < NI_INFINITY) {
            goalNode.SetHeuristic(fgoalHeuristic);
            goalNode.QNodeData().IncrementGoalIndex();
            AStarSearch::AddNode(&goalNode);
        }
    }
#ifdef BETAVERSION
    if (bDebugCombatPathingSystem.Bool() && spRequest->QDebugData())
        spRequest->QDebugData()->AddNode(*apNode, eresult);
#endif
    return eresult == CombatPathingGoalPolicy::GOAL;
}

template <class T, class U>
CombatNavmeshSearch::Node *CombatNavmeshSearchT<T, U>::CreateNode(const Node *apParentNode, const CombatNavmeshSearchNode &arNode,
        const BSFastNavmeshEdgeHandle &arLink) {
    Node *pnode = 0;
    if (apParentNode && (spRequest->QSearchRadius() >= NI_INFINITY || (arNode.Location - spRequest->GetOrigin().GetLocation()).SqrLength() <=
                                                                      spRequest->QSearchRadius() * spRequest->QSearchRadius())) {
        float fdistance = (arNode.Location - apParentNode->QNodeData().Location).Length();
        float ftotalDistance = fdistance + apParentNode->QNodeData().QDistance();
        if (ftotalDistance <= spRequest->QSearchDistance()) {
            float fcost = U::CalculateCost(apParentNode->QNodeData(), arNode, arLink, fdistance);
            if (fcost < NI_INFINITY) {
                fcost += apParentNode->QCost();
                switch (GetOrCreateAStarNode(U::GetNodeKey(arNode), fcost, pnode)) {
                case ASTAR_CREATED_NEW_NODE:
                    pnode->SetNodeData(arNode);
                    pnode->QNodeData().SetDistance(ftotalDistance);
                    pnode->SetHeuristic(T::GetHeuristic(arNode));
                    pnode->SetParentLink(arLink);
                    break;
                case ASTAR_MUST_SET_LINKDATA:
                    pnode->SetParentLink(arLink);
                    pnode->QNodeData().Location = arNode.Location;
                    pnode->QNodeData().SetDistance(ftotalDistance);
                    break;
                default:
                    pnode = 0;
                    break;
                }
            }
        }
    }
    return pnode;
}

template <class T, class U>
CombatPathingGoalPolicy *CombatNavmeshSearchT<T, U>::GetGoalPolicy(unsigned int auiType) {
    return T::GetClassType() == auiType ? &QGoalPolicy() : 0;
}

template <class T, class U>
CombatPathingSearchPolicy *CombatNavmeshSearchT<T, U>::GetSearchPolicy(unsigned int auiType) {
    return U::GetClassType() == auiType ? &QSearchPolicy() : 0;
}

#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"
