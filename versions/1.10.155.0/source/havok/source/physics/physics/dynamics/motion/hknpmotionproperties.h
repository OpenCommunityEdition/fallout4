#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpMotionProperties;
struct hkInternalClassMember;

class hknpMotionProperties {
public:
    enum FlagsEnum {
        NEVER_REBUILD_MASS_PROPERTIES = 2,
        ENABLE_GRAVITY_MODIFICATION = 0x20000000,
        ENABLE_TIME_FACTOR = 0x40000000,
        FLAGS_MASK = -536870912,
        AUTO_FLAGS_MASK = 0x3f00000,
    };
    enum SolverStabilizationType {
        SOLVER_STABILIZATION_OFF,
        SOLVER_STABILIZATION_LOW,
        SOLVER_STABILIZATION_MEDIUM,
        SOLVER_STABILIZATION_HIGH,
        SOLVER_STABILIZATION_AGGRESSIVE,
    };
    enum DeactivationStrategy {
        DEACTIVATION_STRATEGY_AGGRESSIVE = 3,
        DEACTIVATION_STRATEGY_BALANCED,
        DEACTIVATION_STRATEGY_ACCURATE,
    };
    struct FreeListArrayOperations {
        static void setEmpty(hknpMotionProperties &, unsigned int);
        static unsigned int getNext(const hknpMotionProperties &);
        static unsigned int isEmpty(const hknpMotionProperties &);
    };
    typedef hkFlags<hknpMotionProperties::FlagsEnum, unsigned int> Flags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMotionProperties(hkFinishLoadedObjectFlag);
    hknpMotionProperties(hknpMotionPropertiesId::Preset);
    bool operator==(const hknpMotionProperties &) const;
    void setPreset(hknpMotionPropertiesId::Preset, float, float);
    void setSolverStabilization(hknpMotionProperties::SolverStabilizationType, float);
    void setDeactivationParameters(float, float, hknpMotionProperties::DeactivationStrategy);
    void setAdvancedDeactivationParameters(float, float, float, unsigned char, float);
    void checkConsistency() const;
    void mergeWith(const hknpMotionProperties &);
    static const hkInternalClassMember Members[0];
    unsigned int m_isExclusive;  // 0x0
    hkFlags<hknpMotionProperties::FlagsEnum, unsigned int> m_flags;  // 0x4
    float m_gravityFactor;  // 0x8
    float m_timeFactor;  // 0xc
    float m_maxLinearSpeed;  // 0x10
    float m_maxAngularSpeed;  // 0x14
    float m_linearDamping;  // 0x18
    float m_angularDamping;  // 0x1c
    float m_solverStabilizationSpeedThreshold;  // 0x20
    float m_solverStabilizationSpeedReduction;  // 0x24
    float m_maxDistSqrd;  // 0x28
    float m_maxRotSqrd;  // 0x2c
    float m_invBlockSize;  // 0x30
    short m_pathingUpperThreshold;  // 0x34
    short m_pathingLowerThreshold;  // 0x36
    unsigned char m_numDeactivationFrequencyPasses;  // 0x38
    unsigned char m_deactivationVelocityScaleSquare;  // 0x39
    unsigned char m_minimumPathingVelocityScaleSquare;  // 0x3a
    unsigned char m_spikingVelocityScaleThresholdSquared;  // 0x3b
    unsigned char m_minimumSpikingVelocityScaleSquared;  // 0x3c
};
