#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpvehiclelinearcastwheelcollide.h"

extern const hkClass hknpVehicleLinearCastWheelCollideWheelStateClass;
extern const hkClass hknpVehicleLinearCastWheelCollideClass;
extern const hkClass hkAabbClass;
extern const hkClass hknpShapeClass;
extern const hkTypeInfo hknpVehicleLinearCastWheelCollideWheelStateTypeInfo;
extern const hkClass hknpVehicleWheelCollideClass;
extern const hkTypeInfo hknpVehicleLinearCastWheelCollideTypeInfo;

static const hkInternalClassMember hknpVehicleLinearCastWheelCollide_WheelStateClass_Members[] = {
    {"aabb", &hkAabbClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleLinearCastWheelCollide::WheelState, m_aabb), 0},
    {"shape", &hknpShapeClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleLinearCastWheelCollide::WheelState, m_shape), 0},
    {"transform", 0, 0, hkClassMember::TYPE_TRANSFORM, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleLinearCastWheelCollide::WheelState, m_transform), 0},
    {"to", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleLinearCastWheelCollide::WheelState, m_to), 0},
};

const hkClass hknpVehicleLinearCastWheelCollideWheelStateClass(
    "hknpVehicleLinearCastWheelCollideWheelState",
    0,
    sizeof(hknpVehicleLinearCastWheelCollide::WheelState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleLinearCastWheelCollide_WheelStateClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleLinearCastWheelCollide::WheelState::staticClass() {
    return hknpVehicleLinearCastWheelCollideWheelStateClass;
}

static void cleanupLoadedObjecthknpVehicleLinearCastWheelCollideWheelState(void *p) {
    static_cast<hknpVehicleLinearCastWheelCollide::WheelState *>(p)->~WheelState();
}

const hkTypeInfo hknpVehicleLinearCastWheelCollideWheelStateTypeInfo(
    "hknpVehicleLinearCastWheelCollideWheelState",
    "!hknpVehicleLinearCastWheelCollide::WheelState",
    0,
    cleanupLoadedObjecthknpVehicleLinearCastWheelCollideWheelState,
    0,
    sizeof(hknpVehicleLinearCastWheelCollide::WheelState));

static const hkInternalClassMember hknpVehicleLinearCastWheelCollideClass_Members[] = {
    {"wheelStates", &hknpVehicleLinearCastWheelCollideWheelStateClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleLinearCastWheelCollide, m_wheelStates), 0},
    {"maxExtraPenetration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleLinearCastWheelCollide, m_maxExtraPenetration), 0},
    {"startPointTolerance", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleLinearCastWheelCollide, m_startPointTolerance), 0},
    {"chassisBody", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleLinearCastWheelCollide, m_chassisBody), 0},
};

const hkClass hknpVehicleLinearCastWheelCollideClass(
    "hknpVehicleLinearCastWheelCollide",
    &hknpVehicleWheelCollideClass,
    sizeof(hknpVehicleLinearCastWheelCollide),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleLinearCastWheelCollideClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleLinearCastWheelCollide::staticClass() {
    return hknpVehicleLinearCastWheelCollideClass;
}

static void cleanupLoadedObjecthknpVehicleLinearCastWheelCollide(void *p) {
    static_cast<hknpVehicleLinearCastWheelCollide *>(p)->~hknpVehicleLinearCastWheelCollide();
}

static const void *getVtablehknpVehicleLinearCastWheelCollide() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleLinearCastWheelCollide)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleLinearCastWheelCollide(f);
    return u.pointer;
}

static void finishLoadedObjecthknpVehicleLinearCastWheelCollide(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleLinearCastWheelCollide(f);
}

const hkTypeInfo hknpVehicleLinearCastWheelCollideTypeInfo(
    "hknpVehicleLinearCastWheelCollide",
    "!hknpVehicleLinearCastWheelCollide",
    finishLoadedObjecthknpVehicleLinearCastWheelCollide,
    cleanupLoadedObjecthknpVehicleLinearCastWheelCollide,
    getVtablehknpVehicleLinearCastWheelCollide(),
    sizeof(hknpVehicleLinearCastWheelCollide));
