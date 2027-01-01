// The inline functions and templates of headers that the original's compiler wrote out for NavMeshSearchLOS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingLOSMap;
class __declspec(dllexport) BSPathingLOSGridMap;
class __declspec(dllexport) PathingRequestLOS;

#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bspathfinding/bspathinglosmap.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestlos.h"
#ifdef BETAVERSION
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void AllocateSufficient<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &, unsigned int);
template void ArrayReverse<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &, unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::ConstructItems<BSFastNavmeshEdgeHandle const &>(unsigned int, unsigned int, BSFastNavmeshEdgeHandle const &);
template void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::GetPathToNode<BSTArrayHeapAllocator>(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> const *, BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &, BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &);
template void Reverse<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &);
template bool AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::Search<BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> &, BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &, bool);
template BSTSmartPointer<BSPathingLOSMap, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<PathingRequestLOS, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<BSPathingLOSMap, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingRequestLOS, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSPathingLOSMap, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingLOSMap, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSPathingLOSMap *);
template BSTSmartPointer<PathingRequestLOS, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequestLOS, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequestLOS, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSPathingLOSGridMap, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template NiPoint3 const & BSTArray<NiPoint3, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPathingLOSGridMap * BSTSmartPointer<BSPathingLOSGridMap, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSPathingLOSMap * BSTSmartPointer<BSPathingLOSMap, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestLOS * BSTSmartPointer<PathingRequestLOS, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSPathingLOSMap * BSTSmartPointerIntrusiveRefCount<BSPathingLOSMap>::Acquire(BSPathingLOSMap *);
template PathingRequestLOS * BSTSmartPointerIntrusiveRefCount<PathingRequestLOS>::Acquire(PathingRequestLOS *);
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::Add(BSFastNavmeshEdgeHandle const &);
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<const BSTArray<NiPoint3, BSTArrayHeapAllocator> & (PathingRequestLOS::*)() const, &PathingRequestLOS::GetIgnoreLocations>;
template struct Emit<const BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> & (PathingRequestLOS::*)() const, &PathingRequestLOS::GetLOSGridMap>;
template unsigned int BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTSmartPointerIntrusiveRefCount<BSPathingLOSMap>::Release(BSPathingLOSMap *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestLOS>::Release(PathingRequestLOS *);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
