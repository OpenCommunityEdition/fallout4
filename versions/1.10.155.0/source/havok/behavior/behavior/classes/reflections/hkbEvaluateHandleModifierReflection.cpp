#include "havok/behavior/behavior/modifier/evaluatehandle/hkbevaluatehandlemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbEvaluateHandleModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbHandleClass;
extern const hkClassEnum *hkbEvaluateHandleModifierHandleChangeModeEnum;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbEvaluateHandleModifierTypeInfo;

static const hkInternalClassEnumItem hkbEvaluateHandleModifierHandleChangeModeEnumItems[] = {
    {0, "HANDLE_CHANGE_MODE_ABRUPT"},
    {1, "HANDLE_CHANGE_MODE_CONSTANT_VELOCITY"},
};

static const hkInternalClassEnum hkbEvaluateHandleModifierEnums[] = {
    {"HandleChangeMode", hkbEvaluateHandleModifierHandleChangeModeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbEvaluateHandleModifierHandleChangeModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbEvaluateHandleModifierEnums[0]);

static const hkbRoleAttribute hkbEvaluateHandleModifier_handle_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_CHARACTER_PROPERTY};
static const hkDescriptionAttribute hkbEvaluateHandleModifier_handle_hkDescription = {"The handle that is to be evaluated."};
static const hkInternalCustomAttributes::Attribute hkbEvaluateHandleModifier_handle_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEvaluateHandleModifier_handle_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEvaluateHandleModifier_handle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEvaluateHandleModifier_handle_Attributes = {hkbEvaluateHandleModifier_handle_AttributesList, 2};

static const hkbRoleAttribute hkbEvaluateHandleModifier_handlePositionOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbEvaluateHandleModifier_handlePositionOut_hkDescription = {"The position in the world of the handle."};
static const hkInternalCustomAttributes::Attribute hkbEvaluateHandleModifier_handlePositionOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEvaluateHandleModifier_handlePositionOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEvaluateHandleModifier_handlePositionOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEvaluateHandleModifier_handlePositionOut_Attributes = {hkbEvaluateHandleModifier_handlePositionOut_AttributesList, 2};

static const hkbRoleAttribute hkbEvaluateHandleModifier_handleRotationOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbEvaluateHandleModifier_handleRotationOut_hkDescription = {"The orientation in the world of the handle."};
static const hkInternalCustomAttributes::Attribute hkbEvaluateHandleModifier_handleRotationOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEvaluateHandleModifier_handleRotationOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEvaluateHandleModifier_handleRotationOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEvaluateHandleModifier_handleRotationOut_Attributes = {hkbEvaluateHandleModifier_handleRotationOut_AttributesList, 2};

static const hkbRoleAttribute hkbEvaluateHandleModifier_isValidOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbEvaluateHandleModifier_isValidOut_hkDescription = {"Whether or not the handle was evaluated.  If a handle is provided, it will be evaluated."};
static const hkInternalCustomAttributes::Attribute hkbEvaluateHandleModifier_isValidOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbEvaluateHandleModifier_isValidOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbEvaluateHandleModifier_isValidOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEvaluateHandleModifier_isValidOut_Attributes = {hkbEvaluateHandleModifier_isValidOut_AttributesList, 2};

static const hkDescriptionAttribute hkbEvaluateHandleModifier_extrapolationTimeStep_hkDescription = {"If the handle is on a rigid body then while evaluating the handle we can extrapolate it to get its future position."};
static const hkInternalCustomAttributes::Attribute hkbEvaluateHandleModifier_extrapolationTimeStep_AttributesList[] = {
    {"hk.Description", &hkbEvaluateHandleModifier_extrapolationTimeStep_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEvaluateHandleModifier_extrapolationTimeStep_Attributes = {hkbEvaluateHandleModifier_extrapolationTimeStep_AttributesList, 1};

static const hkDescriptionAttribute hkbEvaluateHandleModifier_handleChangeSpeed_hkDescription = {"If the handles have changed then how fast would you like to go from the old handles position and rotation towards the new handle."};
static const hkInternalCustomAttributes::Attribute hkbEvaluateHandleModifier_handleChangeSpeed_AttributesList[] = {
    {"hk.Description", &hkbEvaluateHandleModifier_handleChangeSpeed_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEvaluateHandleModifier_handleChangeSpeed_Attributes = {hkbEvaluateHandleModifier_handleChangeSpeed_AttributesList, 1};

static const hkDescriptionAttribute hkbEvaluateHandleModifier_handleChangeMode_hkDescription = {"What do you want to do when the handle changes."};
static const hkInternalCustomAttributes::Attribute hkbEvaluateHandleModifier_handleChangeMode_AttributesList[] = {
    {"hk.Description", &hkbEvaluateHandleModifier_handleChangeMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbEvaluateHandleModifier_handleChangeMode_Attributes = {hkbEvaluateHandleModifier_handleChangeMode_AttributesList, 1};

const hkInternalClassMember hkbEvaluateHandleModifier::Members[] = {
    {"handle", &hkbHandleClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_handle), &hkbEvaluateHandleModifier_handle_Attributes},
    {"handlePositionOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_handlePositionOut), &hkbEvaluateHandleModifier_handlePositionOut_Attributes},
    {"handleRotationOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_handleRotationOut), &hkbEvaluateHandleModifier_handleRotationOut_Attributes},
    {"isValidOut", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_isValidOut), &hkbEvaluateHandleModifier_isValidOut_Attributes},
    {"extrapolationTimeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_extrapolationTimeStep), &hkbEvaluateHandleModifier_extrapolationTimeStep_Attributes},
    {"handleChangeSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_handleChangeSpeed), &hkbEvaluateHandleModifier_handleChangeSpeed_Attributes},
    {"handleChangeMode", 0, hkbEvaluateHandleModifierHandleChangeModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_handleChangeMode), &hkbEvaluateHandleModifier_handleChangeMode_Attributes},
    {"oldHandle", &hkbHandleClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_oldHandle), 0},
    {"oldHandlePosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_oldHandlePosition), 0},
    {"oldHandleRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_oldHandleRotation), 0},
    {"timeSinceLastModify", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_timeSinceLastModify), 0},
    {"smoothlyChangingHandles", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbEvaluateHandleModifier, m_smoothlyChangingHandles), 0},
};

namespace {
struct hkbEvaluateHandleModifier_DefaultStruct {
    int s_defaultOffsets[12];
    float m_handlePositionOut[4];
    float m_handleRotationOut[4];
    float m_handleChangeSpeed;
    signed char m_handleChangeMode;
};
const hkbEvaluateHandleModifier_DefaultStruct hkbEvaluateHandleModifier_Default = {
    {
        -1, HK_OFFSET_OF(hkbEvaluateHandleModifier_DefaultStruct, m_handlePositionOut),
        HK_OFFSET_OF(hkbEvaluateHandleModifier_DefaultStruct, m_handleRotationOut), -2, -2,
        HK_OFFSET_OF(hkbEvaluateHandleModifier_DefaultStruct, m_handleChangeSpeed),
        HK_OFFSET_OF(hkbEvaluateHandleModifier_DefaultStruct, m_handleChangeMode), -1, -1, -1, -1, -1
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    1.0f,
    0,
};
}  // namespace

const hkClass hkbEvaluateHandleModifierClass(
    "hkbEvaluateHandleModifier",
    &hkbModifierClass,
    sizeof(hkbEvaluateHandleModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbEvaluateHandleModifierEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbEvaluateHandleModifier::Members),
    12,
    &hkbEvaluateHandleModifier_Default,
    0,
    0,
    2);

const hkClass &hkbEvaluateHandleModifier::staticClass() {
    return hkbEvaluateHandleModifierClass;
}

static void finishLoadedObjecthkbEvaluateHandleModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbEvaluateHandleModifier(f);
}

static void cleanupLoadedObjecthkbEvaluateHandleModifier(void *p) {
    static_cast<hkbEvaluateHandleModifier *>(p)->~hkbEvaluateHandleModifier();
}

static const void *getVtablehkbEvaluateHandleModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbEvaluateHandleModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbEvaluateHandleModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbEvaluateHandleModifierTypeInfo(
    "hkbEvaluateHandleModifier",
    "!hkbEvaluateHandleModifier",
    finishLoadedObjecthkbEvaluateHandleModifier,
    cleanupLoadedObjecthkbEvaluateHandleModifier,
    getVtablehkbEvaluateHandleModifier(),
    sizeof(hkbEvaluateHandleModifier));
