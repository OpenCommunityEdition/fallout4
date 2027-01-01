#include "havok/behavior/behavior/modifier/computedirection/hkbcomputedirectionmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbComputeDirectionModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbComputeDirectionModifierTypeInfo;

static const hkDescriptionAttribute hkbComputeDirectionModifier_pointIn_hkDescription = {"The point in world coordinates that we want the direction to."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_pointIn_AttributesList[] = {
    {"hk.Description", &hkbComputeDirectionModifier_pointIn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_pointIn_Attributes = {hkbComputeDirectionModifier_pointIn_AttributesList, 1};

static const hkbRoleAttribute hkbComputeDirectionModifier_pointOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbComputeDirectionModifier_pointOut_hkDescription = {"The input point transformed to the character's coordinates."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_pointOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbComputeDirectionModifier_pointOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbComputeDirectionModifier_pointOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_pointOut_Attributes = {hkbComputeDirectionModifier_pointOut_AttributesList, 2};

static const hkbRoleAttribute hkbComputeDirectionModifier_groundAngleOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbComputeDirectionModifier_groundAngleOut_hkDescription = {"The angle in the ground plane to the point in the character's coordinates.  This is in the range from -180 to 180.  Zero means directly in front of the character.  Positive angles are to the right of the character.  Directly behind the character is PI."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_groundAngleOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbComputeDirectionModifier_groundAngleOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbComputeDirectionModifier_groundAngleOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_groundAngleOut_Attributes = {hkbComputeDirectionModifier_groundAngleOut_AttributesList, 2};

static const hkbRoleAttribute hkbComputeDirectionModifier_upAngleOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbComputeDirectionModifier_upAngleOut_hkDescription = {"The vertical angle to the target."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_upAngleOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbComputeDirectionModifier_upAngleOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbComputeDirectionModifier_upAngleOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_upAngleOut_Attributes = {hkbComputeDirectionModifier_upAngleOut_AttributesList, 2};

static const hkDescriptionAttribute hkbComputeDirectionModifier_verticalOffset_hkDescription = {"This is added to m_pointOut in the up direction before computing the output angles."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_verticalOffset_AttributesList[] = {
    {"hk.Description", &hkbComputeDirectionModifier_verticalOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_verticalOffset_Attributes = {hkbComputeDirectionModifier_verticalOffset_AttributesList, 1};

static const hkDescriptionAttribute hkbComputeDirectionModifier_reverseGroundAngle_hkDescription = {"Flip the sign of m_groundAngleOut."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_reverseGroundAngle_AttributesList[] = {
    {"hk.Description", &hkbComputeDirectionModifier_reverseGroundAngle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_reverseGroundAngle_Attributes = {hkbComputeDirectionModifier_reverseGroundAngle_AttributesList, 1};

static const hkDescriptionAttribute hkbComputeDirectionModifier_reverseUpAngle_hkDescription = {"Flip the sign of m_upAngleOut."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_reverseUpAngle_AttributesList[] = {
    {"hk.Description", &hkbComputeDirectionModifier_reverseUpAngle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_reverseUpAngle_Attributes = {hkbComputeDirectionModifier_reverseUpAngle_AttributesList, 1};

static const hkDescriptionAttribute hkbComputeDirectionModifier_projectPoint_hkDescription = {"Whether to remove the character's up component from m_pointOut, projecting it onto the ground plane."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_projectPoint_AttributesList[] = {
    {"hk.Description", &hkbComputeDirectionModifier_projectPoint_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_projectPoint_Attributes = {hkbComputeDirectionModifier_projectPoint_AttributesList, 1};

static const hkDescriptionAttribute hkbComputeDirectionModifier_normalizePoint_hkDescription = {"Whether to normalize m_pointOut to be of length 1."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_normalizePoint_AttributesList[] = {
    {"hk.Description", &hkbComputeDirectionModifier_normalizePoint_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_normalizePoint_Attributes = {hkbComputeDirectionModifier_normalizePoint_AttributesList, 1};

static const hkDescriptionAttribute hkbComputeDirectionModifier_computeOnlyOnce_hkDescription = {"Whether to compute the output only once."};
static const hkInternalCustomAttributes::Attribute hkbComputeDirectionModifier_computeOnlyOnce_AttributesList[] = {
    {"hk.Description", &hkbComputeDirectionModifier_computeOnlyOnce_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbComputeDirectionModifier_computeOnlyOnce_Attributes = {hkbComputeDirectionModifier_computeOnlyOnce_AttributesList, 1};

const hkInternalClassMember hkbComputeDirectionModifier::Members[] = {
    {"pointIn", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_pointIn), &hkbComputeDirectionModifier_pointIn_Attributes},
    {"pointOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_pointOut), &hkbComputeDirectionModifier_pointOut_Attributes},
    {"groundAngleOut", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_groundAngleOut), &hkbComputeDirectionModifier_groundAngleOut_Attributes},
    {"upAngleOut", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_upAngleOut), &hkbComputeDirectionModifier_upAngleOut_Attributes},
    {"verticalOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_verticalOffset), &hkbComputeDirectionModifier_verticalOffset_Attributes},
    {"reverseGroundAngle", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_reverseGroundAngle), &hkbComputeDirectionModifier_reverseGroundAngle_Attributes},
    {"reverseUpAngle", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_reverseUpAngle), &hkbComputeDirectionModifier_reverseUpAngle_Attributes},
    {"projectPoint", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_projectPoint), &hkbComputeDirectionModifier_projectPoint_Attributes},
    {"normalizePoint", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_normalizePoint), &hkbComputeDirectionModifier_normalizePoint_Attributes},
    {"computeOnlyOnce", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_computeOnlyOnce), &hkbComputeDirectionModifier_computeOnlyOnce_Attributes},
    {"computedOutput", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbComputeDirectionModifier, m_computedOutput), 0},
};

const hkClass hkbComputeDirectionModifierClass(
    "hkbComputeDirectionModifier",
    &hkbModifierClass,
    sizeof(hkbComputeDirectionModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbComputeDirectionModifier::Members),
    11,
    0,
    0,
    0,
    0);

const hkClass &hkbComputeDirectionModifier::staticClass() {
    return hkbComputeDirectionModifierClass;
}

static void finishLoadedObjecthkbComputeDirectionModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbComputeDirectionModifier(f);
}

static void cleanupLoadedObjecthkbComputeDirectionModifier(void *p) {
    static_cast<hkbComputeDirectionModifier *>(p)->~hkbComputeDirectionModifier();
}

static const void *getVtablehkbComputeDirectionModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbComputeDirectionModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbComputeDirectionModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbComputeDirectionModifierTypeInfo(
    "hkbComputeDirectionModifier",
    "!hkbComputeDirectionModifier",
    finishLoadedObjecthkbComputeDirectionModifier,
    cleanupLoadedObjecthkbComputeDirectionModifier,
    getVtablehkbComputeDirectionModifier(),
    sizeof(hkbComputeDirectionModifier));
