#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/transmission/default/hknpvehicledefaulttransmission.h"

extern const hkClass hknpVehicleDefaultTransmissionClass;
extern const hkClass hknpVehicleTransmissionClass;
extern const hkTypeInfo hknpVehicleDefaultTransmissionTypeInfo;

static const hkInternalClassMember hknpVehicleDefaultTransmissionClass_Members[] = {
    {"downshiftRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultTransmission, m_downshiftRPM), 0},
    {"upshiftRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultTransmission, m_upshiftRPM), 0},
    {"primaryTransmissionRatio", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultTransmission, m_primaryTransmissionRatio), 0},
    {"clutchDelayTime", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultTransmission, m_clutchDelayTime), 0},
    {"reverseGearRatio", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultTransmission, m_reverseGearRatio), 0},
    {"gearsRatio", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultTransmission, m_gearsRatio), 0},
    {"wheelsTorqueRatio", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultTransmission, m_wheelsTorqueRatio), 0},
};

const hkClass hknpVehicleDefaultTransmissionClass(
    "hknpVehicleDefaultTransmission",
    &hknpVehicleTransmissionClass,
    sizeof(hknpVehicleDefaultTransmission),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultTransmissionClass_Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultTransmission::staticClass() {
    return hknpVehicleDefaultTransmissionClass;
}

static void finishLoadedObjecthknpVehicleDefaultTransmission(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleDefaultTransmission(f);
}

static void cleanupLoadedObjecthknpVehicleDefaultTransmission(void *p) {
    static_cast<hknpVehicleDefaultTransmission *>(p)->~hknpVehicleDefaultTransmission();
}

static const void *getVtablehknpVehicleDefaultTransmission() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleDefaultTransmission)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleDefaultTransmission(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDefaultTransmissionTypeInfo(
    "hknpVehicleDefaultTransmission",
    "!hknpVehicleDefaultTransmission",
    finishLoadedObjecthknpVehicleDefaultTransmission,
    cleanupLoadedObjecthknpVehicleDefaultTransmission,
    getVtablehknpVehicleDefaultTransmission(),
    sizeof(hknpVehicleDefaultTransmission));
