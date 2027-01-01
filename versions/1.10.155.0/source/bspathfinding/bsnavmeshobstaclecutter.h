#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSNavmesh;
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;
class BSTArrayHeapAllocator;

class BSNavmeshObstacleCutter {
public:
    struct Segment {
        NiPoint3 GetLocation(float) const;
        void GetClosestPoint(const NiPoint3 & arPoint, NiPoint3 & arClosestPoint) const;
        float GetPosition(const NiPoint3 & arPos, float afHeight) const;
        float SqrLength() const { return (Pos1 - Pos0).SqrLength(); }
        NiPoint3 Pos0;  // 0x0
        NiPoint3 Pos1;  // 0xc
    };
    struct Plane {
        float GetSignedDistanceTo(const NiPoint3 & arPos) const;
        bool GetIntersection(const BSNavmeshObstacleCutter::Segment & arSegment, NiPoint3 & arOutIntersection) const;
        NiPoint3 Normal;  // 0x0
        float fDistance;  // 0xc
    };
    BSNavmeshObstacleCutter();
    ~BSNavmeshObstacleCutter();
    bool CutNavmesh(BSNavmesh & arNavmesh, const NiPointer<BSNavmeshObstacleData> & arBox, const bool abRemoveOverlapped, const bool abAddUndoData);
    bool UndoNavmeshCut(BSNavmesh & arNavmesh, BSNavmeshObstacleUndoData & arUndoData, const bool abUpdateState);
    bool ResetNavmesh(BSNavmesh & arNavmesh, BSNavmeshObstacleUndoData & arUndoData, const bool abUpdateState);
private:
    bool ClipTriangle(BSNavmesh & arNavmesh, const unsigned short ausTriIndex, const BSNavmeshObstacleCutter::Plane & arPlane);
    void SplitEdge(BSNavmesh & arNavmesh, const unsigned short ausPrimaryTriIndex, const int aiPrimarySplitEdgeIndex, const unsigned short ausCutVertIndex);
    void BreakTriangleAlongEdge(BSNavmesh & arNavmesh, const unsigned short ausTriIndex, const int aiSplitEdgeIndex, const unsigned short ausCutVertIndex, unsigned short & arusOutTri0, unsigned short & arusOutTri1);
    void BreakTriangleWithInteriorVert(BSNavmesh & arNavmesh, const unsigned short aTriIndex, const unsigned short aInteriorVertIndex);
    void DisableTriangle(BSNavmesh & arNavmesh, const unsigned short ausTriIndex);
    void ReenableTriangle(BSNavmesh & arNavmesh, const unsigned short ausTriIndex);
    void AddCoverToEdge(BSNavmesh & arNavmesh, const unsigned short aTriIndex, const int aEdgeIndex, const unsigned short aCoverIndex);
    void SetEdge(BSNavmesh & arNavmesh, const unsigned short ausTriIndex, const int aiEdgeIndex, const unsigned short ausOtherTriIndex);
    void EnumerateBoundingTriangles(BSNavmesh & arNavmesh, const BSTArray<unsigned short, BSTArrayHeapAllocator> & arTrianglesA, BSTArray<unsigned short, BSTArrayHeapAllocator> & arOutBoundingTrianglesA);
    void AddNewTrianglesToNavMeshGrid(BSNavmesh & arNavmesh);
    void RemoveTrianglesFromNavMeshGrid(BSNavmesh & arNavmesh);
    void CreateCoverEdges(BSNavmesh & arNavmesh);
    NiPointer<BSNavmeshObstacleData> spObstacle;  // 0x0
    BSNavmeshObstacleUndoData * pUndoData;  // 0x8
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;  // 0x10
};
