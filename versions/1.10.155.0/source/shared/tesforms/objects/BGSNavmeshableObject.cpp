#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/objects/bgsnavmeshableobject.h"

void BGSNavmeshableObject::SetEmbeddedNavmesh(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspNavmesh) {
    spEmbeddedNavmesh = arspNavmesh;
}

void BGSNavmeshableObject::GetEmbeddedNavmesh(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspOutNavmesh) const {
    arspOutNavmesh = spEmbeddedNavmesh;
}

bool BGSNavmeshableObject::HasEmbeddedNavmesh() const {
    return spEmbeddedNavmesh != 0;
}
