#include "havok/behavior/custom/modifier/bsroottwist/bsroottwistmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSRootTwistModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *BSRootTwistModifierSetTwistMethodEnum;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSRootTwistModifierTypeInfo;

static const hkInternalClassEnumItem BSRootTwistModifierSetTwistMethodEnumItems[] = {
    {0, "ANGLE_DEGREES"},
    {1, "DIRECTION"},
};

static const hkInternalClassEnum BSRootTwistModifierEnums[] = {
    {"SetTwistMethod", BSRootTwistModifierSetTwistMethodEnumItems, 2, 0, 0},
};

const hkClassEnum *BSRootTwistModifierSetTwistMethodEnum = reinterpret_cast<const hkClassEnum *>(&BSRootTwistModifierEnums[0]);

static const hkbRoleAttribute BSRootTwistModifier_rootTwistAngle_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSRootTwistModifier_rootTwistAngle_hkDescription = {"The rotation to apply to the root."};
static const hkInternalCustomAttributes::Attribute BSRootTwistModifier_rootTwistAngle_AttributesList[] = {
    {"hkb.RoleAttribute", &BSRootTwistModifier_rootTwistAngle_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSRootTwistModifier_rootTwistAngle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSRootTwistModifier_rootTwistAngle_Attributes = {BSRootTwistModifier_rootTwistAngle_AttributesList, 2};

static const hkDescriptionAttribute BSRootTwistModifier_twistType_hkDescription = {"If we should rotate by a certain number of degrees or if we should rotate by a direction [0,1)."};
static const hkInternalCustomAttributes::Attribute BSRootTwistModifier_twistType_AttributesList[] = {
    {"hk.Description", &BSRootTwistModifier_twistType_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSRootTwistModifier_twistType_Attributes = {BSRootTwistModifier_twistType_AttributesList, 1};

const hkInternalClassMember BSRootTwistModifier::Members[] = {
    {"rootTwistAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSRootTwistModifier, m_rootTwistAngle), &BSRootTwistModifier_rootTwistAngle_Attributes},
    {"twistType", 0, BSRootTwistModifierSetTwistMethodEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BSRootTwistModifier, m_twistType), &BSRootTwistModifier_twistType_Attributes},
    {"calculatedRotation", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSRootTwistModifier, m_calculatedRotation), 0},
};

namespace {
struct BSRootTwistModifier_DefaultStruct {
    int s_defaultOffsets[3];
    signed char m_twistType;
};
const BSRootTwistModifier_DefaultStruct BSRootTwistModifier_Default = {
    {-2, HK_OFFSET_OF(BSRootTwistModifier_DefaultStruct, m_twistType), -1},
    0,
};
}  // namespace

const hkClass BSRootTwistModifierClass(
    "BSRootTwistModifier",
    &hkbModifierClass,
    sizeof(BSRootTwistModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(BSRootTwistModifierEnums),
    1,
    reinterpret_cast<const hkClassMember *>(BSRootTwistModifier::Members),
    3,
    &BSRootTwistModifier_Default,
    0,
    0,
    1);

const hkClass &BSRootTwistModifier::staticClass() {
    return BSRootTwistModifierClass;
}

static void finishLoadedObjectBSRootTwistModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSRootTwistModifier(f);
}

static void cleanupLoadedObjectBSRootTwistModifier(void *p) {
    static_cast<BSRootTwistModifier *>(p)->~BSRootTwistModifier();
}

static const void *getVtableBSRootTwistModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSRootTwistModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSRootTwistModifier(f);
    return u.pointer;
}

const hkTypeInfo BSRootTwistModifierTypeInfo(
    "BSRootTwistModifier",
    "!BSRootTwistModifier",
    finishLoadedObjectBSRootTwistModifier,
    cleanupLoadedObjectBSRootTwistModifier,
    getVtableBSRootTwistModifier(),
    sizeof(BSRootTwistModifier));
