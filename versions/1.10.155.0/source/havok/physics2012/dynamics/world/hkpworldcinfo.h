#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics2012/collide/filter/hkpcollisionfilter.h"
#include "havok/physics2012/collide/filter/hkpconvexlistfilter.h"
#include "havok/physics2012/dynamics/world/memory/hkpworldmemoryavailablewatchdog.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpWorldCinfo : public hkReferencedObject {
public:
    enum SolverType {
        SOLVER_TYPE_INVALID,
        SOLVER_TYPE_2ITERS_SOFT,
        SOLVER_TYPE_2ITERS_MEDIUM,
        SOLVER_TYPE_2ITERS_HARD,
        SOLVER_TYPE_4ITERS_SOFT,
        SOLVER_TYPE_4ITERS_MEDIUM,
        SOLVER_TYPE_4ITERS_HARD,
        SOLVER_TYPE_8ITERS_SOFT,
        SOLVER_TYPE_8ITERS_MEDIUM,
        SOLVER_TYPE_8ITERS_HARD,
        SOLVER_TYPE_MAX_ID,
    };
    enum SimulationType {
        SIMULATION_TYPE_INVALID,
        SIMULATION_TYPE_DISCRETE,
        SIMULATION_TYPE_CONTINUOUS,
        SIMULATION_TYPE_MULTITHREADED,
    };
    enum ContactPointGeneration {
        CONTACT_POINT_ACCEPT_ALWAYS,
        CONTACT_POINT_REJECT_DUBIOUS,
        CONTACT_POINT_REJECT_MANY,
    };
    enum BroadPhaseType {
        BROADPHASE_TYPE_SAP,
        BROADPHASE_TYPE_TREE,
        BROADPHASE_TYPE_HYBRID,
    };
    enum BroadPhaseBorderBehaviour {
        BROADPHASE_BORDER_ASSERT,
        BROADPHASE_BORDER_FIX_ENTITY,
        BROADPHASE_BORDER_REMOVE_ENTITY,
        BROADPHASE_BORDER_DO_NOTHING,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpWorldCinfo);
    static const hkClass &staticClass();
    hkpWorldCinfo(hkFinishLoadedObjectFlag);
    hkpWorldCinfo();
    void setupSolverInfo(SolverType);
    void setBroadPhaseWorldSize(float);
    virtual ~hkpWorldCinfo() {}
    static const hkInternalClassMember Members[];
    hkVector4f m_gravity;
    int m_broadPhaseQuerySize;
    float m_contactRestingVelocity;
    hkEnum<BroadPhaseType, signed char> m_broadPhaseType;
    hkEnum<BroadPhaseBorderBehaviour, signed char> m_broadPhaseBorderBehaviour;
    hkBool m_mtPostponeAndSortBroadPhaseBorderCallbacks;
    hkAabb m_broadPhaseWorldAabb;
    float m_collisionTolerance;
    hkRefPtr<hkpCollisionFilter> m_collisionFilter;
    hkRefPtr<hkpConvexListFilter> m_convexListFilter;
    float m_expectedMaxLinearVelocity;
    int m_sizeOfToiEventQueue;
    float m_expectedMinPsiDeltaTime;
    hkRefPtr<hkWorldMemoryAvailableWatchDog> m_memoryWatchDog;
    int m_broadPhaseNumMarkers;
    hkEnum<ContactPointGeneration, signed char> m_contactPointGeneration;
    hkBool m_allowToSkipConfirmedCallbacks;
    float m_solverTau;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    float m_maxConstraintViolation;
    hkBool m_forceCoherentConstraintOrderingInSolver;
    float m_snapCollisionToConvexEdgeThreshold;
    float m_snapCollisionToConcaveEdgeThreshold;
    hkBool m_enableToiWeldRejection;
    hkBool m_enableDeprecatedWelding;
    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
    unsigned char m_deactivationNumInactiveFramesSelectFlag0;
    unsigned char m_deactivationNumInactiveFramesSelectFlag1;
    unsigned char m_deactivationIntegrateCounter;
    hkBool m_shouldActivateOnRigidBodyTransformChange;
    float m_deactivationReferenceDistance;
    float m_toiCollisionResponseRotateNormal;
    hkBool m_useCompoundSpuElf;
    int m_maxSectorsPerMidphaseCollideTask;
    int m_maxSectorsPerNarrowphaseCollideTask;
    hkBool m_processToisMultithreaded;
    int m_maxEntriesPerToiMidphaseCollideTask;
    int m_maxEntriesPerToiNarrowphaseCollideTask;
    int m_maxNumToiCollisionPairsSinglethreaded;
    float m_numToisTillAllowedPenetrationSimplifiedToi;
    float m_numToisTillAllowedPenetrationToi;
    float m_numToisTillAllowedPenetrationToiHigher;
    float m_numToisTillAllowedPenetrationToiForced;
    hkBool m_enableDeactivation;
    hkEnum<SimulationType, signed char> m_simulationType;
    hkBool m_enableSimulationIslands;
    unsigned int m_minDesiredIslandSize;
    hkBool m_processActionsInSingleThread;
    hkBool m_allowIntegrationOfIslandsWithoutConstraintsInASeparateJob;
    float m_frameMarkerPsiSnap;
    hkBool m_fireCollisionCallbacks;
};
