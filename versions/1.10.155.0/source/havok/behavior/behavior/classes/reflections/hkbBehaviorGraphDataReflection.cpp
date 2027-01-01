#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"

extern const hkClass hkbBehaviorGraphDataClass;
extern const hkClass hkbVariableInfoClass;
extern const hkClass hkbEventInfoClass;
extern const hkClass hkbVariableBoundsClass;
extern const hkClass hkbVariableValueSetClass;
extern const hkClass hkbBehaviorGraphStringDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbBehaviorGraphDataTypeInfo;

const hkInternalClassMember hkbBehaviorGraphData::Members[] = {
    {"attributeDefaults", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphData, m_attributeDefaults), 0},
    {"variableInfos", &hkbVariableInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphData, m_variableInfos), 0},
    {"characterPropertyInfos", &hkbVariableInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphData, m_characterPropertyInfos), 0},
    {"eventInfos", &hkbEventInfoClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphData, m_eventInfos), 0},
    {"variableBounds", &hkbVariableBoundsClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphData, m_variableBounds), 0},
    {"variableInitialValues", &hkbVariableValueSetClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphData, m_variableInitialValues), 0},
    {"stringData", &hkbBehaviorGraphStringDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphData, m_stringData), 0},
};

const hkClass hkbBehaviorGraphDataClass(
    "hkbBehaviorGraphData",
    &hkReferencedObjectClass,
    sizeof(hkbBehaviorGraphData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBehaviorGraphData::Members),
    7,
    0,
    0,
    0,
    3);

const hkClass &hkbBehaviorGraphData::staticClass() {
    return hkbBehaviorGraphDataClass;
}

static void finishLoadedObjecthkbBehaviorGraphData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBehaviorGraphData(f);
}

static void cleanupLoadedObjecthkbBehaviorGraphData(void *p) {
    static_cast<hkbBehaviorGraphData *>(p)->~hkbBehaviorGraphData();
}

static const void *getVtablehkbBehaviorGraphData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBehaviorGraphData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBehaviorGraphData(f);
    return u.pointer;
}

const hkTypeInfo hkbBehaviorGraphDataTypeInfo(
    "hkbBehaviorGraphData",
    "!hkbBehaviorGraphData",
    finishLoadedObjecthkbBehaviorGraphData,
    cleanupLoadedObjecthkbBehaviorGraphData,
    getVtablehkbBehaviorGraphData(),
    sizeof(hkbBehaviorGraphData));
