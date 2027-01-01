#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/hknptypes.h"

class hkBlockStreamAllocator;
class hkClass;
class hkFinishLoadedObjectFlag;
class hknpBody;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCollisionFilter;
class hknpConstraint;
class hknpMaterialLibrary;
class hknpMotion;
class hknpMotionPropertiesLibrary;
class hknpShapeTagCodec;
struct hkInternalClassMember;
struct hknpWorldCinfo;

struct hknpWorldCinfo {
    enum SimulationType {
        SIMULATION_TYPE_SINGLE_THREADED,
        SIMULATION_TYPE_MULTI_THREADED,
    };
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
        SOLVER_TYPE_MAX,
    };
    enum LeavingBroadPhaseBehavior {
        ON_LEAVING_BROAD_PHASE_DO_NOTHING,
        ON_LEAVING_BROAD_PHASE_REMOVE_BODY,
        ON_LEAVING_BROAD_PHASE_FREEZE_BODY,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpWorldCinfo);
    static const hkClass &staticClass();
    hknpWorldCinfo(hkFinishLoadedObjectFlag);
    hknpWorldCinfo(const hknpWorldCinfo &);
    hknpWorldCinfo();
    ~hknpWorldCinfo();
    void operator=(const hknpWorldCinfo &);
    void setBroadPhaseSize(float);
    void setSolverType(SolverType);
    static const hkInternalClassMember Members[];
    int m_bodyBufferCapacity;
    hknpBody *m_userBodyBuffer;
    int m_motionBufferCapacity;
    hknpMotion *m_userMotionBuffer;
    int m_constraintBufferCapacity;
    hknpConstraint *m_userConstraintBuffer;
    hkBlockStreamAllocator *m_persistentStreamAllocator;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkEnum<SimulationType, unsigned char> m_simulationType;
    int m_numSplitterCells;
    hkVector4f m_gravity;
    hkBool m_enableContactCaching;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;
    hkAabb m_broadPhaseAabb;
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    float m_collisionTolerance;
    float m_relativeCollisionAccuracy;
    hkBool m_enableWeldingForDefaultObjects;
    hkBool m_enableWeldingForCriticalObjects;
    float m_solverTau;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    float m_defaultSolverTimestep;
    float m_maxApproachSpeedForHighQualitySolver;
    hkBool m_enableDeactivation;
    hkBool m_deleteCachesOnDeactivation;
    int m_largeIslandSize;
    hkBool m_enableSolverDynamicScheduling;
    hknpContactSolverType::Enum m_contactSolverType;
    float m_unitScale;
    hkBool m_applyUnitScaleToStaticConstants;
};
