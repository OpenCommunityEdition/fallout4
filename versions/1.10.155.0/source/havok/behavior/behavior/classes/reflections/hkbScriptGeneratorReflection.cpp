#include "havok/behavior/behavior/generator/script/hkbscriptgenerator.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbScriptGeneratorClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkTypeInfo hkbScriptGeneratorTypeInfo;

static const hkDescriptionAttribute hkbScriptGenerator_child_hkDescription = {"The child node."};
static const hkInternalCustomAttributes::Attribute hkbScriptGenerator_child_AttributesList[] = {
    {"hk.Description", &hkbScriptGenerator_child_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbScriptGenerator_child_Attributes = {hkbScriptGenerator_child_AttributesList, 1};

static const hkbRoleAttribute hkbScriptGenerator_onActivateScript_hkbRoleAttribute = {hkbRoleAttribute::ROLE_SCRIPT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbScriptGenerator_onActivateScript_hkDescription = {"The script code to call on activate."};
static const hkInternalCustomAttributes::Attribute hkbScriptGenerator_onActivateScript_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbScriptGenerator_onActivateScript_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbScriptGenerator_onActivateScript_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbScriptGenerator_onActivateScript_Attributes = {hkbScriptGenerator_onActivateScript_AttributesList, 2};

static const hkbRoleAttribute hkbScriptGenerator_onPreUpdateScript_hkbRoleAttribute = {hkbRoleAttribute::ROLE_SCRIPT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbScriptGenerator_onPreUpdateScript_hkDescription = {"The script code to call on preUpdate."};
static const hkInternalCustomAttributes::Attribute hkbScriptGenerator_onPreUpdateScript_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbScriptGenerator_onPreUpdateScript_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbScriptGenerator_onPreUpdateScript_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbScriptGenerator_onPreUpdateScript_Attributes = {hkbScriptGenerator_onPreUpdateScript_AttributesList, 2};

static const hkbRoleAttribute hkbScriptGenerator_onGenerateScript_hkbRoleAttribute = {hkbRoleAttribute::ROLE_SCRIPT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbScriptGenerator_onGenerateScript_hkDescription = {"The script code to call on generate."};
static const hkInternalCustomAttributes::Attribute hkbScriptGenerator_onGenerateScript_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbScriptGenerator_onGenerateScript_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbScriptGenerator_onGenerateScript_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbScriptGenerator_onGenerateScript_Attributes = {hkbScriptGenerator_onGenerateScript_AttributesList, 2};

static const hkbRoleAttribute hkbScriptGenerator_onHandleEventScript_hkbRoleAttribute = {hkbRoleAttribute::ROLE_SCRIPT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbScriptGenerator_onHandleEventScript_hkDescription = {"The script code to call when an event is raised."};
static const hkInternalCustomAttributes::Attribute hkbScriptGenerator_onHandleEventScript_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbScriptGenerator_onHandleEventScript_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbScriptGenerator_onHandleEventScript_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbScriptGenerator_onHandleEventScript_Attributes = {hkbScriptGenerator_onHandleEventScript_AttributesList, 2};

static const hkbRoleAttribute hkbScriptGenerator_onDeactivateScript_hkbRoleAttribute = {hkbRoleAttribute::ROLE_SCRIPT, static_cast<hkbRoleAttribute::RoleFlags>(36)};
static const hkDescriptionAttribute hkbScriptGenerator_onDeactivateScript_hkDescription = {"The script code to call on deactivate."};
static const hkInternalCustomAttributes::Attribute hkbScriptGenerator_onDeactivateScript_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbScriptGenerator_onDeactivateScript_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbScriptGenerator_onDeactivateScript_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbScriptGenerator_onDeactivateScript_Attributes = {hkbScriptGenerator_onDeactivateScript_AttributesList, 2};

const hkInternalClassMember hkbScriptGenerator::Members[] = {
    {"child", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbScriptGenerator, m_child), &hkbScriptGenerator_child_Attributes},
    {"onActivateScript", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbScriptGenerator, m_onActivateScript), &hkbScriptGenerator_onActivateScript_Attributes},
    {"onPreUpdateScript", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbScriptGenerator, m_onPreUpdateScript), &hkbScriptGenerator_onPreUpdateScript_Attributes},
    {"onGenerateScript", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbScriptGenerator, m_onGenerateScript), &hkbScriptGenerator_onGenerateScript_Attributes},
    {"onHandleEventScript", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbScriptGenerator, m_onHandleEventScript), &hkbScriptGenerator_onHandleEventScript_Attributes},
    {"onDeactivateScript", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbScriptGenerator, m_onDeactivateScript), &hkbScriptGenerator_onDeactivateScript_Attributes},
    {"refOnActivate", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbScriptGenerator, m_refOnActivate), 0},
    {"refOnPreUpdate", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbScriptGenerator, m_refOnPreUpdate), 0},
    {"refOnGenerate", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbScriptGenerator, m_refOnGenerate), 0},
    {"refOnHandleEvent", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbScriptGenerator, m_refOnHandleEvent), 0},
    {"refOnDeactivate", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbScriptGenerator, m_refOnDeactivate), 0},
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbScriptGenerator, m_timeStep), 0},
};

const hkClass hkbScriptGeneratorClass(
    "hkbScriptGenerator",
    &hkbGeneratorClass,
    sizeof(hkbScriptGenerator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbScriptGenerator::Members),
    12,
    0,
    0,
    0,
    0);

const hkClass &hkbScriptGenerator::staticClass() {
    return hkbScriptGeneratorClass;
}

static void finishLoadedObjecthkbScriptGenerator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbScriptGenerator(f);
}

static void cleanupLoadedObjecthkbScriptGenerator(void *p) {
    static_cast<hkbScriptGenerator *>(p)->~hkbScriptGenerator();
}

static const void *getVtablehkbScriptGenerator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbScriptGenerator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbScriptGenerator(f);
    return u.pointer;
}

const hkTypeInfo hkbScriptGeneratorTypeInfo(
    "hkbScriptGenerator",
    "!hkbScriptGenerator",
    finishLoadedObjecthkbScriptGenerator,
    cleanupLoadedObjecthkbScriptGenerator,
    getVtablehkbScriptGenerator(),
    sizeof(hkbScriptGenerator));
