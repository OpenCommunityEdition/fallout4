#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsperformancetimer.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstaskjobber.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#endif

class BSNavmeshInfo;
class BSNavmeshObstacleData;
class BSNavmeshReferenceObstacleArray;
class BSTArrayHeapAllocator;
class IDebugText;
class NavMesh;
class NavMeshObstacleManager;
class NiAVObject;
class ObstacleTaskData;
class TESObjectREFR;
class bhkNPCollisionObject;
class bhkWorld;
class hknpWorld;
struct hknpBodyId;
struct hknpEvent;
struct hknpEventHandlerInput;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class NavMeshObstacleManager : public BSTSingletonSDM<NavMeshObstacleManager, BSTSingletonSDMOpStaticBuffer> {
public:
    enum OBSTACLE_MANAGER_BACKGROUND_STATE {
        OBSTACLE_MANAGER_BACKGROUND_STATE_PROCESSING_OBSTACLES,
        OBSTACLE_MANAGER_BACKGROUND_STATE_WAITING_FOR_PATH_MANAGER_PAUSE,
        OBSTACLE_MANAGER_BACKGROUND_STATE_PAUSE_REQUESTED,
        OBSTACLE_MANAGER_BACKGROUND_STATE_PAUSED,
    };
private:
    NavMeshObstacleManager(const NavMeshObstacleManager &);
public:
    NavMeshObstacleManager();
    ~NavMeshObstacleManager();
    void ClearAllObstacles();
    void AddObstacleForReference(TESObjectREFR * apRef);
    void RemoveObstacleForReference(TESObjectREFR * apRef);
    void OnDoorOpen(TESObjectREFR * apDoorRef);
    void OnDoorClose(TESObjectREFR * apDoorRef);
    void OnDoorRemove(TESObjectREFR * apDoorRef);
    void QueueUpdateAllObstacle();
    void RemoveTasksForNavmesh(const BSNavmeshInfo * const apNavmeshInfo);
    void Update();
    void ForceUpdateAllObstacles();
    void RequestPause();
    void Resume();
    bool QIsPaused() const { return eState == OBSTACLE_MANAGER_BACKGROUND_STATE_PAUSED; }
    void PrintDebugText(IDebugText * apText);
    void AddProcessedTask(ObstacleTaskData * apTaskData);
    BSPerformanceTimer *GetPerformanceTimer() { return &TaskletsPerformaceTimer; }
    bool IsDoorInLists(TESObjectREFR * apDoor) const;
    static bool AddObstaclesForReference(TESObjectREFR * apRef, NiPointer<BSNavmeshReferenceObstacleArray> & arspOUTObstacleArray);
    static bool AddObstaclesFor3D(NiAVObject * ap3D, NiPointer<BSNavmeshReferenceObstacleArray> & arspOUTObstacleArray);
    static void GatherObstaclesForReferenceID(const unsigned int aRefID, const bool abGatherAll, BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> & arOUTspObstaclesA);
    void SubscribeToBodyRemoval(bhkWorld & arWorld);
private:
    void AddObstacleToUpdateList(const bhkNPCollisionObject * apColObj);
    void RemoveObstacleFromUpdateList(const bhkNPCollisionObject * apColObj);
    void OnLostCollisionObject(const bhkNPCollisionObject * apColObj);
    NavMeshObstacleManager & operator=(const NavMeshObstacleManager &);
    bool ProcessMessages();
    void ProcessLostCollisionObjects();
    void ProcessNewReferences();
    void ProcessRemovedReferences();
    void ProcessActivatedObstacles();
    void ProcessDeactivatedObstacles();
    void ProcessAllObstacles();
    void ProcessAllClosedDoors();
    void CheckObstaclesMotion();
    void CheckObstacles3D();
    void ProcessMovingReferences();
    void QueueTasks();
    bool SwapNavmeshes();
    bool DeleteCurrentTasks();
    void ProcessOpenDoors();
    void ProcessClosedDoors();
    void ProcessRemovedDoors();
    void UpdateObstacle(NiPointer<BSNavmeshObstacleData> & spObstacle);
    void UpdateObstaclesForReference(unsigned int aiRefID, TESObjectREFR * apRef);
    ObstacleTaskData * GetTaskForNavMesh(BSNavmeshInfo * apNavMesh);
    bool PushTask(ObstacleTaskData * apTaskData);
    void ReallyAddObstaclesForReference(TESObjectREFR * apRef);
    void ReallyRemoveObstaclesForReference(unsigned int aiFormID);
    void ReplaceNavMesh(ObstacleTaskData *);
    void AddActivationListener(const bhkNPCollisionObject * apColObj);
    static BSContainer::ForEachResult RemoveColObjHelper(const bhkNPCollisionObject * apKey);
    void RemoveActivationListener(const bhkNPCollisionObject * apColObj);
    void onBodyDeactivatedEvent(const hknpEventHandlerInput & input, const hknpEvent & eventIn);
    void onBodyRemovedSignal(hknpWorld * world, hknpBodyId bodyId);
    unsigned int GetProcessedTaskCount();
    unsigned int GetBackgroundTaskCount();
    static bool UpdateObstacleData(BSNavmeshObstacleData * apObstacle);
    static void UpdateObstacleActiveStatus(NiPointer<BSNavmeshObstacleData> & aspObstacle);
    static bool FindFirstObstacleFor3D(NiAVObject * ap3D, BSNavmeshObstacleData & arRetObstacle);
    static bool UpdateObstacleDataForReference(TESObjectREFR *, NiPointer<BSNavmeshReferenceObstacleArray> &);
    void CheckMap();
    void CheckTasks();
    void CheckNavMeshesVersusObstacle(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> & apNavMesh);
    bool bUpdateAllObstacles;  // 0x1
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> FormIDMap;  // 0x8
    BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> QueuedRefsToAddA;  // 0x38
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRefsToRemoveA;  // 0x50
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> ObstaclesUpdateA;  // 0x68
    BSTArray<const bhkNPCollisionObject *, BSTArrayHeapAllocator> ObstaclesToAddToUpdateA;  // 0x80
    BSTArray<const bhkNPCollisionObject *, BSTArrayHeapAllocator> ObstaclesToRemoveFromUpdateA;  // 0x98
    BSTHashMap<const bhkNPCollisionObject *, NiPointer<BSNavmeshObstacleData>, BSTDefaultScatterTable> ColObjToObstacleMap;  // 0xb0
    BSTSet<const bhkNPCollisionObject *, BSTScatterTableDefaultHashPolicy> RemoveSignalSet;  // 0xe0
    BSTSet<const bhkNPCollisionObject *, BSTScatterTableDefaultHashPolicy> LostCollisionObjectSet;  // 0x110
    BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> QueuedClosedDoorA;  // 0x140
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedOpenDoorA;  // 0x158
    BSTArray<unsigned int, BSTArrayHeapAllocator> QueuedRemovedDoorA;  // 0x170
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> OpenDoorMap;  // 0x188
    BSTHashMap<unsigned int, NiPointer<BSNavmeshReferenceObstacleArray>, BSTDefaultScatterTable> ClosedDoorMap;  // 0x1b8
    BSTaskJobber ObstacleTaskletJobber;  // 0x1e8
    BSTHashMap<unsigned int, ObstacleTaskData *, BSTDefaultScatterTable> CurrentNavMeshTaskMap;  // 0x240
    BSTArray<ObstacleTaskData *, BSTArrayHeapAllocator> BackgroundTasks;  // 0x270
    BSTArray<ObstacleTaskData *, BSTArrayHeapAllocator> ProcessedTasks;  // 0x288
    BSSpinLock ProcessedTaskLock;  // 0x2a0
    NavMeshObstacleManager::OBSTACLE_MANAGER_BACKGROUND_STATE eState;  // 0x2a8
    bool bRequestedPathManagerPause;  // 0x2ac
    float fTimeToNextSwap;  // 0x2b0
#ifdef BETAVERSION
    bool bDrawObstacles;  // 0x2ec
    NiPointer<NiNode> spObstacleRootNode;  // 0x2f0
#endif
    BSPerformanceTimer MainThreadPerformaceTimer;  // 0x2b4
    BSPerformanceTimer TaskletsPerformaceTimer;  // 0x2b5
#ifdef BETAVERSION
public:
    void DrawObstacles(bool abDraw);
private:
    void AddBoundingBox3DNode(const NiPointer<BSNavmeshObstacleData> &aBox);
    void RemoveBoundingBox3DNode(const NiPointer<BSNavmeshObstacleData> &aBox);
#endif
};

struct NavMeshObstacleManagerAutoLock {
    NavMeshObstacleManagerAutoLock();
    ~NavMeshObstacleManagerAutoLock();
};
