#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/hknptypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpWorldCinfo(hkFinishLoadedObjectFlag);
    hknpWorldCinfo(const hknpWorldCinfo &);
    hknpWorldCinfo();
    ~hknpWorldCinfo();
    void operator=(const hknpWorldCinfo &);
    void setBroadPhaseSize(float);
    void setSolverType(hknpWorldCinfo::SolverType);
    static const hkInternalClassMember Members[0];
    int m_bodyBufferCapacity;  // 0x0
    hknpBody * m_userBodyBuffer;  // 0x8
    int m_motionBufferCapacity;  // 0x10
    hknpMotion * m_userMotionBuffer;  // 0x18
    int m_constraintBufferCapacity;  // 0x20
    hknpConstraint * m_userConstraintBuffer;  // 0x28
    hkBlockStreamAllocator * m_persistentStreamAllocator;  // 0x30
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;  // 0x38
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;  // 0x40
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;  // 0x48
    hkEnum<hknpWorldCinfo::SimulationType, unsigned char> m_simulationType;  // 0x50
    int m_numSplitterCells;  // 0x54
    hkVector4f m_gravity;  // 0x60
    hkBool m_enableContactCaching;  // 0x70
    hkBool m_mergeEventsBeforeDispatch;  // 0x71
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;  // 0x72
    hkAabb m_broadPhaseAabb;  // 0x80
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;  // 0xa0
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;  // 0xa8
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;  // 0xb0
    float m_collisionTolerance;  // 0xb8
    float m_relativeCollisionAccuracy;  // 0xbc
    hkBool m_enableWeldingForDefaultObjects;  // 0xc0
    hkBool m_enableWeldingForCriticalObjects;  // 0xc1
    float m_solverTau;  // 0xc4
    float m_solverDamp;  // 0xc8
    int m_solverIterations;  // 0xcc
    int m_solverMicrosteps;  // 0xd0
    float m_defaultSolverTimestep;  // 0xd4
    float m_maxApproachSpeedForHighQualitySolver;  // 0xd8
    hkBool m_enableDeactivation;  // 0xdc
    hkBool m_deleteCachesOnDeactivation;  // 0xdd
    int m_largeIslandSize;  // 0xe0
    hkBool m_enableSolverDynamicScheduling;  // 0xe4
    hknpContactSolverType::Enum m_contactSolverType;  // 0xe8
    float m_unitScale;  // 0xec
    hkBool m_applyUnitScaleToStaticConstants;  // 0xf0
};
