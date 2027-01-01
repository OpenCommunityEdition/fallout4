#include "havok/behavior/custom/modifier/bsspeedsampler/bsspeedsamplermodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSSpeedSamplerModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSSpeedSamplerModifierTypeInfo;

static const hkbRoleAttribute BSSpeedSamplerModifier_state_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSSpeedSamplerModifier_state_hkDescription = {"State variable used by the behavior graph."};
static const hkInternalCustomAttributes::Attribute BSSpeedSamplerModifier_state_AttributesList[] = {
    {"hkb.RoleAttribute", &BSSpeedSamplerModifier_state_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSSpeedSamplerModifier_state_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSSpeedSamplerModifier_state_Attributes = {BSSpeedSamplerModifier_state_AttributesList, 2};

static const hkbRoleAttribute BSSpeedSamplerModifier_direction_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSSpeedSamplerModifier_direction_hkDescription = {"Direction variable used to drive the direction blends of the character."};
static const hkInternalCustomAttributes::Attribute BSSpeedSamplerModifier_direction_AttributesList[] = {
    {"hkb.RoleAttribute", &BSSpeedSamplerModifier_direction_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSSpeedSamplerModifier_direction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSSpeedSamplerModifier_direction_Attributes = {BSSpeedSamplerModifier_direction_AttributesList, 2};

static const hkbRoleAttribute BSSpeedSamplerModifier_goalSpeed_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSSpeedSamplerModifier_goalSpeed_hkDescription = {"Variable which defines the speed the character should be moving."};
static const hkInternalCustomAttributes::Attribute BSSpeedSamplerModifier_goalSpeed_AttributesList[] = {
    {"hkb.RoleAttribute", &BSSpeedSamplerModifier_goalSpeed_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSSpeedSamplerModifier_goalSpeed_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSSpeedSamplerModifier_goalSpeed_Attributes = {BSSpeedSamplerModifier_goalSpeed_AttributesList, 2};

static const hkbRoleAttribute BSSpeedSamplerModifier_speedOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSSpeedSamplerModifier_speedOut_hkDescription = {"Output variable used in the blendgenerator for the directional speed animations."};
static const hkInternalCustomAttributes::Attribute BSSpeedSamplerModifier_speedOut_AttributesList[] = {
    {"hkb.RoleAttribute", &BSSpeedSamplerModifier_speedOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSSpeedSamplerModifier_speedOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSSpeedSamplerModifier_speedOut_Attributes = {BSSpeedSamplerModifier_speedOut_AttributesList, 2};

static const hkInternalClassMember BSSpeedSamplerModifierClass_Members[] = {
    {"state", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSSpeedSamplerModifier, m_state), &BSSpeedSamplerModifier_state_Attributes},
    {"direction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSSpeedSamplerModifier, m_direction), &BSSpeedSamplerModifier_direction_Attributes},
    {"goalSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSSpeedSamplerModifier, m_goalSpeed), &BSSpeedSamplerModifier_goalSpeed_Attributes},
    {"speedOut", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSSpeedSamplerModifier, m_speedOut), &BSSpeedSamplerModifier_speedOut_Attributes},
};

namespace {
struct BSSpeedSamplerModifier_DefaultStruct {
    int s_defaultOffsets[4];
    int m_state;
};
const BSSpeedSamplerModifier_DefaultStruct BSSpeedSamplerModifier_Default = {
    {HK_OFFSET_OF(BSSpeedSamplerModifier_DefaultStruct, m_state), -2, -2, -2},
    -1,
};
}  // namespace

const hkClass BSSpeedSamplerModifierClass(
    "BSSpeedSamplerModifier",
    &hkbModifierClass,
    sizeof(BSSpeedSamplerModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSSpeedSamplerModifierClass_Members),
    4,
    &BSSpeedSamplerModifier_Default,
    0,
    0,
    1);

const hkClass &BSSpeedSamplerModifier::staticClass() {
    return BSSpeedSamplerModifierClass;
}

static void finishLoadedObjectBSSpeedSamplerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSSpeedSamplerModifier(f);
}

static void cleanupLoadedObjectBSSpeedSamplerModifier(void *p) {
    static_cast<BSSpeedSamplerModifier *>(p)->~BSSpeedSamplerModifier();
}

static const void *getVtableBSSpeedSamplerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSSpeedSamplerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSSpeedSamplerModifier(f);
    return u.pointer;
}

const hkTypeInfo BSSpeedSamplerModifierTypeInfo(
    "BSSpeedSamplerModifier",
    "!BSSpeedSamplerModifier",
    finishLoadedObjectBSSpeedSamplerModifier,
    cleanupLoadedObjectBSSpeedSamplerModifier,
    getVtableBSSpeedSamplerModifier(),
    sizeof(BSSpeedSamplerModifier));
