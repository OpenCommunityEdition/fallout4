#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpvehicleraycastwheelcollide.h"

extern const hkClass hknpVehicleRayCastWheelCollideClass;
extern const hkClass hknpVehicleWheelCollideClass;
extern const hkTypeInfo hknpVehicleRayCastWheelCollideTypeInfo;

const hkClass hknpVehicleRayCastWheelCollideClass(
    "hknpVehicleRayCastWheelCollide",
    &hknpVehicleWheelCollideClass,
    sizeof(hknpVehicleRayCastWheelCollide),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    1);

const hkClass &hknpVehicleRayCastWheelCollide::staticClass() {
    return hknpVehicleRayCastWheelCollideClass;
}

static void cleanupLoadedObjecthknpVehicleRayCastWheelCollide(void *p) {
    static_cast<hknpVehicleRayCastWheelCollide *>(p)->~hknpVehicleRayCastWheelCollide();
}

static const void *getVtablehknpVehicleRayCastWheelCollide() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleRayCastWheelCollide)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleRayCastWheelCollide(f);
    return u.pointer;
}

static void finishLoadedObjecthknpVehicleRayCastWheelCollide(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleRayCastWheelCollide(f);
}

const hkTypeInfo hknpVehicleRayCastWheelCollideTypeInfo(
    "hknpVehicleRayCastWheelCollide",
    "!hknpVehicleRayCastWheelCollide",
    finishLoadedObjecthknpVehicleRayCastWheelCollide,
    cleanupLoadedObjecthknpVehicleRayCastWheelCollide,
    getVtablehknpVehicleRayCastWheelCollide(),
    sizeof(hknpVehicleRayCastWheelCollide));
