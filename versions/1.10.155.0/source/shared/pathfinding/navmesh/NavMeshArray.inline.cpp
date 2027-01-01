// The inline functions and templates of headers that the original's compiler wrote out for NavMeshArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NavMeshArray;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmesh/navmesharray.h"

template bool BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator==<NavMesh, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int Find<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, ArrayEqualFunctor<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
