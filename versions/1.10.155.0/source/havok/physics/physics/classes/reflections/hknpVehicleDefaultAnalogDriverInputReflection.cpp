#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/default/hknpvehicledefaultanalogdriverinput.h"

extern const hkClass hknpVehicleDriverInputAnalogStatusClass;
extern const hkClass hknpVehicleDefaultAnalogDriverInputClass;
extern const hkClass hknpVehicleDriverInputClass;
extern const hkTypeInfo hknpVehicleDefaultAnalogDriverInputTypeInfo;
extern const hkClass hknpVehicleDriverInputStatusClass;
extern const hkTypeInfo hknpVehicleDriverInputAnalogStatusTypeInfo;

static const hkInternalClassMember hknpVehicleDefaultAnalogDriverInputClass_Members[] = {
    {"slopeChangePointX", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultAnalogDriverInput, m_slopeChangePointX), 0},
    {"initialSlope", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultAnalogDriverInput, m_initialSlope), 0},
    {"deadZone", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultAnalogDriverInput, m_deadZone), 0},
    {"autoReverse", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultAnalogDriverInput, m_autoReverse), 0},
};

const hkClass hknpVehicleDefaultAnalogDriverInputClass(
    "hknpVehicleDefaultAnalogDriverInput",
    &hknpVehicleDriverInputClass,
    sizeof(hknpVehicleDefaultAnalogDriverInput),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultAnalogDriverInputClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultAnalogDriverInput::staticClass() {
    return hknpVehicleDefaultAnalogDriverInputClass;
}

static void finishLoadedObjecthknpVehicleDefaultAnalogDriverInput(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleDefaultAnalogDriverInput(f);
}

static void cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput(void *p) {
    static_cast<hknpVehicleDefaultAnalogDriverInput *>(p)->~hknpVehicleDefaultAnalogDriverInput();
}

static const void *getVtablehknpVehicleDefaultAnalogDriverInput() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleDefaultAnalogDriverInput)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleDefaultAnalogDriverInput(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDefaultAnalogDriverInputTypeInfo(
    "hknpVehicleDefaultAnalogDriverInput",
    "!hknpVehicleDefaultAnalogDriverInput",
    finishLoadedObjecthknpVehicleDefaultAnalogDriverInput,
    cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput,
    getVtablehknpVehicleDefaultAnalogDriverInput(),
    sizeof(hknpVehicleDefaultAnalogDriverInput));

static const hkInternalClassMember hknpVehicleDriverInputAnalogStatusClass_Members[] = {
    {"positionX", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDriverInputAnalogStatus, m_positionX), 0},
    {"positionY", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDriverInputAnalogStatus, m_positionY), 0},
    {"handbrakeButtonPressed", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDriverInputAnalogStatus, m_handbrakeButtonPressed), 0},
    {"reverseButtonPressed", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDriverInputAnalogStatus, m_reverseButtonPressed), 0},
};

const hkClass hknpVehicleDriverInputAnalogStatusClass(
    "hknpVehicleDriverInputAnalogStatus",
    &hknpVehicleDriverInputStatusClass,
    sizeof(hknpVehicleDriverInputAnalogStatus),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDriverInputAnalogStatusClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDriverInputAnalogStatus::staticClass() {
    return hknpVehicleDriverInputAnalogStatusClass;
}

static void finishLoadedObjecthknpVehicleDriverInputAnalogStatus(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleDriverInputAnalogStatus(f);
}

static void cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus(void *p) {
    static_cast<hknpVehicleDriverInputAnalogStatus *>(p)->~hknpVehicleDriverInputAnalogStatus();
}

static const void *getVtablehknpVehicleDriverInputAnalogStatus() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleDriverInputAnalogStatus)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleDriverInputAnalogStatus(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDriverInputAnalogStatusTypeInfo(
    "hknpVehicleDriverInputAnalogStatus",
    "!hknpVehicleDriverInputAnalogStatus",
    finishLoadedObjecthknpVehicleDriverInputAnalogStatus,
    cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus,
    getVtablehknpVehicleDriverInputAnalogStatus(),
    sizeof(hknpVehicleDriverInputAnalogStatus));
