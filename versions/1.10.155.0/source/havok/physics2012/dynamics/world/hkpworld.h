#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/physics/hkstepinfo.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"
#include "havok/physics2012/dynamics/world/hkpworldcinfo.h"
#include "havok/physics2012/dynamics/world/memory/hkpworldmemoryavailablewatchdog.h"

class hkAabb;
class hkClass;
class hkCriticalSection;
class hkFinishLoadedObjectFlag;
class hkJobQueue;
class hkSemaphore;
class hkThreadPool;
class hkdWorld;
class hknpWorld;
class hkpAction;
class hkpActionListener;
class hkpBodyOperation;
class hkpBroadPhase;
class hkpBroadPhaseBorder;
class hkpBroadPhaseBorderListener;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpCollidable;
class hkpCollisionDispatcher;
class hkpCollisionFilter;
class hkpConstraintData;
class hkpConstraintInstance;
class hkpConstraintListener;
class hkpContactImpulseLimitBreachedListener;
class hkpContactListener;
class hkpConvexListFilter;
class hkpEntity;
class hkpEntityEntityBroadPhaseListener;
class hkpEntityListener;
class hkpIslandActivationListener;
class hkpIslandPostCollideListener;
class hkpIslandPostIntegrateListener;
class hkpPhantom;
class hkpPhantomBroadPhaseListener;
class hkpPhantomListener;
class hkpPhysicsSystem;
class hkpRayHitCollector;
class hkpRigidBody;
class hkpSimulation;
class hkpSimulationIsland;
class hkpTypedBroadPhaseDispatcher;
class hkpWorldDeletionListener;
class hkpWorldExtension;
class hkpWorldMaintenanceMgr;
class hkpWorldOperationQueue;
class hkpWorldPostCollideListener;
class hkpWorldPostIntegrateListener;
class hkpWorldPostSimulationListener;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpDebugInfoOnPendingOperationQueues;
struct hkpLinearCastInput;
struct hkpMtThreadStructure;
struct hkpProcessCollisionInput;
struct hkpSolverInfo;
struct hkpViolatedConstraintArray;
struct hkpWorldGetClosestPointsCommand;
struct hkpWorldLinearCastCommand;
struct hkpWorldRayCastCommand;
struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;
namespace hkWorldOperation { class UserCallback; struct BaseOperation; }

enum hkpUpdateCollisionFilterOnWorldMode {
    HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK,
    HK_UPDATE_FILTER_ON_WORLD_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY,
};

enum hkpUpdateCollisionFilterOnEntityMode {
    HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK,
    HK_UPDATE_FILTER_ON_ENTITY_DISABLE_ENTITY_ENTITY_COLLISIONS_ONLY,
};

enum hkpEntityActivation {
    HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE,
    HK_ENTITY_ACTIVATION_DO_ACTIVATE,
};

enum hkpUpdateCollectionFilterMode {
    HK_UPDATE_COLLECTION_FILTER_IGNORE_SHAPE_COLLECTIONS,
    HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS,
};

struct hkpWorldDynamicsStepInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldDynamicsStepInfo);
    hkStepInfo m_stepInfo;
    hkpSolverInfo m_solverInfo;
};

struct hkpMultithreadConfig {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMultithreadConfig);
    hkpMultithreadConfig();
    unsigned int m_maxNumConstraintsSolvedSingleThreaded;
};

enum hkpStepResult {
    HK_STEP_RESULT_SUCCESS,
    HK_STEP_RESULT_MEMORY_FAILURE_BEFORE_INTEGRATION,
    HK_STEP_RESULT_MEMORY_FAILURE_DURING_COLLIDE,
    HK_STEP_RESULT_MEMORY_FAILURE_DURING_TOI_SOLVE,
};

class hkpWorld : public hkReferencedObject {
public:
    enum CachedAabbUpdate {
        SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS,
        SHIFT_BROADPHASE_IGNORE_ENTITY_AABBS,
    };
    enum ReintegrationRecollideMode {
        RR_MODE_REINTEGRATE = 1,
        RR_MODE_RECOLLIDE_BROADPHASE,
        RR_MODE_RECOLLIDE_NARROWPHASE = 4,
        RR_MODE_ALL = 7,
    };
    enum MtAccessChecking {
        MT_ACCESS_CHECKING_ENABLED,
        MT_ACCESS_CHECKING_DISABLED,
    };
    class IgnoreForceMultithreadedSimulation {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(IgnoreForceMultithreadedSimulation);
        IgnoreForceMultithreadedSimulation();
        ~IgnoreForceMultithreadedSimulation();
        hkBool m_originalForceMultithreadedSimulationValue;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpWorld);
    static const hkClass &staticClass();
    hkpWorld(hkFinishLoadedObjectFlag);
    hkpWorld(const hkpWorldCinfo &, unsigned int);
    void getCinfo(hkpWorldCinfo &) const;
    hkpEntity *addEntity(hkpEntity *, hkpEntityActivation);
    hkBool removeEntity(hkpEntity *);
    void addEntityBatch(hkpEntity *const *, int, hkpEntityActivation);
    void removeEntityBatch(hkpEntity *const *, int);
    hkpConstraintInstance *addConstraint(hkpConstraintInstance *);
    hkBool removeConstraint(hkpConstraintInstance *);
    hkpConstraintInstance *createAndAddConstraintInstance(hkpRigidBody *, hkpRigidBody *, hkpConstraintData *);
    hkpAction *addAction(hkpAction *);
    void removeAction(hkpAction *);
    void removeActionImmediately(hkpAction *);
    hkpPhantom *addPhantom(hkpPhantom *);
    void addPhantomBatch(hkpPhantom *const *, int);
    void removePhantom(hkpPhantom *);
    void removePhantomBatch(hkpPhantom *const *, int);
    void activateRegion(const hkAabb &);
    void addPhysicsSystem(const hkpPhysicsSystem *);
    void removePhysicsSystem(const hkpPhysicsSystem *);
    const hkpRigidBody *getFixedRigidBody() const { return m_fixedRigidBody; }
    hkpRigidBody *getFixedRigidBody() { return m_fixedRigidBody; }
    void updateCollisionFilterOnEntity(hkpEntity *, hkpUpdateCollisionFilterOnEntityMode, hkpUpdateCollectionFilterMode);
    void reenableCollisionBetweenEntityPair(hkpEntity *, hkpEntity *);
    void updateCollisionFilterOnPhantom(hkpPhantom *, hkpUpdateCollectionFilterMode);
    void updateCollisionFilterOnWorld(hkpUpdateCollisionFilterOnWorldMode, hkpUpdateCollectionFilterMode);
    void reintegrateAndRecollideEntities(hkpEntity **, int, ReintegrationRecollideMode);
    const hkArray<hkpPhantom *, hkContainerHeapAllocator> &getPhantoms() const { return m_phantoms; }
    void setGravity(const hkVector4f &);
    const hkVector4f &getGravity() const { return m_gravity; }
    void findInitialContactPoints(hkpEntity **, int);
    void findInitialContactPointsOfAllEntities();
    void calcRequiredSolverBufferSize(hkWorldMemoryAvailableWatchDog::MemUsageInfo &);
    void checkDeterminism();
    void checkDeterminismOfIslandBroadPhase(const hkpSimulationIsland *);
    hkWorldMemoryAvailableWatchDog *getMemoryWatchDog() const;
    void setMemoryWatchDog(hkWorldMemoryAvailableWatchDog *);
    void lock();
    void lockReadOnly();
    void unlock();
    void unlockReadOnly();
    bool checkUnmarked();
    void lockIslandForConstraintUpdate(hkpSimulationIsland *);
    void lockForIslandSplit(hkpSimulationIsland *);
    void unlockIslandForConstraintUpdate(hkpSimulationIsland *);
    void unlockForIslandSplit(hkpSimulationIsland *);
    void setMultithreadedAccessChecking(MtAccessChecking);
    MtAccessChecking getMultithreadedAccessChecking() const;
    void markForRead() const {}
    void markForWrite() {}
    void unmarkForRead() const {}
    void unmarkForWrite() {}
    void addActionListener(hkpActionListener *);
    void removeActionListener(hkpActionListener *);
    void addConstraintListener(hkpConstraintListener *);
    void removeConstraintListener(hkpConstraintListener *);
    void addEntityListener(hkpEntityListener *);
    void removeEntityListener(hkpEntityListener *);
    void addPhantomListener(hkpPhantomListener *);
    void removePhantomListener(hkpPhantomListener *);
    void addIslandActivationListener(hkpIslandActivationListener *);
    void removeIslandActivationListener(hkpIslandActivationListener *);
    void addWorldPostCollideListener(hkpWorldPostCollideListener *);
    void removeWorldPostCollideListener(hkpWorldPostCollideListener *);
    void addWorldPostSimulationListener(hkpWorldPostSimulationListener *);
    void removeWorldPostSimulationListener(hkpWorldPostSimulationListener *);
    void addWorldPostIntegrateListener(hkpWorldPostIntegrateListener *);
    void removeWorldPostIntegrateListener(hkpWorldPostIntegrateListener *);
    void addIslandPostCollideListener(hkpIslandPostCollideListener *);
    void removeIslandPostCollideListener(hkpIslandPostCollideListener *);
    void addIslandPostIntegrateListener(hkpIslandPostIntegrateListener *);
    void removeIslandPostIntegrateListener(hkpIslandPostIntegrateListener *);
    void addContactListener(hkpContactListener *);
    void removeContactListener(hkpContactListener *);
    const hkArray<hkpContactListener *, hkContainerHeapAllocator> &getContactListeners() const;
    void addWorldDeletionListener(hkpWorldDeletionListener *);
    void removeWorldDeletionListener(hkpWorldDeletionListener *);
    void addContactImpulseLimitBreachedListener(hkpContactImpulseLimitBreachedListener *);
    void removeContactImpulseLimitBreachedListener(hkpContactImpulseLimitBreachedListener *);
    void addWorldExtension(hkpWorldExtension *);
    void removeWorldExtension(hkpWorldExtension *);
    hkpWorldExtension *findWorldExtension(int) const;
    const hkpBroadPhase *getBroadPhase() const { return m_broadPhase; }
    hkpBroadPhase *getBroadPhase() { return m_broadPhase; }
    const hkpProcessCollisionInput *getCollisionInput() const { return m_collisionInput; }
    hkpProcessCollisionInput *getCollisionInputRw();
    hkpSolverInfo *getSolverInfo();
    hkpCollisionDispatcher *getCollisionDispatcher() const { return m_collisionDispatcher; }
    const hkpCollisionFilter *getCollisionFilter() const { return m_collisionFilter; }
    void setCollisionFilter(hkpCollisionFilter *, hkBool, hkpUpdateCollisionFilterOnWorldMode, hkpUpdateCollectionFilterMode);
    void castRay(const hkpWorldRayCastInput &, hkpRayHitCollector &) const;
    void castRay(const hkpWorldRayCastInput &, hkpWorldRayCastOutput &) const;
    void castRayMt(hkpWorldRayCastCommand *, int, hkJobQueue *, hkThreadPool *, hkSemaphore *, int) const;
    void linearCast(const hkpCollidable *, const hkpLinearCastInput &, hkpCdPointCollector &, hkpCdPointCollector *) const;
    void linearCastMt(hkpWorldLinearCastCommand *, int, hkJobQueue *, hkThreadPool *, hkSemaphore *, int) const;
    void getClosestPoints(const hkpCollidable *, const hkpCollisionInput &, hkpCdPointCollector &) const;
    void getClosestPointsMt(hkpWorldGetClosestPointsCommand *, int, hkJobQueue *, hkThreadPool *, hkSemaphore *, int) const;
    void getPenetrations(const hkpCollidable *, const hkpCollisionInput &, hkpCdBodyPairCollector &) const;
    hkpBroadPhaseBorder *getBroadPhaseBorder() const;
    void setBroadPhaseBorder(hkpBroadPhaseBorder *);
    void shiftBroadPhase(const hkVector4f &, hkVector4f &, CachedAabbUpdate);
    const hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> &getActiveSimulationIslands() const { return m_activeSimulationIslands; }
    const hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> &getInactiveSimulationIslands() const {
        return m_inactiveSimulationIslands;
    }
    const hkpSimulationIsland *getFixedIsland() const { return m_fixedIsland; }
    hkpStepResult stepDeltaTime(float);
    hkpStepResult integrate(float);
    hkpStepResult collide();
    hkpStepResult advanceTime();
    void setFrameTimeMarker(float);
    bool isSimulationAtMarker() const;
    bool isSimulationAtPsi() const;
    static void registerWithJobQueue(hkJobQueue *);
    hkpStepResult stepMultithreaded(hkJobQueue *, hkThreadPool *, float);
    hkpStepResult initMtStep(hkJobQueue *, float);
    hkpStepResult finishMtStep(hkJobQueue *, hkThreadPool *);
    float getCurrentTime() const;
    float getCurrentPsiTime() const;
    void getMultithreadConfig(hkpMultithreadConfig &);
    void setMultithreadConfig(const hkpMultithreadConfig &, hkJobQueue *);
    hkMultiThreadCheck &getMultiThreadCheck() const;
    void checkAccessGetActiveSimulationIslands() const;
    hkpPhysicsSystem *getWorldAsOneSystem() const;
    void getWorldAsSystems(hkArray<hkpPhysicsSystem *, hkContainerHeapAllocator> &) const;
    virtual ~hkpWorld();
    void removeAll();
    void attachActionToEntity(hkpAction *, hkpEntity *);
    void detachActionFromEntity(hkpAction *, hkpEntity *);
    void lockCriticalOperations() { ++m_criticalOperationsLockCount; }
    void unlockCriticalOperations() { --m_criticalOperationsLockCount; }
    int areCriticalOperationsLocked() const { return m_criticalOperationsLockCount; }
    int areCriticalOperationsLockedUnchecked() const { return m_criticalOperationsLockCount; }
    void unlockCriticalOperationsForPhantoms() { --m_criticalOperationsLockCountForPhantoms; }
    void lockCriticalOperationsForPhantoms() { ++m_criticalOperationsLockCountForPhantoms; }
    int areCriticalOperationsLockedForPhantoms() const { return m_criticalOperationsLockCountForPhantoms + m_criticalOperationsLockCount; }
    void blockExecutingPendingOperations(hkBool);
    void unlockAndAttemptToExecutePendingOperations() {
        --m_criticalOperationsLockCount;
        if (m_criticalOperationsLockCount == 0 && !m_blockExecutingPendingOperations) {
            if (m_pendingOperationsCount != 0)
                internal_executePendingOperations();
            if (m_pendingOperationQueueCount == 1 && m_pendingBodyOperationsCount != 0)
                internal_executePendingBodyOperations();
        }
    }
    void attemptToExecutePendingOperations(bool);
    void queueOperation(const hkWorldOperation::BaseOperation &);
    hkWorldOperation::UserCallback *queueCallback(hkWorldOperation::UserCallback *, unsigned __int64);
    void addBodyOperation(hkpRigidBody *, hkpBodyOperation *, int, int);
    void checkConstraintsViolated();
private:
    void internal_executePendingOperations();
    void internal_executePendingBodyOperations();
public:
    void allowCriticalOperations(hkBool);
    static const hkInternalClassMember Members[];
    static hkBool m_forceMultithreadedSimulation;
    hkpSimulation *m_simulation;
    hkVector4f m_gravity;
    hkpSimulationIsland *m_fixedIsland;
    hkpRigidBody *m_fixedRigidBody;
    hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> m_activeSimulationIslands;
    hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> m_inactiveSimulationIslands;
    hkArray<hkpSimulationIsland *, hkContainerHeapAllocator> m_dirtySimulationIslands;
    hkpWorldMaintenanceMgr *m_maintenanceMgr;
    hkRefPtr<hkWorldMemoryAvailableWatchDog> m_memoryWatchDog;
    hkBool m_assertOnRunningOutOfSolverMemory;
    hkEnum<hkpWorldCinfo::BroadPhaseType, signed char> m_broadPhaseType;
    hkpBroadPhase *m_broadPhase;
    hkpTypedBroadPhaseDispatcher *m_broadPhaseDispatcher;
    hkpPhantomBroadPhaseListener *m_phantomBroadPhaseListener;
    hkpEntityEntityBroadPhaseListener *m_entityEntityBroadPhaseListener;
    hkpBroadPhaseBorderListener *m_broadPhaseBorderListener;
    hkpMtThreadStructure *m_multithreadedSimulationJobData;
    hkpProcessCollisionInput *m_collisionInput;
    hkpCollisionFilter *m_collisionFilter;
    hkpCollisionDispatcher *m_collisionDispatcher;
    hkpConvexListFilter *m_convexListFilter;
    hkpWorldOperationQueue *m_pendingOperations;
    int m_pendingOperationsCount;
    int m_pendingBodyOperationsCount;
    int m_criticalOperationsLockCount;
    int m_criticalOperationsLockCountForPhantoms;
    hkBool m_blockExecutingPendingOperations;
    hkBool m_criticalOperationsAllowed;
    hkpDebugInfoOnPendingOperationQueues *m_pendingOperationQueues;
    int m_pendingOperationQueueCount;
    hkMultiThreadCheck m_multiThreadCheck;
    hkBool m_processActionsInSingleThread;
    hkBool m_allowIntegrationOfIslandsWithoutConstraintsInASeparateJob;
    unsigned int m_minDesiredIslandSize;
    hkCriticalSection *m_modifyConstraintCriticalSection;
    int m_isLocked;
    hkCriticalSection *m_islandDirtyListCriticalSection;
    hkCriticalSection *m_propertyMasterLock;
    hkBool m_wantSimulationIslands;
    float m_snapCollisionToConvexEdgeThreshold;
    float m_snapCollisionToConcaveEdgeThreshold;
    hkBool m_enableToiWeldRejection;
    hkBool m_wantDeactivation;
    hkBool m_shouldActivateOnRigidBodyTransformChange;
    float m_deactivationReferenceDistance;
    float m_toiCollisionResponseRotateNormal;
    int m_maxSectorsPerMidphaseCollideTask;
    int m_maxSectorsPerNarrowphaseCollideTask;
    hkBool m_processToisMultithreaded;
    int m_maxEntriesPerToiMidphaseCollideTask;
    int m_maxEntriesPerToiNarrowphaseCollideTask;
    int m_maxNumToiCollisionPairsSinglethreaded;
    hkEnum<hkpWorldCinfo::SimulationType, int> m_simulationType;
    float m_numToisTillAllowedPenetrationSimplifiedToi;
    float m_numToisTillAllowedPenetrationToi;
    float m_numToisTillAllowedPenetrationToiHigher;
    float m_numToisTillAllowedPenetrationToiForced;
    unsigned int m_lastEntityUid;
    unsigned int m_lastIslandUid;
    unsigned int m_lastConstraintUid;
    hkArray<hkpPhantom *, hkContainerHeapAllocator> m_phantoms;
    hkArray<hkpActionListener *, hkContainerHeapAllocator> m_actionListeners;
    hkArray<hkpEntityListener *, hkContainerHeapAllocator> m_entityListeners;
    hkArray<hkpPhantomListener *, hkContainerHeapAllocator> m_phantomListeners;
    hkArray<hkpConstraintListener *, hkContainerHeapAllocator> m_constraintListeners;
    hkArray<hkpWorldDeletionListener *, hkContainerHeapAllocator> m_worldDeletionListeners;
    hkArray<hkpIslandActivationListener *, hkContainerHeapAllocator> m_islandActivationListeners;
    hkArray<hkpWorldPostSimulationListener *, hkContainerHeapAllocator> m_worldPostSimulationListeners;
    hkArray<hkpWorldPostIntegrateListener *, hkContainerHeapAllocator> m_worldPostIntegrateListeners;
    hkArray<hkpWorldPostCollideListener *, hkContainerHeapAllocator> m_worldPostCollideListeners;
    hkArray<hkpIslandPostIntegrateListener *, hkContainerHeapAllocator> m_islandPostIntegrateListeners;
    hkArray<hkpIslandPostCollideListener *, hkContainerHeapAllocator> m_islandPostCollideListeners;
    hkArray<hkpContactListener *, hkContainerHeapAllocator> m_contactListeners;
    hkArray<hkpContactImpulseLimitBreachedListener *, hkContainerHeapAllocator> m_contactImpulseLimitBreachedListeners;
    hkArray<hkpWorldExtension *, hkContainerHeapAllocator> m_worldExtensions;
    hkpViolatedConstraintArray *m_violatedConstraintArray;
    hkpBroadPhaseBorder *m_broadPhaseBorder;
    hkdWorld *m_destructionWorld;
    hknpWorld *m_npWorld;
    hkpWorldDynamicsStepInfo m_dynamicsStepInfo;
    hkVector4f m_broadPhaseExtents[2];
    int m_broadPhaseNumMarkers;
    int m_sizeOfToiEventQueue;
    int m_broadPhaseQuerySize;
    int m_broadPhaseUpdateSize;
    hkEnum<hkpWorldCinfo::ContactPointGeneration, signed char> m_contactPointGeneration;
    hkBool m_useCompoundSpuElf;
};
