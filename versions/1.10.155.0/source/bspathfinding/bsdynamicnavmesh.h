#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bsnavmeshmath.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSNavmesh;
class BSNavmeshObstacleData;
class BSPathingCell;
class BSTArrayHeapAllocator;
class DynamicNavmesh;
class NavMesh;
class NavMeshInfo;
class NiTransform;
class TESObjectREFR;
struct BSFastNavmeshEdgeHandle;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class DynamicNavmesh : public BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer> {
public:
    struct OperationRecord {
        DynamicNavmesh::OperationRecord & operator=(const DynamicNavmesh::OperationRecord & arOther);
        unsigned int uiParentID;  // 0x0
        unsigned char Layer;  // 0x4
        BSNavmeshMath::OrientedBoundingBox Bounds;  // 0x10
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;  // 0x70
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;  // 0x78
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;  // 0x90
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spUndercutObstaclesA;  // 0xa8
    };
    struct PrecutActivationRecord {
        unsigned int PrecutID;  // 0x0
        BSNavmeshMath::OrientedBoundingBox Bounds;  // 0x10
        bool SetActive;  // 0x70
    };
    struct NavmeshPartition {
        NiPoint3 Normal;  // 0x0
        NiPoint3 MinPos;  // 0xc
        NiPoint3 MaxPos;  // 0x18
    };
    class BuildTask : public BSIntrusiveRefCounted {
    public:
        BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator> BuildOperationsA;  // 0x8
        BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator> BuildPrecutTogglesA;  // 0x20
        BSTArray<unsigned int, BSTArrayHeapAllocator> BuildNewNavmeshesToPrecutA;  // 0x38
    };
    class BuildThread : public BSThread {
    public:
        struct NavmeshReplacementRecord {
            NavMeshInfo * pInfo;  // 0x0
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNewNavmesh;  // 0x8
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spOriginalNavmesh;  // 0x10
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;  // 0x18
        };
        struct InjectedNavmeshRecord {
            unsigned int uiNavmeshID;  // 0x0
            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;  // 0x8
            NavMeshInfo * pInfo;  // 0x10
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;  // 0x18
        };
        BuildThread();
        void Build();
        void Finish();
        bool SetTask(BSTSmartPointer<DynamicNavmesh::BuildTask, BSTSmartPointerIntrusiveRefCount> & arspBuildTask);
        void ClearTask();
        bool HasTask() const;
        bool GetTaskCompleted() const;
        void WaitForTaskToComplete() const;
        void Shutdown();
    private:
        virtual unsigned int ThreadProc();
        DynamicNavmesh::BuildThread::NavmeshReplacementRecord * GetNavmeshReplacementRecord(const unsigned int arspNavmesh);
        DynamicNavmesh::BuildThread::NavmeshReplacementRecord * GetNavmeshReplacementRecord(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmesh);
        DynamicNavmesh::BuildThread::NavmeshReplacementRecord & GetOrCreateNavmeshReplacementRecord(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmesh);
        void ResetAllNavmeshReplacements();
        void CreateRecordsForOverlappedNavmeshes();
        void InjectNewNavmeshes();
        void CutInjectedNavmeshes();
        void ConnectExternalPortals();
        void TessellateConnectableEdges(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmeshA, BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmeshB, bool & arOUTTouchedA, bool & arOUTTouchedB);
        void BreakEdgeAndUpdateOpenEdgeList(BSNavmesh * apNavmesh, const int aOpenEdgeArrayIndex, const NiPoint3 & aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle> & arOpenEdgesA);
        void BreakEdgeAndUpdateOpenEdgeList(BSNavmesh * apNavmesh, const int aOpenEdgeArrayIndex, const unsigned short aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle> & arOpenEdgesA);
        void AppendNavmeshToNavmesh(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspSourceNavmesh, const unsigned char aLayer, const NiTransform & arTransform, BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspDestNavmesh);
        BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;  // 0x50
        BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator> InjectedNavmeshesA;  // 0x68
        BSTArray<NavMeshInfo *, BSTArrayHeapAllocator> PreviousInjectedNavmeshesA;  // 0x80
        BSEventFlag HasWork;  // 0x98
        BSEventFlag WorkComplete;  // 0xa0
        BSTSmartPointer<DynamicNavmesh::BuildTask, BSTSmartPointerIntrusiveRefCount> spBuildTask;  // 0xa8
        bool Exiting;  // 0xb0
    };
    typedef BSTSmartPointer<DynamicNavmesh::BuildTask, BSTSmartPointerIntrusiveRefCount> BuildTaskSmartPtr;
    DynamicNavmesh();
    ~DynamicNavmesh();
    void Shutdown();
    void AddNavmeshForObject(const TESObjectREFR * const apRef, BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmesh, const BSNavmeshMath::OrientedBoundingBox & arBounds, const unsigned char aLayer);
    void UpdateNavmeshTransformsForObject(const TESObjectREFR * const apRef, const NiTransform & arTransform, const unsigned char aLayer);
    void RemoveNavmeshesForObject(const TESObjectREFR * const apRef);
    void RemoveNavmeshesForCreatedObjects();
    void Update();
    void ForceUpdate();
    void SetPrecutActivation(const unsigned int aPrecutID, BSNavmeshMath::OrientedBoundingBox & arOBB, const bool aIsActive);
    void ApplyActivePrecutsToNavmesh(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmesh);
    void ForceRebuild();
    const BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> & QActivePrecuts() const { return ActivePrecutIDsA; }
private:
    void SubmitBuildTask();
    void PartitionNavmeshByNormal(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmesh, const float aMinPartitionCos, BSScrapArray<DynamicNavmesh::NavmeshPartition> & arOUTPartitions);
    bool UpdateNavmeshZBoundsForXYRange(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmesh, NiPoint3 & arINOUTMinBounds, NiPoint3 & arINOUTMaxBounds);
    void CreateObstaclesForNavmeshUndercut(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & arspNavmesh, const NiTransform & arTransform, BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> & arOUTUndercutObstaclesA);
    BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator> PrecutTogglesA;  // 0x8
    BSTArray<unsigned int, BSTArrayHeapAllocator> NewNavmeshesToPrecutA;  // 0x20
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> ActivePrecutIDsA;  // 0x38
    BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator> OperationsA;  // 0x68
    BSSpinLock kUpdatePrecutLock;  // 0x80
    BSSpinLock kUpdateOperationsLock;  // 0x88
    DynamicNavmesh::BuildThread * pBuildThread;  // 0x90
    float LastModificationTime;  // 0x98
    bool bNeedsBuild;  // 0x9c
    bool bWaitingForPathManager;  // 0x9d
};
