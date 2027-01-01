#include "havok/behavior/custom/modifier/bsreversespinetwist/bsreversespinetwistmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSSpringStateClass;
extern const hkClass BSReverseSpineTwistModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSReverseSpineTwistModifierTypeInfo;
extern const hkTypeInfo BSSpringStateTypeInfo;

static const hkDescriptionAttribute BSReverseSpineTwistModifier_isAdditive_hkDescription = {"If true the reverse twist is applied on TOP of the bone's rotation"};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_isAdditive_AttributesList[] = {
    {"hk.Description", &BSReverseSpineTwistModifier_isAdditive_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_isAdditive_Attributes = {BSReverseSpineTwistModifier_isAdditive_AttributesList, 1};

static const hkbRoleAttribute BSReverseSpineTwistModifier_COMIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSReverseSpineTwistModifier_COMIndex_hkDescription = {"The COM bone in the chain. It will be rotated to compensate for the bone chain's rotation."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_COMIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSReverseSpineTwistModifier_COMIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_COMIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_COMIndex_Attributes = {BSReverseSpineTwistModifier_COMIndex_AttributesList, 2};

static const hkbRoleAttribute BSReverseSpineTwistModifier_Bone0Index_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSReverseSpineTwistModifier_Bone0Index_hkDescription = {"The first bone in the chain. Closest to the Root, furthest from the Shoulders."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_Bone0Index_AttributesList[] = {
    {"hkb.RoleAttribute", &BSReverseSpineTwistModifier_Bone0Index_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_Bone0Index_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_Bone0Index_Attributes = {BSReverseSpineTwistModifier_Bone0Index_AttributesList, 2};

static const hkDescriptionAttribute BSReverseSpineTwistModifier_Bone0Translate_hkDescription = {"The translation to apply to the first bone"};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_Bone0Translate_AttributesList[] = {
    {"hk.Description", &BSReverseSpineTwistModifier_Bone0Translate_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_Bone0Translate_Attributes = {BSReverseSpineTwistModifier_Bone0Translate_AttributesList, 1};

static const hkDescriptionAttribute BSReverseSpineTwistModifier_Bone0Rotate_hkDescription = {"The rotation to apply to the first bone."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_Bone0Rotate_AttributesList[] = {
    {"hk.Description", &BSReverseSpineTwistModifier_Bone0Rotate_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_Bone0Rotate_Attributes = {BSReverseSpineTwistModifier_Bone0Rotate_AttributesList, 1};

static const hkbRoleAttribute BSReverseSpineTwistModifier_Bone1Index_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSReverseSpineTwistModifier_Bone1Index_hkDescription = {"The second bone in the chain."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_Bone1Index_AttributesList[] = {
    {"hkb.RoleAttribute", &BSReverseSpineTwistModifier_Bone1Index_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_Bone1Index_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_Bone1Index_Attributes = {BSReverseSpineTwistModifier_Bone1Index_AttributesList, 2};

static const hkDescriptionAttribute BSReverseSpineTwistModifier_Bone1Translate_hkDescription = {"The translation to apply to the second bone"};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_Bone1Translate_AttributesList[] = {
    {"hk.Description", &BSReverseSpineTwistModifier_Bone1Translate_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_Bone1Translate_Attributes = {BSReverseSpineTwistModifier_Bone1Translate_AttributesList, 1};

static const hkDescriptionAttribute BSReverseSpineTwistModifier_Bone1Rotate_hkDescription = {"The rotation to apply to the second bone."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_Bone1Rotate_AttributesList[] = {
    {"hk.Description", &BSReverseSpineTwistModifier_Bone1Rotate_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_Bone1Rotate_Attributes = {BSReverseSpineTwistModifier_Bone1Rotate_AttributesList, 1};

static const hkbRoleAttribute BSReverseSpineTwistModifier_Bone2Index_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSReverseSpineTwistModifier_Bone2Index_hkDescription = {"The third bone in the chain. Closest to the Shoulders, furthest from the Root."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_Bone2Index_AttributesList[] = {
    {"hkb.RoleAttribute", &BSReverseSpineTwistModifier_Bone2Index_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_Bone2Index_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_Bone2Index_Attributes = {BSReverseSpineTwistModifier_Bone2Index_AttributesList, 2};

static const hkRangeRealAttribute BSReverseSpineTwistModifier_RunSpeed_hkRangeReal(1.0f, 10000.0f, 1.0f, 10000.0f);
static const hkDescriptionAttribute BSReverseSpineTwistModifier_RunSpeed_hkDescription = {"The running speed of the character."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_RunSpeed_AttributesList[] = {
    {"hk.RangeReal", &BSReverseSpineTwistModifier_RunSpeed_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_RunSpeed_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_RunSpeed_Attributes = {BSReverseSpineTwistModifier_RunSpeed_AttributesList, 2};

static const hkRangeRealAttribute BSReverseSpineTwistModifier_WalkSpeed_hkRangeReal(1.0f, 10000.0f, 1.0f, 10000.0f);
static const hkDescriptionAttribute BSReverseSpineTwistModifier_WalkSpeed_hkDescription = {"The walking speed of the character."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_WalkSpeed_AttributesList[] = {
    {"hk.RangeReal", &BSReverseSpineTwistModifier_WalkSpeed_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_WalkSpeed_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_WalkSpeed_Attributes = {BSReverseSpineTwistModifier_WalkSpeed_AttributesList, 2};

static const hkRangeRealAttribute BSReverseSpineTwistModifier_MaxZRotationRun_hkRangeReal(1.0f, 90.0f, 1.0f, 90.0f);
static const hkDescriptionAttribute BSReverseSpineTwistModifier_MaxZRotationRun_hkDescription = {"The maximum we want to allow the spine to bend on the Z axis while running (modelspace) ."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_MaxZRotationRun_AttributesList[] = {
    {"hk.RangeReal", &BSReverseSpineTwistModifier_MaxZRotationRun_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_MaxZRotationRun_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_MaxZRotationRun_Attributes = {BSReverseSpineTwistModifier_MaxZRotationRun_AttributesList, 2};

static const hkRangeRealAttribute BSReverseSpineTwistModifier_MaxZRotationWalk_hkRangeReal(1.0f, 90.0f, 1.0f, 90.0f);
static const hkDescriptionAttribute BSReverseSpineTwistModifier_MaxZRotationWalk_hkDescription = {"The maximum we want to allow the spine to bend on the Z axis while walking (modelspace) ."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_MaxZRotationWalk_AttributesList[] = {
    {"hk.RangeReal", &BSReverseSpineTwistModifier_MaxZRotationWalk_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_MaxZRotationWalk_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_MaxZRotationWalk_Attributes = {BSReverseSpineTwistModifier_MaxZRotationWalk_AttributesList, 2};

static const hkRangeRealAttribute BSReverseSpineTwistModifier_MaxTurnDeltaRun_hkRangeReal(0.0f, 720.0f, 0.0f, 720.0f);
static const hkDescriptionAttribute BSReverseSpineTwistModifier_MaxTurnDeltaRun_hkDescription = {"The maximum turn delta (+/-) which affects the spring calculation while running."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_MaxTurnDeltaRun_AttributesList[] = {
    {"hk.RangeReal", &BSReverseSpineTwistModifier_MaxTurnDeltaRun_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_MaxTurnDeltaRun_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_MaxTurnDeltaRun_Attributes = {BSReverseSpineTwistModifier_MaxTurnDeltaRun_AttributesList, 2};

static const hkRangeRealAttribute BSReverseSpineTwistModifier_MaxTurnDeltaWalk_hkRangeReal(0.0f, 720.0f, 0.0f, 720.0f);
static const hkDescriptionAttribute BSReverseSpineTwistModifier_MaxTurnDeltaWalk_hkDescription = {"The maximum turn delta (+/-) which affects the spring calculation while walking."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_MaxTurnDeltaWalk_AttributesList[] = {
    {"hk.RangeReal", &BSReverseSpineTwistModifier_MaxTurnDeltaWalk_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_MaxTurnDeltaWalk_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_MaxTurnDeltaWalk_Attributes = {BSReverseSpineTwistModifier_MaxTurnDeltaWalk_AttributesList, 2};

static const hkRangeRealAttribute BSReverseSpineTwistModifier_IN_Speed_hkRangeReal(-10000.0f, 10000.0f, -10000.0f, 10000.0f);
static const hkDescriptionAttribute BSReverseSpineTwistModifier_IN_Speed_hkDescription = {"IN: The speed of the object."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_IN_Speed_AttributesList[] = {
    {"hk.RangeReal", &BSReverseSpineTwistModifier_IN_Speed_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSReverseSpineTwistModifier_IN_Speed_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_IN_Speed_Attributes = {BSReverseSpineTwistModifier_IN_Speed_AttributesList, 2};

static const hkDescriptionAttribute BSReverseSpineTwistModifier_SpringZ_hkDescription = {"The spring state which smooths the spine bending."};
static const hkInternalCustomAttributes::Attribute BSReverseSpineTwistModifier_SpringZ_AttributesList[] = {
    {"hk.Description", &BSReverseSpineTwistModifier_SpringZ_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSReverseSpineTwistModifier_SpringZ_Attributes = {BSReverseSpineTwistModifier_SpringZ_AttributesList, 1};

const hkInternalClassMember BSReverseSpineTwistModifier::Members[] = {
    {"isAdditive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_isAdditive), &BSReverseSpineTwistModifier_isAdditive_Attributes},
    {"COMIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_COMIndex), &BSReverseSpineTwistModifier_COMIndex_Attributes},
    {"Bone0Index", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_Bone0Index), &BSReverseSpineTwistModifier_Bone0Index_Attributes},
    {"Bone0Translate", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_Bone0Translate), &BSReverseSpineTwistModifier_Bone0Translate_Attributes},
    {"Bone0Rotate", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_Bone0Rotate), &BSReverseSpineTwistModifier_Bone0Rotate_Attributes},
    {"Bone1Index", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_Bone1Index), &BSReverseSpineTwistModifier_Bone1Index_Attributes},
    {"Bone1Translate", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_Bone1Translate), &BSReverseSpineTwistModifier_Bone1Translate_Attributes},
    {"Bone1Rotate", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_Bone1Rotate), &BSReverseSpineTwistModifier_Bone1Rotate_Attributes},
    {"Bone2Index", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_Bone2Index), &BSReverseSpineTwistModifier_Bone2Index_Attributes},
    {"RunSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_RunSpeed), &BSReverseSpineTwistModifier_RunSpeed_Attributes},
    {"WalkSpeed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_WalkSpeed), &BSReverseSpineTwistModifier_WalkSpeed_Attributes},
    {"MaxZRotationRun", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_MaxZRotationRun), &BSReverseSpineTwistModifier_MaxZRotationRun_Attributes},
    {"MaxZRotationWalk", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_MaxZRotationWalk), &BSReverseSpineTwistModifier_MaxZRotationWalk_Attributes},
    {"MaxTurnDeltaRun", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_MaxTurnDeltaRun), &BSReverseSpineTwistModifier_MaxTurnDeltaRun_Attributes},
    {"MaxTurnDeltaWalk", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_MaxTurnDeltaWalk), &BSReverseSpineTwistModifier_MaxTurnDeltaWalk_Attributes},
    {"IN_Speed", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_IN_Speed), &BSReverseSpineTwistModifier_IN_Speed_Attributes},
    {"SpringZ", &BSSpringStateClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_SpringZ), &BSReverseSpineTwistModifier_SpringZ_Attributes},
    {"parentOfBone0ToCOMIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSReverseSpineTwistModifier, m_parentOfBone0ToCOMIndices), 0},
};

namespace {
struct BSReverseSpineTwistModifier_DefaultStruct {
    int s_defaultOffsets[18];
    signed char m_isAdditive;
    short m_COMIndex;
    short m_Bone0Index;
    float m_Bone0Translate[4];
    float m_Bone0Rotate[4];
    short m_Bone1Index;
    float m_Bone1Translate[4];
    float m_Bone1Rotate[4];
    short m_Bone2Index;
    float m_RunSpeed;
    float m_WalkSpeed;
    float m_MaxZRotationRun;
    float m_MaxZRotationWalk;
    float m_MaxTurnDeltaRun;
    float m_MaxTurnDeltaWalk;
};
const BSReverseSpineTwistModifier_DefaultStruct BSReverseSpineTwistModifier_Default = {
    {
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_isAdditive),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_COMIndex),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_Bone0Index),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_Bone0Translate),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_Bone0Rotate),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_Bone1Index),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_Bone1Translate),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_Bone1Rotate),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_Bone2Index),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_RunSpeed),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_WalkSpeed),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_MaxZRotationRun),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_MaxZRotationWalk),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_MaxTurnDeltaRun),
        HK_OFFSET_OF(BSReverseSpineTwistModifier_DefaultStruct, m_MaxTurnDeltaWalk), -2, -1, -1
    },
    1,
    -1,
    -1,
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    -1,
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    -1,
    400.0f,
    80.0f,
    30.0f,
    30.0f,
    90.0f,
    90.0f,
};
}  // namespace

const hkClass BSReverseSpineTwistModifierClass(
    "BSReverseSpineTwistModifier",
    &hkbModifierClass,
    sizeof(BSReverseSpineTwistModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSReverseSpineTwistModifier::Members),
    18,
    &BSReverseSpineTwistModifier_Default,
    0,
    0,
    2);

const hkClass &BSReverseSpineTwistModifier::staticClass() {
    return BSReverseSpineTwistModifierClass;
}

static void finishLoadedObjectBSReverseSpineTwistModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSReverseSpineTwistModifier(f);
}

static void cleanupLoadedObjectBSReverseSpineTwistModifier(void *p) {
    static_cast<BSReverseSpineTwistModifier *>(p)->~BSReverseSpineTwistModifier();
}

static const void *getVtableBSReverseSpineTwistModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSReverseSpineTwistModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSReverseSpineTwistModifier(f);
    return u.pointer;
}

const hkTypeInfo BSReverseSpineTwistModifierTypeInfo(
    "BSReverseSpineTwistModifier",
    "!BSReverseSpineTwistModifier",
    finishLoadedObjectBSReverseSpineTwistModifier,
    cleanupLoadedObjectBSReverseSpineTwistModifier,
    getVtableBSReverseSpineTwistModifier(),
    sizeof(BSReverseSpineTwistModifier));

static const hkRangeRealAttribute BSSpringState_SpringConstant_hkRangeReal(0.1f, 100000.0f, 0.1f, 100000.0f);
static const hkDescriptionAttribute BSSpringState_SpringConstant_hkDescription = {"The spring's strength. The higher the value, the faster equilibrium will be reached."};
static const hkInternalCustomAttributes::Attribute BSSpringState_SpringConstant_AttributesList[] = {
    {"hk.RangeReal", &BSSpringState_SpringConstant_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSSpringState_SpringConstant_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSSpringState_SpringConstant_Attributes = {BSSpringState_SpringConstant_AttributesList, 2};

static const hkRangeRealAttribute BSSpringState_IN_ValueToSmooth_hkRangeReal(-100000.0f, 100000.0f, -100000.0f, 100000.0f);
static const hkDescriptionAttribute BSSpringState_IN_ValueToSmooth_hkDescription = {"IN: The value to apply smoothing to."};
static const hkInternalCustomAttributes::Attribute BSSpringState_IN_ValueToSmooth_AttributesList[] = {
    {"hk.RangeReal", &BSSpringState_IN_ValueToSmooth_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSSpringState_IN_ValueToSmooth_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSSpringState_IN_ValueToSmooth_Attributes = {BSSpringState_IN_ValueToSmooth_AttributesList, 2};

static const hkInternalClassMember BSSpringStateClass_Members[] = {
    {"SpringConstant", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSSpringState, m_SpringConstant), &BSSpringState_SpringConstant_Attributes},
    {"IN_ValueToSmooth", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSSpringState, m_IN_ValueToSmooth), &BSSpringState_IN_ValueToSmooth_Attributes},
    {"Current", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSSpringState, m_Current), 0},
    {"Equilibrium", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSSpringState, m_Equilibrium), 0},
    {"Velocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSSpringState, m_Velocity), 0},
};

namespace {
struct BSSpringState_DefaultStruct {
    int s_defaultOffsets[5];
    float m_SpringConstant;
};
const BSSpringState_DefaultStruct BSSpringState_Default = {
    {HK_OFFSET_OF(BSSpringState_DefaultStruct, m_SpringConstant), -2, -1, -1, -1},
    10.0f,
};
}  // namespace

const hkClass BSSpringStateClass(
    "BSSpringState",
    0,
    sizeof(BSSpringState),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSSpringStateClass_Members),
    5,
    &BSSpringState_Default,
    0,
    0,
    2);

const hkClass &BSSpringState::staticClass() {
    return BSSpringStateClass;
}

static void finishLoadedObjectBSSpringState(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSSpringState(f);
}

static void cleanupLoadedObjectBSSpringState(void *p) {
    static_cast<BSSpringState *>(p)->~BSSpringState();
}

const hkTypeInfo BSSpringStateTypeInfo(
    "BSSpringState",
    "!BSSpringState",
    finishLoadedObjectBSSpringState,
    cleanupLoadedObjectBSSpringState,
    0,
    sizeof(BSSpringState));
