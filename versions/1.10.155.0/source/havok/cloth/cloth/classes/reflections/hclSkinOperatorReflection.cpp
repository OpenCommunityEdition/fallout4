#include "havok/cloth/cloth/operator/skin/hclskinoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclSkinOperatorClass;
extern const hkClass hclSkinOperatorBoneInfluenceClass;
extern const hkTypeInfo hclSkinOperatorBoneInfluenceTypeInfo;
extern const hkClass hclOperatorClass;

extern const hkTypeInfo hclSkinOperatorTypeInfo;

static const hkInternalClassMember hclSkinOperator_BoneInfluenceClass_Members[] = {
    {"boneIndex", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator::BoneInfluence, m_boneIndex), 0},
    {"weight", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator::BoneInfluence, m_weight), 0},
};

const hkClass hclSkinOperatorBoneInfluenceClass(
    "hclSkinOperatorBoneInfluence",
    0,
    sizeof(hclSkinOperator::BoneInfluence),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclSkinOperator_BoneInfluenceClass_Members),
    2,
    0,
    0,
    0,
    2);

const hkClass &hclSkinOperator::BoneInfluence::staticClass() {
    return hclSkinOperatorBoneInfluenceClass;
}

static void cleanupLoadedObjecthclSkinOperatorBoneInfluence(void *p) {
    static_cast<hclSkinOperator::BoneInfluence *>(p)->~BoneInfluence();
}

const hkTypeInfo hclSkinOperatorBoneInfluenceTypeInfo(
    "hclSkinOperatorBoneInfluence",
    "!hclSkinOperator::BoneInfluence",
    0,
    cleanupLoadedObjecthclSkinOperatorBoneInfluence,
    0,
    sizeof(hclSkinOperator::BoneInfluence));

static const hkInternalClassEnumItem hclSkinOperatorBONE_GROUP_SIZEEnumItems[] = {
    {1, "GROUP_SIZE_1"},
    {4, "GROUP_SIZE_4"},
    {8, "GROUP_SIZE_8"},
    {16, "GROUP_SIZE_16"},
};

static const hkInternalClassEnum hclSkinOperatorEnums[] = {
    {"BONE_GROUP_SIZE", hclSkinOperatorBONE_GROUP_SIZEEnumItems, 4, 0, 0},
};

const hkClassEnum *hclSkinOperatorBONE_GROUP_SIZEEnum = reinterpret_cast<const hkClassEnum *>(&hclSkinOperatorEnums[0]);

static const hkInternalClassMember hclSkinOperatorClass_Members[] = {
    {"boneInfluences", &hclSkinOperatorBoneInfluenceClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_boneInfluences), 0},
    {"boneInfluenceStartPerVertex", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_boneInfluenceStartPerVertex), 0},
    {"boneFromSkinMeshTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_boneFromSkinMeshTransforms), 0},
    {"usedBoneGroupIds", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_usedBoneGroupIds), 0},
    {"skinPositions", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_skinPositions), 0},
    {"skinNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_skinNormals), 0},
    {"skinTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_skinTangents), 0},
    {"skinBiTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_skinBiTangents), 0},
    {"inputBufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_inputBufferIndex), 0},
    {"outputBufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_outputBufferIndex), 0},
    {"transformSetIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_transformSetIndex), 0},
    {"startVertex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_startVertex), 0},
    {"endVertex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_endVertex), 0},
    {"partialSkinning", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_partialSkinning), 0},
    {"dualQuaternionSkinning", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_dualQuaternionSkinning), 0},
    {"boneGroupSize", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclSkinOperator, m_boneGroupSize), 0},
};

const hkClass hclSkinOperatorClass(
    "hclSkinOperator",
    &hclOperatorClass,
    sizeof(hclSkinOperator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclSkinOperatorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclSkinOperatorClass_Members),
    16,
    0,
    0,
    0,
    4);

const hkClass &hclSkinOperator::staticClass() {
    return hclSkinOperatorClass;
}

static void cleanupLoadedObjecthclSkinOperator(void *p) {
    static_cast<hclSkinOperator *>(p)->~hclSkinOperator();
}


