#include "havok/behavior/behavior/modifier/attribute/hkbattributemodifier.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbAttributeModifierClass;
extern const hkClass hkbAttributeModifierAssignmentClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkTypeInfo hkbAttributeModifierAssignmentTypeInfo;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbAttributeModifierTypeInfo;

static const hkbRoleAttribute hkbAttributeModifierAssignment_attributeIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_ATTRIBUTE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkInternalCustomAttributes::Attribute hkbAttributeModifierAssignment_attributeIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbAttributeModifierAssignment_attributeIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbAttributeModifierAssignment_attributeIndex_Attributes = {hkbAttributeModifierAssignment_attributeIndex_AttributesList, 1};

static const hkInternalClassMember hkbAttributeModifier_AssignmentClass_Members[] = {
    {"attributeIndex", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttributeModifier::Assignment, m_attributeIndex), &hkbAttributeModifierAssignment_attributeIndex_Attributes},
    {"attributeValue", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbAttributeModifier::Assignment, m_attributeValue), 0},
};

namespace {
struct hkbAttributeModifierAssignment_DefaultStruct {
    int s_defaultOffsets[2];
    int m_attributeIndex;
};
const hkbAttributeModifierAssignment_DefaultStruct hkbAttributeModifierAssignment_Default = {
    {HK_OFFSET_OF(hkbAttributeModifierAssignment_DefaultStruct, m_attributeIndex), -2},
    -1,
};
}  // namespace

const hkClass hkbAttributeModifierAssignmentClass(
    "hkbAttributeModifierAssignment",
    0,
    sizeof(hkbAttributeModifier::Assignment),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAttributeModifier_AssignmentClass_Members),
    2,
    &hkbAttributeModifierAssignment_Default,
    0,
    0,
    0);

const hkClass &hkbAttributeModifier::Assignment::staticClass() {
    return hkbAttributeModifierAssignmentClass;
}

static void cleanupLoadedObjecthkbAttributeModifierAssignment(void *p) {
    static_cast<hkbAttributeModifier::Assignment *>(p)->~Assignment();
}

const hkTypeInfo hkbAttributeModifierAssignmentTypeInfo(
    "hkbAttributeModifierAssignment",
    "!hkbAttributeModifier::Assignment",
    0,
    cleanupLoadedObjecthkbAttributeModifierAssignment,
    0,
    sizeof(hkbAttributeModifier::Assignment));

static const hkInternalClassMember hkbAttributeModifierClass_Members[] = {
    {"assignments", &hkbAttributeModifierAssignmentClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbAttributeModifier, m_assignments), 0},
};

const hkClass hkbAttributeModifierClass(
    "hkbAttributeModifier",
    &hkbModifierClass,
    sizeof(hkbAttributeModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbAttributeModifierClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbAttributeModifier::staticClass() {
    return hkbAttributeModifierClass;
}

static void finishLoadedObjecthkbAttributeModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbAttributeModifier(f);
}

static void cleanupLoadedObjecthkbAttributeModifier(void *p) {
    static_cast<hkbAttributeModifier *>(p)->~hkbAttributeModifier();
}

static const void *getVtablehkbAttributeModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbAttributeModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbAttributeModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbAttributeModifierTypeInfo(
    "hkbAttributeModifier",
    "!hkbAttributeModifier",
    finishLoadedObjecthkbAttributeModifier,
    cleanupLoadedObjecthkbAttributeModifier,
    getVtablehkbAttributeModifier(),
    sizeof(hkbAttributeModifier));
