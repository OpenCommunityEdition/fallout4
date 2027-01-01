// The inline functions and templates of headers that the original's compiler wrote out for BGSNavmeshableObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/navmesh/navmesh.h"

template BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator==(NavMesh const *) const;
template bool BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>::operator!=(NavMesh const *) const;
