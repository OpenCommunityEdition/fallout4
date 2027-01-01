#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/modifier/ragdoll/hkbworldfrommodelmodedata.h"

extern const hkClass hkbWorldFromModelModeDataClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *hkbWorldFromModelModeDataWorldFromModelModeEnum;
extern const hkTypeInfo hkbWorldFromModelModeDataTypeInfo;

static const hkInternalClassEnumItem hkbWorldFromModelModeDataWorldFromModelModeEnumItems[] = {
    {0, "WORLD_FROM_MODEL_MODE_USE_OLD"},
    {1, "WORLD_FROM_MODEL_MODE_USE_INPUT"},
    {2, "WORLD_FROM_MODEL_MODE_COMPUTE"},
    {3, "WORLD_FROM_MODEL_MODE_NONE"},
    {4, "WORLD_FROM_MODEL_MODE_RAGDOLL"},
};

static const hkInternalClassEnum hkbWorldFromModelModeDataEnums[] = {
    {"WorldFromModelMode", hkbWorldFromModelModeDataWorldFromModelModeEnumItems, 5, 0, 0},
};

const hkClassEnum *hkbWorldFromModelModeDataWorldFromModelModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbWorldFromModelModeDataEnums[0]);

static const hkbRoleAttribute hkbWorldFromModelModeData_poseMatchingBone0_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbWorldFromModelModeData_poseMatchingBone0_hkUi = {true, true, hkUiAttribute::NONE, "Root Bone Index", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbWorldFromModelModeData_poseMatchingBone0_hkDescription = {"The root bone used for pose matching.  Pose matching uses three bone from the ragdoll skeleton which are assumed to be representative of the pose.  The L-shaped skeleton between these three bones is matched to determine similar poses."};
static const hkInternalCustomAttributes::Attribute hkbWorldFromModelModeData_poseMatchingBone0_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbWorldFromModelModeData_poseMatchingBone0_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbWorldFromModelModeData_poseMatchingBone0_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbWorldFromModelModeData_poseMatchingBone0_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbWorldFromModelModeData_poseMatchingBone0_Attributes = {hkbWorldFromModelModeData_poseMatchingBone0_AttributesList, 3};

static const hkbRoleAttribute hkbWorldFromModelModeData_poseMatchingBone1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbWorldFromModelModeData_poseMatchingBone1_hkUi = {true, true, hkUiAttribute::NONE, "Other Bone Index 1", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbWorldFromModelModeData_poseMatchingBone1_hkDescription = {"A second bone used for pose matching."};
static const hkInternalCustomAttributes::Attribute hkbWorldFromModelModeData_poseMatchingBone1_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbWorldFromModelModeData_poseMatchingBone1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbWorldFromModelModeData_poseMatchingBone1_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbWorldFromModelModeData_poseMatchingBone1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbWorldFromModelModeData_poseMatchingBone1_Attributes = {hkbWorldFromModelModeData_poseMatchingBone1_AttributesList, 3};

static const hkbRoleAttribute hkbWorldFromModelModeData_poseMatchingBone2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbWorldFromModelModeData_poseMatchingBone2_hkUi = {true, true, hkUiAttribute::NONE, "Other Bone Index 2", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbWorldFromModelModeData_poseMatchingBone2_hkDescription = {"A third bone used for pose matching."};
static const hkInternalCustomAttributes::Attribute hkbWorldFromModelModeData_poseMatchingBone2_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbWorldFromModelModeData_poseMatchingBone2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbWorldFromModelModeData_poseMatchingBone2_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbWorldFromModelModeData_poseMatchingBone2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbWorldFromModelModeData_poseMatchingBone2_Attributes = {hkbWorldFromModelModeData_poseMatchingBone2_AttributesList, 3};

static const hkDescriptionAttribute hkbWorldFromModelModeData_mode_hkDescription = {"How to treat the world-from-model when using the powered ragdoll controller."};
static const hkInternalCustomAttributes::Attribute hkbWorldFromModelModeData_mode_AttributesList[] = {
    {"hk.Description", &hkbWorldFromModelModeData_mode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbWorldFromModelModeData_mode_Attributes = {hkbWorldFromModelModeData_mode_AttributesList, 1};

static const hkInternalClassMember hkbWorldFromModelModeDataClass_Members[] = {
    {"poseMatchingBone0", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbWorldFromModelModeData, m_poseMatchingBone0), &hkbWorldFromModelModeData_poseMatchingBone0_Attributes},
    {"poseMatchingBone1", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbWorldFromModelModeData, m_poseMatchingBone1), &hkbWorldFromModelModeData_poseMatchingBone1_Attributes},
    {"poseMatchingBone2", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbWorldFromModelModeData, m_poseMatchingBone2), &hkbWorldFromModelModeData_poseMatchingBone2_Attributes},
    {"mode", 0, hkbWorldFromModelModeDataWorldFromModelModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbWorldFromModelModeData, m_mode), &hkbWorldFromModelModeData_mode_Attributes},
};

namespace {
struct hkbWorldFromModelModeData_DefaultStruct {
    int s_defaultOffsets[4];
    short m_poseMatchingBone0;
    short m_poseMatchingBone1;
    short m_poseMatchingBone2;
    signed char m_mode;
};
const hkbWorldFromModelModeData_DefaultStruct hkbWorldFromModelModeData_Default = {
    {
        HK_OFFSET_OF(hkbWorldFromModelModeData_DefaultStruct, m_poseMatchingBone0),
        HK_OFFSET_OF(hkbWorldFromModelModeData_DefaultStruct, m_poseMatchingBone1),
        HK_OFFSET_OF(hkbWorldFromModelModeData_DefaultStruct, m_poseMatchingBone2),
        HK_OFFSET_OF(hkbWorldFromModelModeData_DefaultStruct, m_mode)
    },
    -1,
    -1,
    -1,
    3,
};
}  // namespace

const hkClass hkbWorldFromModelModeDataClass(
    "hkbWorldFromModelModeData",
    0,
    sizeof(hkbWorldFromModelModeData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbWorldFromModelModeDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbWorldFromModelModeDataClass_Members),
    4,
    &hkbWorldFromModelModeData_Default,
    0,
    0,
    0);

const hkClass &hkbWorldFromModelModeData::staticClass() {
    return hkbWorldFromModelModeDataClass;
}

static void cleanupLoadedObjecthkbWorldFromModelModeData(void *p) {
    static_cast<hkbWorldFromModelModeData *>(p)->~hkbWorldFromModelModeData();
}

const hkTypeInfo hkbWorldFromModelModeDataTypeInfo(
    "hkbWorldFromModelModeData",
    "!hkbWorldFromModelModeData",
    0,
    cleanupLoadedObjecthkbWorldFromModelModeData,
    0,
    sizeof(hkbWorldFromModelModeData));
