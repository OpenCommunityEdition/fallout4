// The inline functions and templates of headers that the original's compiler wrote out for NavMeshObstacleTask.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NavMeshObstacleManager;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bspathingdoor.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/obstacle/navmeshobstaclemanager.h"
#include "shared/pathfinding/obstacle/navmeshobstacletask.h"
#include "shared/pathfinding/pathing/pathingdoor.h"

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingDoor *);
template unsigned int ArrayPartitionRecursive<ObstacleTaskNavMeshOperation, int (ObstacleTaskNavMeshOperation const &, ObstacleTaskNavMeshOperation const &), BSTArrayHeapAllocator>(BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> &, int (&)(ObstacleTaskNavMeshOperation const &, ObstacleTaskNavMeshOperation const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<ObstacleTaskNavMeshOperation, int (ObstacleTaskNavMeshOperation const &, ObstacleTaskNavMeshOperation const &), BSTArrayHeapAllocator>(BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> &, int (&)(ObstacleTaskNavMeshOperation const &, ObstacleTaskNavMeshOperation const &), unsigned int, unsigned int);
template void QuickSort<ObstacleTaskNavMeshOperation, int (ObstacleTaskNavMeshOperation const &, ObstacleTaskNavMeshOperation const &), BSTArrayHeapAllocator>(BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> &, int (&)(ObstacleTaskNavMeshOperation const &, ObstacleTaskNavMeshOperation const &));
template ObstacleTaskNavMeshOperation && std::move<ObstacleTaskNavMeshOperation &>(ObstacleTaskNavMeshOperation &);
template BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::BSTArray();
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::~BSTArray();
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSNavmesh const *) const;
template bool BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSNavmesh const *) const;
template ObstacleTaskNavMeshOperation & BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Add(ObstacleTaskNavMeshOperation &&);
template unsigned int BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<ObstacleTaskNavMeshOperation, 24>::Swap(ObstacleTaskNavMeshOperation *, ObstacleTaskNavMeshOperation *);

#ifdef BETAVERSION
template bool BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
#endif
