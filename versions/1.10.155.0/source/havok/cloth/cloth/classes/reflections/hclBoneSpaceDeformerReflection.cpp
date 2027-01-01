#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBoneSpaceDeformerClass;
extern const hkClass hclBoneSpaceDeformerFourBlendEntryBlockClass;
extern const hkClass hclBoneSpaceDeformerThreeBlendEntryBlockClass;
extern const hkClass hclBoneSpaceDeformerTwoBlendEntryBlockClass;
extern const hkClass hclBoneSpaceDeformerOneBlendEntryBlockClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPNClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPNTClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPNTBClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass;
extern const hkTypeInfo hclBoneSpaceDeformerFourBlendEntryBlockTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerThreeBlendEntryBlockTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerTwoBlendEntryBlockTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerOneBlendEntryBlockTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerLocalBlockPTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerLocalBlockPNTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerLocalBlockPNTTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerLocalBlockPNTBTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerLocalBlockUnpackedPTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerLocalBlockUnpackedPNTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerLocalBlockUnpackedPNTTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerLocalBlockUnpackedPNTBTypeInfo;
extern const hkTypeInfo hclBoneSpaceDeformerTypeInfo;

static const hkInternalClassMember hclBoneSpaceDeformer_FourBlendEntryBlockClass_Members[] = {
    {"vertexIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 4, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::FourBlendEntryBlock, m_vertexIndices), 0},
    {"boneIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::FourBlendEntryBlock, m_boneIndices), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 8, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hclBoneSpaceDeformer::FourBlendEntryBlock, m_padding), 0},
};

const hkClass hclBoneSpaceDeformerFourBlendEntryBlockClass(
    "hclBoneSpaceDeformerFourBlendEntryBlock",
    0,
    sizeof(hclBoneSpaceDeformer::FourBlendEntryBlock),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_FourBlendEntryBlockClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceDeformer::FourBlendEntryBlock::staticClass() {
    return hclBoneSpaceDeformerFourBlendEntryBlockClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerFourBlendEntryBlock(void *p) {
    static_cast<hclBoneSpaceDeformer::FourBlendEntryBlock *>(p)->~FourBlendEntryBlock();
}

const hkTypeInfo hclBoneSpaceDeformerFourBlendEntryBlockTypeInfo(
    "hclBoneSpaceDeformerFourBlendEntryBlock",
    "!hclBoneSpaceDeformer::FourBlendEntryBlock",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerFourBlendEntryBlock,
    0,
    sizeof(hclBoneSpaceDeformer::FourBlendEntryBlock));

static const hkInternalClassMember hclBoneSpaceDeformer_ThreeBlendEntryBlockClass_Members[] = {
    {"vertexIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 5, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::ThreeBlendEntryBlock, m_vertexIndices), 0},
    {"boneIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 15, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::ThreeBlendEntryBlock, m_boneIndices), 0},
    {"padding", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 8, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hclBoneSpaceDeformer::ThreeBlendEntryBlock, m_padding), 0},
};

const hkClass hclBoneSpaceDeformerThreeBlendEntryBlockClass(
    "hclBoneSpaceDeformerThreeBlendEntryBlock",
    0,
    sizeof(hclBoneSpaceDeformer::ThreeBlendEntryBlock),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_ThreeBlendEntryBlockClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceDeformer::ThreeBlendEntryBlock::staticClass() {
    return hclBoneSpaceDeformerThreeBlendEntryBlockClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerThreeBlendEntryBlock(void *p) {
    static_cast<hclBoneSpaceDeformer::ThreeBlendEntryBlock *>(p)->~ThreeBlendEntryBlock();
}

const hkTypeInfo hclBoneSpaceDeformerThreeBlendEntryBlockTypeInfo(
    "hclBoneSpaceDeformerThreeBlendEntryBlock",
    "!hclBoneSpaceDeformer::ThreeBlendEntryBlock",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerThreeBlendEntryBlock,
    0,
    sizeof(hclBoneSpaceDeformer::ThreeBlendEntryBlock));

static const hkInternalClassMember hclBoneSpaceDeformer_TwoBlendEntryBlockClass_Members[] = {
    {"vertexIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 8, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::TwoBlendEntryBlock, m_vertexIndices), 0},
    {"boneIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::TwoBlendEntryBlock, m_boneIndices), 0},
};

const hkClass hclBoneSpaceDeformerTwoBlendEntryBlockClass(
    "hclBoneSpaceDeformerTwoBlendEntryBlock",
    0,
    sizeof(hclBoneSpaceDeformer::TwoBlendEntryBlock),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_TwoBlendEntryBlockClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::TwoBlendEntryBlock::staticClass() {
    return hclBoneSpaceDeformerTwoBlendEntryBlockClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerTwoBlendEntryBlock(void *p) {
    static_cast<hclBoneSpaceDeformer::TwoBlendEntryBlock *>(p)->~TwoBlendEntryBlock();
}

const hkTypeInfo hclBoneSpaceDeformerTwoBlendEntryBlockTypeInfo(
    "hclBoneSpaceDeformerTwoBlendEntryBlock",
    "!hclBoneSpaceDeformer::TwoBlendEntryBlock",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerTwoBlendEntryBlock,
    0,
    sizeof(hclBoneSpaceDeformer::TwoBlendEntryBlock));

static const hkInternalClassMember hclBoneSpaceDeformer_OneBlendEntryBlockClass_Members[] = {
    {"vertexIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::OneBlendEntryBlock, m_vertexIndices), 0},
    {"boneIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::OneBlendEntryBlock, m_boneIndices), 0},
};

const hkClass hclBoneSpaceDeformerOneBlendEntryBlockClass(
    "hclBoneSpaceDeformerOneBlendEntryBlock",
    0,
    sizeof(hclBoneSpaceDeformer::OneBlendEntryBlock),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_OneBlendEntryBlockClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::OneBlendEntryBlock::staticClass() {
    return hclBoneSpaceDeformerOneBlendEntryBlockClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerOneBlendEntryBlock(void *p) {
    static_cast<hclBoneSpaceDeformer::OneBlendEntryBlock *>(p)->~OneBlendEntryBlock();
}

const hkTypeInfo hclBoneSpaceDeformerOneBlendEntryBlockTypeInfo(
    "hclBoneSpaceDeformerOneBlendEntryBlock",
    "!hclBoneSpaceDeformer::OneBlendEntryBlock",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerOneBlendEntryBlock,
    0,
    sizeof(hclBoneSpaceDeformer::OneBlendEntryBlock));

static const hkInternalClassMember hclBoneSpaceDeformer_LocalBlockPClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockP, m_localPosition), 0},
};

const hkClass hclBoneSpaceDeformerLocalBlockPClass(
    "hclBoneSpaceDeformerLocalBlockP",
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockP),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_LocalBlockPClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::LocalBlockP::staticClass() {
    return hclBoneSpaceDeformerLocalBlockPClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockP(void *p) {
    static_cast<hclBoneSpaceDeformer::LocalBlockP *>(p)->~LocalBlockP();
}

const hkTypeInfo hclBoneSpaceDeformerLocalBlockPTypeInfo(
    "hclBoneSpaceDeformerLocalBlockP",
    "!hclBoneSpaceDeformer::LocalBlockP",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockP,
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockP));

static const hkInternalClassMember hclBoneSpaceDeformer_LocalBlockPNClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockPN, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockPN, m_localNormal), 0},
};

const hkClass hclBoneSpaceDeformerLocalBlockPNClass(
    "hclBoneSpaceDeformerLocalBlockPN",
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockPN),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_LocalBlockPNClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::LocalBlockPN::staticClass() {
    return hclBoneSpaceDeformerLocalBlockPNClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPN(void *p) {
    static_cast<hclBoneSpaceDeformer::LocalBlockPN *>(p)->~LocalBlockPN();
}

const hkTypeInfo hclBoneSpaceDeformerLocalBlockPNTypeInfo(
    "hclBoneSpaceDeformerLocalBlockPN",
    "!hclBoneSpaceDeformer::LocalBlockPN",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPN,
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockPN));

static const hkInternalClassMember hclBoneSpaceDeformer_LocalBlockPNTClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockPNT, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockPNT, m_localNormal), 0},
    {"localTangent", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockPNT, m_localTangent), 0},
};

const hkClass hclBoneSpaceDeformerLocalBlockPNTClass(
    "hclBoneSpaceDeformerLocalBlockPNT",
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockPNT),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_LocalBlockPNTClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::LocalBlockPNT::staticClass() {
    return hclBoneSpaceDeformerLocalBlockPNTClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNT(void *p) {
    static_cast<hclBoneSpaceDeformer::LocalBlockPNT *>(p)->~LocalBlockPNT();
}

const hkTypeInfo hclBoneSpaceDeformerLocalBlockPNTTypeInfo(
    "hclBoneSpaceDeformerLocalBlockPNT",
    "!hclBoneSpaceDeformer::LocalBlockPNT",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNT,
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockPNT));

static const hkInternalClassMember hclBoneSpaceDeformer_LocalBlockPNTBClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockPNTB, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockPNTB, m_localNormal), 0},
    {"localTangent", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockPNTB, m_localTangent), 0},
    {"localBiTangent", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockPNTB, m_localBiTangent), 0},
};

const hkClass hclBoneSpaceDeformerLocalBlockPNTBClass(
    "hclBoneSpaceDeformerLocalBlockPNTB",
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockPNTB),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_LocalBlockPNTBClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::LocalBlockPNTB::staticClass() {
    return hclBoneSpaceDeformerLocalBlockPNTBClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNTB(void *p) {
    static_cast<hclBoneSpaceDeformer::LocalBlockPNTB *>(p)->~LocalBlockPNTB();
}

const hkTypeInfo hclBoneSpaceDeformerLocalBlockPNTBTypeInfo(
    "hclBoneSpaceDeformerLocalBlockPNTB",
    "!hclBoneSpaceDeformer::LocalBlockPNTB",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockPNTB,
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockPNTB));

static const hkInternalClassMember hclBoneSpaceDeformer_LocalBlockUnpackedPClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedP, m_localPosition), 0},
};

const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPClass(
    "hclBoneSpaceDeformerLocalBlockUnpackedP",
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedP),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_LocalBlockUnpackedPClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::LocalBlockUnpackedP::staticClass() {
    return hclBoneSpaceDeformerLocalBlockUnpackedPClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedP(void *p) {
    static_cast<hclBoneSpaceDeformer::LocalBlockUnpackedP *>(p)->~LocalBlockUnpackedP();
}

const hkTypeInfo hclBoneSpaceDeformerLocalBlockUnpackedPTypeInfo(
    "hclBoneSpaceDeformerLocalBlockUnpackedP",
    "!hclBoneSpaceDeformer::LocalBlockUnpackedP",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedP,
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedP));

static const hkInternalClassMember hclBoneSpaceDeformer_LocalBlockUnpackedPNClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedPN, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedPN, m_localNormal), 0},
};

const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNClass(
    "hclBoneSpaceDeformerLocalBlockUnpackedPN",
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedPN),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_LocalBlockUnpackedPNClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::LocalBlockUnpackedPN::staticClass() {
    return hclBoneSpaceDeformerLocalBlockUnpackedPNClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPN(void *p) {
    static_cast<hclBoneSpaceDeformer::LocalBlockUnpackedPN *>(p)->~LocalBlockUnpackedPN();
}

const hkTypeInfo hclBoneSpaceDeformerLocalBlockUnpackedPNTypeInfo(
    "hclBoneSpaceDeformerLocalBlockUnpackedPN",
    "!hclBoneSpaceDeformer::LocalBlockUnpackedPN",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPN,
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedPN));

static const hkInternalClassMember hclBoneSpaceDeformer_LocalBlockUnpackedPNTClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedPNT, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedPNT, m_localNormal), 0},
    {"localTangent", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedPNT, m_localTangent), 0},
};

const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTClass(
    "hclBoneSpaceDeformerLocalBlockUnpackedPNT",
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedPNT),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_LocalBlockUnpackedPNTClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::LocalBlockUnpackedPNT::staticClass() {
    return hclBoneSpaceDeformerLocalBlockUnpackedPNTClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNT(void *p) {
    static_cast<hclBoneSpaceDeformer::LocalBlockUnpackedPNT *>(p)->~LocalBlockUnpackedPNT();
}

const hkTypeInfo hclBoneSpaceDeformerLocalBlockUnpackedPNTTypeInfo(
    "hclBoneSpaceDeformerLocalBlockUnpackedPNT",
    "!hclBoneSpaceDeformer::LocalBlockUnpackedPNT",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNT,
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedPNT));

static const hkInternalClassMember hclBoneSpaceDeformer_LocalBlockUnpackedPNTBClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, m_localNormal), 0},
    {"localTangent", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, m_localTangent), 0},
    {"localBiTangent", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, m_localBiTangent), 0},
};

const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass(
    "hclBoneSpaceDeformerLocalBlockUnpackedPNTB",
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformer_LocalBlockUnpackedPNTBClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::LocalBlockUnpackedPNTB::staticClass() {
    return hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass;
}

static void cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNTB(void *p) {
    static_cast<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *>(p)->~LocalBlockUnpackedPNTB();
}

const hkTypeInfo hclBoneSpaceDeformerLocalBlockUnpackedPNTBTypeInfo(
    "hclBoneSpaceDeformerLocalBlockUnpackedPNTB",
    "!hclBoneSpaceDeformer::LocalBlockUnpackedPNTB",
    0,
    cleanupLoadedObjecthclBoneSpaceDeformerLocalBlockUnpackedPNTB,
    0,
    sizeof(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB));

static const hkInternalClassEnumItem hclBoneSpaceDeformerControlByteEnumItems[] = {
    {0, "FOUR_BLEND"},
    {1, "THREE_BLEND"},
    {2, "TWO_BLEND"},
    {3, "ONE_BLEND"},
    {4, "NEXT_SPU_BATCH"},
};

static const hkInternalClassEnum hclBoneSpaceDeformerEnums[] = {
    {"ControlByte", hclBoneSpaceDeformerControlByteEnumItems, 5, 0, 0},
};

const hkClassEnum *hclBoneSpaceDeformerControlByteEnum = reinterpret_cast<const hkClassEnum *>(&hclBoneSpaceDeformerEnums[0]);

static const hkInternalClassMember hclBoneSpaceDeformerClass_Members[] = {
    {"fourBlendEntries", &hclBoneSpaceDeformerFourBlendEntryBlockClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceDeformer, m_fourBlendEntries), 0},
    {"threeBlendEntries", &hclBoneSpaceDeformerThreeBlendEntryBlockClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceDeformer, m_threeBlendEntries), 0},
    {"twoBlendEntries", &hclBoneSpaceDeformerTwoBlendEntryBlockClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceDeformer, m_twoBlendEntries), 0},
    {"oneBlendEntries", &hclBoneSpaceDeformerOneBlendEntryBlockClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceDeformer, m_oneBlendEntries), 0},
    {"controlBytes", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclBoneSpaceDeformer, m_controlBytes), 0},
    {"startVertexIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceDeformer, m_startVertexIndex), 0},
    {"endVertexIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceDeformer, m_endVertexIndex), 0},
    {"batchSizeSpu", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceDeformer, m_batchSizeSpu), 0},
    {"partialWrite", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceDeformer, m_partialWrite), 0},
};

const hkClass hclBoneSpaceDeformerClass(
    "hclBoneSpaceDeformer",
    0,
    sizeof(hclBoneSpaceDeformer),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclBoneSpaceDeformerEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceDeformerClass_Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceDeformer::staticClass() {
    return hclBoneSpaceDeformerClass;
}

static void finishLoadedObjecthclBoneSpaceDeformer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBoneSpaceDeformer(f);
}

static void cleanupLoadedObjecthclBoneSpaceDeformer(void *p) {
    static_cast<hclBoneSpaceDeformer *>(p)->~hclBoneSpaceDeformer();
}

const hkTypeInfo hclBoneSpaceDeformerTypeInfo(
    "hclBoneSpaceDeformer",
    "!hclBoneSpaceDeformer",
    finishLoadedObjecthclBoneSpaceDeformer,
    cleanupLoadedObjecthclBoneSpaceDeformer,
    0,
    sizeof(hclBoneSpaceDeformer));
