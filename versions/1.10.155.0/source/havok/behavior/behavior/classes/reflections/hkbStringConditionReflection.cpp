#include "havok/behavior/behavior/condition/string/hkbstringcondition.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbStringConditionClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbConditionClass;
extern const hkTypeInfo hkbStringConditionTypeInfo;

static const hkDescriptionAttribute hkbStringCondition_conditionString_hkDescription = {"The string that will be passed to the evaluation function."};
static const hkInternalCustomAttributes::Attribute hkbStringCondition_conditionString_AttributesList[] = {
    {"hk.Description", &hkbStringCondition_conditionString_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbStringCondition_conditionString_Attributes = {hkbStringCondition_conditionString_AttributesList, 1};

static const hkInternalClassMember hkbStringConditionClass_Members[] = {
    {"conditionString", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbStringCondition, m_conditionString), &hkbStringCondition_conditionString_Attributes},
};

const hkClass hkbStringConditionClass(
    "hkbStringCondition",
    &hkbConditionClass,
    sizeof(hkbStringCondition),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbStringConditionClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbStringCondition::staticClass() {
    return hkbStringConditionClass;
}

static void finishLoadedObjecthkbStringCondition(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbStringCondition(f);
}

static void cleanupLoadedObjecthkbStringCondition(void *p) {
    static_cast<hkbStringCondition *>(p)->~hkbStringCondition();
}

static const void *getVtablehkbStringCondition() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbStringCondition)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbStringCondition(f);
    return u.pointer;
}

const hkTypeInfo hkbStringConditionTypeInfo(
    "hkbStringCondition",
    "!hkbStringCondition",
    finishLoadedObjecthkbStringCondition,
    cleanupLoadedObjecthkbStringCondition,
    getVtablehkbStringCondition(),
    sizeof(hkbStringCondition));
