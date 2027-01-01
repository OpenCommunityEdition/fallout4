#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"

extern const hkClass hknpVehicleInstanceWheelInfoClass;
extern const hkClass hknpVehicleInstanceClass;
extern const hkClass hkContactPointClass;
extern const hkTypeInfo hknpVehicleInstanceWheelInfoTypeInfo;
extern const hkClass hknpVehicleDataClass;
extern const hkClass hknpVehicleDriverInputClass;
extern const hkClass hknpVehicleSteeringClass;
extern const hkClass hknpVehicleEngineClass;
extern const hkClass hknpVehicleTransmissionClass;
extern const hkClass hknpVehicleBrakeClass;
extern const hkClass hknpVehicleSuspensionClass;
extern const hkClass hknpVehicleAerodynamicsClass;
extern const hkClass hknpVehicleWheelCollideClass;
extern const hkClass hknpTyremarksInfoClass;
extern const hkClass hknpVehicleVelocityDamperClass;
extern const hkClass hkpVehicleFrictionStatusClass;
extern const hkClass hknpVehicleDriverInputStatusClass;
extern const hkClass hknpUnaryActionClass;
extern const hkTypeInfo hknpVehicleInstanceTypeInfo;

static const hkInternalClassMember hknpVehicleInstance_WheelInfoClass_Members[] = {
    {"contactPoint", &hkContactPointClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_contactPoint), 0},
    {"contactFriction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_contactFriction), 0},
    {"contactBodyId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_contactBodyId), 0},
    {"contactShapeKey", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_contactShapeKey), 0},
    {"hardPointWs", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_hardPointWs), 0},
    {"rayEndPointWs", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_rayEndPointWs), 0},
    {"currentSuspensionLength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_currentSuspensionLength), 0},
    {"suspensionDirectionWs", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_suspensionDirectionWs), 0},
    {"spinAxisChassisSpace", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_spinAxisChassisSpace), 0},
    {"spinAxisWs", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_spinAxisWs), 0},
    {"steeringOrientationChassisSpace", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_steeringOrientationChassisSpace), 0},
    {"spinVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_spinVelocity), 0},
    {"noSlipIdealSpinVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_noSlipIdealSpinVelocity), 0},
    {"spinAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_spinAngle), 0},
    {"skidEnergyDensity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_skidEnergyDensity), 0},
    {"sideForce", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_sideForce), 0},
    {"forwardSlipVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_forwardSlipVelocity), 0},
    {"sideSlipVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance::WheelInfo, m_sideSlipVelocity), 0},
};

const hkClass hknpVehicleInstanceWheelInfoClass(
    "hknpVehicleInstanceWheelInfo",
    0,
    sizeof(hknpVehicleInstance::WheelInfo),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleInstance_WheelInfoClass_Members),
    18,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleInstance::WheelInfo::staticClass() {
    return hknpVehicleInstanceWheelInfoClass;
}

static void cleanupLoadedObjecthknpVehicleInstanceWheelInfo(void *p) {
    static_cast<hknpVehicleInstance::WheelInfo *>(p)->~WheelInfo();
}

const hkTypeInfo hknpVehicleInstanceWheelInfoTypeInfo(
    "hknpVehicleInstanceWheelInfo",
    "!hknpVehicleInstance::WheelInfo",
    0,
    cleanupLoadedObjecthknpVehicleInstanceWheelInfo,
    0,
    sizeof(hknpVehicleInstance::WheelInfo));

static const hkInternalClassMember hknpVehicleInstanceClass_Members[] = {
    {"world", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpVehicleInstance, m_world), 0},
    {"data", &hknpVehicleDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_data), 0},
    {"driverInput", &hknpVehicleDriverInputClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_driverInput), 0},
    {"steering", &hknpVehicleSteeringClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_steering), 0},
    {"engine", &hknpVehicleEngineClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_engine), 0},
    {"transmission", &hknpVehicleTransmissionClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_transmission), 0},
    {"brake", &hknpVehicleBrakeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_brake), 0},
    {"suspension", &hknpVehicleSuspensionClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_suspension), 0},
    {"aerodynamics", &hknpVehicleAerodynamicsClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_aerodynamics), 0},
    {"wheelCollide", &hknpVehicleWheelCollideClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_wheelCollide), 0},
    {"tyreMarks", &hknpTyremarksInfoClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_tyreMarks), 0},
    {"velocityDamper", &hknpVehicleVelocityDamperClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_velocityDamper), 0},
    {"wheelsInfo", &hknpVehicleInstanceWheelInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_wheelsInfo), 0},
    {"frictionStatus", &hkpVehicleFrictionStatusClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_frictionStatus), 0},
    {"deviceStatus", &hknpVehicleDriverInputStatusClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_deviceStatus), 0},
    {"isFixed", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_BOOL, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_isFixed), 0},
    {"wheelsTimeSinceMaxPedalInput", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_wheelsTimeSinceMaxPedalInput), 0},
    {"tryingToReverse", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_tryingToReverse), 0},
    {"torque", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_torque), 0},
    {"rpm", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_rpm), 0},
    {"mainSteeringAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_mainSteeringAngle), 0},
    {"mainSteeringAngleAssumingNoReduction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_mainSteeringAngleAssumingNoReduction), 0},
    {"wheelsSteeringAngle", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_wheelsSteeringAngle), 0},
    {"isReversing", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_isReversing), 0},
    {"currentGear", 0, 0, hkClassMember::TYPE_INT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_currentGear), 0},
    {"delayed", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_delayed), 0},
    {"clutchDelayCountdown", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleInstance, m_clutchDelayCountdown), 0},
};

const hkClass hknpVehicleInstanceClass(
    "hknpVehicleInstance",
    &hknpUnaryActionClass,
    sizeof(hknpVehicleInstance),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleInstanceClass_Members),
    27,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleInstance::staticClass() {
    return hknpVehicleInstanceClass;
}

static void cleanupLoadedObjecthknpVehicleInstance(void *p) {
    static_cast<hknpVehicleInstance *>(p)->~hknpVehicleInstance();
}

static const void *getVtablehknpVehicleInstance() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleInstance)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleInstance(f);
    return u.pointer;
}

static void finishLoadedObjecthknpVehicleInstance(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleInstance(f);
}

const hkTypeInfo hknpVehicleInstanceTypeInfo(
    "hknpVehicleInstance",
    "!hknpVehicleInstance",
    finishLoadedObjecthknpVehicleInstance,
    cleanupLoadedObjecthknpVehicleInstance,
    getVtablehknpVehicleInstance(),
    sizeof(hknpVehicleInstance));
