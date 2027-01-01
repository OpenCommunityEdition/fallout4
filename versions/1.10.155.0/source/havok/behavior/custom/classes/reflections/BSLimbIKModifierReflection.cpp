#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/modifier/bslimbik/bslimbikmodifier.h"

extern const hkClass BSLimbIKModifierClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSLimbIKModifierTypeInfo;

static const hkRangeRealAttribute BSLimbIKModifier_limitAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSLimbIKModifier_limitAngleDegrees_hkDescription = {"Maximum pitch angle that the limb may be raised, in degrees."};
static const hkInternalCustomAttributes::Attribute BSLimbIKModifier_limitAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &BSLimbIKModifier_limitAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLimbIKModifier_limitAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbIKModifier_limitAngleDegrees_Attributes = {BSLimbIKModifier_limitAngleDegrees_AttributesList, 2};

static const hkbRoleAttribute BSLimbIKModifier_startBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSLimbIKModifier_startBoneIndex_hkDescription = {"Index of the first bone in the limb chain"};
static const hkInternalCustomAttributes::Attribute BSLimbIKModifier_startBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLimbIKModifier_startBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLimbIKModifier_startBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbIKModifier_startBoneIndex_Attributes = {BSLimbIKModifier_startBoneIndex_AttributesList, 2};

static const hkbRoleAttribute BSLimbIKModifier_endBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSLimbIKModifier_endBoneIndex_hkDescription = {"Index of the last bone in the limb chain"};
static const hkInternalCustomAttributes::Attribute BSLimbIKModifier_endBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLimbIKModifier_endBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLimbIKModifier_endBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbIKModifier_endBoneIndex_Attributes = {BSLimbIKModifier_endBoneIndex_AttributesList, 2};

static const hkRangeRealAttribute BSLimbIKModifier_gain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLimbIKModifier_gain_hkDescription = {"Gain used to smooth out the motion when the limb is raised to a target angle."};
static const hkInternalCustomAttributes::Attribute BSLimbIKModifier_gain_AttributesList[] = {
    {"hk.RangeReal", &BSLimbIKModifier_gain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLimbIKModifier_gain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbIKModifier_gain_Attributes = {BSLimbIKModifier_gain_AttributesList, 2};

static const hkRangeRealAttribute BSLimbIKModifier_boneRadius_hkRangeReal(0.0f, 10.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute BSLimbIKModifier_boneRadius_hkDescription = {"The radius for the bones within the limb."};
static const hkInternalCustomAttributes::Attribute BSLimbIKModifier_boneRadius_AttributesList[] = {
    {"hk.RangeReal", &BSLimbIKModifier_boneRadius_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLimbIKModifier_boneRadius_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbIKModifier_boneRadius_Attributes = {BSLimbIKModifier_boneRadius_AttributesList, 2};

static const hkRangeRealAttribute BSLimbIKModifier_castOffset_hkRangeReal(0.0f, 50.0f, 0.0f, 50.0f);
static const hkDescriptionAttribute BSLimbIKModifier_castOffset_hkDescription = {"The offset above the bones in the limb from which to begin the downward ray-cast from."};
static const hkInternalCustomAttributes::Attribute BSLimbIKModifier_castOffset_AttributesList[] = {
    {"hk.RangeReal", &BSLimbIKModifier_castOffset_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLimbIKModifier_castOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbIKModifier_castOffset_Attributes = {BSLimbIKModifier_castOffset_AttributesList, 2};

const hkInternalClassMember BSLimbIKModifier::Members[] = {
    {"limitAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLimbIKModifier, m_limitAngleDegrees), &BSLimbIKModifier_limitAngleDegrees_Attributes},
    {"currentAngle", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLimbIKModifier, m_currentAngle), 0},
    {"startBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLimbIKModifier, m_startBoneIndex), &BSLimbIKModifier_startBoneIndex_Attributes},
    {"endBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLimbIKModifier, m_endBoneIndex), &BSLimbIKModifier_endBoneIndex_Attributes},
    {"gain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLimbIKModifier, m_gain), &BSLimbIKModifier_gain_Attributes},
    {"boneRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLimbIKModifier, m_boneRadius), &BSLimbIKModifier_boneRadius_Attributes},
    {"castOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLimbIKModifier, m_castOffset), &BSLimbIKModifier_castOffset_Attributes},
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLimbIKModifier, m_timeStep), 0},
    {"pSkeletonMemory", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLimbIKModifier, m_pSkeletonMemory), 0},
};

namespace {
struct BSLimbIKModifier_DefaultStruct {
    int s_defaultOffsets[9];
    float m_limitAngleDegrees;
    short m_startBoneIndex;
    short m_endBoneIndex;
    float m_gain;
    float m_boneRadius;
    float m_castOffset;
};
const BSLimbIKModifier_DefaultStruct BSLimbIKModifier_Default = {
    {
        HK_OFFSET_OF(BSLimbIKModifier_DefaultStruct, m_limitAngleDegrees), -1, HK_OFFSET_OF(BSLimbIKModifier_DefaultStruct,
        m_startBoneIndex), HK_OFFSET_OF(BSLimbIKModifier_DefaultStruct, m_endBoneIndex),
        HK_OFFSET_OF(BSLimbIKModifier_DefaultStruct, m_gain), HK_OFFSET_OF(BSLimbIKModifier_DefaultStruct, m_boneRadius),
        HK_OFFSET_OF(BSLimbIKModifier_DefaultStruct, m_castOffset), -1, -1
    },
    90.0f,
    -1,
    -1,
    0.5f,
    0.8f,
    3.0f,
};
}  // namespace

const hkClass BSLimbIKModifierClass(
    "BSLimbIKModifier",
    &hkbModifierClass,
    sizeof(BSLimbIKModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSLimbIKModifier::Members),
    9,
    &BSLimbIKModifier_Default,
    0,
    0,
    0);

const hkClass &BSLimbIKModifier::staticClass() {
    return BSLimbIKModifierClass;
}

static void finishLoadedObjectBSLimbIKModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSLimbIKModifier(f);
}

static void cleanupLoadedObjectBSLimbIKModifier(void *p) {
    static_cast<BSLimbIKModifier *>(p)->~BSLimbIKModifier();
}

static const void *getVtableBSLimbIKModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSLimbIKModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSLimbIKModifier(f);
    return u.pointer;
}

const hkTypeInfo BSLimbIKModifierTypeInfo(
    "BSLimbIKModifier",
    "!BSLimbIKModifier",
    finishLoadedObjectBSLimbIKModifier,
    cleanupLoadedObjectBSLimbIKModifier,
    getVtableBSLimbIKModifier(),
    sizeof(BSLimbIKModifier));
