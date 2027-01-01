#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/suspension/default/hknpvehicledefaultsuspension.h"

extern const hkClass hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass;
extern const hkClass hknpVehicleDefaultSuspensionClass;
extern const hkTypeInfo hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersTypeInfo;
extern const hkClass hknpVehicleSuspensionClass;
extern const hkTypeInfo hknpVehicleDefaultSuspensionTypeInfo;

static const hkInternalClassMember hknpVehicleDefaultSuspension_WheelSpringSuspensionParametersClass_Members[] = {
    {"strength", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters, m_strength), 0},
    {"dampingCompression", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters, m_dampingCompression), 0},
    {"dampingRelaxation", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters, m_dampingRelaxation), 0},
};

const hkClass hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass(
    "hknpVehicleDefaultSuspensionWheelSpringSuspensionParameters",
    0,
    sizeof(hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultSuspension_WheelSpringSuspensionParametersClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters::staticClass() {
    return hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass;
}

static void cleanupLoadedObjecthknpVehicleDefaultSuspensionWheelSpringSuspensionParameters(void *p) {
    static_cast<hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters *>(p)->~WheelSpringSuspensionParameters();
}

const hkTypeInfo hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersTypeInfo(
    "hknpVehicleDefaultSuspensionWheelSpringSuspensionParameters",
    "!hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters",
    0,
    cleanupLoadedObjecthknpVehicleDefaultSuspensionWheelSpringSuspensionParameters,
    0,
    sizeof(hknpVehicleDefaultSuspension::WheelSpringSuspensionParameters));

static const hkInternalClassMember hknpVehicleDefaultSuspensionClass_Members[] = {
    {"wheelSpringParams", &hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultSuspension, m_wheelSpringParams), 0},
};

const hkClass hknpVehicleDefaultSuspensionClass(
    "hknpVehicleDefaultSuspension",
    &hknpVehicleSuspensionClass,
    sizeof(hknpVehicleDefaultSuspension),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultSuspensionClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultSuspension::staticClass() {
    return hknpVehicleDefaultSuspensionClass;
}

static void finishLoadedObjecthknpVehicleDefaultSuspension(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleDefaultSuspension(f);
}

static void cleanupLoadedObjecthknpVehicleDefaultSuspension(void *p) {
    static_cast<hknpVehicleDefaultSuspension *>(p)->~hknpVehicleDefaultSuspension();
}

static const void *getVtablehknpVehicleDefaultSuspension() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleDefaultSuspension)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleDefaultSuspension(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDefaultSuspensionTypeInfo(
    "hknpVehicleDefaultSuspension",
    "!hknpVehicleDefaultSuspension",
    finishLoadedObjecthknpVehicleDefaultSuspension,
    cleanupLoadedObjecthknpVehicleDefaultSuspension,
    getVtablehknpVehicleDefaultSuspension(),
    sizeof(hknpVehicleDefaultSuspension));
