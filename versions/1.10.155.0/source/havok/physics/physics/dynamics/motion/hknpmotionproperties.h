#pragma once
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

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
        static void setEmpty(hknpMotionProperties &properties, unsigned int next) {
            ::new (reinterpret_cast<hkPlacementNewArg *>(&properties)) hknpMotionProperties(hknpMotionPropertiesId::PRESET_DYNAMIC);
            properties.m_numDeactivationFrequencyPasses = 255;
            properties.m_isExclusive = next;
        }
        static unsigned int getNext(const hknpMotionProperties &other) { return other.m_isExclusive; }
        static unsigned int isEmpty(const hknpMotionProperties &other) { return other.m_numDeactivationFrequencyPasses == 255; }
    };
    typedef hkFlags<FlagsEnum, unsigned int> Flags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMotionProperties);
    static const hkClass &staticClass();
    hknpMotionProperties(hkFinishLoadedObjectFlag);
    hknpMotionProperties(hknpMotionPropertiesId::Preset preset) {
        m_isExclusive = 0;
        setPreset(preset, 9.81f, 1.0f);
    }
    bool operator==(const hknpMotionProperties &other) const {
        return hkString::memCmpUint32(&m_isExclusive, &other.m_isExclusive, 16) == 0;
    }
    void setPreset(hknpMotionPropertiesId::Preset, float, float);
    void setSolverStabilization(SolverStabilizationType, float);
    void setDeactivationParameters(float, float, DeactivationStrategy);
    void setAdvancedDeactivationParameters(float, float, float, unsigned char, float);
    void checkConsistency() const {}
    void mergeWith(const hknpMotionProperties &);
    static const hkInternalClassMember Members[];
    unsigned int m_isExclusive;
    hkFlags<FlagsEnum, unsigned int> m_flags;
    float m_gravityFactor;
    float m_timeFactor;
    float m_maxLinearSpeed;
    float m_maxAngularSpeed;
    float m_linearDamping;
    float m_angularDamping;
    float m_solverStabilizationSpeedThreshold;
    float m_solverStabilizationSpeedReduction;
    float m_maxDistSqrd;
    float m_maxRotSqrd;
    float m_invBlockSize;
    short m_pathingUpperThreshold;
    short m_pathingLowerThreshold;
    unsigned char m_numDeactivationFrequencyPasses;
    unsigned char m_deactivationVelocityScaleSquare;
    unsigned char m_minimumPathingVelocityScaleSquare;
    unsigned char m_spikingVelocityScaleThresholdSquared;
    unsigned char m_minimumSpikingVelocityScaleSquared;
};
