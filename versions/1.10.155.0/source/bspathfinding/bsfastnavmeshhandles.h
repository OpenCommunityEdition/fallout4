#pragma once

class BSNavmesh;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle;
struct BSFastNavmeshVertHandle;

struct BSFastNavmeshVertHandle {
    BSFastNavmeshVertHandle(const BSFastNavmeshVertHandle & aVertHandle);
    BSFastNavmeshVertHandle(BSNavmesh * apNavMesh, unsigned short ausVertex);
    BSFastNavmeshVertHandle();
    BSFastNavmeshVertHandle & operator=(const BSFastNavmeshVertHandle &);
    bool operator==(const BSFastNavmeshVertHandle & aNavMeshVertHandle) const;
    bool operator!=(const BSFastNavmeshVertHandle &) const;
    operator unsigned __int64() const;
    void Print(char *, unsigned int) const;
    BSNavmesh * pNavMesh;  // 0x0
    unsigned short usVertex;  // 0x8
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle & aTriHandle);
    BSFastNavmeshTriHandle(BSNavmesh * apNavMesh, unsigned short ausTriangle);
    BSFastNavmeshTriHandle();
    BSFastNavmeshTriHandle & operator=(const BSFastNavmeshTriHandle & aTriHandle);
    bool operator==(const BSFastNavmeshTriHandle & aNavMeshEdgeHandle) const;
    bool operator!=(const BSFastNavmeshTriHandle & aNavMeshEdgeHandle) const;
    operator unsigned __int64() const;
    void Print(char *, unsigned int) const;
    BSNavmesh * pNavMesh;  // 0x0
    unsigned short usTriangle;  // 0x8
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle & aNavMeshEdgeHandle);
    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle & aTriangleHandle, int aiEdgeIndex);
    BSFastNavmeshEdgeHandle(BSNavmesh * apNavMesh, unsigned short ausTriangle, int aiEdgeIndex);
    BSFastNavmeshEdgeHandle();
    BSFastNavmeshEdgeHandle & operator=(const BSFastNavmeshEdgeHandle & aNavMeshEdgeHandle);
    bool operator==(const BSFastNavmeshEdgeHandle & aNavMeshEdgeHandle) const;
    bool operator!=(const BSFastNavmeshEdgeHandle &) const;
    operator unsigned __int64() const;
    void Print(char *, unsigned int) const;
    int iEdgeIndex;  // 0x10
};
