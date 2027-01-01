#pragma once
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "shared/pathfinding/pathing/pathfind.h"

extern SettingT<GameSettingCollection> fCombatPathingTunnelHavokSearchDistance;

// Can an actor with these traversal flags be on a triangle with those?
inline bool TraversalFlagsAreCompatible(const unsigned char aucActorFlags, const unsigned char aucNavmeshFlags) {
    bool bactorCanSwim = (aucActorFlags >> 1) & 1;
    bool bactorCanTraverseFloat = (aucActorFlags >> 3) & 1;
    bool bactorCanTraverseNoLargeCreature = !((aucActorFlags >> 4) & 1);
    bool bnavmeshIsNoLargeCreature = (aucNavmeshFlags >> 1) & 1;
    bool bnavmeshIsWater = (aucNavmeshFlags >> 2) & 1;
    bool bnavmeshIsFloat = (aucNavmeshFlags >> 4) & 1;
    return (!bnavmeshIsFloat || bactorCanTraverseFloat) && (!bnavmeshIsNoLargeCreature || bactorCanTraverseNoLargeCreature) &&
           (!bnavmeshIsWater || bactorCanSwim || bactorCanTraverseFloat);
}

template <class T>
void CombatPathingSearchPolicyTunnel<T>::Setup(CombatNavmeshSearch *apSearch) {
    T::Setup(apSearch);
    fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*T::QRequest());
    bTunneled = false;
}

template <class T>
bool CombatPathingSearchPolicyTunnel<T>::GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *apNode,
        BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > &arConnectionArray) {
    enum { TUNNEL_TRIANGLE = 0x40 };

    if (!bTunneled && fTunnelCost < FLT_MAX && BSNavmesh::GetTriangle(apNode->QNodeData())->GetFlag(TUNNEL_TRIANGLE)) {
        CombatPathingRequest *prequest = T::QRequest();
        if (!prequest->QRequiresHavok() || !prequest->GetDestination().QUnused()) {
            BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> navmeshArray;
            BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>::QInstance().GetAllLoadedNavmeshes(navmeshArray);
            for (BSTSmartPointer<BSNavmesh> &rspnavmesh : navmeshArray) {
                for (unsigned short ustriangle = 0; ustriangle < rspnavmesh->GetTriangleCount(); ++ustriangle) {
                    BSFastNavmeshTriHandle triangleHandle(rspnavmesh.GetPtr(), ustriangle);
                    const BSNavmeshTriangle *ptri = rspnavmesh->GetTriangle(ustriangle);
                    if (!ptri->GetFlag(TUNNEL_TRIANGLE) || triangleHandle == apNode->QNodeData() ||
                        !TraversalFlagsAreCompatible(prequest->QTraversalFlags(), ptri->GetTraversalFlags()))
                        continue;

                    BSFastNavmeshTriLocation triangleLocation(triangleHandle, rspnavmesh->GetCenter(ustriangle));
                    if (prequest->QRequiresHavok() &&
                        (triangleLocation.Location - prequest->GetDestination().GetLocation()).SqrLength() >=
                            fCombatPathingTunnelHavokSearchDistance.Float() * fCombatPathingTunnelHavokSearchDistance.Float())
                        continue;
                    if (prequest->CheckLocation(triangleLocation.Location))
                        arConnectionArray.Add(T::QSearch().CreateSearchNode(triangleLocation, 0.0f, 0, 0, 0),
                                              BSFastNavmeshEdgeHandle(0, USHRT_MAX, USHRT_MAX));
                }
            }
        }
        bTunneled = true;
    }
    return T::GetNodeConnections(apNode, arConnectionArray);
}

template <class T>
float CombatPathingSearchPolicyTunnel<T>::CalculateCost(const CombatNavmeshSearchNode &arStartLocation,
        const CombatNavmeshSearchNode &arEndLocation,
        const BSFastNavmeshEdgeHandle &arConnection, float afDistance) {
    // The link of a tunnel has no triangle.
    return arConnection.usTriangle == USHRT_MAX ? fTunnelCost : T::CalculateCost(arStartLocation, arEndLocation, arConnection, afDistance);
}

template <class T, class U>
CombatNavmeshSearchTunnel<T, U>::CombatNavmeshSearchTunnel(CombatPathBuilder *apBuilder,
                                                           const BSTSmartPointer<CombatPathingRequest> &arspRequest)
    : CombatNavmeshSearchT<T, CombatPathingSearchPolicyTunnel<U> >(apBuilder, arspRequest) {}

template <class T, class U>
CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<T, U>::Search() {
    typedef CombatNavmeshSearchT<T, CombatPathingSearchPolicyTunnel<U> > Base;
    CombatNavmeshSearch::STATE eresult = Base::Search();
    if (this->bTunneled) {
        BSTArray<BSFastNavmeshEdgeHandle> &linkArray = this->LinkArray;
        BSTArray<CombatNavmeshSearchNode> &nodeArray = this->NodeArray;
        BSTArray<CombatNavmeshSearchNode> &waypointArray = this->WaypointArray;
        unsigned int uiindex = Find(linkArray, static_cast<unsigned short>(USHRT_MAX), 0, [](const BSFastNavmeshEdgeHandle &arLink,
                                    unsigned short ausTriangle) -> bool {
            return arLink.usTriangle == ausTriangle;
        });
        if (uiindex < UINT_MAX) {
            NiPoint3 tunnelLocation = BSNavmesh::GetCenter(nodeArray[uiindex]);
            if (uiindex == 0 && tunnelLocation != nodeArray[0].Location) {
                nodeArray.Insert(0, CombatNavmeshSearchNode(nodeArray[0]));
                linkArray.Insert(0, BSFastNavmeshEdgeHandle(nodeArray[0].pNavMesh, USHRT_MAX, USHRT_MAX));
                waypointArray.Add(nodeArray[0]);
                uiindex = 1;
            }
            nodeArray[uiindex].Location = tunnelLocation;
            waypointArray.Add(nodeArray[uiindex]);
        }
    }
    return eresult;
}
