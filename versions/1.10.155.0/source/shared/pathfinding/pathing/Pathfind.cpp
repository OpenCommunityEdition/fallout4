#include <float.h>
#include <intrin.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/imovementstate.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfomap.h"
#include "shared/pathfinding/pathing/pathfind.h"
#include "shared/pathfinding/pathing/pathfind.local.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/pathing/pathingcellinfo.h"
#include "shared/pathfinding/pathing/pathingdoor.h"
#include "shared/pathfinding/pathing/teleportdoorsearch.h"
#include "shared/pathfinding/pathing/teleportpath.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Pathfinding\\Pathing\\Pathfind.cpp"
namespace { template <class T> bool FindNavmeshesForLocation(BSPathingLocation &, float, T &, bool); }
extern TES *tes;

bool Pathing::BuildTeleportDoorPath(const BSPathingLocation &aOrigin, const BSPathingLocation &aDestination, TeleportPath *apRetPath,
    BSPathing::TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist, BSPathingLockData *apActorLockData,
    BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisp) {
    AutoMemContext tempMemContext(MC_NM_PATH, true, BS_FILE, 383);
    TeleportDoorSearch search;
    apRetPath->Clear();
    reinterpret_cast<BSTArray<TeleportLink> *>(apRetPath)->SetAllocSize(10);
    apRetPath->Doors.SetAllocSize(10);
    if (search.BuildNodePath(aOrigin, aDestination, apRetPath, aRestrictions, afMaxDist, apActorLockData, aeDoorLockDisp)) {
        apRetPath->Start = aOrigin.GetLocation();
        apRetPath->End = aDestination.GetLocation();
        return true;
    }
    return false;
}

float Pathing::ComputeTeleportDoorPathLength(const BSPathingLocation &aOrigin, const BSPathingLocation &aDestination, float aMaxDist,
    BSPathingLockData *apActorLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisp) {
    TeleportPath path;
    bool found = BuildTeleportDoorPath(aOrigin, aDestination, &path, TELEPORT_DOOR_PATH_NONE, aMaxDist, apActorLockData, aeDoorLockDisp);
    float length;
    if (found)
        length = path.ComputeLength();
    else
        length = FLT_MAX;
    return length;
}

bool Pathing::ComputeLowPathDistance(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation, float *apReturnDistance) {
    TeleportPath tp;
    bool bResult;
    if (BuildLowPath(aStartLocation, aGoalLocation, &tp, 0, DOOR_LOCK_DISPOSITION_IGNORELOCKS, true)) {
        *apReturnDistance = tp.ComputeLength();
        bResult = true;
    } else {
        *apReturnDistance = 0.0f;
        bResult = false;
    }
    return bResult;
}

const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *Pathing::GetPotentialNavMeshInfoForLocation(TESObjectCELL *aCell) {
    return tes->GetNavMeshInfoMap()->FindNavMeshInfoForCell(aCell);
}

const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *Pathing::GetPotentialNavMeshInfoForLocation(TESWorldSpace *apWorldSpace,
    const NiPoint3 &aiCellKey) {
    int iKeyForWorldCoord = TESWorldSpace::GetKeyForWorldCoord(aiCellKey);
    return tes->GetNavMeshInfoMap()->FindNavMeshInfoForCellKey(apWorldSpace, iKeyForWorldCoord);
}

const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *Pathing::GetPotentialNavMeshInfoForLocation(TESWorldSpace *apWorldSpace,
    int aiCellKey) {
    return tes->GetNavMeshInfoMap()->FindNavMeshInfoForCellKey(apWorldSpace, aiCellKey);
}

bool Pathing::FindClosestPointOnNavmesh(const BSTSmartPointer<BSPathingCell> &aspCell, const NiPoint3 &arLocation, NiPoint3 &arRetPt) {
    return FindClosestPointOnNavmesh(aspCell, arLocation, BSPathing::QInstance().QDefaultTriangleFilter(), arRetPt);
}

void Pathing::FindPotentialNavmeshesForLocation(BSPathingLocation &aLocation, float afRadius,
    BSTArray<BSTSmartPointer<BSNavmesh>> &arRetNavMeshes) const {
    FindNavmeshesForLocation(aLocation, afRadius, arRetNavMeshes, false);
}

void Pathing::FindPotentialNavmeshesForLocation(BSPathingLocation &aLocation, float afRadius,
    BSScrapArray<BSTSmartPointer<BSNavmesh> > &arRetNavMeshes) const {
    FindNavmeshesForLocation<BSScrapArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>>(aLocation, afRadius,
        arRetNavMeshes, false);
}

void Pathing::FindPotentialNavmeshesForLocation(BSPathingLocation &aLocation, float afRadius, BSTObjectArena<BSTSmartPointer<BSNavmesh>,
    BSTObjectArenaScrapAlloc, 32> &arRetNavMeshes) const {
    FindNavmeshesForLocation(aLocation, afRadius, arRetNavMeshes, false);
}

bool Pathing::CheckLocationsConnected(BSPathingLocation &arLocation1, BSPathingLocation &arLocation2) const {
    if (arLocation1.ResolveNavMeshInfo() && arLocation2.ResolveNavMeshInfo())
        return CheckNavmeshesConnected(arLocation1.QNavmeshInfo(), arLocation2.QNavmeshInfo());
    return false;
}

unsigned int Pathing::FindTeleportDoorsForLocation(TESForm *apSpace, const NiPoint3 &arLocation, float afRadius,
                                                   BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> &arRetDoors) {
    if (apSpace) {
        if (apSpace->GetFormTypeAsChar() == 74)
            return static_cast<TESWorldSpace *>(apSpace)->FindTeleportDoorsForLocation(arLocation, afRadius, arRetDoors);
        return static_cast<TESObjectCELL *>(apSpace)->FindTeleportDoorsForLocation(arLocation, afRadius, arRetDoors);
    }
    return 0;
}

namespace {

FetchNavmeshPtrIntoScrapMap::FetchNavmeshPtrIntoScrapMap(BSTScrapHashMap<unsigned int,
                                                         BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &arMap) :
                                                         rMap(arMap) {}

}  // namespace

BSPathingLocation Pathing::MakePathingLocation(const Actor *apActor) {
    BSPathingLocation kPathingLocation;
    if (!const_cast<Actor *>(apActor)->GetCachedPathingLocation(kPathingLocation)) {
        BSTSmartPointer<BSPathingCell> spcell;
        GetPathingCell(apActor, spcell);
        kPathingLocation = BSPathingLocation(apActor->GetLocationOnReference(), spcell);
    }
    return kPathingLocation;
}

BSPathingLocation Pathing::MakePathingLocation(const NiPoint3 &arLocation, TESObjectCELL *apCell) {
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spTSmartPointer(0);
    GetPathingCell(apCell, spTSmartPointer);
    return BSPathingLocation(arLocation, spTSmartPointer);
}

BSPathingLocation Pathing::MakePathingLocation(const NiPoint3 &arLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace) {
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spTSmartPointer(0);
    GetPathingCell(arLocation, apCell, apWorldSpace, spTSmartPointer);
    return BSPathingLocation(arLocation, spTSmartPointer);
}

BSPathingLocation Pathing::MakePathingLocation(const BGSWorldLocation &apActor) {
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spTSmartPointer(0);
    GetPathingCell(apActor, spTSmartPointer);
    return BSPathingLocation(apActor.GetPoint(), spTSmartPointer);
}

TESObjectCELL *Pathing::GetCell(const BSTSmartPointer<BSPathingCell> &aspCell) const {
    if (aspCell.GetPtr())
        return static_cast<PathingCell *>(aspCell.GetPtr())->GetCell();
    return 0;
}

TESWorldSpace *Pathing::GetWorldSpace(const BSTSmartPointer<BSPathingCell> &aspCell) const {
    if (aspCell.GetPtr())
        return static_cast<PathingCell *>(aspCell.GetPtr())->GetWorldSpace();
    return 0;
}

bool Pathing::GetPathingCell(const TESObjectREFR *apRef, BSTSmartPointer<BSPathingCell> &aspRetCell) {
    AutoMemContext tempMemContext(MC_NM_SYSTEM, false, __FILE__, __LINE__);
    PathingCellInfo newCellInfo;
    unsigned int newworldID = 0;
    if (const_cast<TESObjectREFR *>(apRef)->GetWorldSpace())
        newworldID = const_cast<TESObjectREFR *>(apRef)->GetWorldSpace()->GetFormID();
    newCellInfo.SetWorldSpaceID(newworldID);
    bool bret = false;
    if (newworldID) {
        newCellInfo.SetCellID(TESWorldSpace::GetKeyForWorldCoord(apRef->GetLocationOnReference()));
        bret = GetPathingCell(newCellInfo, aspRetCell);
    } else if (apRef->GetParentCell()) {
        newCellInfo.SetCellID(apRef->GetParentCell()->GetFormID());
        bret = GetPathingCell(newCellInfo, aspRetCell);
    }
    return bret;
}

bool Pathing::GetPathingCell(const NiPoint3 &arLocation, TESWorldSpace *apWorldSpace, BSTSmartPointer<BSPathingCell> &aspRetCell) {
    PathingCellInfo newCellInfo;
    newCellInfo.SetCellID(0);
    AutoMemContext tempMemContext(MC_NM_SYSTEM, true, BS_FILE, 2037);
    newCellInfo.SetWorldSpaceID(apWorldSpace->GetFormID());
    newCellInfo.SetCellID(TESWorldSpace::GetKeyForWorldCoord(arLocation));
    return GetPathingCell(newCellInfo, aspRetCell);
}

bool Pathing::GetPathingCell(const BGSWorldLocation &arWorldLocation, BSTSmartPointer<BSPathingCell> &aspRetCell) {
    AutoMemContext tempMemContext(MC_NM_SYSTEM, true, BS_FILE, 2096);
    PathingCellInfo newCellInfo;
    TESWorldSpace *pworldSpace = 0;
    TESObjectCELL *pcell = 0;
    arWorldLocation.GetCellOrWorld(pcell, pworldSpace);
    if (pworldSpace) {
        newCellInfo.SetWorldSpaceID(pworldSpace->GetFormID());
        newCellInfo.SetCellID(TESWorldSpace::GetKeyForWorldCoord(arWorldLocation.GetPoint()));
    } else {
        newCellInfo.SetCellID(pcell->GetFormID());
    }
    return GetPathingCell(newCellInfo, aspRetCell);
}

PathingDoor *Pathing::MakePathingDoor(TESObjectREFR *apDoor) {
    return new PathingDoor(apDoor->GetFormID());
}

PathingDoor *Pathing::MakePathingDoor(unsigned int apDoor) {
    return new PathingDoor(apDoor);
}

TESForm *Pathing::GetFormByNumericID(unsigned int aiFormID) const {
    return TESForm::GetFormByNumericID(aiFormID);
}

namespace {

bool FindCellByInfoFunctor::operator()(const BSTTuple<unsigned __int64,
                                     BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> > &arItem,
                                     const PathingCellInfo &arInfo) const {
    return arItem.Second->Info.QWorldSpaceID() == arInfo.QWorldSpaceID() && arItem.Second->Info.QCellID() == arInfo.QCellID();
}

}  // namespace

Pathing::AddAvoidNodesForActorFunctor::AddAvoidNodesForActorFunctor(BSPathingAvoidNodeArray &arOutArray, const Actor &arThisActor,
    float afMaxDistance) : ThisActorLocation(arThisActor.GetLocationOnReference()), rOutArray(arOutArray), rThisActor(arThisActor) {
    float fValue = arThisActor.GetMovementRadius();
    fMaxDistance = afMaxDistance;
    fThisActorRadius = fValue;
}
