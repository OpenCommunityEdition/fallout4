#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics2012/dynamics/world/hkpworldcinfo.h"

extern const hkClass hkpWorldCinfoClass;
extern const hkClassEnum *hkpWorldCinfoBroadPhaseTypeEnum;
extern const hkClassEnum *hkpWorldCinfoBroadPhaseBorderBehaviourEnum;
extern const hkClass hkAabbClass;
extern const hkClass hkpCollisionFilterClass;
extern const hkClass hkpConvexListFilterClass;
extern const hkClass hkWorldMemoryAvailableWatchDogClass;
extern const hkClassEnum *hkpWorldCinfoContactPointGenerationEnum;
extern const hkClassEnum *hkpWorldCinfoSimulationTypeEnum;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkpWorldCinfoTypeInfo;

static const hkInternalClassEnumItem hkpWorldCinfoSolverTypeEnumItems[] = {
    {0, "SOLVER_TYPE_INVALID"},
    {1, "SOLVER_TYPE_2ITERS_SOFT"},
    {2, "SOLVER_TYPE_2ITERS_MEDIUM"},
    {3, "SOLVER_TYPE_2ITERS_HARD"},
    {4, "SOLVER_TYPE_4ITERS_SOFT"},
    {5, "SOLVER_TYPE_4ITERS_MEDIUM"},
    {6, "SOLVER_TYPE_4ITERS_HARD"},
    {7, "SOLVER_TYPE_8ITERS_SOFT"},
    {8, "SOLVER_TYPE_8ITERS_MEDIUM"},
    {9, "SOLVER_TYPE_8ITERS_HARD"},
    {10, "SOLVER_TYPE_MAX_ID"},
};

static const hkInternalClassEnumItem hkpWorldCinfoSimulationTypeEnumItems[] = {
    {0, "SIMULATION_TYPE_INVALID"},
    {1, "SIMULATION_TYPE_DISCRETE"},
    {2, "SIMULATION_TYPE_CONTINUOUS"},
    {3, "SIMULATION_TYPE_MULTITHREADED"},
};

static const hkInternalClassEnumItem hkpWorldCinfoContactPointGenerationEnumItems[] = {
    {0, "CONTACT_POINT_ACCEPT_ALWAYS"},
    {1, "CONTACT_POINT_REJECT_DUBIOUS"},
    {2, "CONTACT_POINT_REJECT_MANY"},
};

static const hkInternalClassEnumItem hkpWorldCinfoBroadPhaseTypeEnumItems[] = {
    {0, "BROADPHASE_TYPE_SAP"},
    {1, "BROADPHASE_TYPE_TREE"},
    {2, "BROADPHASE_TYPE_HYBRID"},
};

static const hkInternalClassEnumItem hkpWorldCinfoBroadPhaseBorderBehaviourEnumItems[] = {
    {0, "BROADPHASE_BORDER_ASSERT"},
    {1, "BROADPHASE_BORDER_FIX_ENTITY"},
    {2, "BROADPHASE_BORDER_REMOVE_ENTITY"},
    {3, "BROADPHASE_BORDER_DO_NOTHING"},
};

static const hkInternalClassEnum hkpWorldCinfoEnums[] = {
    {"SolverType", hkpWorldCinfoSolverTypeEnumItems, 11, 0, 0},
    {"SimulationType", hkpWorldCinfoSimulationTypeEnumItems, 4, 0, 0},
    {"ContactPointGeneration", hkpWorldCinfoContactPointGenerationEnumItems, 3, 0, 0},
    {"BroadPhaseType", hkpWorldCinfoBroadPhaseTypeEnumItems, 3, 0, 0},
    {"BroadPhaseBorderBehaviour", hkpWorldCinfoBroadPhaseBorderBehaviourEnumItems, 4, 0, 0},
};

const hkClassEnum *hkpWorldCinfoSolverTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpWorldCinfoEnums[0]);
const hkClassEnum *hkpWorldCinfoSimulationTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpWorldCinfoEnums[1]);
const hkClassEnum *hkpWorldCinfoContactPointGenerationEnum = reinterpret_cast<const hkClassEnum *>(&hkpWorldCinfoEnums[2]);
const hkClassEnum *hkpWorldCinfoBroadPhaseTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpWorldCinfoEnums[3]);
const hkClassEnum *hkpWorldCinfoBroadPhaseBorderBehaviourEnum = reinterpret_cast<const hkClassEnum *>(&hkpWorldCinfoEnums[4]);

static const hkInternalClassMember hkpWorldCinfoClass_Members[] = {
    {"gravity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_gravity), 0},
    {"broadPhaseQuerySize", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_broadPhaseQuerySize), 0},
    {"contactRestingVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_contactRestingVelocity), 0},
    {"broadPhaseType", 0, hkpWorldCinfoBroadPhaseTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_broadPhaseType), 0},
    {"broadPhaseBorderBehaviour", 0, hkpWorldCinfoBroadPhaseBorderBehaviourEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_broadPhaseBorderBehaviour), 0},
    {"mtPostponeAndSortBroadPhaseBorderCallbacks", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_mtPostponeAndSortBroadPhaseBorderCallbacks), 0},
    {"broadPhaseWorldAabb", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_broadPhaseWorldAabb), 0},
    {"collisionTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_collisionTolerance), 0},
    {"collisionFilter", &hkpCollisionFilterClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_collisionFilter), 0},
    {"convexListFilter", &hkpConvexListFilterClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_convexListFilter), 0},
    {"expectedMaxLinearVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_expectedMaxLinearVelocity), 0},
    {"sizeOfToiEventQueue", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_sizeOfToiEventQueue), 0},
    {"expectedMinPsiDeltaTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_expectedMinPsiDeltaTime), 0},
    {"memoryWatchDog", &hkWorldMemoryAvailableWatchDogClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_memoryWatchDog), 0},
    {"broadPhaseNumMarkers", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_broadPhaseNumMarkers), 0},
    {"contactPointGeneration", 0, hkpWorldCinfoContactPointGenerationEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_contactPointGeneration), 0},
    {"allowToSkipConfirmedCallbacks", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_allowToSkipConfirmedCallbacks), 0},
    {"solverTau", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_solverTau), 0},
    {"solverDamp", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_solverDamp), 0},
    {"solverIterations", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_solverIterations), 0},
    {"solverMicrosteps", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_solverMicrosteps), 0},
    {"maxConstraintViolation", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_maxConstraintViolation), 0},
    {"forceCoherentConstraintOrderingInSolver", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_forceCoherentConstraintOrderingInSolver), 0},
    {"snapCollisionToConvexEdgeThreshold", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_snapCollisionToConvexEdgeThreshold), 0},
    {"snapCollisionToConcaveEdgeThreshold", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_snapCollisionToConcaveEdgeThreshold), 0},
    {"enableToiWeldRejection", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_enableToiWeldRejection), 0},
    {"enableDeprecatedWelding", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_enableDeprecatedWelding), 0},
    {"iterativeLinearCastEarlyOutDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_iterativeLinearCastEarlyOutDistance), 0},
    {"iterativeLinearCastMaxIterations", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_iterativeLinearCastMaxIterations), 0},
    {"deactivationNumInactiveFramesSelectFlag0", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_deactivationNumInactiveFramesSelectFlag0), 0},
    {"deactivationNumInactiveFramesSelectFlag1", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_deactivationNumInactiveFramesSelectFlag1), 0},
    {"deactivationIntegrateCounter", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_deactivationIntegrateCounter), 0},
    {"shouldActivateOnRigidBodyTransformChange", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_shouldActivateOnRigidBodyTransformChange), 0},
    {"deactivationReferenceDistance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_deactivationReferenceDistance), 0},
    {"toiCollisionResponseRotateNormal", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_toiCollisionResponseRotateNormal), 0},
    {"useCompoundSpuElf", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_useCompoundSpuElf), 0},
    {"maxSectorsPerMidphaseCollideTask", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_maxSectorsPerMidphaseCollideTask), 0},
    {"maxSectorsPerNarrowphaseCollideTask", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_maxSectorsPerNarrowphaseCollideTask), 0},
    {"processToisMultithreaded", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_processToisMultithreaded), 0},
    {"maxEntriesPerToiMidphaseCollideTask", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_maxEntriesPerToiMidphaseCollideTask), 0},
    {"maxEntriesPerToiNarrowphaseCollideTask", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_maxEntriesPerToiNarrowphaseCollideTask), 0},
    {"maxNumToiCollisionPairsSinglethreaded", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_maxNumToiCollisionPairsSinglethreaded), 0},
    {"numToisTillAllowedPenetrationSimplifiedToi", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_numToisTillAllowedPenetrationSimplifiedToi), 0},
    {"numToisTillAllowedPenetrationToi", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_numToisTillAllowedPenetrationToi), 0},
    {"numToisTillAllowedPenetrationToiHigher", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_numToisTillAllowedPenetrationToiHigher), 0},
    {"numToisTillAllowedPenetrationToiForced", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_numToisTillAllowedPenetrationToiForced), 0},
    {"enableDeactivation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_enableDeactivation), 0},
    {"simulationType", 0, hkpWorldCinfoSimulationTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_simulationType), 0},
    {"enableSimulationIslands", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_enableSimulationIslands), 0},
    {"minDesiredIslandSize", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_minDesiredIslandSize), 0},
    {"processActionsInSingleThread", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_processActionsInSingleThread), 0},
    {"allowIntegrationOfIslandsWithoutConstraintsInASeparateJob", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_allowIntegrationOfIslandsWithoutConstraintsInASeparateJob), 0},
    {"frameMarkerPsiSnap", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_frameMarkerPsiSnap), 0},
    {"fireCollisionCallbacks", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWorldCinfo, m_fireCollisionCallbacks), 0},
};

namespace {
struct hkpWorldCinfo_DefaultStruct {
    int s_defaultOffsets[54];
    float m_gravity[4];
    int m_broadPhaseQuerySize;
    float m_collisionTolerance;
    float m_expectedMaxLinearVelocity;
    int m_sizeOfToiEventQueue;
    float m_expectedMinPsiDeltaTime;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    float m_maxConstraintViolation;
    float m_snapCollisionToConvexEdgeThreshold;
    float m_snapCollisionToConcaveEdgeThreshold;
    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
    signed char m_shouldActivateOnRigidBodyTransformChange;
    float m_deactivationReferenceDistance;
    float m_toiCollisionResponseRotateNormal;
    int m_maxSectorsPerMidphaseCollideTask;
    int m_maxSectorsPerNarrowphaseCollideTask;
    signed char m_processToisMultithreaded;
    int m_maxEntriesPerToiMidphaseCollideTask;
    int m_maxEntriesPerToiNarrowphaseCollideTask;
    float m_numToisTillAllowedPenetrationSimplifiedToi;
    float m_numToisTillAllowedPenetrationToi;
    float m_numToisTillAllowedPenetrationToiHigher;
    float m_numToisTillAllowedPenetrationToiForced;
    signed char m_enableDeactivation;
    signed char m_enableSimulationIslands;
    unsigned int m_minDesiredIslandSize;
    signed char m_processActionsInSingleThread;
    float m_frameMarkerPsiSnap;
};
const hkpWorldCinfo_DefaultStruct hkpWorldCinfo_Default = {
    {
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_gravity), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_broadPhaseQuerySize), -1,
        -1, -1, -2, -1, HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_collisionTolerance), -1, -1,
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_expectedMaxLinearVelocity), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_sizeOfToiEventQueue), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_expectedMinPsiDeltaTime), -1, -1, -1, -2, -1,
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_solverDamp), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_solverIterations),
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_solverMicrosteps), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_maxConstraintViolation), -2, HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_snapCollisionToConvexEdgeThreshold),
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_snapCollisionToConcaveEdgeThreshold), -2, -2,
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_iterativeLinearCastEarlyOutDistance), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_iterativeLinearCastMaxIterations), -2, -2, -2, HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_shouldActivateOnRigidBodyTransformChange), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_deactivationReferenceDistance),
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_toiCollisionResponseRotateNormal), -2,
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_maxSectorsPerMidphaseCollideTask), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_maxSectorsPerNarrowphaseCollideTask), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_processToisMultithreaded),
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_maxEntriesPerToiMidphaseCollideTask), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_maxEntriesPerToiNarrowphaseCollideTask), -2, HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_numToisTillAllowedPenetrationSimplifiedToi), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_numToisTillAllowedPenetrationToi), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_numToisTillAllowedPenetrationToiHigher),
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_numToisTillAllowedPenetrationToiForced),
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_enableDeactivation), -1, HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_enableSimulationIslands), HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_minDesiredIslandSize),
        HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct, m_processActionsInSingleThread), -2, HK_OFFSET_OF(hkpWorldCinfo_DefaultStruct,
        m_frameMarkerPsiSnap), -2
    },
    {0.0f, -9.8f, 0.0f, 0.0f},
    1024,
    0.1f,
    200.0f,
    250,
    0.033333335f,
    0.6f,
    4,
    1,
    1.8446726e+19f,
    0.524f,
    0.698f,
    0.01f,
    20,
    1,
    0.02f,
    0.2f,
    2,
    4,
    1,
    -1,
    -1,
    3.0f,
    3.0f,
    4.0f,
    20.0f,
    1,
    1,
    64,
    1,
    0.0001f,
};
}  // namespace

const hkClass hkpWorldCinfoClass(
    "hkpWorldCinfo",
    &hkReferencedObjectClass,
    sizeof(hkpWorldCinfo),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpWorldCinfoEnums),
    5,
    reinterpret_cast<const hkClassMember *>(hkpWorldCinfoClass_Members),
    54,
    &hkpWorldCinfo_Default,
    0,
    0,
    18);

const hkClass &hkpWorldCinfo::staticClass() {
    return hkpWorldCinfoClass;
}

static void finishLoadedObjecthkpWorldCinfo(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpWorldCinfo(f);
}

static void cleanupLoadedObjecthkpWorldCinfo(void *p) {
    static_cast<hkpWorldCinfo *>(p)->~hkpWorldCinfo();
}

static const void *getVtablehkpWorldCinfo() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpWorldCinfo)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpWorldCinfo(f);
    return u.pointer;
}

const hkTypeInfo hkpWorldCinfoTypeInfo(
    "hkpWorldCinfo",
    "!hkpWorldCinfo",
    finishLoadedObjecthkpWorldCinfo,
    cleanupLoadedObjecthkpWorldCinfo,
    getVtablehkpWorldCinfo(),
    sizeof(hkpWorldCinfo));
