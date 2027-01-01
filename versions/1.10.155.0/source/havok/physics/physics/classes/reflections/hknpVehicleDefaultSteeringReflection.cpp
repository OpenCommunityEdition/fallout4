#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/steering/default/hknpvehicledefaultsteering.h"

extern const hkClass hknpVehicleDefaultSteeringClass;
extern const hkClass hknpVehicleSteeringClass;
extern const hkTypeInfo hknpVehicleDefaultSteeringTypeInfo;

static const hkInternalClassMember hknpVehicleDefaultSteeringClass_Members[] = {
    {"maxSteeringAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultSteering, m_maxSteeringAngle), 0},
    {"maxSpeedFullSteeringAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultSteering, m_maxSpeedFullSteeringAngle), 0},
    {"doesWheelSteer", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_BOOL, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultSteering, m_doesWheelSteer), 0},
};

const hkClass hknpVehicleDefaultSteeringClass(
    "hknpVehicleDefaultSteering",
    &hknpVehicleSteeringClass,
    sizeof(hknpVehicleDefaultSteering),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultSteeringClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultSteering::staticClass() {
    return hknpVehicleDefaultSteeringClass;
}

static void finishLoadedObjecthknpVehicleDefaultSteering(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleDefaultSteering(f);
}

static void cleanupLoadedObjecthknpVehicleDefaultSteering(void *p) {
    static_cast<hknpVehicleDefaultSteering *>(p)->~hknpVehicleDefaultSteering();
}

static const void *getVtablehknpVehicleDefaultSteering() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleDefaultSteering)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleDefaultSteering(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDefaultSteeringTypeInfo(
    "hknpVehicleDefaultSteering",
    "!hknpVehicleDefaultSteering",
    finishLoadedObjecthknpVehicleDefaultSteering,
    cleanupLoadedObjecthknpVehicleDefaultSteering,
    getVtablehknpVehicleDefaultSteering(),
    sizeof(hknpVehicleDefaultSteering));
