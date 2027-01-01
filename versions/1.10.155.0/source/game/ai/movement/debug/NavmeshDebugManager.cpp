#include "bscore/bsassert.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/bsgeometryconstructor.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfomap.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingdebugmanager.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingspace.h"
#include "game/ai/movement/debug/navmeshdebugmanager.h"
#include "game/ai/movement/debug/navmeshdebugmanager.local.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/fileio/tes.h"
#include "shared/pathfinding/pathing/pathingspace.h"
#include "shared/tesforms/world/tesworldspace.h"

#undef BS_FILE
#define BS_FILE "AI\\Movement\\Debug\\NavmeshDebugManager.cpp"

namespace {

Connection::Connection(const BSNavmeshInfo &arSourceInfo, const BSNavmeshInfo &arDestInfo, bool abTwoWayConnection)
    : bTwoWayConnection(abTwoWayConnection), pSourceInfo(&arSourceInfo), pDestInfo(&arDestInfo) {
}

Connection::Connection(const Connection &arConnection)
    : bTwoWayConnection(arConnection.bTwoWayConnection), pSourceInfo(arConnection.pSourceInfo), pDestInfo(arConnection.pDestInfo) {
}

const BSNavmeshInfo *Connection::QSourceInfo() const {
    return pSourceInfo;
}

const BSNavmeshInfo *Connection::QDestInfo() const {
    return pDestInfo;
}

DoorConnection::DoorConnection(const BSNavmeshInfo &arSourceInfo, const BSPathingDoor &arSourceDoor, const BSPathingDoor &arDestDoor,
                               const BSNavmeshInfo &arDestInfo, bool abTwoWayConnection)
    : Connection(arSourceInfo, arDestInfo, abTwoWayConnection), spSourceDoor(&arSourceDoor), spDestDoor(&arDestDoor) {
}

DoorConnection::DoorConnection(const DoorConnection &arConnection)
    : Connection(arConnection), spSourceDoor(arConnection.spSourceDoor), spDestDoor(arConnection.spDestDoor) {
}

const BSTSmartPointer<const BSPathingDoor> &DoorConnection::QSourceDoor() const {
    return spSourceDoor;
}

const BSTSmartPointer<const BSPathingDoor> &DoorConnection::QDestDoor() const {
    return spDestDoor;
}

// The same connection, or the one back.
bool AreConnectionsSimilar(const Connection &arConnection1, const Connection &arConnection2) {
    return (arConnection1.QSourceInfo() == arConnection2.QSourceInfo() && arConnection1.QDestInfo() == arConnection2.QDestInfo()) ||
           (arConnection1.QSourceInfo() == arConnection2.QDestInfo() && arConnection1.QDestInfo() == arConnection2.QSourceInfo());
}

bool AreDoorConnectionsSimilar(const DoorConnection &arConnection1, const DoorConnection &arConnection2) {
    return (arConnection1.QSourceInfo() == arConnection2.QSourceInfo() && arConnection1.QSourceDoor()->IsEqual(arConnection2.QSourceDoor()) &&
            arConnection1.QDestDoor()->IsEqual(arConnection2.QDestDoor()) && arConnection1.QDestInfo() == arConnection2.QDestInfo()) ||
           (arConnection1.QSourceInfo() == arConnection2.QDestInfo() && arConnection1.QSourceDoor()->IsEqual(arConnection2.QDestDoor()) &&
            arConnection1.QDestDoor()->IsEqual(arConnection2.QSourceDoor()) && arConnection1.QDestInfo() == arConnection2.QSourceInfo());
}

void PrintDuplicatePortalWarning(const BSNavmeshInfo &arSourceInfo, const BSNavmeshInfo &arDestInfo) {
    char srcNavmeshInfoBuffer[260];
    arSourceInfo.PrintDebugText(srcNavmeshInfoBuffer, sizeof(srcNavmeshInfoBuffer));
    char dstNavmeshInfoBuffer[260];
    arDestInfo.PrintDebugText(dstNavmeshInfoBuffer, sizeof(dstNavmeshInfoBuffer));
    BSWARNING(WARN_PATHFINDING, "Found duplicate connection from Navmeshinfo %s to Navmeshinfo %s", srcNavmeshInfoBuffer, dstNavmeshInfoBuffer);
}

void PrintOneWayPortalWarning(const BSNavmeshInfo &arSourceInfo, const BSNavmeshInfo &arDestInfo) {
    char srcNavmeshInfoBuffer[260];
    arSourceInfo.PrintDebugText(srcNavmeshInfoBuffer, sizeof(srcNavmeshInfoBuffer));
    char dstNavmeshInfoBuffer[260];
    arDestInfo.PrintDebugText(dstNavmeshInfoBuffer, sizeof(dstNavmeshInfoBuffer));
    BSWARNING(WARN_PATHFINDING, "Found one-way only connection from Navmeshinfo %s to Navmeshinfo %s", srcNavmeshInfoBuffer, dstNavmeshInfoBuffer);
}

void PrintDuplicateDoorPortalWarning(const BSNavmeshInfo &arSourceInfo, const BSPathingDoor &arSourceDoor, const BSPathingDoor &arDestDoor,
                                     const BSNavmeshInfo &arDestInfo) {
    char srcNavmeshInfoBuffer[260];
    arSourceInfo.PrintDebugText(srcNavmeshInfoBuffer, sizeof(srcNavmeshInfoBuffer));
    char srcDoorBuffer[260];
    arSourceDoor.PrintDebugText(srcDoorBuffer, sizeof(srcDoorBuffer));
    char dstDoorBuffer[260];
    arDestDoor.PrintDebugText(dstDoorBuffer, sizeof(dstDoorBuffer));
    char dstNavmeshInfoBuffer[260];
    arDestInfo.PrintDebugText(dstNavmeshInfoBuffer, sizeof(dstNavmeshInfoBuffer));
    BSWARNING(WARN_PATHFINDING, "Found duplicate door connection from Navmeshinfo %s and door %s to door %s and Navmeshinfo %s", srcNavmeshInfoBuffer,
              srcDoorBuffer, dstDoorBuffer, dstNavmeshInfoBuffer);
}

void PrintOneWayDoorPortalWarning(const BSNavmeshInfo &arSourceInfo, const BSPathingDoor &arSourceDoor, const BSPathingDoor &arDestDoor,
                                  const BSNavmeshInfo &arDestInfo) {
    char srcNavmeshInfoBuffer[260];
    arSourceInfo.PrintDebugText(srcNavmeshInfoBuffer, sizeof(srcNavmeshInfoBuffer));
    char srcDoorBuffer[260];
    arSourceDoor.PrintDebugText(srcDoorBuffer, sizeof(srcDoorBuffer));
    char dstDoorBuffer[260];
    arDestDoor.PrintDebugText(dstDoorBuffer, sizeof(dstDoorBuffer));
    char dstNavmeshInfoBuffer[260];
    arDestInfo.PrintDebugText(dstNavmeshInfoBuffer, sizeof(dstNavmeshInfoBuffer));
    BSWARNING(WARN_PATHFINDING, "Found one-way only door connection from Navmeshinfo %s and door %s to door %s and Navmeshinfo %s",
              srcNavmeshInfoBuffer, srcDoorBuffer, dstDoorBuffer, dstNavmeshInfoBuffer);
}

FindConnectedNavmeshInfosVisitor::FindConnectedNavmeshInfosVisitor(BSTScrapHashMap<const BSNavmeshInfo *, unsigned int> &arAllInfosAndGroupMap,
                                                                   NavmeshInfoCollection &arCollection, unsigned int auiCurrentGroupID)
    : rAllInfosAndGroupMap(arAllInfosAndGroupMap), rCollection(arCollection), uiCurrentGroupID(auiCurrentGroupID) {
}

BSContainer::ForEachResult FindConnectedNavmeshInfosVisitor::TraversePortal(const BSNavmeshInfo &arSourceInfo, const BSNavmeshInfo &arDestInfo, bool) {
    BSASSERT(249, rAllInfosAndGroupMap.QContainsKey(&arSourceInfo), "Source info not already in the map");
    BSContainer::ForEachResult eres = BSContainer::Stop;
    unsigned int uiprevInfoGroupID;
    Connection newConnection(arSourceInfo, arDestInfo, false);
    if (!rAllInfosAndGroupMap.GetAt(&arDestInfo, uiprevInfoGroupID)) {
        rAllInfosAndGroupMap.SetAt(&arDestInfo, uiCurrentGroupID);
        rCollection.NavmeshInfos.Add(&arDestInfo);
        rCollection.PortalConnections.Add(newConnection);
        eres = BSContainer::Continue;
    } else if (uiprevInfoGroupID == uiCurrentGroupID) {
        BSTObjectArena<Connection, BSTObjectArenaScrapAlloc, 32>::Iterator citprevConnection =
            FindArenaIterator(rCollection.PortalConnections, newConnection, AreConnectionsSimilar);
        if (citprevConnection != rCollection.PortalConnections.End()) {
            if (citprevConnection->QSourceInfo() != newConnection.QSourceInfo()) {
                BSASSERT(279, citprevConnection->QSourceInfo() == newConnection.QDestInfo() && citprevConnection->QDestInfo() == newConnection.QSourceInfo(),
                         "Found similar connection, yet they are not inverse of one another");
                if (!citprevConnection->bTwoWayConnection)
                    citprevConnection->bTwoWayConnection = true;
                else
                    PrintDuplicatePortalWarning(arSourceInfo, arDestInfo);
            } else {
                BSASSERT(294, citprevConnection->QDestInfo() == newConnection.QDestInfo(),
                         "Found connections with same source but not destination, yet the connections tested as similar");
                PrintDuplicatePortalWarning(arSourceInfo, arDestInfo);
            }
        } else {
            rCollection.PortalConnections.Add(newConnection);
        }
    } else {
        rCollection.PortalConnections.Add(newConnection);
    }
    return eres;
}

BSContainer::ForEachResult FindConnectedNavmeshInfosVisitor::TraverseDoor(const BSNavmeshInfo &arSourceInfo, const BSPathingDoor &arSourceDoor,
                                                                          const BSPathingDoor &arDestDoor, const BSNavmeshInfo &arDestInfo) {
    unsigned int uiprevInfoGroupID;
    BSASSERT(326, rAllInfosAndGroupMap.GetAt(&arSourceInfo, uiprevInfoGroupID), "Source info not already in the map");
    BSContainer::ForEachResult eres = BSContainer::Stop;
    DoorConnection newDoorConnection(arSourceInfo, arSourceDoor, arDestDoor, arDestInfo, false);
    if (!rAllInfosAndGroupMap.GetAt(&arDestInfo, uiprevInfoGroupID)) {
        rAllInfosAndGroupMap.SetAt(&arDestInfo, uiCurrentGroupID);
        rCollection.NavmeshInfos.Add(&arDestInfo);
        rCollection.DoorConnections.Add(newDoorConnection);
        eres = BSContainer::Continue;
    } else if (uiprevInfoGroupID == uiCurrentGroupID) {
        BSTObjectArena<DoorConnection, BSTObjectArenaScrapAlloc, 32>::Iterator citprevConnection =
            FindArenaIterator(rCollection.DoorConnections, newDoorConnection, AreDoorConnectionsSimilar);
        if (citprevConnection != rCollection.DoorConnections.End()) {
            if (citprevConnection->QSourceInfo() != newDoorConnection.QSourceInfo()) {
                BSASSERT(356, citprevConnection->QSourceInfo() == newDoorConnection.QDestInfo() && citprevConnection->QDestInfo() == newDoorConnection.QSourceInfo(),
                         "Found similar connection, yet they are not inverse of one another");
                BSASSERT(357, citprevConnection->QSourceDoor()->IsEqual(newDoorConnection.QDestDoor()) && citprevConnection->QDestDoor()->IsEqual(newDoorConnection.QSourceDoor()),
                         "Found similar connection, yet they are not inverse of one another");
                if (!citprevConnection->bTwoWayConnection)
                    citprevConnection->bTwoWayConnection = true;
                else
                    PrintDuplicateDoorPortalWarning(arSourceInfo, arSourceDoor, arDestDoor, arDestInfo);
            } else {
                BSASSERT(372, citprevConnection->QDestInfo() == newDoorConnection.QDestInfo(),
                         "Found connections with same source but not destination, yet the connections tested as similar");
                BSASSERT(373, citprevConnection->QSourceDoor()->IsEqual(newDoorConnection.QSourceDoor()),
                         "Found connections with same source but not destination, yet the connections tested as similar");
                BSASSERT(374, citprevConnection->QDestDoor()->IsEqual(newDoorConnection.QDestDoor()),
                         "Found connections with same source but not destination, yet the connections tested as similar");
                PrintDuplicateDoorPortalWarning(arSourceInfo, arSourceDoor, arDestDoor, arDestInfo);
            }
        } else {
            rCollection.DoorConnections.Add(newDoorConnection);
        }
    } else {
        rCollection.DoorConnections.Add(newDoorConnection);
    }
    return eres;
}

BuildNavmeshInfoCollections::BuildNavmeshInfoCollections(BSScrapArray<NavmeshInfoCollection> &arCollections) : rCollections(arCollections) {
}

// All that can be reached from an info that is in no collection yet makes a new one.
BSContainer::ForEachResult BuildNavmeshInfoCollections::Visit(const BSNavmeshInfo &arInfo) {
    unsigned int uigroupID;
    if (!AllInfosAndGroupMap.GetAt(&arInfo, uigroupID)) {
        unsigned int uinewCollectionIndex = rCollections.Add();
        NavmeshInfoCollection &rcollection = rCollections[uinewCollectionIndex];
        rcollection.NavmeshInfos.Add(&arInfo);
        AllInfosAndGroupMap.SetAt(&arInfo, uinewCollectionIndex);

        FindConnectedNavmeshInfosVisitor findFunctor(AllInfosAndGroupMap, rcollection, uinewCollectionIndex);
        BSNavmeshInfoMap::QInstance().TraverseConnectedNavmeshInfos(arInfo, findFunctor);

        for (auto cit = rcollection.PortalConnections.Begin(); cit != rcollection.PortalConnections.End(); ++cit) {
            if (!cit->bTwoWayConnection) {
                BSASSERT(448, cit->QSourceInfo() && cit->QDestInfo(), "nullptr Source or Destination navmesh info");
                PrintOneWayPortalWarning(*cit->QSourceInfo(), *cit->QDestInfo());
            }
        }
        for (auto cit = rcollection.DoorConnections.Begin(); cit != rcollection.DoorConnections.End(); ++cit) {
            if (!cit->bTwoWayConnection) {
                BSASSERT(458, cit->QSourceInfo() && cit->QDestInfo() && cit->QSourceDoor() && cit->QDestDoor(), "nullptr Source or Destination navmesh info");
                PrintOneWayDoorPortalWarning(*cit->QSourceInfo(), *cit->QSourceDoor(), *cit->QDestDoor(), *cit->QDestInfo());
            }
        }
    }
    return BSContainer::Continue;
}

// The collection with the most infos first.
int CollectionInfoCountReverseComparator(const NavmeshInfoCollection &arCollection1, const NavmeshInfoCollection &arCollection2) {
    int iret = 0;
    if (arCollection1.NavmeshInfos.QSize() > arCollection2.NavmeshInfos.QSize())
        iret = -1;
    else if (arCollection1.NavmeshInfos.QSize() < arCollection2.NavmeshInfos.QSize())
        iret = 1;
    return iret;
}

IsNavmeshInfoDisplayable::IsNavmeshInfoDisplayable(const TESWorldSpace *apCurrentWorldSpace) : pWorldSpace(apCurrentWorldSpace) {
}

bool IsNavmeshInfoDisplayable::operator()(const BSNavmeshInfo &arInfo) {
    BSTSmartPointer<BSPathingCell> spcell(arInfo.QCell());
    bool bret = spcell != nullptr;
    if (bret) {
        BSTSmartPointer<BSPathingSpace> spspace;
        spcell->GetSpace(spspace);
        bret = spspace && spspace->GetType() == PathingSpace::GetClassType() && pWorldSpace &&
               static_cast<const PathingSpace *>(GetPtr(spspace))->QWorldSpace() &&
               (static_cast<const PathingSpace *>(GetPtr(spspace))->QWorldSpace() == pWorldSpace ||
                static_cast<const PathingSpace *>(GetPtr(spspace))->QWorldSpace()->GetParentWorldSimple() == pWorldSpace);
    }
    return bret;
}

}  // namespace

NavmeshDebugManagerImpl::NavmeshDebugManagerImpl() {
}

NavmeshDebugManagerImpl::~NavmeshDebugManagerImpl() {
}

void NavmeshDebugManagerImpl::CreateOverlay() {
    BSScrapArray<NavmeshInfoCollection> Collections;
    BuildNavmeshInfoCollections buildCollections(Collections);
    BSNavmeshInfoMap::QInstance().ForEach(buildCollections);
    QuickSort(Collections, CollectionInfoCountReverseComparator);

    BSASSERT(578, !QOverlayShown(), "Debug Geometry not nullptr");
    spDebugGeometry = new NiNode(0);
    BSGeometryConstructor constructor(spDebugGeometry);

    static const NiColorA largestCollectionColor(0.0f, 1.0f, 0.1f, 0.85f);
    static const NiColorA oneWayColor(1.0f, 0.0f, 0.0f, 1.0f);
    static const NiColorA collectionColors[] = {
        NiColorA(0.2f, 0.2f, 0.2f, 0.75f), NiColorA(0.4f, 0.4f, 0.4f, 0.75f), NiColorA(0.6f, 0.6f, 0.6f, 0.75f),
        NiColorA(0.8f, 0.8f, 0.8f, 0.75f), NiColorA(0.3f, 0.4f, 0.4f, 0.75f), NiColorA(0.5f, 0.6f, 0.6f, 0.75f),
        NiColorA(0.7f, 0.8f, 0.8f, 0.75f), NiColorA(0.4f, 0.3f, 0.4f, 0.75f), NiColorA(0.6f, 0.5f, 0.6f, 0.75f),
        NiColorA(0.8f, 0.7f, 0.8f, 0.75f), NiColorA(0.4f, 0.4f, 0.3f, 0.75f), NiColorA(0.6f, 0.6f, 0.5f, 0.75f),
        NiColorA(0.8f, 0.8f, 0.7f, 0.75f)};
    static const float fconeRadius = 250.0f;
    static const float fconeHeight = 800.0f;
    static const NiPoint3 boxDimensions = NiPoint3::UNIT_ALL * 1000.0f;
    static const NiPoint3 boxOffset = NiPoint3::UNIT_Z * 1000.0f * 0.5f;

    IsNavmeshInfoDisplayable isInfoDisplayable(tes->GetWorldSpace());
    for (unsigned int i = 0; i < Collections.QSize(); ++i) {
        const NavmeshInfoCollection &rcollection = Collections[i];
        const NiColorA &rdefaultColor = i == 0 ? largestCollectionColor : collectionColors[i % 13];
        for (auto cit = rcollection.NavmeshInfos.Begin(); cit != rcollection.NavmeshInfos.End(); ++cit) {
            if (isInfoDisplayable(**cit))
                constructor.AddBox(boxDimensions, (*cit)->ApproxLocation + boxOffset, rdefaultColor, NiMatrix3::IDENTITY);
        }
        for (auto cit = rcollection.PortalConnections.Begin(); cit != rcollection.PortalConnections.End(); ++cit) {
            if (isInfoDisplayable(*cit->QSourceInfo()))
                constructor.AddLine(cit->QSourceInfo()->ApproxLocation + boxOffset, cit->QDestInfo()->ApproxLocation + boxOffset,
                                    cit->bTwoWayConnection ? rdefaultColor : oneWayColor);
        }
        for (auto cit = rcollection.DoorConnections.Begin(); cit != rcollection.DoorConnections.End(); ++cit) {
            if (isInfoDisplayable(*cit->QSourceInfo())) {
                BSPathingLocation srcDoorLoc;
                cit->QSourceDoor()->GetThisSideDoorLoc(srcDoorLoc);
                const NiColorA &rcolor = cit->bTwoWayConnection ? rdefaultColor : oneWayColor;
                constructor.AddCone(0.0f, fconeRadius, fconeHeight, srcDoorLoc.GetLocation(), rcolor, NiMatrix3::IDENTITY);
                constructor.AddLine(cit->QSourceInfo()->ApproxLocation + boxOffset, srcDoorLoc.GetLocation(), rcolor);
            }
            if (isInfoDisplayable(*cit->QDestInfo())) {
                BSPathingLocation dstDoorLoc;
                cit->QDestDoor()->GetThisSideDoorLoc(dstDoorLoc);
                const NiColorA &rcolor = cit->bTwoWayConnection ? rdefaultColor : oneWayColor;
                constructor.AddCone(0.0f, fconeRadius, fconeHeight, dstDoorLoc.GetLocation(), rcolor, NiMatrix3::IDENTITY);
                constructor.AddLine(cit->QDestInfo()->ApproxLocation + boxOffset, dstDoorLoc.GetLocation(), rcolor);
            }
        }
    }
    constructor.Flush();
    BSPathingDebugManager::QInstance().AddLODGeometry(spDebugGeometry);
}

void NavmeshDebugManagerImpl::RemoveOverlay() {
    BSASSERT(664, QOverlayShown(), "Debug Geometry is nullptr");
    BSPathingDebugManager::QInstance().RemoveGeometry(spDebugGeometry);
    spDebugGeometry = nullptr;
}

bool NavmeshDebugManagerImpl::QOverlayShown() const {
    return spDebugGeometry != nullptr;
}

void NavmeshDebugManagerImpl::UpdateOverlay() {
}

NavmeshDebugManager::NavmeshDebugManager() : pImpl(nullptr) {
    AutoMemContext tempMemContext28(MC_DEBUG_DATA, true, BS_FILE, 692);
    pImpl = new NavmeshDebugManagerImpl;
}

NavmeshDebugManager::~NavmeshDebugManager() {
    AutoMemContext tempMemContext29(MC_DEBUG_DATA, true, BS_FILE, 701);
    if (pImpl)
        delete pImpl;
}

void NavmeshDebugManager::Update() {
    AutoMemContext tempMemContext30(MC_DEBUG_DATA, true, BS_FILE, 711);
}

void NavmeshDebugManager::Activate() {
    AutoMemContext tempMemContext31(MC_DEBUG_DATA, true, BS_FILE, 720);
    if (pImpl)
        pImpl->CreateOverlay();
}

void NavmeshDebugManager::Deactivate() {
    AutoMemContext tempMemContext32(MC_DEBUG_DATA, true, BS_FILE, 729);
    if (pImpl)
        pImpl->RemoveOverlay();
}

bool NavmeshDebugManager::QActive() const {
    return pImpl && pImpl->QOverlayShown();
}
