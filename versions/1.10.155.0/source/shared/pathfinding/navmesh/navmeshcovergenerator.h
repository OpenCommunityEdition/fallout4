#pragma once
#include "bscore/bstsingleton.h"
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bspathfinding/bspathinglocation.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/pathfinding/navmesh/navmesh.h"

class BSGeometryConstructor;
class BSNavmeshObstacleData;
class BSTArrayHeapAllocator;
class IDebugText;
class TESObjectCELL;
class bhkWorld;
#endif

class NavMeshCoverGenerator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

#ifdef BETAVERSION
class NavMeshCoverGenerator : public BSTSingletonSDM<NavMeshCoverGenerator, BSTSingletonSDMOpStaticBuffer> {
public:
    enum STAGE {
        STAGE_NONE,
        STAGE_GENERATE_EDGE_DATA,
        STAGE_GENERATE_HEIGHT_DATA,
        STAGE_GENERATE_COVER_EDGES,
        STAGE_GENERATE_COVER_EDGE_DATA,
        STAGE_GENERATE_COVER_ARRAY,
        STAGE_FINISHED,
        STAGE_COUNT,
    };
    class Edge;
    class EdgeGroup;
    class HeightData;
    class CoverEdge;
    class RayCaster;
    NavMeshCoverGenerator();
    ~NavMeshCoverGenerator();
    void Clear();
protected:
    bool Generate(STAGE apCell);
public:
    bool Generate(const char *apCell);
    static bool Generate(const BSNavmeshObstacleData &apCell);
    static void Generate(NavMesh *apCell);
    static void Generate(TESObjectCELL *apCell);
    bool Debug(const char *apInput);
    const TESObjectCELL *QCell() const;
    const NiPoint3 &QCentralPoint() const;
    void Update();
    void DisplayDebugText(IDebugText *apDebugText) const;
protected:
    void CreateNavmeshDebugGeometry(BSGeometryConstructor &arConstructor) const;
public:
    static void CreateNavmeshDebugGeometry(BSGeometryConstructor &arConstructor, const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspNavmesh);
protected:
    void SetCell(TESObjectCELL *apCell);
    void SetNavmesh(NavMesh *apNavmesh);
    void SetObstacleData(const BSNavmeshObstacleData *apObstacleData);
    bool QGeneratingObstacleCover() const { return pObstacleData != 0; }
    bhkWorld *GetWorld() const;
    void UpdateCell();
    bool UpdateCentralLocation();
    void GenerateEdgeData();
    void GenerateEdges(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> &arspNavmesh);
    void GenerateEdgeGroups();
    unsigned int MergeContinuousEdges(EdgeGroup &arEdgeGroup);
    void MergeContinuousEdges();
    void MergeEdges(unsigned int auiEdge1, unsigned int auiEdge2);
    bool CheckEdgesContinuous(unsigned int auiEdge1, unsigned int auiEdge2) const;
    void GenerateHeightData(const Edge &arEdge, RayCaster &arRayCaster, HeightData &arHeightData) const;
    void GenerateHeightData();
    void GenerateCoverEdges(unsigned int arEdgeGroup);
    void GenerateCoverEdges(EdgeGroup &arEdgeGroup);
    void GenerateCoverEdges();
    bool CanMergeCover(const HeightData &arHeightData, unsigned int auiSegment1, unsigned int auiSegment2, unsigned int auiMinWidth);
    bool CheckCoverEdgeValid(unsigned int auiCoverEdgeIndex) const;
    bool CheckContinuousCoverEdgeValid(unsigned int auiCoverEdgeIndex) const;
    void GenerateCoverEdgeData(CoverEdge &arEdgeGroup, RayCaster &arRayCaster);
    void GenerateCoverEdgeData(const EdgeGroup &arEdgeGroup, RayCaster &arRayCaster);
    void GenerateCoverEdgeData();
    void GenerateCoverEdgeLOSData(CoverEdge &arCoverEdge, RayCaster &arRayCaster);
    void GenerateCoverEdgeExtentData(CoverEdge &arCoverEdge, RayCaster &arRayCaster);
    void GenerateCoverArray(const EdgeGroup &arEdgeGroup);
    void GenerateCoverArray();
    unsigned int FindEdge(unsigned int aiNavmeshID, unsigned int auiTriangleIndex) const;
    unsigned int FindClosestCoverEdge(const NiPoint3 &arLocation, float afMaxDistance, bool abValidOnly) const;
    unsigned int FindCoverEdgeForEdge(const EdgeGroup &arEdgeGroup, unsigned int auiEdgeIndex, const NiPoint3 *arEdgeVertexArray) const;
    void FindContinuousCoverEdges(const CoverEdge &arCoverEdge, unsigned int &aruiContinuousStartIndex, unsigned int &aruiContinuousEndIndex) const;
    unsigned short GetParentEdge(const Edge &arEdge) const;
    void RemoveDynamicObjects() const;
    void RestoreDynamicObjects() const;
    void RemoveObstacles() const;
    void RestoreObstacles() const;
    void CreateDebugGeometry();
    void CreateDynamicDebugGeometry();
    void ClearDebugGeometry();
    void ClearDynamicDebugGeometry();
    void CreateEdgeDataDebugGeometry(BSGeometryConstructor &arConstructor, const Edge &arEdge) const;
    void CreateHeightDataDebugGeometry(BSGeometryConstructor &arConstructor, const Edge &arEdge, const HeightData &arHeightData) const;
    void CreateCoverEdgeDebugGeometry(BSGeometryConstructor &arConstructor, const CoverEdge &arCoverEdge) const;
    void CreateDynamicNavmeshDebugGeometry(BSGeometryConstructor &arConstructor) const;
    void PrintLine(const char *apMessage, ...) const;
    STAGE eStage;
    BSTArray<Edge, BSTArrayHeapAllocator> EdgeArray;
    BSTHashMap<unsigned __int64, unsigned int, BSTDefaultScatterTable> EdgeMap;
    BSTArray<EdgeGroup, BSTArrayHeapAllocator> EdgeGroupArray;
    BSTArray<HeightData, BSTArrayHeapAllocator> HeightDataArray;
    BSTArray<CoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
    TESObjectCELL *pCell;
    BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;
    const BSNavmeshObstacleData *pObstacleData;
    NiPointer<NiNode> spDebugGeometry;
    NiPointer<NiNode> spDynamicDebugGeometry;
    NiPoint3 CentralPoint;
    BSPathingLocation CentralPathingLocation;
    static bool bDrawLOSDebugGeometry;
};
#else
class NavMeshCoverGenerator : public BSTSingletonSDM<NavMeshCoverGenerator, BSTSingletonSDMOpStaticBuffer> {
public:
    void Update();
    bool Generate(const char * apCell) { return false; }
    bool Debug(const char * apInput) { return false; }
};
#endif
