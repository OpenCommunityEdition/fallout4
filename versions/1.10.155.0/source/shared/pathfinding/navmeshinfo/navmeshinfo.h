#pragma once
#include "bspathfinding/bsnavmeshinfo.h"

class NavMesh;
class NavMeshInfo;
class PathingCell;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class NavMeshInfo : public BSNavmeshInfo {
public:
    NavMeshInfo();
    ~NavMeshInfo();
    void CopyTo(NavMeshInfo * apDestInfo) const;
    void CreateFromNavMesh(const NavMesh & arNavmesh);
    bool QHasMesh() const { return pNavMesh != 0; }
    bool GetNavMesh(NavMesh *& aReturnNavMeshPtr) const;
    bool GetNavMesh(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & aReturnNavMeshPtr) const;
    void SetNavMesh(NavMesh * apNavMesh);
    bool GetAltered() const { return false; }
    void SetAltered(bool abAltered);
    const PathingCell * QCell() const;
    PathingCell * QCell();
    bool RemoveDuplicateConnections();
};
