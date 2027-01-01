#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/suspension/hknpvehiclesuspension.h"

extern const hkClass hknpVehicleSuspensionSuspensionWheelParametersClass;
extern const hkClass hknpVehicleSuspensionClass;
extern const hkTypeInfo hknpVehicleSuspensionSuspensionWheelParametersTypeInfo;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassMember hknpVehicleSuspension_SuspensionWheelParametersClass_Members[] = {
    {"hardpointChassisSpace", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleSuspension::SuspensionWheelParameters, m_hardpointChassisSpace), 0},
    {"directionChassisSpace", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleSuspension::SuspensionWheelParameters, m_directionChassisSpace), 0},
    {"length", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleSuspension::SuspensionWheelParameters, m_length), 0},
};

const hkClass hknpVehicleSuspensionSuspensionWheelParametersClass(
    "hknpVehicleSuspensionSuspensionWheelParameters",
    0,
    sizeof(hknpVehicleSuspension::SuspensionWheelParameters),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleSuspension_SuspensionWheelParametersClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleSuspension::SuspensionWheelParameters::staticClass() {
    return hknpVehicleSuspensionSuspensionWheelParametersClass;
}

static void cleanupLoadedObjecthknpVehicleSuspensionSuspensionWheelParameters(void *p) {
    static_cast<hknpVehicleSuspension::SuspensionWheelParameters *>(p)->~SuspensionWheelParameters();
}

const hkTypeInfo hknpVehicleSuspensionSuspensionWheelParametersTypeInfo(
    "hknpVehicleSuspensionSuspensionWheelParameters",
    "!hknpVehicleSuspension::SuspensionWheelParameters",
    0,
    cleanupLoadedObjecthknpVehicleSuspensionSuspensionWheelParameters,
    0,
    sizeof(hknpVehicleSuspension::SuspensionWheelParameters));

static const hkInternalClassMember hknpVehicleSuspensionClass_Members[] = {
    {"wheelParams", &hknpVehicleSuspensionSuspensionWheelParametersClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpVehicleSuspension, m_wheelParams), 0},
};

const hkClass hknpVehicleSuspensionClass(
    "hknpVehicleSuspension",
    &hkReferencedObjectClass,
    sizeof(hknpVehicleSuspension),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleSuspensionClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleSuspension::staticClass() {
    return hknpVehicleSuspensionClass;
}
