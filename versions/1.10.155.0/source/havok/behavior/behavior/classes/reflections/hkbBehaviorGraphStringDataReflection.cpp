#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"

extern const hkClass hkbBehaviorGraphStringDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbBehaviorGraphStringDataTypeInfo;

static const hkInternalClassMember hkbBehaviorGraphStringDataClass_Members[] = {
    {"eventNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphStringData, m_eventNames), 0},
    {"attributeNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphStringData, m_attributeNames), 0},
    {"variableNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphStringData, m_variableNames), 0},
    {"characterPropertyNames", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRINGPTR, 0, 0, HK_OFFSET_OF(hkbBehaviorGraphStringData, m_characterPropertyNames), 0},
};

const hkClass hkbBehaviorGraphStringDataClass(
    "hkbBehaviorGraphStringData",
    &hkReferencedObjectClass,
    sizeof(hkbBehaviorGraphStringData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbBehaviorGraphStringDataClass_Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkbBehaviorGraphStringData::staticClass() {
    return hkbBehaviorGraphStringDataClass;
}

static void finishLoadedObjecthkbBehaviorGraphStringData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBehaviorGraphStringData(f);
}

static void cleanupLoadedObjecthkbBehaviorGraphStringData(void *p) {
    static_cast<hkbBehaviorGraphStringData *>(p)->~hkbBehaviorGraphStringData();
}

static const void *getVtablehkbBehaviorGraphStringData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBehaviorGraphStringData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBehaviorGraphStringData(f);
    return u.pointer;
}

const hkTypeInfo hkbBehaviorGraphStringDataTypeInfo(
    "hkbBehaviorGraphStringData",
    "!hkbBehaviorGraphStringData",
    finishLoadedObjecthkbBehaviorGraphStringData,
    cleanupLoadedObjecthkbBehaviorGraphStringData,
    getVtablehkbBehaviorGraphStringData(),
    sizeof(hkbBehaviorGraphStringData));
