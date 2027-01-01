#pragma once
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

// A point on a triangle of a loaded navmesh.
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(BSNavmesh *apNavMesh, unsigned short asTriangle, const NiPoint3 &aLocation)
        : BSFastNavmeshTriHandle(apNavMesh, asTriangle), Location(aLocation) {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &aHandle, const NiPoint3 &aLocation)
        : BSFastNavmeshTriHandle(aHandle), Location(aLocation) {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &aLocation) : BSFastNavmeshTriHandle(aLocation), Location(aLocation.Location) {}

    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &aLocation) {
        pNavMesh = aLocation.pNavMesh;
        usTriangle = aLocation.usTriangle;
        Location = aLocation.Location;
        return *this;
    }

    bool operator==(const BSFastNavmeshTriLocation &aLocation) const {
        return pNavMesh == aLocation.pNavMesh && usTriangle == aLocation.usTriangle && Location == aLocation.Location;
    }
    bool operator!=(const BSFastNavmeshTriLocation &aLocation) const { return !(*this == aLocation); }

    NiPoint3 Location;
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    BSFastNavmeshEdgeLocation() {}
    BSFastNavmeshEdgeLocation(BSNavmesh *apNavMesh, unsigned short asTriangle, int aiEdge, const NiPoint3 &aLocation)
        : BSFastNavmeshEdgeHandle(apNavMesh, asTriangle, aiEdge), Location(aLocation) {}
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeHandle &aTriLocation, const NiPoint3 &aiEdge)
        : BSFastNavmeshEdgeHandle(aTriLocation), Location(aiEdge) {}
    BSFastNavmeshEdgeLocation(const BSFastNavmeshTriLocation &aTriLocation, int aiEdge)
        : BSFastNavmeshEdgeHandle(aTriLocation, aiEdge), Location(aTriLocation.Location) {}
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation &aLocation)
        : BSFastNavmeshEdgeHandle(aLocation), Location(aLocation.Location) {}

    BSFastNavmeshEdgeLocation &operator=(const BSFastNavmeshEdgeLocation &aLocation) {
        pNavMesh = aLocation.pNavMesh;
        usTriangle = aLocation.usTriangle;
        iEdgeIndex = aLocation.iEdgeIndex;
        Location = aLocation.Location;
        return *this;
    }

    bool operator==(const BSFastNavmeshEdgeLocation &aLocation) const {
        return pNavMesh == aLocation.pNavMesh && usTriangle == aLocation.usTriangle && iEdgeIndex == aLocation.iEdgeIndex &&
               Location == aLocation.Location;
    }
    bool operator!=(const BSFastNavmeshEdgeLocation &aLocation) const { return !(*this == aLocation); }

    NiPoint3 Location;
};
