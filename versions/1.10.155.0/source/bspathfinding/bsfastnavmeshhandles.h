#pragma once

class BSNavmesh;

// Handles of parts of a navmesh that is loaded. BSNavmeshVertHandle and the like also work without the mesh.
struct BSFastNavmeshVertHandle {
    BSFastNavmeshVertHandle() {}
    BSFastNavmeshVertHandle(BSNavmesh *apNavMesh, unsigned short ausVertex) : pNavMesh(apNavMesh), usVertex(ausVertex) {}
    BSFastNavmeshVertHandle(const BSFastNavmeshVertHandle &aVertHandle) : pNavMesh(aVertHandle.pNavMesh), usVertex(aVertHandle.usVertex) {}

    BSFastNavmeshVertHandle &operator=(const BSFastNavmeshVertHandle &aVertHandle) {
        pNavMesh = aVertHandle.pNavMesh;
        usVertex = aVertHandle.usVertex;
        return *this;
    }

    bool operator==(const BSFastNavmeshVertHandle &aNavMeshVertHandle) const {
        return pNavMesh == aNavMeshVertHandle.pNavMesh && usVertex == aNavMeshVertHandle.usVertex;
    }
    bool operator!=(const BSFastNavmeshVertHandle &aNavMeshVertHandle) const { return !(*this == aNavMeshVertHandle); }

    operator unsigned __int64() const;
    void Print(char *, unsigned int) const;

    BSNavmesh *pNavMesh;
    unsigned short usVertex;
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh *apNavMesh, unsigned short ausTriangle) : pNavMesh(apNavMesh), usTriangle(ausTriangle) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &aTriHandle) : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle) {}

    BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &aTriHandle) {
        pNavMesh = aTriHandle.pNavMesh;
        usTriangle = aTriHandle.usTriangle;
        return *this;
    }

    bool operator==(const BSFastNavmeshTriHandle &aNavMeshEdgeHandle) const {
        return pNavMesh == aNavMeshEdgeHandle.pNavMesh && usTriangle == aNavMeshEdgeHandle.usTriangle;
    }
    bool operator!=(const BSFastNavmeshTriHandle &aNavMeshEdgeHandle) const { return !(*this == aNavMeshEdgeHandle); }

    operator unsigned __int64() const;
    void Print(char *, unsigned int) const;

    BSNavmesh *pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(BSNavmesh *apNavMesh, unsigned short ausTriangle, int aiEdgeIndex)
        : BSFastNavmeshTriHandle(apNavMesh, ausTriangle), iEdgeIndex(aiEdgeIndex) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshTriHandle &aTriangleHandle, int aiEdgeIndex)
        : BSFastNavmeshTriHandle(aTriangleHandle), iEdgeIndex(aiEdgeIndex) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &aNavMeshEdgeHandle)
        : BSFastNavmeshTriHandle(aNavMeshEdgeHandle), iEdgeIndex(aNavMeshEdgeHandle.iEdgeIndex) {}

    BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &aNavMeshEdgeHandle) {
        pNavMesh = aNavMeshEdgeHandle.pNavMesh;
        usTriangle = aNavMeshEdgeHandle.usTriangle;
        iEdgeIndex = aNavMeshEdgeHandle.iEdgeIndex;
        return *this;
    }

    bool operator==(const BSFastNavmeshEdgeHandle &aNavMeshEdgeHandle) const {
        return pNavMesh == aNavMeshEdgeHandle.pNavMesh && usTriangle == aNavMeshEdgeHandle.usTriangle &&
               iEdgeIndex == aNavMeshEdgeHandle.iEdgeIndex;
    }
    bool operator!=(const BSFastNavmeshEdgeHandle &aNavMeshEdgeHandle) const { return !(*this == aNavMeshEdgeHandle); }

    operator unsigned __int64() const;
    void Print(char *, unsigned int) const;

    int iEdgeIndex;
};
