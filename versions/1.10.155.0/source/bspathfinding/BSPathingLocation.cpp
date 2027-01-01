#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

BSPathingLocation::~BSPathingLocation() {}

BSPathingLocation &BSPathingLocation::operator=(const BSPathingLocation &arLoc) {
    Location = arLoc.Location;
    pNavMesh = arLoc.pNavMesh;
    pNavMeshes = arLoc.pNavMeshes;
    usTriangle = arLoc.usTriangle;
    uiFlags = arLoc.uiFlags;
    spCell = arLoc.spCell;
    uiClientData = arLoc.uiClientData;
    return *this;
}

BSPathingLocation::BSPathingLocation(const NiPoint3 &arLocation, const BSPathingLocation &apNavMeshInfo,
                                     FindTriangleForLocationFilter &ausTriangleIndex) : Location(arLocation), pNavMesh(0), pNavMeshes(0) {
    spCell = 0;
    usTriangle = 0xFFFF;
    uiFlags = 0;
    uiClientData = 0;
    SetupData(apNavMeshInfo, ausTriangleIndex);
}

void BSPathingLocation::SetTriangleIndex(unsigned short aiTriIndex) {
    usTriangle = aiTriIndex;
}

bool BSPathingLocation::QValid() const {
    return static_cast<unsigned char>(uiFlags & 2) > 0 || (spCell && spCell->QValid());
}

bool BSPathingLocation::GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &arRetNavMesh) const {
    arRetNavMesh = 0;
    if (pNavMesh)
        pNavMesh->GetNavMesh(arRetNavMesh);
    return arRetNavMesh != 0;
}

bool BSPathingLocation::GetNavMeshAndTriangle(BSNavmesh *&arpRetNavMesh, unsigned short &arRetTriangle) const {
    if (pNavMesh && usTriangle != 0xFFFF && pNavMesh->GetNavMesh(arpRetNavMesh)) {
        arRetTriangle = usTriangle;
        return true;
    }
    return false;
}

bool BSPathingLocation::GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &arpRetNavMesh,
                                              unsigned short &arRetTriangle) const {
    if (pNavMesh && usTriangle != 0xFFFF && pNavMesh->GetNavMesh(arpRetNavMesh)) {
        arRetTriangle = usTriangle;
        return true;
    }
    return false;
}

bool BSPathingLocation::GetNavMeshTriLocation(BSNavmeshTriLocation &arRetLocation) const {
    if (pNavMesh && usTriangle != 0xFFFF) {
        arRetLocation.pNavMeshInfo = const_cast<BSNavmeshInfo *>(pNavMesh);
        arRetLocation.usTriangle = usTriangle;
        arRetLocation.Location = Location;
        return true;
    }
    return false;
}

bool BSPathingLocation::ForceResolveNavMeshInfo(FindTriangleForLocationFilter &arFilter) {
    usTriangle = 0xFFFF;
    return ResolveNavMeshInfo(arFilter);
}

void BSPathingLocation::ClearTriangleData() {
    usTriangle = 0xFFFF;
}

const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &BSPathingLocation::GetCell() const {
    return spCell;
}
