#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#include "bspathfinding/bsnavmeshgrid.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/imovementparameters.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmesh;
class BSNavmeshCoverEdge;
class BSNavmeshInfo;
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;
class BSPathingCell;
class BSPathingDoor;
class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class NiPoint2;
class NiPoint3;
class NiPoint3A;
struct AngleSinCos;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle;
struct BSNavmeshClosedDoorInfo;
struct BSNavmeshEdge;
struct BSNavmeshEdgeHandle;
struct BSNavmeshEdgeVertices;
struct BSNavmeshTriHandle;
struct BSNavmeshTriangle;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshVertex;
struct BSNavmeshWaypoint;
struct FindTriangleForLocationFilter;
struct Sphere;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSNavMeshInternal { struct FIEResult; struct FSIEResult; }

struct BSNavmeshWaypoint {
    bool operator==(const BSNavmeshWaypoint & arOther) const {
        return usTriangleIndex == arOther.usTriangleIndex && (Position - arOther.Position).SqrLength() < 0.01f;
    }
    bool operator!=(const BSNavmeshWaypoint & arOther) const { return !(*this == arOther); }
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    static const float fRadiusSC;
    static const float fHeightSC;
    NiPoint3 Position;  // 0x0
    unsigned short usTriangleIndex;  // 0xc
    unsigned int uiFlags;  // 0x10
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    struct DisabledLink {
        unsigned short TriIndex;  // 0x0
        unsigned short AdjTriIndex;  // 0x2
        int EdgeIndex;  // 0x4
        int AdjEdgeIndex;  // 0x8
    };
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
protected:
    BSNavmesh();
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & QParentCell() const;
    BSNavmeshInfo * QNavmeshInfo() const;
    void ClearNavmeshInfo() { pNavmeshInfo = 0; }
    void DoClearNavMesh();
    unsigned int GetVertexCount() const { return Vertices.QSize(); }
    unsigned int GetTriangleCount() const { return Triangles.QSize(); }
    unsigned int GetExtraEdgeInfoCount() const { return ExtraEdgeInfo.QSize(); }
    unsigned int GetDoorPortalCount() const { return DoorPortals.QSize(); }
    const BSNavmeshVertex * GetVertex(unsigned short asVertexIndex) const;
    BSNavmeshVertex * GetVertex(unsigned short asVertexIndex);
    static BSNavmeshTriangle * GetTriangle(const BSNavmeshTriHandle & ahTriangle);
    static const BSNavmeshTriangle * GetTriangle(const BSFastNavmeshTriHandle & ahTriangle);
    static BSNavmeshTriangle * GetTriangle(BSFastNavmeshTriHandle & ahTriangle);
    const BSNavmeshTriangle * GetTriangle(unsigned short ahTriangle) const;
    BSNavmeshTriangle * GetTriangle(unsigned short ahTriangle);
    const BSNavmeshTriangle * GetTriangle_Safe(unsigned short asTriangleIndex) const;
    BSNavmeshTriangle * GetTriangle_Safe(unsigned short asTriangleIndex);
    const BSNavmeshEdgeExtraInfo * GetExtraEdgeInfo(unsigned short asExtraInfoIndex) const { return &ExtraEdgeInfo[asExtraInfoIndex]; }
    BSNavmeshEdgeExtraInfo * GetExtraEdgeInfo(unsigned short asExtraInfoIndex) { return &ExtraEdgeInfo[asExtraInfoIndex]; }
    const BSNavmeshEdgeExtraInfo * GetEdgeExtraInfo(unsigned short ausTriangleIndex, int aiEdgeIndex) const;
    BSNavmeshEdgeExtraInfo * GetEdgeExtraInfo(unsigned short ausTriangleIndex, int aiEdgeIndex) {
        if (static_cast<unsigned int>(aiEdgeIndex) < 3 && Triangles[ausTriangleIndex].EdgeHasExtraInfo(aiEdgeIndex)) {
            unsigned int uiIndex = Triangles[ausTriangleIndex].GetEdgeExtraInfo(aiEdgeIndex);
            if (uiIndex < ExtraEdgeInfo.QSize())
                return &ExtraEdgeInfo[uiIndex];
        }
        return 0;
    }
    NiPoint3 GetCenter(const BSNavmeshTriangle & ahTriangle) const;
    NiPoint3 GetCenter(unsigned short ahTriangle) const;
    static NiPoint3 GetCenter(const BSFastNavmeshTriHandle & ahTriangle);
    static unsigned int GetKey(const BSFastNavmeshTriHandle & arhTriangle);
    static float CalcEdgeLengthCostMult(const BSFastNavmeshEdgeHandle &);
    void DeleteVertex(unsigned short aiVert);
    void DeleteExtraEdgeInfo(unsigned short aiExtraInfo);
    void CreatePortal(const unsigned short ausSourceTriangleIndex, const unsigned int auiSourceEdgeIndex, BSNavmesh * apDestNavmesh, const unsigned short ausDestTriangleIndex, const unsigned int auiDestEdgeIndex);
    unsigned short AddVertex(const BSNavmeshVertex & aVertex);
    unsigned short AddTriangle(const BSNavmeshTriangle & aTriangle);
    unsigned short AddExtraEdgeInfo(const BSNavmeshEdgeExtraInfo & aExtraInfo);
    unsigned int AddDoorPortal(const BSNavmeshTriangleDoorPortal & aDoorPortal);
    unsigned short GetOrCreateVertexAt(const NiPoint3 & arPosition, const float afMaxError);
    int BreakTriangleOnEdge(const unsigned short ausTriIndex, const int aiSplitEdgeIndex, const unsigned short ausCutVertIndex);
    void CollapseTriangle(const unsigned short aTriIndex);
    void ClearDisabledTriangleLinks();
    void LinkAdjacentTriangleEdges();
    unsigned short AddCoverEdge(const BSNavmeshCoverEdge & arCoverEdge);
    void AddCoverToEdge(unsigned short ausTriIndex, int aiEdgeIndex, unsigned short ausCoverEdgeIndex);
    void RemoveCoverFromEdge(unsigned short ausTriIndex, int aiEdgeIndex);
    void RemoveCoverFromTriangle(unsigned short ausTriIndex);
    unsigned short GetCoverIndexForEdge(unsigned short ausTriIndex, int aiEdgeIndex) const;
    unsigned short GetCoverIndexForVertex(unsigned short ausVertexIndex) const;
    bool GetEdgeForCoverEdge(unsigned short ausCoverEdgeIndex, unsigned short & arusTriIndex, int & ariEdgeIndex) const;
    unsigned short QCoverEdgeCount() const;
    const BSNavmeshCoverEdge & QCoverEdge(unsigned short ausCoverEdgeIndex) const;
    bool IsCoverEdgeDynamic(unsigned short ausCoverEdgeIndex) const;
    static unsigned short GetEdgeKey(unsigned short ausTriIndex, int aiEdgeIndex) { return ausTriIndex << 2 | aiEdgeIndex; }
    static void GetEdgeKeyData(unsigned short ausEdgeKey, unsigned short & arusTriIndex, int & ariEdgeIndex) {
        arusTriIndex = ausEdgeKey >> 2;
        ariEdgeIndex = ausEdgeKey & 2;
    }
    bool GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3 * arOutEdgeVert1, NiPoint3 * arOutEdgeVert2);
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex);
    bool GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, unsigned short & arOutEdgeVert1, unsigned short & arOutEdgeVert2) const;
    BSNavmeshEdge GetEdge(unsigned short ausTriIndex, int aiEdgeIndex);
    void GetTriangleVertices(unsigned short ausTriIndex, BSNavmeshVertex *& apV0, BSNavmeshVertex *& apV1, BSNavmeshVertex *& apV2);
    void GetTriangleVertices(unsigned short ausTriIndex, const BSNavmeshVertex *& apV0, const BSNavmeshVertex *& apV1, const BSNavmeshVertex *& apV2) const;
    static bool GetMatchingTri(const BSFastNavmeshEdgeHandle & arThisEdge, BSFastNavmeshTriHandle & arRetOtherTri);
    bool GetMatchingTri(const BSNavmeshEdgeHandle & arThisEdge, BSNavmeshTriHandle & arRetOtherTri);
    bool GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmeshInfo *& aspReturnNavMesh, unsigned short & arOtherTriangleIndex);
    bool GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh *& aspReturnNavMesh, unsigned short & arOtherTriangleIndex);
    bool GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aspReturnNavMesh, unsigned short & arOtherTriangleIndex);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle & aThisEdge, BSFastNavmeshEdgeHandle & aRetOtherEdge);
    static bool GetMatchingEdge(const BSNavmeshEdgeHandle & aThisEdge, BSNavmeshEdgeHandle & aRetOtherEdge);
    bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh *& aspReturnNavMesh, unsigned short & arOtherTriangleIndex, int & arOtherEdgeIndex);
    bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> & aspReturnNavMesh, unsigned short & arOtherTriangleIndex, int & arOtherEdgeIndex);
    static bool GetConnectingEdge(const BSFastNavmeshTriHandle & arTriangle1, const BSFastNavmeshTriHandle & arTriangle2, int & ariConnectingEdge);
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle & arEdge);
    const BSNavmeshTriangleDoorPortal * GetDoorPortalForTriangle(unsigned short aiTriangleIndex) const;
    BSNavmeshTriangleDoorPortal * GetDoorPortalForTriangle(unsigned short aiTriangleIndex);
    const BSNavmeshTriangleDoorPortal * GetDoorPortalFromArray(unsigned short aiDoorPortalIndex) const;
    BSNavmeshTriangleDoorPortal * GetDoorPortalFromArray(unsigned short aiDoorPortalIndex);
    int GetDoorPortalArrayIndex(unsigned short aiTriangleIndex) const;
    void Write(BSPathingStreamWrite & aStream);
    void Read(BSPathingStreamRead & aStream);
    void FixupNumericIDs(BSPathingNumericIDVisitor & aVisitor);
    bool FindPortalTriangles(const BSNavmeshInfo * apNavMeshInfo, BSScrapArray<int> & arOUTPortalTriangleIndicesA);
    bool HasPortalTriangles(const BSNavmeshInfo & arTargetNavmeshInfo);
    void GetVerticesForTriangles(const BSScrapArray<unsigned short> & arTrianglesList, BSScrapArray<unsigned short> & arReturnVertexArray);
    void GetExtraEdgeInfoForTriangles(const BSScrapArray<unsigned short> & arTrianglesList, BSScrapArray<unsigned short> & arReturnInfoArray);
    void GetExtraTriangleInfoForTriangles(const BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTArray<unsigned short, BSTArrayHeapAllocator> *);
    void FlipTriangle(unsigned short aiTriIndex);
    void CloneTriangleSettings(const unsigned short aSourceTriIndex, const unsigned short aDestTriIndex);
    bool ComputeLogicalBounds(NiPoint3 & arRetMin, NiPoint3 & arRetMax);
    bool ComputeGeometricBounds(NiPoint3 & arRetMin, NiPoint3 & arRetMax);
    void CreateGrid();
    bool AddTriangleToGrid(unsigned short ausTriangleIndex);
    bool AddTrianglesToGrid(unsigned short ausFirstTriangleIndex, unsigned short ausLastTriangleIndex);
    bool RemoveTriangleFromGrid(unsigned short ausTriangleIndex);
    bool RemoveTrianglesFromGrid(unsigned short ausFirstTriangleIndex, unsigned short ausLastTriangleIndex);
    bool GetBounds(NiPoint3 & aRetMin, NiPoint3 & aRetMax) const;
    NiPoint3 GetNormal(unsigned short apTriangle) const;
    char GetNeighborCount(unsigned short apTriangle) const;
    NiPoint3 GetCircumCenter(unsigned short apTriangle) const;
    void GetCircumCenter2D(unsigned short apTriangle, NiPoint3 & aOut) const;
    NiPoint3 GetClosestVertex(unsigned short apTriangle, unsigned short apGoal) const;
    unsigned short FindTriangleForLocation(const NiPoint3 & arLocation, FindTriangleForLocationFilter & arFilter, float & arfOutZDiff) const;
    unsigned short FindTriangleForLocation(const NiPoint3 & arLocation, FindTriangleForLocationFilter & arFilter) const;
    unsigned short FindTriangleForLocation(const NiPoint3 & arLocation) const;
    void GetTrianglesForAABB(const NiPoint3 & arLocStart, const NiPoint3 & arLocEnd, BSScrapArray<unsigned short> & arReturnArray) const;
    void GetTrianglesForAABB(const NiPoint3 & arLocStart, const NiPoint3 & arLocEnd, BSTArray<unsigned short, BSTArrayHeapAllocator> & arReturnArray) const;
    void GetTrianglesForAABB(const NiPoint3 & arLocStart, const NiPoint3 & arLocEnd, BSTArray<unsigned short, BSTArrayHeapAllocator> * arReturnArray) const;
    bool FindClosestTriangleForLocation(const NiPoint3 & arLocation, FindTriangleForLocationFilter & arFilter, unsigned short & arRetTriIndex, bool & arbRetOnTriangle, float * apfClosestZ) const;
    bool FindClosestTriangleForLocation(const NiPoint3 & arLocation, unsigned short & arRetTriIndex, bool & arbRetOnTriangle, float * apfClosestZ) const;
    bool FindClosestOpenEdgeForLocation(const NiPoint3 & aLocation, float afRadius, unsigned short * apRetTriIndex, int * apRetEdgeIndex, bool abFlipForStartNode);
    unsigned short FindPointForLocation(NiPoint3 aTarget);
    bool IsSegmentInsideNavMesh(const NiPoint3 &, const NiPoint3 &);
    bool IsPointInsideNavmesh(const NiPoint3 & arPoint, FindTriangleForLocationFilter & arFilter);
    bool IsPointInsideNavmesh(const NiPoint3 & arPoint);
    bool IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3 & arLocation, FindTriangleForLocationFilter & arFilter, float & arfRetZDiff) const;
    bool IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3 & arLocation, float & arfRetZDiff) const;
    bool ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3 & arLocation, float & arfRetZCoord) const;
    bool ComputeNavMeshZForLocation(const NiPoint3 & arLocation, FindTriangleForLocationFilter & arFilter, float & arfRetZCoord) const;
    bool ComputeNavMeshZForLocation(const NiPoint3 & arLocation, float afMaxZdistAbove, float afMaxZdistBelow, float & arfRetZCoord) const;
    bool FindRandomPointAroundRadius(const NiPoint3 & aStartLocation, float aRadius, NiPoint3 * apRet1);
    bool FindRandomPointWithinRadius(const NiPoint3 & aStartLocation, float aRadius, NiPoint3 * apRet1);
    NiPoint3 MoveAwayFromEdge(const NiPoint3 & aLocation, float afDistance);
    void BuildEdgeList(BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator> * apReturnArray);
    BSNavmeshEdgeExtraInfo * SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex);
    void ClearPortal(unsigned short aTriangle, int aEdgeIndex);
    bool CheckOpenEdgeFromTriToLocation(unsigned short, const NiPoint3 &, const NiPoint3 &);
    int FindInterectingEdge(unsigned short ausTri, int aIgnoreEdge, const NiPoint2 & aStartPoint, const NiPoint2 & aEndPoint, NiPoint2 * apReturnIntersection);
    int FindExitEdge(const unsigned short aTriIndex, const NiPoint3 & arRayStart, const NiPoint3 & arRayEnd, NiPoint3 & arOUTIntersectionPoint);
    void FindInterectingEdge2(BSNavMeshInternal::FIEResult & arResult, unsigned short ausTri, int aIgnoreEdge, const NiPoint3 & aStartPoint, NiPoint3 & aEndPoint);
    int FindIntersectingEdgeFast(unsigned short ausTri, int aIgnoreEdge, const NiPoint3 & aStartPoint, const NiPoint3 & aEndPoint);
    void FindNextSphereIntersectingEdge(BSNavMeshInternal::FSIEResult & arResult, unsigned short ausTri, int aiIgnoreEdge, const AngleSinCos & aIgnoreAngle, ANGLE_DIRECTION aDirection, Sphere & aCircle);
    void FindSphereIntersectingEdge(BSNavMeshInternal::FSIEResult & arResult, unsigned short ausTri, const AngleSinCos & arIgnoreAngle, ANGLE_DIRECTION aDirection, Sphere & aCircle);
    bool DoesSegmentCrossEdge(unsigned short aiTriangle, int aiEdge, const NiPoint2 & aSegmentStart, const NiPoint2 & aSegmentEnd);
    bool AddObstacle(const NiPointer<BSNavmeshObstacleData> & apObstacle);
    bool RemoveObstacle(unsigned int apObstacle, const bool abUpdateState);
    bool RemoveObstacle(const NiPointer<BSNavmeshObstacleData> & apObstacle, const bool abUpdateState);
    void ClearAllObstacles(const bool abUpdateState);
    void ClearAllClosedDoors();
    bool IsTriangleOverlapped(const unsigned short ausTriangleIndex, const NiPointer<BSNavmeshObstacleData> & arpObstacle, const NiPoint3 & afFudge);
    void GetOverlappedTriangleList(const NiPointer<BSNavmeshObstacleData> & apObstacle, const NiPoint3 & afFudge, BSTArray<unsigned short, BSTArrayHeapAllocator> & arRetTriangles);
    void GetOverlappedTriangleList(const NiPointer<BSNavmeshObstacleData> & apObstacle, const NiPoint3 & afFudge, BSScrapArray<unsigned short> & arRetTriangles);
protected:
    template <class Allocator> void GetOverlappedTriangleList_Priv(const NiPointer<BSNavmeshObstacleData> & apObstacle, const NiPoint3 & afFudge, BSTArray<unsigned short, Allocator> & arRetTriangles);
public:
    unsigned int AddObstacleUndoData(BSNavmeshObstacleUndoData * apUndoData);
    void RemoveObstacleUndoData(unsigned int aiUndoDataIndex);
    unsigned int GetUndoDataCount() const { return Obstacles.QSize(); }
    NiPointer<BSNavmeshObstacleUndoData> & GetUndoDataByIndex(unsigned int);
    unsigned int GetUndoDataIndexForObstacle(const NiPointer<BSNavmeshObstacleData> & aBox);
    unsigned int GetUndoDataForObstacle(const NiPointer<BSNavmeshObstacleData> & aBox, BSNavmeshObstacleUndoData *& apRetUndoData);
    unsigned int GetUndoDataMaxObstacleCount(BSNavmeshObstacleUndoData * apUndoData);
    bool GetObstacleForTriangle(unsigned short ausTriangle, NiPointer<BSNavmeshObstacleData> & spRetObstacle) const;
    bool AddClosedDoor(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & aspDoor, const NiPointer<BSNavmeshObstacleData> & aspData);
    bool RemoveClosedDoor(unsigned int aiDoorID);
    bool GetClosedDoorInfoForTriangle(unsigned short aiTriangle, BSScrapArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > & arOutClosedDoors);
    bool GetClosedDoorClosestToPoint(const NiPoint3A & aTestPoint, const float aMaxDistance, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> & arOutClosedDoor, NiPoint3 & arOutDoorLocation);
    unsigned int GetGridCellCount() const;
    const BSTArray<unsigned short, BSTArrayHeapAllocator> * GetTrianglesForGridCell(unsigned int aiRow, unsigned int aiCol) const;
    const BSTArray<unsigned short, BSTArrayHeapAllocator> * GetTrianglesForGridCell(unsigned int aiGridCellIndex) const;
    unsigned int GetGridIndex(const NiPoint3 & arLoc) const;
    unsigned int GetGridIndicesForTriangle(unsigned short ausTriangleIndex, BSScrapArray<unsigned int> & arGridCells) const;
    const BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> & GetVertexArray() const { return Vertices; }
    const BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> & GetTriangleArray() const { return Triangles; }
    const BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> & GetEdgeExtraInfoArray() const { return ExtraEdgeInfo; }
    void SetEdgeExtraInfoArray(BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> &);
    const BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> & GetDoorPortalArray() const;
    void DeleteOrphanVertices();
    void EnumerateWaypoints();
    void RemoveWaypointsFromChokepoints();
    void CoaleseWaypoints();
    void RemoveDisabledWaypoints();
    void ClipByPlane(const NiPoint3 & arPlaneNormal, const float afPlaneDistance, const float afVertWeldDistance);
    BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> & QWaypoints() { return WaypointsA; }
    const BSTHashMap<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> & QPrecuts() const {
        return Precuts;
    }
    void AddPrecut(const unsigned int aPrecutID, const unsigned short aTriangleIndex);
    void RemovePrecutsForTriangle(const unsigned short aTriangleIndex);
    void RemovePrecutsForID(const unsigned int aPrecutID);
    void RemovePrecutsForTriangleRange(const unsigned short aStartingTriIndex, const unsigned short aEndingTriIndex);
    void ClearPrecuts();
    void ClearActivePrecuts();
    void UpdatePrecutState(const unsigned int aPrecutID, const bool aEnablePrecut);
    bool HasPrecutFor(const unsigned int) const;
    bool IsPrecutActive(const unsigned int) const;
    void GetPrecutIDsForTriangle(const unsigned short aTriangleIndex, BSScrapArray<unsigned int> & arOUTPrecutIDsA) const;
    void ApplyActivePrecuts(const BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> & arActivePrecutIDsA);
    void ResolvePortal(const unsigned short aOriginalTriIndex, const int aOriginalEdgeIndex, unsigned short & arOUTRemappedTriIndex, int & arOUTRemappedEdgeIndex) const;
    void SetPortalSwap(const unsigned short aOriginalTriIndex, const int aOriginalEdgeIndex, const unsigned short aNewTriIndex, const int aNewEdgeIndex);
    void ClearPortalSwap(const unsigned short aTriIndex, const int aEdgeIndex);
    void DisablePortal(const unsigned short aTriangleIndex, const int aEdgeIndex);
    void ReenablePortal(const unsigned short aTriangleIndex, const int aEdgeIndex);
    void ClearPortalSwapsForTriangleRange(const unsigned short aStartingTriIndex, const unsigned short aEndingTriIndex);
    bool IsWaterTriangle(unsigned short ausTriangleIndex) const;
    bool Validate();
protected:
    bool TryGetDisabledLinkForEdge(const unsigned short aTriIndex, const int aEdgeIndex, unsigned short & arOUTAdjTriIndex, int & arOUTAdjEdgeIndex) const;
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;  // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;  // 0x28
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;  // 0x40
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;  // 0x58
    BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;  // 0x70
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;  // 0x88
    BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable> CoverMap;  // 0xa0
    BSNavmeshGrid MeshGrid;  // 0xd0
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> Obstacles;  // 0x100
    BSTHashMap<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> * pTriangleToObstacleMap;  // 0x118
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;  // 0x120
    BSTHashMap<unsigned int, BSTArray<unsigned short, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> Precuts;  // 0x138
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> ActivePrecutsA;  // 0x168
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> PortalSwapsA;  // 0x198
    BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;  // 0x1c8
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;  // 0x1e0
    BSNavmeshInfo * pNavmeshInfo;  // 0x1e8
    BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;  // 0x1f0
};

#include "bspathfinding/bsnavmesh.inl"
