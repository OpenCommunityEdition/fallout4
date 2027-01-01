#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/brake/default/hknpvehicledefaultbrake.h"

extern const hkClass hknpVehicleDefaultBrakeWheelBrakingPropertiesClass;
extern const hkClass hknpVehicleDefaultBrakeClass;
extern const hkTypeInfo hknpVehicleDefaultBrakeWheelBrakingPropertiesTypeInfo;
extern const hkClass hknpVehicleBrakeClass;
extern const hkTypeInfo hknpVehicleDefaultBrakeTypeInfo;

static const hkInternalClassMember hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members[] = {
    {"maxBreakingTorque", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultBrake::WheelBrakingProperties, m_maxBreakingTorque), 0},
    {"minPedalInputToBlock", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultBrake::WheelBrakingProperties, m_minPedalInputToBlock), 0},
    {"isConnectedToHandbrake", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultBrake::WheelBrakingProperties, m_isConnectedToHandbrake), 0},
};

const hkClass hknpVehicleDefaultBrakeWheelBrakingPropertiesClass(
    "hknpVehicleDefaultBrakeWheelBrakingProperties",
    0,
    sizeof(hknpVehicleDefaultBrake::WheelBrakingProperties),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultBrake::WheelBrakingProperties::staticClass() {
    return hknpVehicleDefaultBrakeWheelBrakingPropertiesClass;
}

static void cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties(void *p) {
    static_cast<hknpVehicleDefaultBrake::WheelBrakingProperties *>(p)->~WheelBrakingProperties();
}

const hkTypeInfo hknpVehicleDefaultBrakeWheelBrakingPropertiesTypeInfo(
    "hknpVehicleDefaultBrakeWheelBrakingProperties",
    "!hknpVehicleDefaultBrake::WheelBrakingProperties",
    0,
    cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties,
    0,
    sizeof(hknpVehicleDefaultBrake::WheelBrakingProperties));

static const hkInternalClassMember hknpVehicleDefaultBrakeClass_Members[] = {
    {"wheelBrakingProperties", &hknpVehicleDefaultBrakeWheelBrakingPropertiesClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultBrake, m_wheelBrakingProperties), 0},
    {"wheelsMinTimeToBlock", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultBrake, m_wheelsMinTimeToBlock), 0},
};

const hkClass hknpVehicleDefaultBrakeClass(
    "hknpVehicleDefaultBrake",
    &hknpVehicleBrakeClass,
    sizeof(hknpVehicleDefaultBrake),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultBrakeClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultBrake::staticClass() {
    return hknpVehicleDefaultBrakeClass;
}

static void finishLoadedObjecthknpVehicleDefaultBrake(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleDefaultBrake(f);
}

static void cleanupLoadedObjecthknpVehicleDefaultBrake(void *p) {
    static_cast<hknpVehicleDefaultBrake *>(p)->~hknpVehicleDefaultBrake();
}

static const void *getVtablehknpVehicleDefaultBrake() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleDefaultBrake)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleDefaultBrake(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDefaultBrakeTypeInfo(
    "hknpVehicleDefaultBrake",
    "!hknpVehicleDefaultBrake",
    finishLoadedObjecthknpVehicleDefaultBrake,
    cleanupLoadedObjecthknpVehicleDefaultBrake,
    getVtablehknpVehicleDefaultBrake(),
    sizeof(hknpVehicleDefaultBrake));
