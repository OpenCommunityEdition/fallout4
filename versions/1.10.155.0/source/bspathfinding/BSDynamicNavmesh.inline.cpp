// The inline functions and templates of headers that the original's compiler wrote out for BSDynamicNavmesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bspathfinding/bspathingcell.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfo.h"

template bool BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator!=<NavMesh, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSTArray<NavMeshInfo *, BSTArrayHeapAllocator>::ConstructItems<NavMeshInfo *const &>(unsigned int, unsigned int, NavMeshInfo *const &);
