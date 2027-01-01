#pragma once
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmesh;
struct BSFastNavmeshEdgeLocation;
struct BSFastNavmeshTriLocation;

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation & aLocation);
    BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle & aHandle, const NiPoint3 & aLocation);
    BSFastNavmeshTriLocation(BSNavmesh * apNavMesh, unsigned short asTriangle, const NiPoint3 & aLocation);
    BSFastNavmeshTriLocation();
    BSFastNavmeshTriLocation & operator=(const BSFastNavmeshTriLocation & aLocation);
    bool operator==(const BSFastNavmeshTriLocation & aLocation) const;
    bool operator!=(const BSFastNavmeshTriLocation &) const;
    NiPoint3 Location;  // 0x10
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation & aLocation);
    BSFastNavmeshEdgeLocation(const BSFastNavmeshTriLocation & aTriLocation, int aiEdge);
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeHandle & aTriLocation, const NiPoint3 & aiEdge);
    BSFastNavmeshEdgeLocation(BSNavmesh * apNavMesh, unsigned short asTriangle, int aiEdge, const NiPoint3 & aLocation);
    BSFastNavmeshEdgeLocation();
    BSFastNavmeshEdgeLocation & operator=(const BSFastNavmeshEdgeLocation & aLocation);
    bool operator==(const BSFastNavmeshEdgeLocation &) const;
    bool operator!=(const BSFastNavmeshEdgeLocation &) const;
    NiPoint3 Location;  // 0x18
};
