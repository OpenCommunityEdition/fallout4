#include "bscore/bstscraphashmap.h"
#include "bscore/bsttuple.h"
#include "bspathfinding/bsnavmesh.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/pathing/pathfind.local.h"
#include "shared/pathfinding/pathing/pathingcell.h"
#include "shared/pathfinding/pathing/pathingcellinfo.h"

namespace {

FetchNavmeshPtrIntoScrapMap::FetchNavmeshPtrIntoScrapMap(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > &arMap) : rMap(arMap) {}

bool FindCellByInfoFunctor::operator()(const BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell, BSTSmartPointerIntrusiveRefCount> > &arItem, const PathingCellInfo &arInfo) const {
    return arItem.Second->Info.QWorldSpaceID() == arInfo.QWorldSpaceID() && arItem.Second->Info.QCellID() == arInfo.QCellID();
}

}  // namespace
