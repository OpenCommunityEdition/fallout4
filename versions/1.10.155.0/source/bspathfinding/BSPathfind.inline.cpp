// The inline functions and templates of headers that the original's compiler wrote out for BSPathfind.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) AngleSinCos;
struct __declspec(dllexport) AngleSinCosArc;
struct __declspec(dllexport) BSFastNavmeshEdgeLocation;
class __declspec(dllexport) FindMatchingEdgeFunctorKeepSmartPointers;
struct __declspec(dllexport) IPathSmootherRayCast;
struct __declspec(dllexport) ITrianglePathSplitter;
class __declspec(dllexport) PathSmootherActorWidthCast;
class __declspec(dllexport) BSPathingSolution;
class __declspec(dllexport) BSPathingLOSMap;
class __declspec(dllexport) BSPathingLOSGridMap;
class __declspec(dllexport) BSTAlignedScrapArrayAllocatorBase;
struct __declspec(dllexport) FindTriangleForLocationFilterCheckDeltaZ;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstalignedscraparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/anglesincos.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinfopath.h"
#include "bspathfinding/bsnavmeshraycast.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathfind.local.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bspathfinding/bspathinglosmap.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingnodegenerator.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bspathsmootherraycast.h"
#include "bspathfinding/bsprecomputednavmeshinfopath.h"
#include "bspathfinding/ipathsmootherraycast.h"
#include "bspathfinding/itrianglepathsplitter.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::operator!=<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add<BSNavmesh *>(BSNavmesh *);
template unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add<BSNavmesh *, unsigned short, int, NiPoint3>(BSNavmesh *, unsigned short, int, NiPoint3);
template unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle, NiPoint3>(BSFastNavmeshEdgeHandle, NiPoint3);
template void AllocateSufficient<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator> &, unsigned int);
template void BSTArray<IPathingNodeGenerator *, BSScrapArrayAllocator>::ConstructItems<IPathingNodeGenerator *const &>(unsigned int, unsigned int, IPathingNodeGenerator *const &);
template void BSTArray<ISmoothingRayValidator *, BSScrapArrayAllocator>::ConstructItems<ISmoothingRayValidator *const &>(unsigned int, unsigned int, ISmoothingRayValidator *const &);
template void BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::ConstructItems<FastNavMeshEdgeLocationProxy const &>(unsigned int, unsigned int, FastNavMeshEdgeLocationProxy const &);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSNavmesh *>(unsigned int, unsigned int, BSNavmesh *);
template void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSNavmesh *, unsigned short, int, NiPoint3>(unsigned int, unsigned int, BSNavmesh *, unsigned short, int, NiPoint3);
template void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle, NiPoint3>(unsigned int, unsigned int, BSFastNavmeshEdgeHandle, NiPoint3);
template bool BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::CopyTo<BSNavmeshInfo const *, BSScrapArrayAllocator>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> &) const;
template unsigned int FindFirstGreaterEqualSorted<float, ArrayQuickSortFunctor<float>, BSScrapArrayAllocator, float>(BSTArray<float, BSScrapArrayAllocator> const &, float const &, ArrayQuickSortFunctor<float> const &, bool &);
template unsigned int FindFirstGreaterEqualSorted<float, BSScrapArrayAllocator>(BSTArray<float, BSScrapArrayAllocator> const &, float const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IPathBuilderFactoryBase const *, 48, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IPathBuilderFactoryBase const *>(BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IPathBuilderFactoryBase const *&) const;
template bool BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Insert<BSNavmesh *, unsigned short, int, NiPoint3>(unsigned int, BSNavmesh *, unsigned short, int, NiPoint3);
template BSNavmeshEdgeLocation && std::move<BSNavmeshEdgeLocation &>(BSNavmeshEdgeLocation &);
template CrossedTriangle && std::move<CrossedTriangle &>(CrossedTriangle &);
template BSNavmeshInfoPathBase<BSScrapArrayAllocator>::BSNavmeshInfoPathBase();
template BSScrapArray<IPathingNodeGenerator *>::BSScrapArray();
template BSScrapArray<ISmoothingRayValidator *>::BSScrapArray();
template BSScrapArray<BSFastNavmeshEdgeLocation>::BSScrapArray(unsigned int);
template BSScrapArray<FastNavMeshEdgeLocationProxy>::BSScrapArray();
template BSScrapArray<TrianglePathSegment>::BSScrapArray(unsigned int, unsigned int);
template BSScrapArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::BSScrapArray(unsigned int);
template BSScrapArray<BSPathingNode>::BSScrapArray(unsigned int);
template BSTArray<IPathingNodeGenerator *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<ISmoothingRayValidator *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::BSTArray();
template BSTArray<SegmentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::BSTArray(unsigned int);
template BSTArray<TangentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::BSTArray(unsigned int);
template BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSPathingNode, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<CrossedTriangle>::BSTArrayConstIterator(CrossedTriangle const *);
template BSTArrayIterator<CrossedTriangle>::BSTArrayIterator(CrossedTriangle *);
template BSTSingletonExplicit<BSPathing>::BSTSingletonExplicit();
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSNavmesh *);
template BSTSmartPointer<BSPathingLOSMap, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingLOSMap *);
template BSTAlignedScrapArrayAllocator<16>::Allocator::Allocator();
template BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::AllocatorFunctor(BSTAlignedScrapArrayAllocatorBase *);
template BSTArray<IPathingNodeGenerator *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<ISmoothingRayValidator *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CrossedTriangle, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<SegmentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<TangentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::~BSTArray();
template BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<CrossedTriangle>::~BSTArrayConstIterator();
template BSTArrayIterator<CrossedTriangle>::~BSTArrayIterator();
template BSTSingletonExplicit<BSPathing>::~BSTSingletonExplicit();
template BSTAlignedScrapArrayAllocator<16>::Allocator::~Allocator();
template BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::~AllocatorFunctor();
template bool BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingLockData const *) const;
template bool BSTArrayConstIterator<CrossedTriangle>::operator!=(BSTArrayConstIterator<CrossedTriangle> const &) const;
template bool BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSPathingLockData const *) const;
template IPathingNodeGenerator *& BSTArray<IPathingNodeGenerator *, BSScrapArrayAllocator>::operator[](unsigned int);
template ISmoothingRayValidator *& BSTArray<ISmoothingRayValidator *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFastNavmeshEdgeHandle & BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFastNavmeshEdgeLocation & BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::operator[](unsigned int);
template CrossedTriangle & BSTArray<CrossedTriangle, BSScrapArrayAllocator>::operator[](unsigned int);
template FastNavMeshEdgeLocationProxy & BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::operator[](unsigned int);
template SegmentData & BSTArray<SegmentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template TangentData & BSTArray<TangentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template TrianglePathSegment & BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPathingStart const & BSTArray<BSPathingStart, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPathingLockData * BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template CrossedTriangle & BSTArrayIterator<CrossedTriangle>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<CrossedTriangle> & BSTArrayIterator<CrossedTriangle>::operator++();
template unsigned int BSTArray<IPathingNodeGenerator *, BSScrapArrayAllocator>::Add(IPathingNodeGenerator *const &);
template unsigned int BSTArray<ISmoothingRayValidator *, BSScrapArrayAllocator>::Add(ISmoothingRayValidator *const &);
template unsigned int BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::Add(BSNavmeshEdgeLocation &&);
template unsigned int BSTArray<CrossedTriangle, BSScrapArrayAllocator>::Add(CrossedTriangle &&);
template unsigned int BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::Add(FastNavMeshEdgeLocationProxy const &);
template unsigned int BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::Add();
template unsigned int BSTArray<IPathingNodeGenerator *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<ISmoothingRayValidator *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CrossedTriangle, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::AddUninitialized();
template bool BSTAlignedScrapArrayAllocator<16>::Allocator::Allocate(unsigned int, unsigned int);
template bool BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::Allocate(unsigned int, unsigned int) const;
template void BSTArray<IPathingNodeGenerator *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<ISmoothingRayValidator *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CrossedTriangle, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<SegmentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<TangentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::Clear(bool);
template void BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<SegmentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<TangentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTAlignedScrapArrayAllocator<16>::Allocator::Deallocate();
template void BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::Deallocate() const;
template void BSTArray<IPathingNodeGenerator *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<ISmoothingRayValidator *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CrossedTriangle, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<SegmentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TangentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template float const & BSTArray<float, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template BSFastNavmeshTriLocation const & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IPathBuilderFactoryBase const *, BSTStaticHashMapBase<unsigned int, IPathBuilderFactoryBase const *, 48, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IPathBuilderFactoryBase const *>>>::GetAt(unsigned int const &, IPathBuilderFactoryBase const *&) const;
template BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IPathBuilderFactoryBase const *, 48, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt(BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IPathBuilderFactoryBase const *, 48, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAtImpl(unsigned int const &, IPathBuilderFactoryBase const *&) const;
template IPathBuilderFactoryBase const * BSTFactoryManager<unsigned int, IPathBuilderFactoryBase, 48, ::BSTSingletonImplicit>::GetFactory(unsigned int const &);
template BSNavmeshInfo const *& BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::GetLast();
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::GetLast();
template BSPathingLocation const & BSTArray<BSPathingLocation, BSScrapArrayAllocator>::GetLast() const;
template struct Emit<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & (BSPathingLOSMap::*)(unsigned int), &BSPathingLOSMap::GetNavMeshByIndex>;
template struct Emit<const BSTArray<BSPathingStart, BSTArrayHeapAllocator> & (BSPathingRequest::*)() const, &BSPathingRequest::GetOptionalStartArray>;
template BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IPathBuilderFactoryBase const *, 48, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template bool BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<CrossedTriangle, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<SegmentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::InitialReserve(unsigned int);
template bool BSTArray<TangentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::InitialReserve(unsigned int);
template bool BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::QAllocSize() const;
template BSPrecomputedNavmeshInfoPathMap & BSTSingletonExplicit<BSPrecomputedNavmeshInfoPathMap>::QInstance();
template BSPrecomputedNavmeshInfoPathMap *& BSTSingletonExplicit<BSPrecomputedNavmeshInfoPathMap>::QinstancePtr();
template bool BSTAlignedScrapArrayAllocator<16>::Allocator::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSTAlignedScrapArrayAllocator<16>::AllocatorFunctor::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template void BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<SegmentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::SetSize(unsigned int);
template bool BSTArray<TangentData, BSTAlignedScrapArrayAllocator<16>::Allocator>::SetSize(unsigned int);
template bool BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BSNavmeshInfo const *> BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<CrossedTriangle> BSTArray<CrossedTriangle, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshInfo const *> BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<CrossedTriangle> BSTArray<CrossedTriangle, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::AppendTo<BSPathingNode, BSTArrayHeapAllocator>(BSTArray<BSPathingNode, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::CopyTo<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &) const;
template BSScrapArray<CrossedTriangle>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<CrossedTriangle, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
#endif
