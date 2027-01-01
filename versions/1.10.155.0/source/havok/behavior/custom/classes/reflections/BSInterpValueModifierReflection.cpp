#include "havok/behavior/custom/modifier/bsinterpvalue/bsinterpvaluemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSInterpValueModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSInterpValueModifierTypeInfo;

static const hkDescriptionAttribute BSInterpValueModifier_source_hkDescription = {"The source value."};
static const hkInternalCustomAttributes::Attribute BSInterpValueModifier_source_AttributesList[] = {
    {"hk.Description", &BSInterpValueModifier_source_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSInterpValueModifier_source_Attributes = {BSInterpValueModifier_source_AttributesList, 1};

static const hkDescriptionAttribute BSInterpValueModifier_target_hkDescription = {"The target value."};
static const hkInternalCustomAttributes::Attribute BSInterpValueModifier_target_AttributesList[] = {
    {"hk.Description", &BSInterpValueModifier_target_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSInterpValueModifier_target_Attributes = {BSInterpValueModifier_target_AttributesList, 1};

static const hkbRoleAttribute BSInterpValueModifier_result_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSInterpValueModifier_result_hkDescription = {"The result value."};
static const hkInternalCustomAttributes::Attribute BSInterpValueModifier_result_AttributesList[] = {
    {"hkb.RoleAttribute", &BSInterpValueModifier_result_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSInterpValueModifier_result_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSInterpValueModifier_result_Attributes = {BSInterpValueModifier_result_AttributesList, 2};

static const hkRangeRealAttribute BSInterpValueModifier_gain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSInterpValueModifier_gain_hkDescription = {"The gain."};
static const hkInternalCustomAttributes::Attribute BSInterpValueModifier_gain_AttributesList[] = {
    {"hk.RangeReal", &BSInterpValueModifier_gain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSInterpValueModifier_gain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSInterpValueModifier_gain_Attributes = {BSInterpValueModifier_gain_AttributesList, 2};

static const hkInternalClassMember BSInterpValueModifierClass_Members[] = {
    {"source", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSInterpValueModifier, m_source), &BSInterpValueModifier_source_Attributes},
    {"target", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSInterpValueModifier, m_target), &BSInterpValueModifier_target_Attributes},
    {"result", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSInterpValueModifier, m_result), &BSInterpValueModifier_result_Attributes},
    {"gain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSInterpValueModifier, m_gain), &BSInterpValueModifier_gain_Attributes},
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSInterpValueModifier, m_timeStep), 0},
};

namespace {
struct BSInterpValueModifier_DefaultStruct {
    int s_defaultOffsets[5];
};
const BSInterpValueModifier_DefaultStruct BSInterpValueModifier_Default = {
    {-2, -2, -2, -2, -1},
};
}  // namespace

const hkClass BSInterpValueModifierClass(
    "BSInterpValueModifier",
    &hkbModifierClass,
    sizeof(BSInterpValueModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSInterpValueModifierClass_Members),
    5,
    &BSInterpValueModifier_Default,
    0,
    0,
    0);

const hkClass &BSInterpValueModifier::staticClass() {
    return BSInterpValueModifierClass;
}

static void finishLoadedObjectBSInterpValueModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSInterpValueModifier(f);
}

static void cleanupLoadedObjectBSInterpValueModifier(void *p) {
    static_cast<BSInterpValueModifier *>(p)->~BSInterpValueModifier();
}

static const void *getVtableBSInterpValueModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSInterpValueModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSInterpValueModifier(f);
    return u.pointer;
}

const hkTypeInfo BSInterpValueModifierTypeInfo(
    "BSInterpValueModifier",
    "!BSInterpValueModifier",
    finishLoadedObjectBSInterpValueModifier,
    cleanupLoadedObjectBSInterpValueModifier,
    getVtableBSInterpValueModifier(),
    sizeof(BSInterpValueModifier));
