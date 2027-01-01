#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"

extern const hkClass hkpConstraintAtomClass;
extern const hkClass hkpSetupStabilizationAtomClass;
extern const hkClass hkp3dAngConstraintAtomClass;
extern const hkClass hkpDeformableLinConstraintAtomClass;
extern const hkClass hkpDeformableAngConstraintAtomClass;
extern const hkClass hkpBallSocketConstraintAtomClass;
extern const hkClass hkpStiffSpringConstraintAtomClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpSetLocalTranslationsConstraintAtomClass;
extern const hkClass hkpSetLocalRotationsConstraintAtomClass;
extern const hkClass hkpOverwritePivotConstraintAtomClass;
extern const hkClass hkpLinConstraintAtomClass;
extern const hkClass hkpLinSoftConstraintAtomClass;
extern const hkClass hkpLinLimitConstraintAtomClass;
extern const hkClass hkp2dAngConstraintAtomClass;
extern const hkClass hkpAngConstraintAtomClass;
extern const hkClass hkpAngLimitConstraintAtomClass;
extern const hkClass hkpTwistLimitConstraintAtomClass;
extern const hkClass hkpConeLimitConstraintAtomClass;
extern const hkClass hkpAngFrictionConstraintAtomClass;
extern const hkClass hkpAngMotorConstraintAtomClass;
extern const hkClass hkpRagdollMotorConstraintAtomClass;
extern const hkClass hkpLinFrictionConstraintAtomClass;
extern const hkClass hkpWheelFrictionConstraintAtomAxleClass;
extern const hkClass hkpWheelFrictionConstraintAtomClass;
extern const hkClass hkpLinMotorConstraintAtomClass;
extern const hkClass hkpPulleyConstraintAtomClass;
extern const hkClass hkpRackAndPinionConstraintAtomClass;
extern const hkClass hkpCogWheelConstraintAtomClass;
extern const hkTypeInfo hkp2dAngConstraintAtomTypeInfo;
extern const hkTypeInfo hkp3dAngConstraintAtomTypeInfo;
extern const hkTypeInfo hkpAngConstraintAtomTypeInfo;
extern const hkTypeInfo hkpAngFrictionConstraintAtomTypeInfo;
extern const hkTypeInfo hkpAngLimitConstraintAtomTypeInfo;
extern const hkClass hkpConstraintMotorClass;
extern const hkTypeInfo hkpAngMotorConstraintAtomTypeInfo;
extern const hkClassEnum *hkpConstraintAtomSolvingMethodEnum;
extern const hkClass hkUFloat8Class;
extern const hkTypeInfo hkpBallSocketConstraintAtomTypeInfo;
extern const hkTypeInfo hkpCogWheelConstraintAtomTypeInfo;
extern const hkClassEnum *hkpConeLimitConstraintAtomMeasurementModeEnum;
extern const hkTypeInfo hkpConeLimitConstraintAtomTypeInfo;
extern const hkClassEnum *hkpConstraintAtomAtomTypeEnum;
extern const hkTypeInfo hkpConstraintAtomTypeInfo;
extern const hkTypeInfo hkpDeformableAngConstraintAtomTypeInfo;
extern const hkTypeInfo hkpDeformableLinConstraintAtomTypeInfo;
extern const hkTypeInfo hkpLinConstraintAtomTypeInfo;
extern const hkTypeInfo hkpLinFrictionConstraintAtomTypeInfo;
extern const hkTypeInfo hkpLinLimitConstraintAtomTypeInfo;
extern const hkTypeInfo hkpLinMotorConstraintAtomTypeInfo;
extern const hkTypeInfo hkpLinSoftConstraintAtomTypeInfo;
extern const hkTypeInfo hkpOverwritePivotConstraintAtomTypeInfo;
extern const hkTypeInfo hkpPulleyConstraintAtomTypeInfo;
extern const hkTypeInfo hkpRackAndPinionConstraintAtomTypeInfo;
extern const hkTypeInfo hkpRagdollMotorConstraintAtomTypeInfo;
extern const hkTypeInfo hkpSetLocalRotationsConstraintAtomTypeInfo;
extern const hkTypeInfo hkpSetLocalTransformsConstraintAtomTypeInfo;
extern const hkTypeInfo hkpSetLocalTranslationsConstraintAtomTypeInfo;
extern const hkTypeInfo hkpSetupStabilizationAtomTypeInfo;
extern const hkTypeInfo hkpStiffSpringConstraintAtomTypeInfo;
extern const hkTypeInfo hkpTwistLimitConstraintAtomTypeInfo;
extern const hkTypeInfo hkpWheelFrictionConstraintAtomAxleTypeInfo;
extern const hkTypeInfo hkpWheelFrictionConstraintAtomTypeInfo;

static const hkInternalClassMember hkp2dAngConstraintAtomClass_Members[] = {
    {"freeRotationAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkp2dAngConstraintAtom, m_freeRotationAxis), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 12, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkp2dAngConstraintAtom, m_padding), 0},
};

const hkClass hkp2dAngConstraintAtomClass(
    "hkp2dAngConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkp2dAngConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkp2dAngConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkp2dAngConstraintAtom::staticClass() {
    return hkp2dAngConstraintAtomClass;
}

static void finishLoadedObjecthkp2dAngConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkp2dAngConstraintAtom(f);
}

static void cleanupLoadedObjecthkp2dAngConstraintAtom(void *p) {
    static_cast<hkp2dAngConstraintAtom *>(p)->~hkp2dAngConstraintAtom();
}

const hkTypeInfo hkp2dAngConstraintAtomTypeInfo(
    "hkp2dAngConstraintAtom",
    "!hkp2dAngConstraintAtom",
    finishLoadedObjecthkp2dAngConstraintAtom,
    cleanupLoadedObjecthkp2dAngConstraintAtom,
    0,
    sizeof(hkp2dAngConstraintAtom));

static const hkInternalClassMember hkp3dAngConstraintAtomClass_Members[] = {
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 14, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkp3dAngConstraintAtom, m_padding), 0},
};

const hkClass hkp3dAngConstraintAtomClass(
    "hkp3dAngConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkp3dAngConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkp3dAngConstraintAtomClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkp3dAngConstraintAtom::staticClass() {
    return hkp3dAngConstraintAtomClass;
}

static void finishLoadedObjecthkp3dAngConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkp3dAngConstraintAtom(f);
}

static void cleanupLoadedObjecthkp3dAngConstraintAtom(void *p) {
    static_cast<hkp3dAngConstraintAtom *>(p)->~hkp3dAngConstraintAtom();
}

const hkTypeInfo hkp3dAngConstraintAtomTypeInfo(
    "hkp3dAngConstraintAtom",
    "!hkp3dAngConstraintAtom",
    finishLoadedObjecthkp3dAngConstraintAtom,
    cleanupLoadedObjecthkp3dAngConstraintAtom,
    0,
    sizeof(hkp3dAngConstraintAtom));

static const hkInternalClassMember hkpAngConstraintAtomClass_Members[] = {
    {"firstConstrainedAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngConstraintAtom, m_firstConstrainedAxis), 0},
    {"numConstrainedAxes", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngConstraintAtom, m_numConstrainedAxes), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 12, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpAngConstraintAtom, m_padding), 0},
};

const hkClass hkpAngConstraintAtomClass(
    "hkpAngConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpAngConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpAngConstraintAtomClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkpAngConstraintAtom::staticClass() {
    return hkpAngConstraintAtomClass;
}

static void finishLoadedObjecthkpAngConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpAngConstraintAtom(f);
}

static void cleanupLoadedObjecthkpAngConstraintAtom(void *p) {
    static_cast<hkpAngConstraintAtom *>(p)->~hkpAngConstraintAtom();
}

const hkTypeInfo hkpAngConstraintAtomTypeInfo(
    "hkpAngConstraintAtom",
    "!hkpAngConstraintAtom",
    finishLoadedObjecthkpAngConstraintAtom,
    cleanupLoadedObjecthkpAngConstraintAtom,
    0,
    sizeof(hkpAngConstraintAtom));

static const hkInternalClassMember hkpAngFrictionConstraintAtomClass_Members[] = {
    {"isEnabled", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngFrictionConstraintAtom, m_isEnabled), 0},
    {"firstFrictionAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngFrictionConstraintAtom, m_firstFrictionAxis), 0},
    {"numFrictionAxes", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngFrictionConstraintAtom, m_numFrictionAxes), 0},
    {"maxFrictionTorque", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngFrictionConstraintAtom, m_maxFrictionTorque), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpAngFrictionConstraintAtom, m_padding), 0},
};

const hkClass hkpAngFrictionConstraintAtomClass(
    "hkpAngFrictionConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpAngFrictionConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpAngFrictionConstraintAtomClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hkpAngFrictionConstraintAtom::staticClass() {
    return hkpAngFrictionConstraintAtomClass;
}

static void finishLoadedObjecthkpAngFrictionConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpAngFrictionConstraintAtom(f);
}

static void cleanupLoadedObjecthkpAngFrictionConstraintAtom(void *p) {
    static_cast<hkpAngFrictionConstraintAtom *>(p)->~hkpAngFrictionConstraintAtom();
}

const hkTypeInfo hkpAngFrictionConstraintAtomTypeInfo(
    "hkpAngFrictionConstraintAtom",
    "!hkpAngFrictionConstraintAtom",
    finishLoadedObjecthkpAngFrictionConstraintAtom,
    cleanupLoadedObjecthkpAngFrictionConstraintAtom,
    0,
    sizeof(hkpAngFrictionConstraintAtom));

static const hkInternalClassMember hkpAngLimitConstraintAtomClass_Members[] = {
    {"isEnabled", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngLimitConstraintAtom, m_isEnabled), 0},
    {"limitAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngLimitConstraintAtom, m_limitAxis), 0},
    {"minAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngLimitConstraintAtom, m_minAngle), 0},
    {"maxAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngLimitConstraintAtom, m_maxAngle), 0},
    {"angularLimitsTauFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngLimitConstraintAtom, m_angularLimitsTauFactor), 0},
};

namespace {
struct hkpAngLimitConstraintAtom_DefaultStruct {
    int s_defaultOffsets[5];
    float m_angularLimitsTauFactor;
};
const hkpAngLimitConstraintAtom_DefaultStruct hkpAngLimitConstraintAtom_Default = {
    {-1, -1, -1, -1, HK_OFFSET_OF(hkpAngLimitConstraintAtom_DefaultStruct, m_angularLimitsTauFactor)},
    1.0f,
};
}  // namespace

const hkClass hkpAngLimitConstraintAtomClass(
    "hkpAngLimitConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpAngLimitConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpAngLimitConstraintAtomClass_Members),
    5,
    &hkpAngLimitConstraintAtom_Default,
    0,
    0,
    0);

const hkClass &hkpAngLimitConstraintAtom::staticClass() {
    return hkpAngLimitConstraintAtomClass;
}

static void finishLoadedObjecthkpAngLimitConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpAngLimitConstraintAtom(f);
}

static void cleanupLoadedObjecthkpAngLimitConstraintAtom(void *p) {
    static_cast<hkpAngLimitConstraintAtom *>(p)->~hkpAngLimitConstraintAtom();
}

const hkTypeInfo hkpAngLimitConstraintAtomTypeInfo(
    "hkpAngLimitConstraintAtom",
    "!hkpAngLimitConstraintAtom",
    finishLoadedObjecthkpAngLimitConstraintAtom,
    cleanupLoadedObjecthkpAngLimitConstraintAtom,
    0,
    sizeof(hkpAngLimitConstraintAtom));

static const hkInternalClassMember hkpAngMotorConstraintAtomClass_Members[] = {
    {"isEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngMotorConstraintAtom, m_isEnabled), 0},
    {"motorAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngMotorConstraintAtom, m_motorAxis), 0},
    {"initializedOffset", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpAngMotorConstraintAtom, m_initializedOffset), 0},
    {"previousTargetAngleOffset", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpAngMotorConstraintAtom, m_previousTargetAngleOffset), 0},
    {"correspondingAngLimitSolverResultOffset", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpAngMotorConstraintAtom, m_correspondingAngLimitSolverResultOffset), 0},
    {"targetAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpAngMotorConstraintAtom, m_targetAngle), 0},
    {"motor", &hkpConstraintMotorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpAngMotorConstraintAtom, m_motor), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 12, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpAngMotorConstraintAtom, m_padding), 0},
};

const hkClass hkpAngMotorConstraintAtomClass(
    "hkpAngMotorConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpAngMotorConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpAngMotorConstraintAtomClass_Members),
    8,
    0,
    0,
    0,
    1);

const hkClass &hkpAngMotorConstraintAtom::staticClass() {
    return hkpAngMotorConstraintAtomClass;
}

static void finishLoadedObjecthkpAngMotorConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpAngMotorConstraintAtom(f);
}

static void cleanupLoadedObjecthkpAngMotorConstraintAtom(void *p) {
    static_cast<hkpAngMotorConstraintAtom *>(p)->~hkpAngMotorConstraintAtom();
}

const hkTypeInfo hkpAngMotorConstraintAtomTypeInfo(
    "hkpAngMotorConstraintAtom",
    "!hkpAngMotorConstraintAtom",
    finishLoadedObjecthkpAngMotorConstraintAtom,
    cleanupLoadedObjecthkpAngMotorConstraintAtom,
    0,
    sizeof(hkpAngMotorConstraintAtom));

const hkInternalClassMember hkpBallSocketConstraintAtom::Members[] = {
    {"solvingMethod", 0, hkpConstraintAtomSolvingMethodEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpBallSocketConstraintAtom, m_solvingMethod), 0},
    {"bodiesToNotify", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpBallSocketConstraintAtom, m_bodiesToNotify), 0},
    {"velocityStabilizationFactor", &hkUFloat8Class, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpBallSocketConstraintAtom, m_velocityStabilizationFactor), 0},
    {"enableLinearImpulseLimit", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpBallSocketConstraintAtom, m_enableLinearImpulseLimit), 0},
    {"breachImpulse", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpBallSocketConstraintAtom, m_breachImpulse), 0},
    {"inertiaStabilizationFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpBallSocketConstraintAtom, m_inertiaStabilizationFactor), 0},
};

namespace {
struct hkpBallSocketConstraintAtom_DefaultStruct {
    int s_defaultOffsets[6];
    unsigned char m_solvingMethod;
    float m_breachImpulse;
};
const hkpBallSocketConstraintAtom_DefaultStruct hkpBallSocketConstraintAtom_Default = {
    {
        HK_OFFSET_OF(hkpBallSocketConstraintAtom_DefaultStruct, m_solvingMethod), -2, -1, -2,
        HK_OFFSET_OF(hkpBallSocketConstraintAtom_DefaultStruct, m_breachImpulse), -2
    },
    1,
    3.40282e+38f,
};
}  // namespace

const hkClass hkpBallSocketConstraintAtomClass(
    "hkpBallSocketConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpBallSocketConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpBallSocketConstraintAtom::Members),
    6,
    &hkpBallSocketConstraintAtom_Default,
    0,
    0,
    5);

const hkClass &hkpBallSocketConstraintAtom::staticClass() {
    return hkpBallSocketConstraintAtomClass;
}

static void finishLoadedObjecthkpBallSocketConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpBallSocketConstraintAtom(f);
}

static void cleanupLoadedObjecthkpBallSocketConstraintAtom(void *p) {
    static_cast<hkpBallSocketConstraintAtom *>(p)->~hkpBallSocketConstraintAtom();
}

const hkTypeInfo hkpBallSocketConstraintAtomTypeInfo(
    "hkpBallSocketConstraintAtom",
    "!hkpBallSocketConstraintAtom",
    finishLoadedObjecthkpBallSocketConstraintAtom,
    cleanupLoadedObjecthkpBallSocketConstraintAtom,
    0,
    sizeof(hkpBallSocketConstraintAtom));

static const hkInternalClassMember hkpCogWheelConstraintAtomClass_Members[] = {
    {"cogWheelRadiusA", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCogWheelConstraintAtom, m_cogWheelRadiusA), 0},
    {"cogWheelRadiusB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCogWheelConstraintAtom, m_cogWheelRadiusB), 0},
    {"isScrew", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCogWheelConstraintAtom, m_isScrew), 0},
    {"memOffsetToInitialAngleOffset", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCogWheelConstraintAtom, m_memOffsetToInitialAngleOffset), 0},
    {"memOffsetToPrevAngle", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCogWheelConstraintAtom, m_memOffsetToPrevAngle), 0},
    {"memOffsetToRevolutionCounter", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCogWheelConstraintAtom, m_memOffsetToRevolutionCounter), 0},
};

const hkClass hkpCogWheelConstraintAtomClass(
    "hkpCogWheelConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpCogWheelConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpCogWheelConstraintAtomClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkpCogWheelConstraintAtom::staticClass() {
    return hkpCogWheelConstraintAtomClass;
}

static void finishLoadedObjecthkpCogWheelConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpCogWheelConstraintAtom(f);
}

static void cleanupLoadedObjecthkpCogWheelConstraintAtom(void *p) {
    static_cast<hkpCogWheelConstraintAtom *>(p)->~hkpCogWheelConstraintAtom();
}

const hkTypeInfo hkpCogWheelConstraintAtomTypeInfo(
    "hkpCogWheelConstraintAtom",
    "!hkpCogWheelConstraintAtom",
    finishLoadedObjecthkpCogWheelConstraintAtom,
    cleanupLoadedObjecthkpCogWheelConstraintAtom,
    0,
    sizeof(hkpCogWheelConstraintAtom));

static const hkInternalClassEnumItem hkpConeLimitConstraintAtomMeasurementModeEnumItems[] = {
    {0, "ZERO_WHEN_VECTORS_ALIGNED"},
    {1, "ZERO_WHEN_VECTORS_PERPENDICULAR"},
};

static const hkInternalClassEnum hkpConeLimitConstraintAtomEnums[] = {
    {"MeasurementMode", hkpConeLimitConstraintAtomMeasurementModeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkpConeLimitConstraintAtomMeasurementModeEnum = reinterpret_cast<const hkClassEnum *>(&hkpConeLimitConstraintAtomEnums[0]);

static const hkInternalClassMember hkpConeLimitConstraintAtomClass_Members[] = {
    {"isEnabled", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConeLimitConstraintAtom, m_isEnabled), 0},
    {"twistAxisInA", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConeLimitConstraintAtom, m_twistAxisInA), 0},
    {"refAxisInB", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConeLimitConstraintAtom, m_refAxisInB), 0},
    {"angleMeasurementMode", 0, hkpConeLimitConstraintAtomMeasurementModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hkpConeLimitConstraintAtom, m_angleMeasurementMode), 0},
    {"memOffsetToAngleOffset", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConeLimitConstraintAtom, m_memOffsetToAngleOffset), 0},
    {"minAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConeLimitConstraintAtom, m_minAngle), 0},
    {"maxAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConeLimitConstraintAtom, m_maxAngle), 0},
    {"angularLimitsTauFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpConeLimitConstraintAtom, m_angularLimitsTauFactor), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 12, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpConeLimitConstraintAtom, m_padding), 0},
};

namespace {
struct hkpConeLimitConstraintAtom_DefaultStruct {
    int s_defaultOffsets[9];
    unsigned char m_memOffsetToAngleOffset;
    float m_angularLimitsTauFactor;
};
const hkpConeLimitConstraintAtom_DefaultStruct hkpConeLimitConstraintAtom_Default = {
    {
        -1, -1, -1, -1, HK_OFFSET_OF(hkpConeLimitConstraintAtom_DefaultStruct, m_memOffsetToAngleOffset), -1, -1,
        HK_OFFSET_OF(hkpConeLimitConstraintAtom_DefaultStruct, m_angularLimitsTauFactor), -1
    },
    1,
    1.0f,
};
}  // namespace

const hkClass hkpConeLimitConstraintAtomClass(
    "hkpConeLimitConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpConeLimitConstraintAtom),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpConeLimitConstraintAtomEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpConeLimitConstraintAtomClass_Members),
    9,
    &hkpConeLimitConstraintAtom_Default,
    0,
    0,
    0);

const hkClass &hkpConeLimitConstraintAtom::staticClass() {
    return hkpConeLimitConstraintAtomClass;
}

static void finishLoadedObjecthkpConeLimitConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpConeLimitConstraintAtom(f);
}

static void cleanupLoadedObjecthkpConeLimitConstraintAtom(void *p) {
    static_cast<hkpConeLimitConstraintAtom *>(p)->~hkpConeLimitConstraintAtom();
}

const hkTypeInfo hkpConeLimitConstraintAtomTypeInfo(
    "hkpConeLimitConstraintAtom",
    "!hkpConeLimitConstraintAtom",
    finishLoadedObjecthkpConeLimitConstraintAtom,
    cleanupLoadedObjecthkpConeLimitConstraintAtom,
    0,
    sizeof(hkpConeLimitConstraintAtom));

static const hkInternalClassEnumItem hkpConstraintAtomAtomTypeEnumItems[] = {
    {0, "TYPE_INVALID"},
    {1, "TYPE_BRIDGE"},
    {2, "TYPE_SET_LOCAL_TRANSFORMS"},
    {3, "TYPE_SET_LOCAL_TRANSLATIONS"},
    {4, "TYPE_SET_LOCAL_ROTATIONS"},
    {5, "TYPE_BALL_SOCKET"},
    {6, "TYPE_STIFF_SPRING"},
    {7, "TYPE_LIN"},
    {8, "TYPE_LIN_SOFT"},
    {9, "TYPE_LIN_LIMIT"},
    {10, "TYPE_LIN_FRICTION"},
    {11, "TYPE_LIN_MOTOR"},
    {12, "TYPE_2D_ANG"},
    {13, "TYPE_ANG"},
    {14, "TYPE_ANG_LIMIT"},
    {15, "TYPE_TWIST_LIMIT"},
    {16, "TYPE_CONE_LIMIT"},
    {17, "TYPE_ANG_FRICTION"},
    {18, "TYPE_ANG_MOTOR"},
    {19, "TYPE_RAGDOLL_MOTOR"},
    {20, "TYPE_PULLEY"},
    {21, "TYPE_RACK_AND_PINION"},
    {22, "TYPE_COG_WHEEL"},
    {23, "TYPE_SETUP_STABILIZATION"},
    {24, "TYPE_3D_ANG"},
    {25, "TYPE_DEFORMABLE_3D_LIN"},
    {26, "TYPE_DEFORMABLE_3D_ANG"},
    {27, "TYPE_OVERWRITE_PIVOT"},
    {28, "TYPE_WHEEL_FRICTION"},
    {29, "TYPE_CONTACT"},
    {30, "FIRST_MODIFIER_TYPE"},
    {30, "TYPE_MODIFIER_SOFT_CONTACT"},
    {31, "TYPE_MODIFIER_MASS_CHANGER"},
    {32, "TYPE_MODIFIER_VISCOUS_SURFACE"},
    {33, "TYPE_MODIFIER_MOVING_SURFACE"},
    {34, "TYPE_MODIFIER_IGNORE_CONSTRAINT"},
    {35, "TYPE_MODIFIER_CENTER_OF_MASS_CHANGER"},
    {35, "LAST_MODIFIER_TYPE"},
    {36, "TYPE_MAX"},
};

static const hkInternalClassEnumItem hkpConstraintAtomCallbackRequestEnumItems[] = {
    {0, "CALLBACK_REQUEST_NONE"},
    {1, "CALLBACK_REQUEST_NEW_CONTACT_POINT"},
    {2, "CALLBACK_REQUEST_SETUP_PPU_ONLY"},
    {4, "CALLBACK_REQUEST_SETUP_CALLBACK"},
    {8, "CALLBACK_REQUEST_CONTACT_POINT_CALLBACK"},
};

static const hkInternalClassEnumItem hkpConstraintAtomSolvingMethodEnumItems[] = {
    {0, "METHOD_STABILIZED"},
    {1, "METHOD_OLD"},
};

static const hkInternalClassEnum hkpConstraintAtomEnums[] = {
    {"AtomType", hkpConstraintAtomAtomTypeEnumItems, 39, 0, 0},
    {"CallbackRequest", hkpConstraintAtomCallbackRequestEnumItems, 5, 0, 0},
    {"SolvingMethod", hkpConstraintAtomSolvingMethodEnumItems, 2, 0, 0},
};

const hkClassEnum *hkpConstraintAtomAtomTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintAtomEnums[0]);
const hkClassEnum *hkpConstraintAtomCallbackRequestEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintAtomEnums[1]);
const hkClassEnum *hkpConstraintAtomSolvingMethodEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintAtomEnums[2]);

static const hkInternalClassMember hkpConstraintAtomClass_Members[] = {
    {"type", 0, hkpConstraintAtomAtomTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkpConstraintAtom, m_type), 0},
};

const hkClass hkpConstraintAtomClass(
    "hkpConstraintAtom",
    0,
    sizeof(hkpConstraintAtom),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpConstraintAtomEnums),
    3,
    reinterpret_cast<const hkClassMember *>(hkpConstraintAtomClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpConstraintAtom::staticClass() {
    return hkpConstraintAtomClass;
}

static void finishLoadedObjecthkpConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpConstraintAtom(f);
}

static void cleanupLoadedObjecthkpConstraintAtom(void *p) {
    static_cast<hkpConstraintAtom *>(p)->~hkpConstraintAtom();
}

const hkTypeInfo hkpConstraintAtomTypeInfo(
    "hkpConstraintAtom",
    "!hkpConstraintAtom",
    finishLoadedObjecthkpConstraintAtom,
    cleanupLoadedObjecthkpConstraintAtom,
    0,
    sizeof(hkpConstraintAtom));

static const hkInternalClassMember hkpDeformableAngConstraintAtomClass_Members[] = {
    {"offset", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableAngConstraintAtom, m_offset), 0},
    {"yieldStrengthDiag", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableAngConstraintAtom, m_yieldStrengthDiag), 0},
    {"yieldStrengthOffDiag", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableAngConstraintAtom, m_yieldStrengthOffDiag), 0},
    {"ultimateStrengthDiag", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableAngConstraintAtom, m_ultimateStrengthDiag), 0},
    {"ultimateStrengthOffDiag", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableAngConstraintAtom, m_ultimateStrengthOffDiag), 0},
};

namespace {
struct hkpDeformableAngConstraintAtom_DefaultStruct {
    int s_defaultOffsets[5];
    float m_offset[4];
};
const hkpDeformableAngConstraintAtom_DefaultStruct hkpDeformableAngConstraintAtom_Default = {
    {HK_OFFSET_OF(hkpDeformableAngConstraintAtom_DefaultStruct, m_offset), -1, -1, -1, -1},
    {0.0f, 0.0f, 0.0f, 1.0f},
};
}  // namespace

const hkClass hkpDeformableAngConstraintAtomClass(
    "hkpDeformableAngConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpDeformableAngConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpDeformableAngConstraintAtomClass_Members),
    5,
    &hkpDeformableAngConstraintAtom_Default,
    0,
    0,
    1);

const hkClass &hkpDeformableAngConstraintAtom::staticClass() {
    return hkpDeformableAngConstraintAtomClass;
}

static void finishLoadedObjecthkpDeformableAngConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpDeformableAngConstraintAtom(f);
}

static void cleanupLoadedObjecthkpDeformableAngConstraintAtom(void *p) {
    static_cast<hkpDeformableAngConstraintAtom *>(p)->~hkpDeformableAngConstraintAtom();
}

const hkTypeInfo hkpDeformableAngConstraintAtomTypeInfo(
    "hkpDeformableAngConstraintAtom",
    "!hkpDeformableAngConstraintAtom",
    finishLoadedObjecthkpDeformableAngConstraintAtom,
    cleanupLoadedObjecthkpDeformableAngConstraintAtom,
    0,
    sizeof(hkpDeformableAngConstraintAtom));

static const hkInternalClassMember hkpDeformableLinConstraintAtomClass_Members[] = {
    {"offset", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableLinConstraintAtom, m_offset), 0},
    {"yieldStrengthDiag", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableLinConstraintAtom, m_yieldStrengthDiag), 0},
    {"yieldStrengthOffDiag", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableLinConstraintAtom, m_yieldStrengthOffDiag), 0},
    {"ultimateStrengthDiag", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableLinConstraintAtom, m_ultimateStrengthDiag), 0},
    {"ultimateStrengthOffDiag", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableLinConstraintAtom, m_ultimateStrengthOffDiag), 0},
};

namespace {
struct hkpDeformableLinConstraintAtom_DefaultStruct {
    int s_defaultOffsets[5];
    float m_offset[4];
};
const hkpDeformableLinConstraintAtom_DefaultStruct hkpDeformableLinConstraintAtom_Default = {
    {HK_OFFSET_OF(hkpDeformableLinConstraintAtom_DefaultStruct, m_offset), -1, -1, -1, -1},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hkpDeformableLinConstraintAtomClass(
    "hkpDeformableLinConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpDeformableLinConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpDeformableLinConstraintAtomClass_Members),
    5,
    &hkpDeformableLinConstraintAtom_Default,
    0,
    0,
    1);

const hkClass &hkpDeformableLinConstraintAtom::staticClass() {
    return hkpDeformableLinConstraintAtomClass;
}

static void finishLoadedObjecthkpDeformableLinConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpDeformableLinConstraintAtom(f);
}

static void cleanupLoadedObjecthkpDeformableLinConstraintAtom(void *p) {
    static_cast<hkpDeformableLinConstraintAtom *>(p)->~hkpDeformableLinConstraintAtom();
}

const hkTypeInfo hkpDeformableLinConstraintAtomTypeInfo(
    "hkpDeformableLinConstraintAtom",
    "!hkpDeformableLinConstraintAtom",
    finishLoadedObjecthkpDeformableLinConstraintAtom,
    cleanupLoadedObjecthkpDeformableLinConstraintAtom,
    0,
    sizeof(hkpDeformableLinConstraintAtom));

static const hkInternalClassMember hkpLinConstraintAtomClass_Members[] = {
    {"axisIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinConstraintAtom, m_axisIndex), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 12, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpLinConstraintAtom, m_padding), 0},
};

const hkClass hkpLinConstraintAtomClass(
    "hkpLinConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpLinConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpLinConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpLinConstraintAtom::staticClass() {
    return hkpLinConstraintAtomClass;
}

static void finishLoadedObjecthkpLinConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLinConstraintAtom(f);
}

static void cleanupLoadedObjecthkpLinConstraintAtom(void *p) {
    static_cast<hkpLinConstraintAtom *>(p)->~hkpLinConstraintAtom();
}

const hkTypeInfo hkpLinConstraintAtomTypeInfo(
    "hkpLinConstraintAtom",
    "!hkpLinConstraintAtom",
    finishLoadedObjecthkpLinConstraintAtom,
    cleanupLoadedObjecthkpLinConstraintAtom,
    0,
    sizeof(hkpLinConstraintAtom));

static const hkInternalClassMember hkpLinFrictionConstraintAtomClass_Members[] = {
    {"isEnabled", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinFrictionConstraintAtom, m_isEnabled), 0},
    {"frictionAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinFrictionConstraintAtom, m_frictionAxis), 0},
    {"maxFrictionForce", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinFrictionConstraintAtom, m_maxFrictionForce), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 8, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpLinFrictionConstraintAtom, m_padding), 0},
};

const hkClass hkpLinFrictionConstraintAtomClass(
    "hkpLinFrictionConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpLinFrictionConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpLinFrictionConstraintAtomClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkpLinFrictionConstraintAtom::staticClass() {
    return hkpLinFrictionConstraintAtomClass;
}

static void finishLoadedObjecthkpLinFrictionConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLinFrictionConstraintAtom(f);
}

static void cleanupLoadedObjecthkpLinFrictionConstraintAtom(void *p) {
    static_cast<hkpLinFrictionConstraintAtom *>(p)->~hkpLinFrictionConstraintAtom();
}

const hkTypeInfo hkpLinFrictionConstraintAtomTypeInfo(
    "hkpLinFrictionConstraintAtom",
    "!hkpLinFrictionConstraintAtom",
    finishLoadedObjecthkpLinFrictionConstraintAtom,
    cleanupLoadedObjecthkpLinFrictionConstraintAtom,
    0,
    sizeof(hkpLinFrictionConstraintAtom));

static const hkInternalClassMember hkpLinLimitConstraintAtomClass_Members[] = {
    {"axisIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinLimitConstraintAtom, m_axisIndex), 0},
    {"min", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinLimitConstraintAtom, m_min), 0},
    {"max", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinLimitConstraintAtom, m_max), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpLinLimitConstraintAtom, m_padding), 0},
};

const hkClass hkpLinLimitConstraintAtomClass(
    "hkpLinLimitConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpLinLimitConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpLinLimitConstraintAtomClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkpLinLimitConstraintAtom::staticClass() {
    return hkpLinLimitConstraintAtomClass;
}

static void finishLoadedObjecthkpLinLimitConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLinLimitConstraintAtom(f);
}

static void cleanupLoadedObjecthkpLinLimitConstraintAtom(void *p) {
    static_cast<hkpLinLimitConstraintAtom *>(p)->~hkpLinLimitConstraintAtom();
}

const hkTypeInfo hkpLinLimitConstraintAtomTypeInfo(
    "hkpLinLimitConstraintAtom",
    "!hkpLinLimitConstraintAtom",
    finishLoadedObjecthkpLinLimitConstraintAtom,
    cleanupLoadedObjecthkpLinLimitConstraintAtom,
    0,
    sizeof(hkpLinLimitConstraintAtom));

static const hkInternalClassMember hkpLinMotorConstraintAtomClass_Members[] = {
    {"isEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinMotorConstraintAtom, m_isEnabled), 0},
    {"motorAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinMotorConstraintAtom, m_motorAxis), 0},
    {"initializedOffset", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpLinMotorConstraintAtom, m_initializedOffset), 0},
    {"previousTargetPositionOffset", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpLinMotorConstraintAtom, m_previousTargetPositionOffset), 0},
    {"targetPosition", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinMotorConstraintAtom, m_targetPosition), 0},
    {"motor", &hkpConstraintMotorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpLinMotorConstraintAtom, m_motor), 0},
};

const hkClass hkpLinMotorConstraintAtomClass(
    "hkpLinMotorConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpLinMotorConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpLinMotorConstraintAtomClass_Members),
    6,
    0,
    0,
    0,
    1);

const hkClass &hkpLinMotorConstraintAtom::staticClass() {
    return hkpLinMotorConstraintAtomClass;
}

static void finishLoadedObjecthkpLinMotorConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLinMotorConstraintAtom(f);
}

static void cleanupLoadedObjecthkpLinMotorConstraintAtom(void *p) {
    static_cast<hkpLinMotorConstraintAtom *>(p)->~hkpLinMotorConstraintAtom();
}

const hkTypeInfo hkpLinMotorConstraintAtomTypeInfo(
    "hkpLinMotorConstraintAtom",
    "!hkpLinMotorConstraintAtom",
    finishLoadedObjecthkpLinMotorConstraintAtom,
    cleanupLoadedObjecthkpLinMotorConstraintAtom,
    0,
    sizeof(hkpLinMotorConstraintAtom));

static const hkInternalClassMember hkpLinSoftConstraintAtomClass_Members[] = {
    {"axisIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinSoftConstraintAtom, m_axisIndex), 0},
    {"tau", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinSoftConstraintAtom, m_tau), 0},
    {"damping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinSoftConstraintAtom, m_damping), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpLinSoftConstraintAtom, m_padding), 0},
};

const hkClass hkpLinSoftConstraintAtomClass(
    "hkpLinSoftConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpLinSoftConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpLinSoftConstraintAtomClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkpLinSoftConstraintAtom::staticClass() {
    return hkpLinSoftConstraintAtomClass;
}

static void finishLoadedObjecthkpLinSoftConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLinSoftConstraintAtom(f);
}

static void cleanupLoadedObjecthkpLinSoftConstraintAtom(void *p) {
    static_cast<hkpLinSoftConstraintAtom *>(p)->~hkpLinSoftConstraintAtom();
}

const hkTypeInfo hkpLinSoftConstraintAtomTypeInfo(
    "hkpLinSoftConstraintAtom",
    "!hkpLinSoftConstraintAtom",
    finishLoadedObjecthkpLinSoftConstraintAtom,
    cleanupLoadedObjecthkpLinSoftConstraintAtom,
    0,
    sizeof(hkpLinSoftConstraintAtom));

static const hkInternalClassMember hkpOverwritePivotConstraintAtomClass_Members[] = {
    {"copyToPivotBFromPivotA", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpOverwritePivotConstraintAtom, m_copyToPivotBFromPivotA), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 12, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpOverwritePivotConstraintAtom, m_padding), 0},
};

const hkClass hkpOverwritePivotConstraintAtomClass(
    "hkpOverwritePivotConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpOverwritePivotConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpOverwritePivotConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpOverwritePivotConstraintAtom::staticClass() {
    return hkpOverwritePivotConstraintAtomClass;
}

static void finishLoadedObjecthkpOverwritePivotConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpOverwritePivotConstraintAtom(f);
}

static void cleanupLoadedObjecthkpOverwritePivotConstraintAtom(void *p) {
    static_cast<hkpOverwritePivotConstraintAtom *>(p)->~hkpOverwritePivotConstraintAtom();
}

const hkTypeInfo hkpOverwritePivotConstraintAtomTypeInfo(
    "hkpOverwritePivotConstraintAtom",
    "!hkpOverwritePivotConstraintAtom",
    finishLoadedObjecthkpOverwritePivotConstraintAtom,
    cleanupLoadedObjecthkpOverwritePivotConstraintAtom,
    0,
    sizeof(hkpOverwritePivotConstraintAtom));

static const hkInternalClassMember hkpPulleyConstraintAtomClass_Members[] = {
    {"fixedPivotAinWorld", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPulleyConstraintAtom, m_fixedPivotAinWorld), 0},
    {"fixedPivotBinWorld", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPulleyConstraintAtom, m_fixedPivotBinWorld), 0},
    {"ropeLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPulleyConstraintAtom, m_ropeLength), 0},
    {"leverageOnBodyB", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPulleyConstraintAtom, m_leverageOnBodyB), 0},
};

const hkClass hkpPulleyConstraintAtomClass(
    "hkpPulleyConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpPulleyConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpPulleyConstraintAtomClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkpPulleyConstraintAtom::staticClass() {
    return hkpPulleyConstraintAtomClass;
}

static void finishLoadedObjecthkpPulleyConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPulleyConstraintAtom(f);
}

static void cleanupLoadedObjecthkpPulleyConstraintAtom(void *p) {
    static_cast<hkpPulleyConstraintAtom *>(p)->~hkpPulleyConstraintAtom();
}

const hkTypeInfo hkpPulleyConstraintAtomTypeInfo(
    "hkpPulleyConstraintAtom",
    "!hkpPulleyConstraintAtom",
    finishLoadedObjecthkpPulleyConstraintAtom,
    cleanupLoadedObjecthkpPulleyConstraintAtom,
    0,
    sizeof(hkpPulleyConstraintAtom));

static const hkInternalClassMember hkpRackAndPinionConstraintAtomClass_Members[] = {
    {"pinionRadiusOrScrewPitch", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRackAndPinionConstraintAtom, m_pinionRadiusOrScrewPitch), 0},
    {"isScrew", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRackAndPinionConstraintAtom, m_isScrew), 0},
    {"memOffsetToInitialAngleOffset", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRackAndPinionConstraintAtom, m_memOffsetToInitialAngleOffset), 0},
    {"memOffsetToPrevAngle", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRackAndPinionConstraintAtom, m_memOffsetToPrevAngle), 0},
    {"memOffsetToRevolutionCounter", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRackAndPinionConstraintAtom, m_memOffsetToRevolutionCounter), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 4, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpRackAndPinionConstraintAtom, m_padding), 0},
};

const hkClass hkpRackAndPinionConstraintAtomClass(
    "hkpRackAndPinionConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpRackAndPinionConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpRackAndPinionConstraintAtomClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hkpRackAndPinionConstraintAtom::staticClass() {
    return hkpRackAndPinionConstraintAtomClass;
}

static void finishLoadedObjecthkpRackAndPinionConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRackAndPinionConstraintAtom(f);
}

static void cleanupLoadedObjecthkpRackAndPinionConstraintAtom(void *p) {
    static_cast<hkpRackAndPinionConstraintAtom *>(p)->~hkpRackAndPinionConstraintAtom();
}

const hkTypeInfo hkpRackAndPinionConstraintAtomTypeInfo(
    "hkpRackAndPinionConstraintAtom",
    "!hkpRackAndPinionConstraintAtom",
    finishLoadedObjecthkpRackAndPinionConstraintAtom,
    cleanupLoadedObjecthkpRackAndPinionConstraintAtom,
    0,
    sizeof(hkpRackAndPinionConstraintAtom));

static const hkInternalClassMember hkpRagdollMotorConstraintAtomClass_Members[] = {
    {"isEnabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollMotorConstraintAtom, m_isEnabled), 0},
    {"initializedOffset", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpRagdollMotorConstraintAtom, m_initializedOffset), 0},
    {"previousTargetAnglesOffset", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpRagdollMotorConstraintAtom, m_previousTargetAnglesOffset), 0},
    {"target_bRca", 0, 0, hkClassMember::TYPE_MATRIX3, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollMotorConstraintAtom, m_target_bRca), 0},
    {"motors", &hkpConstraintMotorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 3, 0, HK_OFFSET_OF(hkpRagdollMotorConstraintAtom, m_motors), 0},
};

const hkClass hkpRagdollMotorConstraintAtomClass(
    "hkpRagdollMotorConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpRagdollMotorConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpRagdollMotorConstraintAtomClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hkpRagdollMotorConstraintAtom::staticClass() {
    return hkpRagdollMotorConstraintAtomClass;
}

static void finishLoadedObjecthkpRagdollMotorConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRagdollMotorConstraintAtom(f);
}

static void cleanupLoadedObjecthkpRagdollMotorConstraintAtom(void *p) {
    static_cast<hkpRagdollMotorConstraintAtom *>(p)->~hkpRagdollMotorConstraintAtom();
}

const hkTypeInfo hkpRagdollMotorConstraintAtomTypeInfo(
    "hkpRagdollMotorConstraintAtom",
    "!hkpRagdollMotorConstraintAtom",
    finishLoadedObjecthkpRagdollMotorConstraintAtom,
    cleanupLoadedObjecthkpRagdollMotorConstraintAtom,
    0,
    sizeof(hkpRagdollMotorConstraintAtom));

static const hkInternalClassMember hkpSetLocalRotationsConstraintAtomClass_Members[] = {
    {"rotationA", 0, 0, hkClassMember::TYPE_ROTATION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetLocalRotationsConstraintAtom, m_rotationA), 0},
    {"rotationB", 0, 0, hkClassMember::TYPE_ROTATION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetLocalRotationsConstraintAtom, m_rotationB), 0},
};

const hkClass hkpSetLocalRotationsConstraintAtomClass(
    "hkpSetLocalRotationsConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpSetLocalRotationsConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpSetLocalRotationsConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpSetLocalRotationsConstraintAtom::staticClass() {
    return hkpSetLocalRotationsConstraintAtomClass;
}

static void finishLoadedObjecthkpSetLocalRotationsConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSetLocalRotationsConstraintAtom(f);
}

static void cleanupLoadedObjecthkpSetLocalRotationsConstraintAtom(void *p) {
    static_cast<hkpSetLocalRotationsConstraintAtom *>(p)->~hkpSetLocalRotationsConstraintAtom();
}

const hkTypeInfo hkpSetLocalRotationsConstraintAtomTypeInfo(
    "hkpSetLocalRotationsConstraintAtom",
    "!hkpSetLocalRotationsConstraintAtom",
    finishLoadedObjecthkpSetLocalRotationsConstraintAtom,
    cleanupLoadedObjecthkpSetLocalRotationsConstraintAtom,
    0,
    sizeof(hkpSetLocalRotationsConstraintAtom));

static const hkInternalClassMember hkpSetLocalTransformsConstraintAtomClass_Members[] = {
    {"transformA", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetLocalTransformsConstraintAtom, m_transformA), 0},
    {"transformB", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetLocalTransformsConstraintAtom, m_transformB), 0},
};

const hkClass hkpSetLocalTransformsConstraintAtomClass(
    "hkpSetLocalTransformsConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpSetLocalTransformsConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpSetLocalTransformsConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpSetLocalTransformsConstraintAtom::staticClass() {
    return hkpSetLocalTransformsConstraintAtomClass;
}

static void finishLoadedObjecthkpSetLocalTransformsConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSetLocalTransformsConstraintAtom(f);
}

static void cleanupLoadedObjecthkpSetLocalTransformsConstraintAtom(void *p) {
    static_cast<hkpSetLocalTransformsConstraintAtom *>(p)->~hkpSetLocalTransformsConstraintAtom();
}

const hkTypeInfo hkpSetLocalTransformsConstraintAtomTypeInfo(
    "hkpSetLocalTransformsConstraintAtom",
    "!hkpSetLocalTransformsConstraintAtom",
    finishLoadedObjecthkpSetLocalTransformsConstraintAtom,
    cleanupLoadedObjecthkpSetLocalTransformsConstraintAtom,
    0,
    sizeof(hkpSetLocalTransformsConstraintAtom));

static const hkInternalClassMember hkpSetLocalTranslationsConstraintAtomClass_Members[] = {
    {"translationA", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetLocalTranslationsConstraintAtom, m_translationA), 0},
    {"translationB", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetLocalTranslationsConstraintAtom, m_translationB), 0},
};

const hkClass hkpSetLocalTranslationsConstraintAtomClass(
    "hkpSetLocalTranslationsConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpSetLocalTranslationsConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpSetLocalTranslationsConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpSetLocalTranslationsConstraintAtom::staticClass() {
    return hkpSetLocalTranslationsConstraintAtomClass;
}

static void finishLoadedObjecthkpSetLocalTranslationsConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSetLocalTranslationsConstraintAtom(f);
}

static void cleanupLoadedObjecthkpSetLocalTranslationsConstraintAtom(void *p) {
    static_cast<hkpSetLocalTranslationsConstraintAtom *>(p)->~hkpSetLocalTranslationsConstraintAtom();
}

const hkTypeInfo hkpSetLocalTranslationsConstraintAtomTypeInfo(
    "hkpSetLocalTranslationsConstraintAtom",
    "!hkpSetLocalTranslationsConstraintAtom",
    finishLoadedObjecthkpSetLocalTranslationsConstraintAtom,
    cleanupLoadedObjecthkpSetLocalTranslationsConstraintAtom,
    0,
    sizeof(hkpSetLocalTranslationsConstraintAtom));

static const hkInternalClassMember hkpSetupStabilizationAtomClass_Members[] = {
    {"enabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetupStabilizationAtom, m_enabled), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 1, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpSetupStabilizationAtom, m_padding), 0},
    {"maxLinImpulse", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetupStabilizationAtom, m_maxLinImpulse), 0},
    {"maxAngImpulse", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetupStabilizationAtom, m_maxAngImpulse), 0},
    {"maxAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSetupStabilizationAtom, m_maxAngle), 0},
};

namespace {
struct hkpSetupStabilizationAtom_DefaultStruct {
    int s_defaultOffsets[5];
    float m_maxLinImpulse;
    float m_maxAngImpulse;
    float m_maxAngle;
};
const hkpSetupStabilizationAtom_DefaultStruct hkpSetupStabilizationAtom_Default = {
    {
        -2, -1, HK_OFFSET_OF(hkpSetupStabilizationAtom_DefaultStruct, m_maxLinImpulse),
        HK_OFFSET_OF(hkpSetupStabilizationAtom_DefaultStruct, m_maxAngImpulse),
        HK_OFFSET_OF(hkpSetupStabilizationAtom_DefaultStruct, m_maxAngle)
    },
    3.40282e+38f,
    3.40282e+38f,
    1.8446726e+19f,
};
}  // namespace

const hkClass hkpSetupStabilizationAtomClass(
    "hkpSetupStabilizationAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpSetupStabilizationAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpSetupStabilizationAtomClass_Members),
    5,
    &hkpSetupStabilizationAtom_Default,
    0,
    0,
    3);

const hkClass &hkpSetupStabilizationAtom::staticClass() {
    return hkpSetupStabilizationAtomClass;
}

static void finishLoadedObjecthkpSetupStabilizationAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSetupStabilizationAtom(f);
}

static void cleanupLoadedObjecthkpSetupStabilizationAtom(void *p) {
    static_cast<hkpSetupStabilizationAtom *>(p)->~hkpSetupStabilizationAtom();
}

const hkTypeInfo hkpSetupStabilizationAtomTypeInfo(
    "hkpSetupStabilizationAtom",
    "!hkpSetupStabilizationAtom",
    finishLoadedObjecthkpSetupStabilizationAtom,
    cleanupLoadedObjecthkpSetupStabilizationAtom,
    0,
    sizeof(hkpSetupStabilizationAtom));

static const hkInternalClassMember hkpStiffSpringConstraintAtomClass_Members[] = {
    {"length", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpStiffSpringConstraintAtom, m_length), 0},
    {"maxLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpStiffSpringConstraintAtom, m_maxLength), 0},
};

const hkClass hkpStiffSpringConstraintAtomClass(
    "hkpStiffSpringConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpStiffSpringConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpStiffSpringConstraintAtomClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkpStiffSpringConstraintAtom::staticClass() {
    return hkpStiffSpringConstraintAtomClass;
}

static void finishLoadedObjecthkpStiffSpringConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpStiffSpringConstraintAtom(f);
}

static void cleanupLoadedObjecthkpStiffSpringConstraintAtom(void *p) {
    static_cast<hkpStiffSpringConstraintAtom *>(p)->~hkpStiffSpringConstraintAtom();
}

const hkTypeInfo hkpStiffSpringConstraintAtomTypeInfo(
    "hkpStiffSpringConstraintAtom",
    "!hkpStiffSpringConstraintAtom",
    finishLoadedObjecthkpStiffSpringConstraintAtom,
    cleanupLoadedObjecthkpStiffSpringConstraintAtom,
    0,
    sizeof(hkpStiffSpringConstraintAtom));

static const hkInternalClassMember hkpTwistLimitConstraintAtomClass_Members[] = {
    {"isEnabled", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTwistLimitConstraintAtom, m_isEnabled), 0},
    {"twistAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTwistLimitConstraintAtom, m_twistAxis), 0},
    {"refAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTwistLimitConstraintAtom, m_refAxis), 0},
    {"minAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTwistLimitConstraintAtom, m_minAngle), 0},
    {"maxAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTwistLimitConstraintAtom, m_maxAngle), 0},
    {"angularLimitsTauFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpTwistLimitConstraintAtom, m_angularLimitsTauFactor), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 12, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkpTwistLimitConstraintAtom, m_padding), 0},
};

namespace {
struct hkpTwistLimitConstraintAtom_DefaultStruct {
    int s_defaultOffsets[7];
    float m_angularLimitsTauFactor;
};
const hkpTwistLimitConstraintAtom_DefaultStruct hkpTwistLimitConstraintAtom_Default = {
    {-1, -1, -1, -1, -1, HK_OFFSET_OF(hkpTwistLimitConstraintAtom_DefaultStruct, m_angularLimitsTauFactor), -1},
    1.0f,
};
}  // namespace

const hkClass hkpTwistLimitConstraintAtomClass(
    "hkpTwistLimitConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpTwistLimitConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpTwistLimitConstraintAtomClass_Members),
    7,
    &hkpTwistLimitConstraintAtom_Default,
    0,
    0,
    0);

const hkClass &hkpTwistLimitConstraintAtom::staticClass() {
    return hkpTwistLimitConstraintAtomClass;
}

static void finishLoadedObjecthkpTwistLimitConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpTwistLimitConstraintAtom(f);
}

static void cleanupLoadedObjecthkpTwistLimitConstraintAtom(void *p) {
    static_cast<hkpTwistLimitConstraintAtom *>(p)->~hkpTwistLimitConstraintAtom();
}

const hkTypeInfo hkpTwistLimitConstraintAtomTypeInfo(
    "hkpTwistLimitConstraintAtom",
    "!hkpTwistLimitConstraintAtom",
    finishLoadedObjecthkpTwistLimitConstraintAtom,
    cleanupLoadedObjecthkpTwistLimitConstraintAtom,
    0,
    sizeof(hkpTwistLimitConstraintAtom));

static const hkInternalClassMember hkpWheelFrictionConstraintAtom_AxleClass_Members[] = {
    {"spinVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_spinVelocity), 0},
    {"sumVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_sumVelocity), 0},
    {"numWheels", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_numWheels), 0},
    {"wheelsSolved", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_wheelsSolved), 0},
    {"stepsSolved", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_stepsSolved), 0},
    {"invInertia", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_invInertia), 0},
    {"inertia", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_inertia), 0},
    {"impulseScaling", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_impulseScaling), 0},
    {"impulseMax", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_impulseMax), 0},
    {"isFixed", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_isFixed), 0},
    {"numWheelsOnGround", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom::Axle, m_numWheelsOnGround), 0},
};

const hkClass hkpWheelFrictionConstraintAtomAxleClass(
    "hkpWheelFrictionConstraintAtomAxle",
    0,
    sizeof(hkpWheelFrictionConstraintAtom::Axle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpWheelFrictionConstraintAtom_AxleClass_Members),
    11,
    0,
    0,
    0,
    0);

const hkClass &hkpWheelFrictionConstraintAtom::Axle::staticClass() {
    return hkpWheelFrictionConstraintAtomAxleClass;
}

static void finishLoadedObjecthkpWheelFrictionConstraintAtomAxle(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpWheelFrictionConstraintAtom::Axle(f);
}

static void cleanupLoadedObjecthkpWheelFrictionConstraintAtomAxle(void *p) {
    static_cast<hkpWheelFrictionConstraintAtom::Axle *>(p)->~Axle();
}

const hkTypeInfo hkpWheelFrictionConstraintAtomAxleTypeInfo(
    "hkpWheelFrictionConstraintAtomAxle",
    "!hkpWheelFrictionConstraintAtom::Axle",
    finishLoadedObjecthkpWheelFrictionConstraintAtomAxle,
    cleanupLoadedObjecthkpWheelFrictionConstraintAtomAxle,
    0,
    sizeof(hkpWheelFrictionConstraintAtom::Axle));

static const hkInternalClassMember hkpWheelFrictionConstraintAtomClass_Members[] = {
    {"isEnabled", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom, m_isEnabled), 0},
    {"forwardAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom, m_forwardAxis), 0},
    {"sideAxis", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom, m_sideAxis), 0},
    {"maxFrictionForce", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom, m_maxFrictionForce), 0},
    {"torque", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom, m_torque), 0},
    {"radius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom, m_radius), 0},
    {"frictionImpulse", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom, m_frictionImpulse), 0},
    {"slipImpulse", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 2, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom, m_slipImpulse), 0},
    {"axle", &hkpWheelFrictionConstraintAtomAxleClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintAtom, m_axle), 0},
};

const hkClass hkpWheelFrictionConstraintAtomClass(
    "hkpWheelFrictionConstraintAtom",
    &hkpConstraintAtomClass,
    sizeof(hkpWheelFrictionConstraintAtom),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpWheelFrictionConstraintAtomClass_Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hkpWheelFrictionConstraintAtom::staticClass() {
    return hkpWheelFrictionConstraintAtomClass;
}

static void finishLoadedObjecthkpWheelFrictionConstraintAtom(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpWheelFrictionConstraintAtom(f);
}

static void cleanupLoadedObjecthkpWheelFrictionConstraintAtom(void *p) {
    static_cast<hkpWheelFrictionConstraintAtom *>(p)->~hkpWheelFrictionConstraintAtom();
}

const hkTypeInfo hkpWheelFrictionConstraintAtomTypeInfo(
    "hkpWheelFrictionConstraintAtom",
    "!hkpWheelFrictionConstraintAtom",
    finishLoadedObjecthkpWheelFrictionConstraintAtom,
    cleanupLoadedObjecthkpWheelFrictionConstraintAtom,
    0,
    sizeof(hkpWheelFrictionConstraintAtom));
