#include "bscore/bstscraphashmap.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/pathfinding/pathing/pathfind.h"
#include "shared/pathfinding/pathing/pathfind.local.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/pathing/pathingcellinfo.h"
#include "shared/tesforms/world/bgsworldlocation.h"

extern const float CELL_WIDTH_FLOAT;

bool Pathing::CheckLocationsConnected(BSPathingLocation &arLocation1, BSPathingLocation &arLocation2) const {
    if (arLocation1.ResolveNavMeshInfo() && arLocation2.ResolveNavMeshInfo())
        return CheckNavmeshesConnected(arLocation1.QNavmeshInfo(), arLocation2.QNavmeshInfo());
    return false;
}

namespace {

FetchNavmeshPtrIntoScrapMap::FetchNavmeshPtrIntoScrapMap(BSTScrapHashMap<unsigned int,
                                                         BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &arMap) :
                                                         rMap(arMap) {}

}  // namespace

BSPathingLocation Pathing::MakePathingLocation(const BGSWorldLocation &apActor) {
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spTSmartPointer(0);
    GetPathingCell(apActor, spTSmartPointer);
    return BSPathingLocation(apActor.GetPoint(), spTSmartPointer);
}

float Pathing::GetExteriorCellWidth() const {
    return CELL_WIDTH_FLOAT;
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
