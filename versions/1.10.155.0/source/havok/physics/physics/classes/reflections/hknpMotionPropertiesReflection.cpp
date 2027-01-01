#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionproperties.h"

extern const hkClass hknpMotionPropertiesClass;
extern const hkClassEnum *hknpMotionPropertiesFlagsEnumEnum;
extern const hkTypeInfo hknpMotionPropertiesTypeInfo;

static const hkInternalClassEnumItem hknpMotionPropertiesFlagsEnumEnumItems[] = {
    {2, "NEVER_REBUILD_MASS_PROPERTIES"},
    {536870912, "ENABLE_GRAVITY_MODIFICATION"},
    {1073741824, "ENABLE_TIME_FACTOR"},
    {-536870912, "FLAGS_MASK"},
    {66060288, "AUTO_FLAGS_MASK"},
};

static const hkInternalClassEnumItem hknpMotionPropertiesSolverStabilizationTypeEnumItems[] = {
    {0, "SOLVER_STABILIZATION_OFF"},
    {1, "SOLVER_STABILIZATION_LOW"},
    {2, "SOLVER_STABILIZATION_MEDIUM"},
    {3, "SOLVER_STABILIZATION_HIGH"},
    {4, "SOLVER_STABILIZATION_AGGRESSIVE"},
};

static const hkInternalClassEnumItem hknpMotionPropertiesDeactivationStrategyEnumItems[] = {
    {3, "DEACTIVATION_STRATEGY_AGGRESSIVE"},
    {4, "DEACTIVATION_STRATEGY_BALANCED"},
    {5, "DEACTIVATION_STRATEGY_ACCURATE"},
};

static const hkInternalClassEnum hknpMotionPropertiesEnums[] = {
    {"FlagsEnum", hknpMotionPropertiesFlagsEnumEnumItems, 5, 0, 0},
    {"SolverStabilizationType", hknpMotionPropertiesSolverStabilizationTypeEnumItems, 5, 0, 0},
    {"DeactivationStrategy", hknpMotionPropertiesDeactivationStrategyEnumItems, 3, 0, 0},
};

const hkClassEnum *hknpMotionPropertiesFlagsEnumEnum = reinterpret_cast<const hkClassEnum *>(&hknpMotionPropertiesEnums[0]);
const hkClassEnum *hknpMotionPropertiesSolverStabilizationTypeEnum = reinterpret_cast<const hkClassEnum *>(&hknpMotionPropertiesEnums[1]);
const hkClassEnum *hknpMotionPropertiesDeactivationStrategyEnum = reinterpret_cast<const hkClassEnum *>(&hknpMotionPropertiesEnums[2]);

static const hkInternalClassMember hknpMotionPropertiesClass_Members[] = {
    {"isExclusive", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hknpMotionProperties, m_isExclusive), 0},
    {"flags", 0, hknpMotionPropertiesFlagsEnumEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_flags), 0},
    {"gravityFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_gravityFactor), 0},
    {"timeFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_timeFactor), 0},
    {"maxLinearSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_maxLinearSpeed), 0},
    {"maxAngularSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_maxAngularSpeed), 0},
    {"linearDamping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_linearDamping), 0},
    {"angularDamping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_angularDamping), 0},
    {"solverStabilizationSpeedThreshold", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_solverStabilizationSpeedThreshold), 0},
    {"solverStabilizationSpeedReduction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_solverStabilizationSpeedReduction), 0},
    {"maxDistSqrd", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_maxDistSqrd), 0},
    {"maxRotSqrd", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_maxRotSqrd), 0},
    {"invBlockSize", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_invBlockSize), 0},
    {"pathingUpperThreshold", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_pathingUpperThreshold), 0},
    {"pathingLowerThreshold", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_pathingLowerThreshold), 0},
    {"numDeactivationFrequencyPasses", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_numDeactivationFrequencyPasses), 0},
    {"deactivationVelocityScaleSquare", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_deactivationVelocityScaleSquare), 0},
    {"minimumPathingVelocityScaleSquare", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_minimumPathingVelocityScaleSquare), 0},
    {"spikingVelocityScaleThresholdSquared", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_spikingVelocityScaleThresholdSquared), 0},
    {"minimumSpikingVelocityScaleSquared", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMotionProperties, m_minimumSpikingVelocityScaleSquared), 0},
};

namespace {
struct hknpMotionProperties_DefaultStruct {
    int s_defaultOffsets[20];
    float m_gravityFactor;
    float m_timeFactor;
    float m_solverStabilizationSpeedThreshold;
};
const hknpMotionProperties_DefaultStruct hknpMotionProperties_Default = {
    {
        -1, -1, HK_OFFSET_OF(hknpMotionProperties_DefaultStruct, m_gravityFactor), HK_OFFSET_OF(hknpMotionProperties_DefaultStruct,
        m_timeFactor), -1, -1, -2, -2, HK_OFFSET_OF(hknpMotionProperties_DefaultStruct, m_solverStabilizationSpeedThreshold), -2,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
    },
    1.0f,
    1.0f,
    1.0f,
};
}  // namespace

const hkClass hknpMotionPropertiesClass(
    "hknpMotionProperties",
    0,
    sizeof(hknpMotionProperties),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpMotionPropertiesEnums),
    3,
    reinterpret_cast<const hkClassMember *>(hknpMotionPropertiesClass_Members),
    20,
    &hknpMotionProperties_Default,
    0,
    0,
    3);

const hkClass &hknpMotionProperties::staticClass() {
    return hknpMotionPropertiesClass;
}

static void finishLoadedObjecthknpMotionProperties(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMotionProperties(f);
}

static void cleanupLoadedObjecthknpMotionProperties(void *p) {
    static_cast<hknpMotionProperties *>(p)->~hknpMotionProperties();
}

const hkTypeInfo hknpMotionPropertiesTypeInfo(
    "hknpMotionProperties",
    "!hknpMotionProperties",
    finishLoadedObjecthknpMotionProperties,
    cleanupLoadedObjecthknpMotionProperties,
    0,
    sizeof(hknpMotionProperties));
