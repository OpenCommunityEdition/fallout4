#include <intrin.h>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmesh.local.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshedge.h"
#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#include "bspathfinding/bsnavmeshgrid.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bsnavmeshinternal.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bspathfinding/bsnavmeshobstacledata.h"
#include "bspathfinding/bsnavmeshportal.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingcell.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

#undef BS_FILE
#define BS_FILE "BSNavmesh.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
const float MAX_DISTANCE = 150.0f;

namespace {

const unsigned int GetPortalEdgeHashID(const unsigned short aTriIndex, const int aEdgeIndex) {
    BSASSERT(62, aEdgeIndex >= 0 && aEdgeIndex < 3, "aEdgeIndex>=0 && aEdgeIndex<3");
    return (aTriIndex << 2) | (aEdgeIndex % 3);
}

void UnpackPortalEdgeHashID(unsigned int aHashID, unsigned short &arOUTTriIndex, int &arOUTEdgeIndex) {
    arOUTTriIndex = aHashID >> 2;
    arOUTEdgeIndex = aHashID & 3;
}

}  // namespace

BSNavmeshInfo *BSNavmesh::QNavmeshInfo() const {
    return pNavmeshInfo;
}

const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> &BSNavmesh::QParentCell() const {
    return spParentCell;
}

BSNavmeshEdgeVertices BSNavmesh::GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex) {
    unsigned short vertexIndices[2] = {(&Triangles.GetFirst())[ausTriIndex].GetVert(aiEdgeIndex),
        (&Triangles.GetFirst())[ausTriIndex].GetVert((aiEdgeIndex + 1) % 3)};
    BSNavmeshEdgeVertices edgeVertices;
    edgeVertices.Vertices[0] = &(&Vertices.GetFirst())[vertexIndices[0]];
    edgeVertices.Vertices[1] = &(&Vertices.GetFirst())[vertexIndices[1]];
    return edgeVertices;
}

BSNavmeshTriangle *BSNavmesh::GetTriangle(const BSNavmeshTriHandle &ahTriangle) {
    BSNavmeshTriangle *ptriangle = 0;
    BSTSmartPointer<BSNavmesh> spnavmesh;
    if (ahTriangle.pNavMeshInfo && ahTriangle.pNavMeshInfo->GetNavMesh(spnavmesh)) {
        if (ahTriangle.usTriangle < spnavmesh->Triangles.QSize())
            ptriangle = &(&spnavmesh->Triangles.GetFirst())[ahTriangle.usTriangle];
    }
    return ptriangle;
}

bool BSNavmesh::GetMatchingTri(const BSFastNavmeshEdgeHandle &arThisEdge, BSFastNavmeshTriHandle &arRetOtherTri) {
    BSASSERT(380, arThisEdge.pNavMesh != 0, "BSNavmesh::GetMatchingTri() - We're trying to get matching edge for edge with no navmesh");
    BSNavmesh *pNavmesh = 0;
    int iValue;
    bool bMatchingEdge = arThisEdge.pNavMesh->GetMatchingEdge(arThisEdge.usTriangle, arThisEdge.iEdgeIndex, pNavmesh,
        arRetOtherTri.usTriangle, iValue);
    if (bMatchingEdge)
        arRetOtherTri.pNavMesh = pNavmesh;
    return bMatchingEdge;
}

bool BSNavmesh::GetMatchingEdge(const BSFastNavmeshEdgeHandle &aThisEdge, BSFastNavmeshEdgeHandle &aRetOtherEdge) {
    return aThisEdge.pNavMesh->GetMatchingEdge(aThisEdge.usTriangle, aThisEdge.iEdgeIndex, aRetOtherEdge.pNavMesh,
        aRetOtherEdge.usTriangle, aRetOtherEdge.iEdgeIndex);
}

EDGE_EXTRA_INFO_TYPE BSNavmesh::GetEdgeType(const BSFastNavmeshEdgeHandle &arEdge) {
    BSNavmeshTriangle *ptriangle = &(&arEdge.pNavMesh->Triangles.GetFirst())[arEdge.usTriangle];
    int index = arEdge.iEdgeIndex;
    if (ptriangle->EdgeHasExtraInfo(index))
        return (&arEdge.pNavMesh->ExtraEdgeInfo.GetFirst())[ptriangle->GetEdgeExtraInfo(index)].eType;
    return EIT_INVALID;
}

BSNavmeshTriangleDoorPortal *BSNavmesh::GetDoorPortalForTriangle(unsigned short aiTriangleIndex) {
    unsigned int isize = DoorPortals.QSize();
    BSNavmeshTriangleDoorPortal *pret = 0;
    for (unsigned int i = 0; i < isize; ++i) {
        if (pret)
            break;
        if ((&DoorPortals.GetFirst())[i].iOwningTriangleIndex == aiTriangleIndex)
            pret = &(&DoorPortals.GetFirst())[i];
    }
    return pret;
}

BSNavmeshTriangleDoorPortal *BSNavmesh::GetDoorPortalFromArray(unsigned short aiDoorPortalIndex) {
    return &DoorPortals[aiDoorPortalIndex];
}

const BSNavmeshTriangleDoorPortal *BSNavmesh::GetDoorPortalFromArray(unsigned short aiDoorPortalIndex) const {
    return &DoorPortals[aiDoorPortalIndex];
}

unsigned short BSNavmesh::AddVertex(const BSNavmeshVertex &aVertex) {
    AutoMemContext memContext(MC_NM_DATA, true, BS_FILE, 706);
    return static_cast<unsigned short>(Vertices.Add(aVertex));
}

unsigned short BSNavmesh::AddTriangle(const BSNavmeshTriangle &aTriangle) {
    AutoMemContext memContext(MC_NM_DATA, true, BS_FILE, 746);
    return static_cast<unsigned short>(Triangles.Add(aTriangle));
}

unsigned short BSNavmesh::AddExtraEdgeInfo(const BSNavmeshEdgeExtraInfo &aExtraInfo) {
    AutoMemContext memContext(MC_NM_DATA, true, BS_FILE, 757);
    return static_cast<unsigned short>(ExtraEdgeInfo.Add(aExtraInfo));
}

unsigned int BSNavmesh::AddDoorPortal(const BSNavmeshTriangleDoorPortal &aDoorPortal) {
    AutoMemContext memContext(MC_NM_DATA, true, BS_FILE, 767);
    return DoorPortals.Add(aDoorPortal);
}

unsigned short BSNavmesh::AddCoverEdge(const BSNavmeshCoverEdge &arCoverEdge) {
    return CoverArray.Add(arCoverEdge);
}

unsigned short BSNavmesh::QCoverEdgeCount() const {
    return CoverArray.QSize();
}

const BSNavmeshCoverEdge &BSNavmesh::QCoverEdge(unsigned short ausCoverEdgeIndex) const {
    return CoverArray[ausCoverEdgeIndex];
}

bool BSNavmesh::IsCoverEdgeDynamic(unsigned short ausCoverEdgeIndex) const {
    bool bResult = false;
    if (Obstacles.QSize() != 0 && Obstacles[0]->iFirstAddedCoverEdgeIndex <= ausCoverEdgeIndex)
        bResult = true;
    return bResult;
}

unsigned int BSNavmesh::GetGridCellCount() const {
    return MeshGrid.GetGridSize() * MeshGrid.GetGridSize();
}

const BSTArray<unsigned short> *BSNavmesh::GetTrianglesForGridCell(unsigned int aiGridCellIndex) const {
    return MeshGrid.GetTriangleArray(aiGridCellIndex);
}

unsigned int BSNavmesh::GetGridIndex(const NiPoint3 &arLoc) const {
    return MeshGrid.GetGridIndex(arLoc);
}

bool BSNavmesh::AddTriangleToGrid(unsigned short ausTriangleIndex) {
    return AddTrianglesToGrid(ausTriangleIndex, ausTriangleIndex);
}

bool BSNavmesh::RemoveTriangleFromGrid(unsigned short ausTriangleIndex) {
    return RemoveTrianglesFromGrid(ausTriangleIndex, ausTriangleIndex);
}

unsigned short BSNavmesh::FindTriangleForLocation(const NiPoint3 &arLocation) const {
    unsigned __int64 out;
    return const_cast<BSNavmesh *>(this)->FindTriangleForLocation(arLocation, BSPathing::QInstance().QDefaultTriangleFilter(),
        *reinterpret_cast<float *>(&out));
}

unsigned short BSNavmesh::FindTriangleForLocation(const NiPoint3 &arLocation, FindTriangleForLocationFilter &arFilter) const {
    float fValue;
    return FindTriangleForLocation(arLocation, arFilter, fValue);
}

bool BSNavmesh::FindClosestTriangleForLocation(const NiPoint3 &arLocation, unsigned short &arRetTriIndex, bool &arbRetOnTriangle,
    float *apfClosestZ) const {
    return const_cast<BSNavmesh *>(this)->FindClosestTriangleForLocation(arLocation, BSPathing::QInstance().QDefaultTriangleFilter(),
        arRetTriIndex, arbRetOnTriangle, apfClosestZ);
}

int NavMeshTriangleEdgeSortFunction(const void *apEdge1, const void *apEdge2) {
    const float fLeft = static_cast<const float *>(apEdge1)[2];
    const float fRight = static_cast<const float *>(apEdge2)[2];
    if (fLeft > fRight)
        return 1;
    else if (fLeft < fRight)
        return -1;
    return 0;
}

unsigned short BSNavmesh::FindPointForLocation(NiPoint3 aTarget) {
    for (unsigned int i = 0; i < Vertices.QSize(); ++i) {
        NiPoint3 center0 = GetVertex(i)->Location;
        center0.z = 0.0f;
        aTarget.z = 0.0f;
        if ((center0 - aTarget).Length() < MAX_DISTANCE)
            return i;
    }
    return 0xFFFF;
}

bool BSNavmesh::IsPointInsideNavmesh(const NiPoint3 &arPoint) {
    unsigned short local;
    unsigned short id = FindTriangleForLocation(arPoint, BSPathing::QInstance().QDefaultTriangleFilter(),
        *reinterpret_cast<float *>(&local));
    return id != 65535;
}

bool BSNavmesh::IsPointInsideNavmesh(const NiPoint3 &arPoint, FindTriangleForLocationFilter &arFilter) {
    float fValue;
    return FindTriangleForLocation(arPoint, arFilter, fValue) != 0xFFFF;
}

bool BSNavmesh::IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3 &arLocation, float &arfRetZDiff) const {
    return const_cast<BSNavmesh *>(this)->IsPointInsideTriangle(asTriangleIndex, arLocation,
        BSPathing::QInstance().QDefaultTriangleFilter(), arfRetZDiff);
}

void BSNavmesh::FindInterectingEdge2(BSNavMeshInternal::FIEResult &arResult, unsigned short ausTri, int aIgnoreEdge,
    const NiPoint3 &aStartPoint, NiPoint3 &aEndPoint) {
    arResult.iEdge = -1;
    arResult.eType = BSNavMeshInternal::FIE_NONE;
    NiPoint3 edgeVerts[3];
    for (int i = 0; i < 3; ++i)
        edgeVerts[i] = (&Vertices.GetFirst())[(&Triangles.GetFirst())[ausTri].GetVert(i)].Location;
    for (int j = 0; j < 3 && !arResult.eType; ++j) {
        int next = (j + 1) % 3;
        if (j != aIgnoreEdge && edgeVerts[j] != edgeVerts[next] && BSNavmeshMath::Find2DIntersectionStable(edgeVerts[j],
            edgeVerts[next], aStartPoint, aEndPoint, &arResult.Intersection)) {
            arResult.eType = BSNavMeshInternal::FIE_INTERSECTION;
            arResult.iEdge = j;
        }
    }
}

void BSNavmesh::GetOverlappedTriangleList(const NiPointer<BSNavmeshObstacleData> &apObstacle, const NiPoint3 &afFudge, BSScrapArray<unsigned short> &arRetTriangles) {
    GetOverlappedTriangleList_Priv(apObstacle, afFudge, arRetTriangles);
}

bool BSNavmesh::RemoveObstacle(const NiPointer<BSNavmeshObstacleData> &apObstacle, bool abUpdateState) {
    AutoMemContext tempMemContext(MC_NM_DATA, true, BS_FILE, 3269);
    for (unsigned int iindex = 0; iindex < Obstacles.QSize(); ++iindex) {
        if ((&Obstacles.GetFirst())[iindex]->spObstacle == apObstacle) {
            if (iindex == 0xFFFFFFFF)
                return false;
            return RemoveObstacle(iindex, abUpdateState);
        }
    }
    return false;
}

void BSNavmesh::ClearAllObstacles(bool abUpdateState) {
    unsigned int i;
    AutoMemContext tempMemContext(MC_NM_DATA, true, BS_FILE, 3374);
    i = Obstacles.QSize();
    while (i -= 1, i != 0xFFFFFFFF)
        RemoveObstacle(i, abUpdateState);
}

unsigned int BSNavmesh::GetUndoDataIndexForObstacle(const NiPointer<BSNavmeshObstacleData> &aBox) {
    for (unsigned int i = 0; i < Obstacles.QSize(); ++i) {
        if (Obstacles[i]->spObstacle == aBox)
            return i;
    }
    return 0xFFFFFFFF;
}

void BSNavmesh::GetTrianglesForAABB(const NiPoint3 &arLocStart, const NiPoint3 &arLocEnd,
                                    BSTArray<unsigned short, BSTArrayHeapAllocator> &arReturnArray) const {
    MeshGrid.GetTriangleDataForAABB(arLocStart, arLocEnd, arReturnArray);
}

void BSNavmesh::GetTrianglesForAABB(const NiPoint3 &arLocStart, const NiPoint3 &arLocEnd,
                                    BSScrapArray<unsigned short> &arReturnArray) const {
    MeshGrid.GetTriangleDataForAABB(arLocStart, arLocEnd, arReturnArray);
}

namespace {

BSContainer::ForEachResult OrphanVertexArray::operator()(unsigned short ausIndex) {
    Array.Add(ausIndex);
    return BSContainer::Continue;
}

}  // namespace

void BSNavmesh::DisablePortal(unsigned short aTriangleIndex, int aEdgeIndex) {
    SetPortalSwap(aTriangleIndex, aEdgeIndex, 0xFFFF, 0);
}
