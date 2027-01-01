#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"

extern const hkClass hkbWorldEnumsClass;
extern const hkTypeInfo hkbWorldEnumsTypeInfo;

static const hkInternalClassEnumItem hkbWorldEnumsSimulationStateEnumItems[] = {
    {0, "SIMULATION_STATE_PLAY"},
    {1, "SIMULATION_STATE_PAUSE"},
    {2, "SIMULATION_STATE_STEP"},
    {3, "SIMULATION_STATE_STOP"},
};

static const hkInternalClassEnumItem hkbWorldEnumsAccumulateMotionStateEnumItems[] = {
    {0, "ACCUMULATE_MOTION"},
    {1, "DO_NOT_ACCUMULATE_MOTION"},
};

static const hkInternalClassEnum hkbWorldEnumsEnums[] = {
    {"SimulationState", hkbWorldEnumsSimulationStateEnumItems, 4, 0, 0},
    {"AccumulateMotionState", hkbWorldEnumsAccumulateMotionStateEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbWorldEnumsSimulationStateEnum = reinterpret_cast<const hkClassEnum *>(&hkbWorldEnumsEnums[0]);
const hkClassEnum *hkbWorldEnumsAccumulateMotionStateEnum = reinterpret_cast<const hkClassEnum *>(&hkbWorldEnumsEnums[1]);

const hkClass hkbWorldEnumsClass(
    "hkbWorldEnums",
    0,
    sizeof(hkbWorldEnums),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbWorldEnumsEnums),
    2,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkbWorldEnums::staticClass() {
    return hkbWorldEnumsClass;
}

static void finishLoadedObjecthkbWorldEnums(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbWorldEnums(f);
}

static void cleanupLoadedObjecthkbWorldEnums(void *p) {
    static_cast<hkbWorldEnums *>(p)->~hkbWorldEnums();
}

const hkTypeInfo hkbWorldEnumsTypeInfo(
    "hkbWorldEnums",
    "!hkbWorldEnums",
    finishLoadedObjecthkbWorldEnums,
    cleanupLoadedObjecthkbWorldEnums,
    0,
    sizeof(hkbWorldEnums));
