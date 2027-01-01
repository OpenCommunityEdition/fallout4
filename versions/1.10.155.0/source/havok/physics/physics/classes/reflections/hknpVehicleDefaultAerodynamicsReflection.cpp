#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpvehicledefaultaerodynamics.h"

extern const hkClass hknpVehicleDefaultAerodynamicsClass;
extern const hkClass hknpVehicleAerodynamicsClass;
extern const hkTypeInfo hknpVehicleDefaultAerodynamicsTypeInfo;

static const hkInternalClassMember hknpVehicleDefaultAerodynamicsClass_Members[] = {
    {"airDensity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultAerodynamics, m_airDensity), 0},
    {"frontalArea", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultAerodynamics, m_frontalArea), 0},
    {"dragCoefficient", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultAerodynamics, m_dragCoefficient), 0},
    {"liftCoefficient", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultAerodynamics, m_liftCoefficient), 0},
    {"extraGravityws", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultAerodynamics, m_extraGravityws), 0},
};

const hkClass hknpVehicleDefaultAerodynamicsClass(
    "hknpVehicleDefaultAerodynamics",
    &hknpVehicleAerodynamicsClass,
    sizeof(hknpVehicleDefaultAerodynamics),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultAerodynamicsClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultAerodynamics::staticClass() {
    return hknpVehicleDefaultAerodynamicsClass;
}

static void finishLoadedObjecthknpVehicleDefaultAerodynamics(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleDefaultAerodynamics(f);
}

static void cleanupLoadedObjecthknpVehicleDefaultAerodynamics(void *p) {
    static_cast<hknpVehicleDefaultAerodynamics *>(p)->~hknpVehicleDefaultAerodynamics();
}

static const void *getVtablehknpVehicleDefaultAerodynamics() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleDefaultAerodynamics)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleDefaultAerodynamics(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDefaultAerodynamicsTypeInfo(
    "hknpVehicleDefaultAerodynamics",
    "!hknpVehicleDefaultAerodynamics",
    finishLoadedObjecthknpVehicleDefaultAerodynamics,
    cleanupLoadedObjecthknpVehicleDefaultAerodynamics,
    getVtablehknpVehicleDefaultAerodynamics(),
    sizeof(hknpVehicleDefaultAerodynamics));
