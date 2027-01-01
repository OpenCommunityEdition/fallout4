#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/velocitydamper/default/hknpvehicledefaultvelocitydamper.h"

extern const hkClass hknpVehicleDefaultVelocityDamperClass;
extern const hkClass hknpVehicleVelocityDamperClass;
extern const hkTypeInfo hknpVehicleDefaultVelocityDamperTypeInfo;

static const hkInternalClassMember hknpVehicleDefaultVelocityDamperClass_Members[] = {
    {"normalSpinDamping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultVelocityDamper, m_normalSpinDamping), 0},
    {"collisionSpinDamping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultVelocityDamper, m_collisionSpinDamping), 0},
    {"collisionThreshold", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultVelocityDamper, m_collisionThreshold), 0},
};

const hkClass hknpVehicleDefaultVelocityDamperClass(
    "hknpVehicleDefaultVelocityDamper",
    &hknpVehicleVelocityDamperClass,
    sizeof(hknpVehicleDefaultVelocityDamper),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultVelocityDamperClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultVelocityDamper::staticClass() {
    return hknpVehicleDefaultVelocityDamperClass;
}

static void finishLoadedObjecthknpVehicleDefaultVelocityDamper(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleDefaultVelocityDamper(f);
}

static void cleanupLoadedObjecthknpVehicleDefaultVelocityDamper(void *p) {
    static_cast<hknpVehicleDefaultVelocityDamper *>(p)->~hknpVehicleDefaultVelocityDamper();
}

static const void *getVtablehknpVehicleDefaultVelocityDamper() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleDefaultVelocityDamper)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleDefaultVelocityDamper(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDefaultVelocityDamperTypeInfo(
    "hknpVehicleDefaultVelocityDamper",
    "!hknpVehicleDefaultVelocityDamper",
    finishLoadedObjecthknpVehicleDefaultVelocityDamper,
    cleanupLoadedObjecthknpVehicleDefaultVelocityDamper,
    getVtablehknpVehicleDefaultVelocityDamper(),
    sizeof(hknpVehicleDefaultVelocityDamper));
