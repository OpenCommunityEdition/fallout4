#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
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
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern TES *tes;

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
