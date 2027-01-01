#include "havok/behavior/behavior/condition/script/hkbscriptcondition.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbScriptConditionClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbConditionClass;
extern const hkTypeInfo hkbScriptConditionTypeInfo;

static const hkbRoleAttribute hkbScriptCondition_conditionScript_hkbRoleAttribute = {hkbRoleAttribute::ROLE_SCRIPT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbScriptCondition_conditionScript_hkDescription = {"The script code to call to evaluate the condition."};
static const hkInternalCustomAttributes::Attribute hkbScriptCondition_conditionScript_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbScriptCondition_conditionScript_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbScriptCondition_conditionScript_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbScriptCondition_conditionScript_Attributes = {hkbScriptCondition_conditionScript_AttributesList, 2};

static const hkInternalClassMember hkbScriptConditionClass_Members[] = {
    {"conditionScript", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbScriptCondition, m_conditionScript), &hkbScriptCondition_conditionScript_Attributes},
};

const hkClass hkbScriptConditionClass(
    "hkbScriptCondition",
    &hkbConditionClass,
    sizeof(hkbScriptCondition),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbScriptConditionClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbScriptCondition::staticClass() {
    return hkbScriptConditionClass;
}

static void finishLoadedObjecthkbScriptCondition(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbScriptCondition(f);
}

static void cleanupLoadedObjecthkbScriptCondition(void *p) {
    static_cast<hkbScriptCondition *>(p)->~hkbScriptCondition();
}

static const void *getVtablehkbScriptCondition() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbScriptCondition)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbScriptCondition(f);
    return u.pointer;
}

const hkTypeInfo hkbScriptConditionTypeInfo(
    "hkbScriptCondition",
    "!hkbScriptCondition",
    finishLoadedObjecthkbScriptCondition,
    cleanupLoadedObjecthkbScriptCondition,
    getVtablehkbScriptCondition(),
    sizeof(hkbScriptCondition));
