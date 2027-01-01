#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/modifier/eventdriven/hkbeventdrivenmodifier.h"

extern const hkClass hkbEventDrivenModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierWrapperClass;
extern const hkTypeInfo hkbEventDrivenModifierTypeInfo;

static const hkbRoleAttribute hkbEventDrivenModifier_activateEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbEventDrivenModifier_activateEventId_hkDescription = {"Event used to activate the wrapped modifier."};
static const hkInternalCustomAttributes::Attribute hkbEventDrivenModifier_activateEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEventDrivenModifier_activateEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEventDrivenModifier_activateEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventDrivenModifier_activateEventId_Attributes = {hkbEventDrivenModifier_activateEventId_AttributesList, 2};

static const hkbRoleAttribute hkbEventDrivenModifier_deactivateEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbEventDrivenModifier_deactivateEventId_hkDescription = {"Event used to deactivate the wrapped modifier."};
static const hkInternalCustomAttributes::Attribute hkbEventDrivenModifier_deactivateEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEventDrivenModifier_deactivateEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEventDrivenModifier_deactivateEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventDrivenModifier_deactivateEventId_Attributes = {hkbEventDrivenModifier_deactivateEventId_AttributesList, 2};

static const hkDescriptionAttribute hkbEventDrivenModifier_activeByDefault_hkDescription = {"If the child needs to be activated when this modifier is activated set this to true."};
static const hkInternalCustomAttributes::Attribute hkbEventDrivenModifier_activeByDefault_AttributesList[] = {
    {"hk.Description", &hkbEventDrivenModifier_activeByDefault_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEventDrivenModifier_activeByDefault_Attributes = {hkbEventDrivenModifier_activeByDefault_AttributesList, 1};

const hkInternalClassMember hkbEventDrivenModifier::Members[] = {
    {"activateEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventDrivenModifier, m_activateEventId), &hkbEventDrivenModifier_activateEventId_Attributes},
    {"deactivateEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventDrivenModifier, m_deactivateEventId), &hkbEventDrivenModifier_deactivateEventId_Attributes},
    {"activeByDefault", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEventDrivenModifier, m_activeByDefault), &hkbEventDrivenModifier_activeByDefault_Attributes},
    {"isActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEventDrivenModifier, m_isActive), 0},
};

namespace {
struct hkbEventDrivenModifier_DefaultStruct {
    int s_defaultOffsets[4];
    int m_activateEventId;
    int m_deactivateEventId;
};
const hkbEventDrivenModifier_DefaultStruct hkbEventDrivenModifier_Default = {
    {
        HK_OFFSET_OF(hkbEventDrivenModifier_DefaultStruct, m_activateEventId), HK_OFFSET_OF(hkbEventDrivenModifier_DefaultStruct,
        m_deactivateEventId), -2, -1
    },
    -1,
    -1,
};
}  // namespace

const hkClass hkbEventDrivenModifierClass(
    "hkbEventDrivenModifier",
    &hkbModifierWrapperClass,
    sizeof(hkbEventDrivenModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbEventDrivenModifier::Members),
    4,
    &hkbEventDrivenModifier_Default,
    0,
    0,
    0);

const hkClass &hkbEventDrivenModifier::staticClass() {
    return hkbEventDrivenModifierClass;
}

static void finishLoadedObjecthkbEventDrivenModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEventDrivenModifier(f);
}

static void cleanupLoadedObjecthkbEventDrivenModifier(void *p) {
    static_cast<hkbEventDrivenModifier *>(p)->~hkbEventDrivenModifier();
}

static const void *getVtablehkbEventDrivenModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEventDrivenModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEventDrivenModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbEventDrivenModifierTypeInfo(
    "hkbEventDrivenModifier",
    "!hkbEventDrivenModifier",
    finishLoadedObjecthkbEventDrivenModifier,
    cleanupLoadedObjecthkbEventDrivenModifier,
    getVtablehkbEventDrivenModifier(),
    sizeof(hkbEventDrivenModifier));
