#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/extensions/vehicle/engine/default/hknpvehicledefaultengine.h"

extern const hkClass hknpVehicleDefaultEngineClass;
extern const hkClass hknpVehicleEngineClass;
extern const hkTypeInfo hknpVehicleDefaultEngineTypeInfo;

static const hkInternalClassMember hknpVehicleDefaultEngineClass_Members[] = {
    {"minRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_minRPM), 0},
    {"optRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_optRPM), 0},
    {"maxRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_maxRPM), 0},
    {"maxTorque", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_maxTorque), 0},
    {"torqueFactorAtMinRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_torqueFactorAtMinRPM), 0},
    {"torqueFactorAtMaxRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_torqueFactorAtMaxRPM), 0},
    {"resistanceFactorAtMinRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_resistanceFactorAtMinRPM), 0},
    {"resistanceFactorAtOptRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_resistanceFactorAtOptRPM), 0},
    {"resistanceFactorAtMaxRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_resistanceFactorAtMaxRPM), 0},
    {"clutchSlipRPM", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpVehicleDefaultEngine, m_clutchSlipRPM), 0},
};

const hkClass hknpVehicleDefaultEngineClass(
    "hknpVehicleDefaultEngine",
    &hknpVehicleEngineClass,
    sizeof(hknpVehicleDefaultEngine),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpVehicleDefaultEngineClass_Members),
    10,
    0,
    0,
    0,
    0);

const hkClass &hknpVehicleDefaultEngine::staticClass() {
    return hknpVehicleDefaultEngineClass;
}

static void finishLoadedObjecthknpVehicleDefaultEngine(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpVehicleDefaultEngine(f);
}

static void cleanupLoadedObjecthknpVehicleDefaultEngine(void *p) {
    static_cast<hknpVehicleDefaultEngine *>(p)->~hknpVehicleDefaultEngine();
}

static const void *getVtablehknpVehicleDefaultEngine() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpVehicleDefaultEngine)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpVehicleDefaultEngine(f);
    return u.pointer;
}

const hkTypeInfo hknpVehicleDefaultEngineTypeInfo(
    "hknpVehicleDefaultEngine",
    "!hknpVehicleDefaultEngine",
    finishLoadedObjecthknpVehicleDefaultEngine,
    cleanupLoadedObjecthknpVehicleDefaultEngine,
    getVtablehknpVehicleDefaultEngine(),
    sizeof(hknpVehicleDefaultEngine));
