#include "havok/behavior/behavior/modifier/handik/hkbhandikcontroldata.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbHandIkControlDataClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbHandleClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClassEnum *hkbHandIkControlDataHandleChangeModeEnum;
extern const hkTypeInfo hkbHandIkControlDataTypeInfo;

static const hkInternalClassEnumItem hkbHandIkControlDataHandleChangeModeEnumItems[] = {
    {0, "HANDLE_CHANGE_MODE_ABRUPT"},
    {1, "HANDLE_CHANGE_MODE_CONSTANT_VELOCITY"},
};

static const hkInternalClassEnum hkbHandIkControlDataEnums[] = {
    {"HandleChangeMode", hkbHandIkControlDataHandleChangeModeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbHandIkControlDataHandleChangeModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbHandIkControlDataEnums[0]);

static const hkDescriptionAttribute hkbHandIkControlData_targetPosition_hkDescription = {"The target hand position in world space."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_targetPosition_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlData_targetPosition_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_targetPosition_Attributes = {hkbHandIkControlData_targetPosition_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkControlData_targetRotation_hkDescription = {"The target hand rotation in world space."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_targetRotation_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlData_targetRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_targetRotation_Attributes = {hkbHandIkControlData_targetRotation_AttributesList, 1};

static const hkbRoleAttribute hkbHandIkControlData_targetNormal_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute hkbHandIkControlData_targetNormal_hkDescription = {"The target normal of the back of the hand in world space."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_targetNormal_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkControlData_targetNormal_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbHandIkControlData_targetNormal_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_targetNormal_Attributes = {hkbHandIkControlData_targetNormal_AttributesList, 2};

static const hkbRoleAttribute hkbHandIkControlData_targetHandle_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_CHARACTER_PROPERTY};
static const hkDescriptionAttribute hkbHandIkControlData_targetHandle_hkDescription = {"The target handle."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_targetHandle_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbHandIkControlData_targetHandle_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbHandIkControlData_targetHandle_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_targetHandle_Attributes = {hkbHandIkControlData_targetHandle_AttributesList, 2};

static const hkRangeRealAttribute hkbHandIkControlData_transformOnFraction_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbHandIkControlData_transformOnFraction_hkDescription = {"By what fraction to transform the hand toward the target."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_transformOnFraction_AttributesList[] = {
    {"hk.RangeReal", &hkbHandIkControlData_transformOnFraction_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbHandIkControlData_transformOnFraction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_transformOnFraction_Attributes = {hkbHandIkControlData_transformOnFraction_AttributesList, 2};

static const hkRangeRealAttribute hkbHandIkControlData_normalOnFraction_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbHandIkControlData_normalOnFraction_hkDescription = {"By what fraction to rotate the hand normal toward the target."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_normalOnFraction_AttributesList[] = {
    {"hk.RangeReal", &hkbHandIkControlData_normalOnFraction_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbHandIkControlData_normalOnFraction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_normalOnFraction_Attributes = {hkbHandIkControlData_normalOnFraction_AttributesList, 2};

static const hkRangeRealAttribute hkbHandIkControlData_fadeInDuration_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbHandIkControlData_fadeInDuration_hkDescription = {"Duration in seconds to fade in the IK when it is turned off."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_fadeInDuration_AttributesList[] = {
    {"hk.RangeReal", &hkbHandIkControlData_fadeInDuration_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbHandIkControlData_fadeInDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_fadeInDuration_Attributes = {hkbHandIkControlData_fadeInDuration_AttributesList, 2};

static const hkRangeRealAttribute hkbHandIkControlData_fadeOutDuration_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbHandIkControlData_fadeOutDuration_hkDescription = {"Duration in seconds to fade out the IK when it is turned off."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_fadeOutDuration_AttributesList[] = {
    {"hk.RangeReal", &hkbHandIkControlData_fadeOutDuration_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbHandIkControlData_fadeOutDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_fadeOutDuration_Attributes = {hkbHandIkControlData_fadeOutDuration_AttributesList, 2};

static const hkDescriptionAttribute hkbHandIkControlData_extrapolationTimeStep_hkDescription = {"If the handle is on a rigid body then while evaluating the handle we can extrapolate it to get its future position."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_extrapolationTimeStep_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlData_extrapolationTimeStep_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_extrapolationTimeStep_Attributes = {hkbHandIkControlData_extrapolationTimeStep_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkControlData_handleChangeSpeed_hkDescription = {"If the handles have changed then how fast would you like to go from the old handles position and rotation towards the new handle."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_handleChangeSpeed_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlData_handleChangeSpeed_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_handleChangeSpeed_Attributes = {hkbHandIkControlData_handleChangeSpeed_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkControlData_handleChangeMode_hkDescription = {"What do you want to do when the handle changes."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_handleChangeMode_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlData_handleChangeMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_handleChangeMode_Attributes = {hkbHandIkControlData_handleChangeMode_AttributesList, 1};

static const hkDescriptionAttribute hkbHandIkControlData_fixUp_hkDescription = {"Whether we want to do handIk fixup."};
static const hkInternalCustomAttributes::Attribute hkbHandIkControlData_fixUp_AttributesList[] = {
    {"hk.Description", &hkbHandIkControlData_fixUp_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbHandIkControlData_fixUp_Attributes = {hkbHandIkControlData_fixUp_AttributesList, 1};

static const hkInternalClassMember hkbHandIkControlDataClass_Members[] = {
    {"targetPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_targetPosition), &hkbHandIkControlData_targetPosition_Attributes},
    {"targetRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_targetRotation), &hkbHandIkControlData_targetRotation_Attributes},
    {"targetNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_targetNormal), &hkbHandIkControlData_targetNormal_Attributes},
    {"targetHandle", &hkbHandleClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_targetHandle), &hkbHandIkControlData_targetHandle_Attributes},
    {"transformOnFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_transformOnFraction), &hkbHandIkControlData_transformOnFraction_Attributes},
    {"normalOnFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_normalOnFraction), &hkbHandIkControlData_normalOnFraction_Attributes},
    {"fadeInDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_fadeInDuration), &hkbHandIkControlData_fadeInDuration_Attributes},
    {"fadeOutDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_fadeOutDuration), &hkbHandIkControlData_fadeOutDuration_Attributes},
    {"extrapolationTimeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_extrapolationTimeStep), &hkbHandIkControlData_extrapolationTimeStep_Attributes},
    {"handleChangeSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_handleChangeSpeed), &hkbHandIkControlData_handleChangeSpeed_Attributes},
    {"handleChangeMode", 0, hkbHandIkControlDataHandleChangeModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_handleChangeMode), &hkbHandIkControlData_handleChangeMode_Attributes},
    {"fixUp", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbHandIkControlData, m_fixUp), &hkbHandIkControlData_fixUp_Attributes},
};

namespace {
struct hkbHandIkControlData_DefaultStruct {
    int s_defaultOffsets[12];
    float m_targetPosition[4];
    float m_targetRotation[4];
    float m_targetNormal[4];
    float m_transformOnFraction;
    float m_handleChangeSpeed;
    signed char m_handleChangeMode;
};
const hkbHandIkControlData_DefaultStruct hkbHandIkControlData_Default = {
    {
        HK_OFFSET_OF(hkbHandIkControlData_DefaultStruct, m_targetPosition), HK_OFFSET_OF(hkbHandIkControlData_DefaultStruct,
        m_targetRotation), HK_OFFSET_OF(hkbHandIkControlData_DefaultStruct, m_targetNormal), -2,
        HK_OFFSET_OF(hkbHandIkControlData_DefaultStruct, m_transformOnFraction), -2, -2, -2, -2,
        HK_OFFSET_OF(hkbHandIkControlData_DefaultStruct, m_handleChangeSpeed), HK_OFFSET_OF(hkbHandIkControlData_DefaultStruct,
        m_handleChangeMode), -2
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    1.0f,
    1.0f,
    0,
};
}  // namespace

const hkClass hkbHandIkControlDataClass(
    "hkbHandIkControlData",
    0,
    sizeof(hkbHandIkControlData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbHandIkControlDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbHandIkControlDataClass_Members),
    12,
    &hkbHandIkControlData_Default,
    0,
    0,
    2);

const hkClass &hkbHandIkControlData::staticClass() {
    return hkbHandIkControlDataClass;
}

static void finishLoadedObjecthkbHandIkControlData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbHandIkControlData(f);
}

static void cleanupLoadedObjecthkbHandIkControlData(void *p) {
    static_cast<hkbHandIkControlData *>(p)->~hkbHandIkControlData();
}

const hkTypeInfo hkbHandIkControlDataTypeInfo(
    "hkbHandIkControlData",
    "!hkbHandIkControlData",
    finishLoadedObjecthkbHandIkControlData,
    cleanupLoadedObjecthkbHandIkControlData,
    0,
    sizeof(hkbHandIkControlData));
