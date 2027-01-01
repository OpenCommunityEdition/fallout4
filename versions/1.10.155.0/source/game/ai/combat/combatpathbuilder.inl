#pragma once
#include <float.h>
#include "bscore/bstarrayalg.h"
#include "bspathfinding/bsnavmesh.h"
#include "shared/misc/xgamesetting.h"

class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingGoalPolicyCovered;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingGoalPolicyFindCover;
class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingGoalPolicyFindValidLocation;
class CombatPathingGoalPolicyFlankDistant;
class CombatPathingGoalPolicyFlee;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyMultiGoal;
class CombatPathingGoalPolicyRetreat;
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicySearch;
class CombatPathingGoalPolicySearchWander;
class CombatPathingGoalPolicyStandard;
class CombatPathingGoalPolicyWithdraw;
template <class T, class U> class CombatNavmeshSearchTunnel;

extern SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost;
extern SettingT<GameSettingCollection> fCombatPathingLocationCenterOffsetMult;
extern SettingT<GameSettingCollection> fCombatPathingPreferredAreaCostMult;

namespace CombatPathBuilderUtilities {

// The builder for a goal policy, and the policies for later paths of the same request: a request whose first search has chosen
// its goal goes on with the standard policy.
template <class BuilderType, class RepathPolicy, class RebuildPolicy>
struct GoalPolicyTraitsT {
    typedef BuilderType Builder;
    typedef RepathPolicy RepathGoalPolicy;
    typedef RebuildPolicy RebuildGoalPolicy;
};

template <class GoalPolicy>
struct GoalPolicyTraits : public GoalPolicyTraitsT<CombatPathBuilderStandard, GoalPolicy, GoalPolicy> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyWithdraw>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyWithdraw, CombatPathingGoalPolicyWithdraw> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyCovered>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyCovered> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyFindCover>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyFindCover> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyAvoidThreat>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyAvoidThreat> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyRetreat>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyRetreat> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyFindAttackLocation>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyFindAttackLocation> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyDistract>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyDistract, CombatPathingGoalPolicyDistract> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyFlankDistant>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyFlankDistant, CombatPathingGoalPolicyFlankDistant> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyFlee>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyFlee> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyFindValidLocation>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyFindValidLocation> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyReturnToCombatArea>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyReturnToCombatArea, CombatPathingGoalPolicyReturnToCombatArea> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyInvestigateLocation>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyInvestigateLocation> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicySearch>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicySearch> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicySearchWander>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicySearchWander> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyFindFlankCover>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyFindFlankCover> {};

template <>
struct GoalPolicyTraits<CombatPathingGoalPolicyMultiGoal>
    : public GoalPolicyTraitsT<CombatPathBuilderOpen, CombatPathingGoalPolicyStandard, CombatPathingGoalPolicyStandard> {};

template <class Request, class GoalPolicy, class SearchPolicy>
CombatPathBuilder *CreateBuilder(Request *apRequest, const BSTSmartPointer<BSPathingSolution> &arspSolution) {
    typedef CombatPathBuilderT<typename GoalPolicyTraits<GoalPolicy>::Builder, GoalPolicy, SearchPolicy> Builder;
    return new Builder(BSTSmartPointer<Request>(apRequest), arspSolution);
}

template <class Request>
CombatPathBuilder *CreateBuilder(Request *apRequest, const BSTSmartPointer<BSPathingSolution> &arspSolution) {
    typedef typename Request::GoalPolicy GoalPolicy;
    typedef typename Request::SearchPolicy SearchPolicy;
    if (apRequest->QRepathing())
        return CreateBuilder<Request, typename GoalPolicyTraits<GoalPolicy>::RepathGoalPolicy, SearchPolicy>(apRequest, arspSolution);
    if (apRequest->QRebuilding())
        return CreateBuilder<Request, typename GoalPolicyTraits<GoalPolicy>::RebuildGoalPolicy, SearchPolicy>(apRequest, arspSolution);
    return CreateBuilder<Request, GoalPolicy, SearchPolicy>(apRequest, arspSolution);
}

template <class GoalPolicy>
unsigned int GetBuilderType() {
    return GoalPolicyTraits<GoalPolicy>::Builder::GetClassType();
}

template <class Request>
unsigned int GetBuilderType(Request *apRequest) {
    typedef typename Request::GoalPolicy GoalPolicy;
    if (apRequest->QRepathing())
        return GetBuilderType<typename GoalPolicyTraits<GoalPolicy>::RepathGoalPolicy>();
    if (apRequest->QRebuilding())
        return GetBuilderType<typename GoalPolicyTraits<GoalPolicy>::RebuildGoalPolicy>();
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
    float fcost = BSClamp(U::CalculateCost(parentNode, arNode, arLink, (parentNode.Location - arNode.Location).Length()), 0.0f,
                          fCombatPathingAddNodeMaxCost.Float());
    Node *pnode =
        AStarSearch::AddNode(U::GetNodeKey(arNode), arNode, fcost * afCostMult + apParentNode->QCost(), T::GetHeuristic(arNode));
    if (pnode) {
        pnode->SetParentNode(apParentNode);
        pnode->SetParentLink(arLink);
    }
    return pnode;
}

template <class T, class U>
CombatNavmeshSearch::Node *CombatNavmeshSearchT<T, U>::AddGoalNode(Node &arNode, const NiPoint3 &arLocation, unsigned short ausUserData) {
    const CombatNavmeshSearchNode &node = arNode.QNodeData();
    CombatNavmeshSearchNode goalNode =
        CreateSearchNode(node, node.QDistance(), ausUserData, node.QGoalIndex(),
                         node.QFlags() | (CombatNavmeshSearchNode::PROCESSED | CombatNavmeshSearchNode::GOAL));
    goalNode.Location = arLocation;

    float fgoalHeuristic = T::GetGoalHeuristic(goalNode) *
                           (node.QFlag(CombatNavmeshSearchNode::PREFERRED) ? fCombatPathingPreferredAreaCostMult.Float() : 1.0f);
    if (fgoalHeuristic < FLT_MAX) {
        Node &previousNode = arNode.QParentNode() ? *arNode.QParentNode() : arNode;
        float fdistance = (goalNode.Location - previousNode.QNodeData().Location).Length();
        float fgoalCost = U::CalculateCost(previousNode.QNodeData(), goalNode, BSFastNavmeshEdgeHandle(), fdistance);
        if (fgoalCost < FLT_MAX) {
            goalNode.SetDistance(previousNode.QNodeData().QDistance() + fdistance);
            goalNode.IncrementGoalIndex();
            Node *pgoalNode = AStarSearch::AddGoalNode(goalNode, previousNode.QCost() + fgoalCost, fgoalHeuristic);
            pgoalNode->SetParentNode(&previousNode);
            pgoalNode->SetParentLink(arNode.QParentLink());
            return pgoalNode;
        }
    }
    return 0;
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
                eresult = QSearchFinished() ? FAILED : NONE;

            if (eresult == FAILED && pAlternateGoalNode) {
                GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                eresult = FINISHED;
            }

            if (eresult == FINISHED && !NodeArray.QEmpty()) {
                // There is no edge to cross when the path stays in one triangle.
                if (NodeArray.QSize() == 2 && NodeArray[0] == BSFastNavmeshTriHandle(NodeArray[NodeArray.QSize() - 1]))
                    LinkArray.Clear();

                NiPoint3 goalLocation;
                if (T::GetGoalLocation(goalLocation)) {
                    if (NodeArray.QSize() == 1)
                        NodeArray.Add(NodeArray[0]);
                    if (spRequest->CheckGoalLocation(goalLocation, QBuilder().GetGoalRadius()))
                        NodeArray[NodeArray.QSize() - 1].Location = goalLocation;
                    else
                        eresult = FAILED;
                }
            }
        }
        eState = eresult;
    }

    if (eState != NONE)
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
    BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > nodeArray(64);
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
                BSFastNavmeshTriLocation triangleLocation(hmatchingTriangle, location);
                nodeArray.Add(CreateSearchNode(triangleLocation, 0.0f, 0, 0, 0), hedge);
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
    }
    return eresult == CombatPathingGoalPolicy::GOAL;
}

template <class T, class U>
CombatNavmeshSearch::Node *CombatNavmeshSearchT<T, U>::CreateNode(const Node *apParentNode, const CombatNavmeshSearchNode &arNode,
        const BSFastNavmeshEdgeHandle &arLink) {
    Node *pnode = 0;
    if (apParentNode) {
        if (spRequest->QSearchRadius() < FLT_MAX &&
            (arNode.Location - spRequest->GetOrigin().GetLocation()).SqrLength() > spRequest->QSearchRadius() * spRequest->QSearchRadius())
            return 0;

        float fdistance = (arNode.Location - apParentNode->QNodeData().Location).Length();
        float ftotalDistance = fdistance + apParentNode->QNodeData().QDistance();
        if (ftotalDistance > spRequest->QSearchDistance())
            return 0;

        float fcost = U::CalculateCost(apParentNode->QNodeData(), arNode, arLink, fdistance);
        if (fcost < FLT_MAX) {
            switch (GetOrCreateAStarNode(U::GetNodeKey(arNode), fcost + apParentNode->QCost(), pnode)) {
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
                return 0;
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

#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combattunnelpath.h"
