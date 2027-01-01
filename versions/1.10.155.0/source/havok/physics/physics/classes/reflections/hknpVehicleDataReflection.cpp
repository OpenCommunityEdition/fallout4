#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicledata.h"

extern const hkClass hknpVehicleDataWheelComponentParamsClass;
extern const hkClass hknpVehicleDataClass;
extern const hkTypeInfo hknpVehicleDataWheelComponentParamsTypeInfo;
extern const hkClass hkpVehicleFrictionDescriptionClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpVehicleDataTypeInfo;

static const hkInternalClassMember hknpVehicleData_WheelComponentParamsClass_Members[] = {
    {"radius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_radius), 0},
    {"mass", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_mass), 0},
    {"width", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_width), 0},
    {"friction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_friction), 0},
    {"viscosityFriction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_viscosityFriction), 0},
    {"maxFriction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_maxFriction), 0},
    {"slipAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_slipAngle), 0},
    {"forceFeedbackMultiplier", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_forceFeedbackMultiplier), 0},
    {"maxContactBodyAcceleration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_maxContactBodyAcceleration), 0},
    {"axle", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData::WheelComponentParams, m_axle), 0},
};

const hkClass hknpVehicleDataWheelComponentParamsClass(
    "hknpVehicleDataWheelComponentParams",
    0,
    sizeof(hknpVehicleData::WheelComponentParams),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleData_WheelComponentParamsClass_Members),
    10,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleData::WheelComponentParams::staticClass() {
    return hknpVehicleDataWheelComponentParamsClass;
}

static void cleanupLoadedObjecthknpVehicleDataWheelComponentParams(void *p) {
    static_cast<hknpVehicleData::WheelComponentParams *>(p)->~WheelComponentParams();
}

const hkTypeInfo hknpVehicleDataWheelComponentParamsTypeInfo(
    "hknpVehicleDataWheelComponentParams",
    "!hknpVehicleData::WheelComponentParams",
    0,
    cleanupLoadedObjecthknpVehicleDataWheelComponentParams,
    0,
    sizeof(hknpVehicleData::WheelComponentParams));

static const hkInternalClassMember hknpVehicleDataClass_Members[] = {
    {"gravity", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_gravity), 0},
    {"numWheels", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_numWheels), 0},
    {"chassisOrientation", 0, 0, hkClassMember::TYPE_ROTATION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_chassisOrientation), 0},
    {"torqueRollFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_torqueRollFactor), 0},
    {"torquePitchFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_torquePitchFactor), 0},
    {"torqueYawFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_torqueYawFactor), 0},
    {"extraTorqueFactor", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_extraTorqueFactor), 0},
    {"maxVelocityForPositionalFriction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_maxVelocityForPositionalFriction), 0},
    {"chassisUnitInertiaYaw", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_chassisUnitInertiaYaw), 0},
    {"chassisUnitInertiaRoll", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_chassisUnitInertiaRoll), 0},
    {"chassisUnitInertiaPitch", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_chassisUnitInertiaPitch), 0},
    {"frictionEqualizer", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_frictionEqualizer), 0},
    {"normalClippingAngleCos", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_normalClippingAngleCos), 0},
    {"maxFrictionSolverMassRatio", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_maxFrictionSolverMassRatio), 0},
    {"wheelParams", &hknpVehicleDataWheelComponentParamsClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_wheelParams), 0},
    {"numWheelsPerAxle", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_numWheelsPerAxle), 0},
    {"frictionDescription", &hkpVehicleFrictionDescriptionClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_frictionDescription), 0},
    {"chassisFrictionInertiaInvDiag", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_chassisFrictionInertiaInvDiag), 0},
    {"alreadyInitialised", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleData, m_alreadyInitialised), 0},
};

namespace {
struct hknpVehicleData_DefaultStruct {
    int s_defaultOffsets[19];
    float m_maxFrictionSolverMassRatio;
};
const hknpVehicleData_DefaultStruct hknpVehicleData_Default = {
    {
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, HK_OFFSET_OF(hknpVehicleData_DefaultStruct,
        m_maxFrictionSolverMassRatio), -1, -1, -1, -1, -1
    },
    30.0f,
};
}  // namespace

const hkClass hknpVehicleDataClass(
    "hknpVehicleData",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDataClass_Members),
    19,
    &hknpVehicleData_Default,
    0,
    0,
    0);

const hkClass &hknpVehicleData::staticClass() {
    return hknpVehicleDataClass;
}

static void finishLoadedObjecthknpVehicleData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleData(f);
}

static void cleanupLoadedObjecthknpVehicleData(void *p) {
    static_cast<hknpVehicleData *>(p)->~hknpVehicleData();
}

static const void *getVtablehknpVehicleData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleData(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDataTypeInfo(
    "hknpVehicleData",
    "!hknpVehicleData",
    finishLoadedObjecthknpVehicleData,
    cleanupLoadedObjecthknpVehicleData,
    getVtablehknpVehicleData(),
    sizeof(hknpVehicleData));
