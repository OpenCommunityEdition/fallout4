// The inline functions and templates of headers that the original's compiler wrote out for MovementNavmeshBoundsManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) NavmeshBoundsBuildObstacleOperation;
#endif

#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/velocityobstacle.h"
#ifdef BETAVERSION
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/movementnavmeshboundsmanager.h"
#include "bssystem/bstsmartpointer.h"
#endif

template BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::~BSTArray();

#ifdef BETAVERSION
template bool BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>::operator==<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTSingletonSDM<MovementNavmeshBoundsManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager, BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTSingletonSDM<MovementNavmeshBoundsManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<MovementNavmeshBoundsManager, BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<MovementNavmeshBoundsManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4>::~BSTSmallArray();
template BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NavmeshBoundsBuildObstacleOperation * BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template bool ArrayEqualFunctor<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template NavmeshBoundsBuildObstacleOperation * BSTSmartPointerIntrusiveRefCount<NavmeshBoundsBuildObstacleOperation>::Acquire(NavmeshBoundsBuildObstacleOperation *);
template unsigned int BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::Clear(bool);
template void BSTSmallArrayHeapAllocator<672>::Deallocate();
template void BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<672>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<672>::QBuffer();
template void BSTSmartPointerIntrusiveRefCount<NavmeshBoundsBuildObstacleOperation>::Release(NavmeshBoundsBuildObstacleOperation *);
template void BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
#endif
