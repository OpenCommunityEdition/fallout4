// The inline functions and templates of headers that the original's compiler wrote out for VelocityObstacle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace VelocityObstacle { struct __declspec(dllexport) MovingSphere; }
namespace VelocityObstacle { class __declspec(dllexport) Polygon; }

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template unsigned int BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Add<BSNavmesh *>(BSNavmesh *);
template void BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::ConstructItems<BSScrapArray<BSFastNavmeshVertHandle> *const &>(unsigned int, unsigned int, BSScrapArray<BSFastNavmeshVertHandle> *const &);
template void BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshVertHandle const &>(unsigned int, unsigned int, BSFastNavmeshVertHandle const &);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::ConstructItems<NiPoint3 const &>(unsigned int, unsigned int, NiPoint3 const &);
template bool BSPathingStreamRead::ReadEnum<VelocityObstacle::ObstaclePolygon::VO_TYPE>(VelocityObstacle::ObstaclePolygon::VO_TYPE &);
template bool BSPathingStreamWrite::WriteEnum<VelocityObstacle::ObstaclePolygon::VO_TYPE>(VelocityObstacle::ObstaclePolygon::VO_TYPE);
template BSScrapArray<BSScrapArray<BSFastNavmeshVertHandle> *>::BSScrapArray(unsigned int);
template BSScrapArray<BSFastNavmeshVertHandle>::BSScrapArray(unsigned int);
template BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::BSTArray(BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>> const &);
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<672> *);
template BSTArrayConstIterator<BSFastNavmeshVertHandle>::BSTArrayConstIterator(BSFastNavmeshVertHandle const *);
template BSTSmallArray<NiPoint3, 10>::BSTSmallArray(BSTSmallArray<NiPoint3, 10> const &);
template BSTSmallArray<NiPoint3, 10>::BSTSmallArray<NiPoint3, 10>();
template BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::~BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>();
template BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::~BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>();
template BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::~BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672>>();
template BSTArrayConstIterator<BSFastNavmeshVertHandle>::~BSTArrayConstIterator<BSFastNavmeshVertHandle>();
template void * BSScrapArray<BSFastNavmeshVertHandle>::operator new(unsigned __int64);
template void BSScrapArray<BSFastNavmeshVertHandle>::operator delete(void *);
template bool BSTArrayConstIterator<BSFastNavmeshVertHandle>::operator!=(BSTArrayConstIterator<BSFastNavmeshVertHandle> const &) const;
template BSScrapArray<BSFastNavmeshVertHandle> *& BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFastNavmeshVertHandle const & BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::operator[](unsigned int) const;
template NiPoint3 & BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::operator[](unsigned int);
template VelocityObstacle::ObstaclePolygon & BSTArray<VelocityObstacle::ObstaclePolygon, BSScrapArrayAllocator>::operator[](unsigned int);
template VelocityObstacle::ObstaclePolygon & BSTArray<VelocityObstacle::ObstaclePolygon, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSFastNavmeshVertHandle const & BSTArrayConstIterator<BSFastNavmeshVertHandle>::operator*() const;
template BSTArrayConstIterator<BSFastNavmeshVertHandle> & BSTArrayConstIterator<BSFastNavmeshVertHandle>::operator++();
template unsigned int BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::Add(BSScrapArray<BSFastNavmeshVertHandle> *const &);
template unsigned int BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::Add(BSFastNavmeshVertHandle const &);
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::Add(NiPoint3 const &);
template unsigned int BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::AddUninitialized();
template unsigned int BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::AddUninitialized();
template unsigned int BSTArray<VelocityObstacle::ObstaclePolygon, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<VelocityObstacle::ObstaclePolygon, BSTArrayHeapAllocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672>>::Allocate(unsigned int, unsigned int) const;
template void BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::Clear(bool);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672>>::Deallocate() const;
template void BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::DestructItems(unsigned int, unsigned int);
template BSFastNavmeshVertHandle & BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::GetFirst();
template BSFastNavmeshVertHandle & BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::GetLast();
template bool BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::InitialReserve(unsigned int);
template bool BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::Insert(unsigned int, BSFastNavmeshVertHandle const &);
template bool BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::QAllocSize() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<672>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template void BSTArray<BSScrapArray<BSFastNavmeshVertHandle> *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::SetAllocSize(unsigned int);
template bool BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672>>::SetAllocSize(unsigned int);
template bool BSTArray<VelocityObstacle::ObstaclePolygon, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<VelocityObstacle::ObstaclePolygon, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::SetSize(unsigned int);
template BSTArrayConstIterator<BSFastNavmeshVertHandle> BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<NiPoint3> BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::begin() const;
template BSTArrayConstIterator<BSFastNavmeshVertHandle> BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<NiPoint3> BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::AppendTo<BSFastNavmeshVertHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator> &) const;
#endif
