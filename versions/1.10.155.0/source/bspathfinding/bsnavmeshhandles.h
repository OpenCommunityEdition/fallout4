#pragma once
#include "bscore/bstscattertable.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshTriHandle;
struct BSFastNavmeshTriLocation;
struct BSFastNavmeshVertHandle;

// Handles of parts of a navmesh that need not be loaded.
struct BSNavmeshVertHandle {
    BSNavmeshVertHandle() {}
    BSNavmeshVertHandle(BSNavmeshInfo *apInfo, unsigned short ausVertex) : pNavMeshInfo(apInfo), usVertex(ausVertex) {}
    BSNavmeshVertHandle(const BSNavmeshVertHandle &aFastVertHandle)
        : pNavMeshInfo(aFastVertHandle.pNavMeshInfo), usVertex(aFastVertHandle.usVertex) {}
    BSNavmeshVertHandle(const BSFastNavmeshVertHandle &aFastVertHandle);

    BSNavmeshVertHandle &operator=(const BSNavmeshVertHandle &aVertHandle) {
        pNavMeshInfo = aVertHandle.pNavMeshInfo;
        usVertex = aVertHandle.usVertex;
        return *this;
    }

    bool operator==(const BSNavmeshVertHandle &aVertHandle) const {
        return pNavMeshInfo == aVertHandle.pNavMeshInfo && usVertex == aVertHandle.usVertex;
    }
    bool operator!=(const BSNavmeshVertHandle &aVertHandle) const { return !(*this == aVertHandle); }

    operator unsigned __int64() const;
    void Print(char *apBuffer, unsigned int aiSize) const;

    BSNavmeshInfo *pNavMeshInfo;
    unsigned short usVertex;
};

struct BSNavmeshTriHandle {
    BSNavmeshTriHandle() {}
    BSNavmeshTriHandle(BSNavmeshInfo *apInfo, unsigned short ausTriangle) : pNavMeshInfo(apInfo), usTriangle(ausTriangle) {}
    BSNavmeshTriHandle(const BSNavmeshTriHandle &aTriHandle) : pNavMeshInfo(aTriHandle.pNavMeshInfo), usTriangle(aTriHandle.usTriangle) {}
    BSNavmeshTriHandle(const BSFastNavmeshTriHandle &aTriHandle);

    BSNavmeshTriHandle &operator=(const BSNavmeshTriHandle &aTriHandle) {
        pNavMeshInfo = aTriHandle.pNavMeshInfo;
        usTriangle = aTriHandle.usTriangle;
        return *this;
    }

    bool operator==(const BSNavmeshTriHandle &aNavMeshEdgeHandle) const {
        return pNavMeshInfo == aNavMeshEdgeHandle.pNavMeshInfo && usTriangle == aNavMeshEdgeHandle.usTriangle;
    }
    bool operator!=(const BSNavmeshTriHandle &aNavMeshEdgeHandle) const { return !(*this == aNavMeshEdgeHandle); }

    operator unsigned __int64() const;
    void Print(char *apBuffer, unsigned int aiSize) const;

    BSNavmeshInfo *pNavMeshInfo;
    unsigned short usTriangle;
};

struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle {
    BSNavmeshEdgeHandle() {}
    BSNavmeshEdgeHandle(BSNavmeshInfo *apInfo, unsigned short ausTriangle, int aiEdgeIndex)
        : BSNavmeshTriHandle(apInfo, ausTriangle), iEdgeIndex(aiEdgeIndex) {}
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle &aNavMeshEdgeHandle)
        : BSNavmeshTriHandle(aNavMeshEdgeHandle), iEdgeIndex(aNavMeshEdgeHandle.iEdgeIndex) {}
    BSNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &aNavMeshEdgeHandle);

    BSNavmeshEdgeHandle &operator=(const BSNavmeshEdgeHandle &aNavMeshEdgeHandle) {
        pNavMeshInfo = aNavMeshEdgeHandle.pNavMeshInfo;
        usTriangle = aNavMeshEdgeHandle.usTriangle;
        iEdgeIndex = aNavMeshEdgeHandle.iEdgeIndex;
        return *this;
    }

    bool operator==(const BSNavmeshEdgeHandle &aNavMeshEdgeHandle) const {
        return pNavMeshInfo == aNavMeshEdgeHandle.pNavMeshInfo && usTriangle == aNavMeshEdgeHandle.usTriangle &&
               iEdgeIndex == aNavMeshEdgeHandle.iEdgeIndex;
    }
    bool operator!=(const BSNavmeshEdgeHandle &aNavMeshEdgeHandle) const { return !(*this == aNavMeshEdgeHandle); }

    operator unsigned __int64() const;
    void Print(char *apBuffer, unsigned int aiSize) const;

    int iEdgeIndex;
};

struct BSNavmeshTriLocation : public BSNavmeshTriHandle {
    BSNavmeshTriLocation() {}
    BSNavmeshTriLocation(BSNavmeshInfo *apInfo, unsigned short ausTriangle, const NiPoint3 &aLocation)
        : BSNavmeshTriHandle(apInfo, ausTriangle), Location(aLocation) {}
    BSNavmeshTriLocation(const BSNavmeshTriLocation &aTriHandle) : BSNavmeshTriHandle(aTriHandle), Location(aTriHandle.Location) {}
    BSNavmeshTriLocation(const BSFastNavmeshTriLocation &aTriHandle);

    BSNavmeshTriLocation &operator=(const BSNavmeshTriLocation &aTriHandle) {
        pNavMeshInfo = aTriHandle.pNavMeshInfo;
        usTriangle = aTriHandle.usTriangle;
        Location = aTriHandle.Location;
        return *this;
    }

    bool operator==(const BSNavmeshTriLocation &aNavMeshEdgeHandle) const {
        return pNavMeshInfo == aNavMeshEdgeHandle.pNavMeshInfo && usTriangle == aNavMeshEdgeHandle.usTriangle &&
               Location == aNavMeshEdgeHandle.Location;
    }
    bool operator!=(const BSNavmeshTriLocation &aNavMeshEdgeHandle) const { return !(*this == aNavMeshEdgeHandle); }

    void Print(char *apBuffer, unsigned int aiSize) const;

    NiPoint3 Location;
};

struct BSNavmeshEdgeLocation : public BSNavmeshEdgeHandle {
    BSNavmeshEdgeLocation() {}
    BSNavmeshEdgeLocation(BSNavmeshInfo *apInfo, unsigned short ausTriangle, int aiEdgeIndex, const NiPoint3 &aLocation)
        : BSNavmeshEdgeHandle(apInfo, ausTriangle, aiEdgeIndex), Location(aLocation) {}
    BSNavmeshEdgeLocation(const BSNavmeshEdgeLocation &aTriHandle) : BSNavmeshEdgeHandle(aTriHandle), Location(aTriHandle.Location) {}
    BSNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation &aTriHandle);

    BSNavmeshEdgeLocation &operator=(const BSNavmeshEdgeLocation &aTriHandle) {
        pNavMeshInfo = aTriHandle.pNavMeshInfo;
        usTriangle = aTriHandle.usTriangle;
        iEdgeIndex = aTriHandle.iEdgeIndex;
        Location = aTriHandle.Location;
        return *this;
    }

    bool operator==(const BSNavmeshEdgeLocation &aTriHandle) const {
        return pNavMeshInfo == aTriHandle.pNavMeshInfo && usTriangle == aTriHandle.usTriangle && iEdgeIndex == aTriHandle.iEdgeIndex &&
               Location == aTriHandle.Location;
    }
    bool operator!=(const BSNavmeshEdgeLocation &aTriHandle) const { return !(*this == aTriHandle); }

    void Print(char *apBuffer, unsigned int aiSize) const;

    NiPoint3 Location;
};

template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<BSNavmeshEdgeHandle>::Hash(const BSNavmeshEdgeHandle &aKey) const {
    return aKey.pNavMeshInfo ? aKey.pNavMeshInfo->GetNavMeshID() : aKey.usTriangle * 4 + aKey.iEdgeIndex;
}
