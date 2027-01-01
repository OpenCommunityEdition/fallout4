#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclObjectSpaceDeformerClass;
extern const hkClass hclObjectSpaceDeformerFourBlendEntryBlockClass;
extern const hkClass hclObjectSpaceDeformerThreeBlendEntryBlockClass;
extern const hkClass hclObjectSpaceDeformerTwoBlendEntryBlockClass;
extern const hkClass hclObjectSpaceDeformerOneBlendEntryBlockClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPNClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPNTClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPNTBClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass;
extern const hkTypeInfo hclObjectSpaceDeformerFourBlendEntryBlockTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerThreeBlendEntryBlockTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerTwoBlendEntryBlockTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerOneBlendEntryBlockTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerLocalBlockPTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerLocalBlockPNTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerLocalBlockPNTTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerLocalBlockPNTBTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerLocalBlockUnpackedPTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerLocalBlockUnpackedPNTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerLocalBlockUnpackedPNTTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerLocalBlockUnpackedPNTBTypeInfo;
extern const hkTypeInfo hclObjectSpaceDeformerTypeInfo;

static const hkInternalClassMember hclObjectSpaceDeformer_FourBlendEntryBlockClass_Members[] = {
    {"vertexIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::FourBlendEntryBlock, m_vertexIndices), 0},
    {"boneIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::FourBlendEntryBlock, m_boneIndices), 0},
    {"boneWeights", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::FourBlendEntryBlock, m_boneWeights), 0},
};

const hkClass hclObjectSpaceDeformerFourBlendEntryBlockClass(
    "hclObjectSpaceDeformerFourBlendEntryBlock",
    0,
    sizeof(hclObjectSpaceDeformer::FourBlendEntryBlock),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_FourBlendEntryBlockClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::FourBlendEntryBlock::staticClass() {
    return hclObjectSpaceDeformerFourBlendEntryBlockClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerFourBlendEntryBlock(void *p) {
    static_cast<hclObjectSpaceDeformer::FourBlendEntryBlock *>(p)->~FourBlendEntryBlock();
}

const hkTypeInfo hclObjectSpaceDeformerFourBlendEntryBlockTypeInfo(
    "hclObjectSpaceDeformerFourBlendEntryBlock",
    "!hclObjectSpaceDeformer::FourBlendEntryBlock",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerFourBlendEntryBlock,
    0,
    sizeof(hclObjectSpaceDeformer::FourBlendEntryBlock));

static const hkInternalClassMember hclObjectSpaceDeformer_ThreeBlendEntryBlockClass_Members[] = {
    {"vertexIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::ThreeBlendEntryBlock, m_vertexIndices), 0},
    {"boneIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 48, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::ThreeBlendEntryBlock, m_boneIndices), 0},
    {"boneWeights", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 48, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::ThreeBlendEntryBlock, m_boneWeights), 0},
};

const hkClass hclObjectSpaceDeformerThreeBlendEntryBlockClass(
    "hclObjectSpaceDeformerThreeBlendEntryBlock",
    0,
    sizeof(hclObjectSpaceDeformer::ThreeBlendEntryBlock),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_ThreeBlendEntryBlockClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::ThreeBlendEntryBlock::staticClass() {
    return hclObjectSpaceDeformerThreeBlendEntryBlockClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerThreeBlendEntryBlock(void *p) {
    static_cast<hclObjectSpaceDeformer::ThreeBlendEntryBlock *>(p)->~ThreeBlendEntryBlock();
}

const hkTypeInfo hclObjectSpaceDeformerThreeBlendEntryBlockTypeInfo(
    "hclObjectSpaceDeformerThreeBlendEntryBlock",
    "!hclObjectSpaceDeformer::ThreeBlendEntryBlock",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerThreeBlendEntryBlock,
    0,
    sizeof(hclObjectSpaceDeformer::ThreeBlendEntryBlock));

static const hkInternalClassMember hclObjectSpaceDeformer_TwoBlendEntryBlockClass_Members[] = {
    {"vertexIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::TwoBlendEntryBlock, m_vertexIndices), 0},
    {"boneIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 32, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::TwoBlendEntryBlock, m_boneIndices), 0},
    {"boneWeights", 0, 0, hkClassMember::TYPE_UINT8, hkClassMember::TYPE_VOID, 32, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::TwoBlendEntryBlock, m_boneWeights), 0},
};

const hkClass hclObjectSpaceDeformerTwoBlendEntryBlockClass(
    "hclObjectSpaceDeformerTwoBlendEntryBlock",
    0,
    sizeof(hclObjectSpaceDeformer::TwoBlendEntryBlock),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_TwoBlendEntryBlockClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::TwoBlendEntryBlock::staticClass() {
    return hclObjectSpaceDeformerTwoBlendEntryBlockClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerTwoBlendEntryBlock(void *p) {
    static_cast<hclObjectSpaceDeformer::TwoBlendEntryBlock *>(p)->~TwoBlendEntryBlock();
}

const hkTypeInfo hclObjectSpaceDeformerTwoBlendEntryBlockTypeInfo(
    "hclObjectSpaceDeformerTwoBlendEntryBlock",
    "!hclObjectSpaceDeformer::TwoBlendEntryBlock",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerTwoBlendEntryBlock,
    0,
    sizeof(hclObjectSpaceDeformer::TwoBlendEntryBlock));

static const hkInternalClassMember hclObjectSpaceDeformer_OneBlendEntryBlockClass_Members[] = {
    {"vertexIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::OneBlendEntryBlock, m_vertexIndices), 0},
    {"boneIndices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::OneBlendEntryBlock, m_boneIndices), 0},
};

const hkClass hclObjectSpaceDeformerOneBlendEntryBlockClass(
    "hclObjectSpaceDeformerOneBlendEntryBlock",
    0,
    sizeof(hclObjectSpaceDeformer::OneBlendEntryBlock),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_OneBlendEntryBlockClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::OneBlendEntryBlock::staticClass() {
    return hclObjectSpaceDeformerOneBlendEntryBlockClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerOneBlendEntryBlock(void *p) {
    static_cast<hclObjectSpaceDeformer::OneBlendEntryBlock *>(p)->~OneBlendEntryBlock();
}

const hkTypeInfo hclObjectSpaceDeformerOneBlendEntryBlockTypeInfo(
    "hclObjectSpaceDeformerOneBlendEntryBlock",
    "!hclObjectSpaceDeformer::OneBlendEntryBlock",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerOneBlendEntryBlock,
    0,
    sizeof(hclObjectSpaceDeformer::OneBlendEntryBlock));

static const hkInternalClassMember hclObjectSpaceDeformer_LocalBlockPClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockP, m_localPosition), 0},
};

const hkClass hclObjectSpaceDeformerLocalBlockPClass(
    "hclObjectSpaceDeformerLocalBlockP",
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockP),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_LocalBlockPClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::LocalBlockP::staticClass() {
    return hclObjectSpaceDeformerLocalBlockPClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockP(void *p) {
    static_cast<hclObjectSpaceDeformer::LocalBlockP *>(p)->~LocalBlockP();
}

const hkTypeInfo hclObjectSpaceDeformerLocalBlockPTypeInfo(
    "hclObjectSpaceDeformerLocalBlockP",
    "!hclObjectSpaceDeformer::LocalBlockP",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockP,
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockP));

static const hkInternalClassMember hclObjectSpaceDeformer_LocalBlockPNClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockPN, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockPN, m_localNormal), 0},
};

const hkClass hclObjectSpaceDeformerLocalBlockPNClass(
    "hclObjectSpaceDeformerLocalBlockPN",
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockPN),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_LocalBlockPNClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::LocalBlockPN::staticClass() {
    return hclObjectSpaceDeformerLocalBlockPNClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPN(void *p) {
    static_cast<hclObjectSpaceDeformer::LocalBlockPN *>(p)->~LocalBlockPN();
}

const hkTypeInfo hclObjectSpaceDeformerLocalBlockPNTypeInfo(
    "hclObjectSpaceDeformerLocalBlockPN",
    "!hclObjectSpaceDeformer::LocalBlockPN",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPN,
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockPN));

static const hkInternalClassMember hclObjectSpaceDeformer_LocalBlockPNTClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockPNT, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockPNT, m_localNormal), 0},
    {"localTangent", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockPNT, m_localTangent), 0},
};

const hkClass hclObjectSpaceDeformerLocalBlockPNTClass(
    "hclObjectSpaceDeformerLocalBlockPNT",
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockPNT),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_LocalBlockPNTClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::LocalBlockPNT::staticClass() {
    return hclObjectSpaceDeformerLocalBlockPNTClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNT(void *p) {
    static_cast<hclObjectSpaceDeformer::LocalBlockPNT *>(p)->~LocalBlockPNT();
}

const hkTypeInfo hclObjectSpaceDeformerLocalBlockPNTTypeInfo(
    "hclObjectSpaceDeformerLocalBlockPNT",
    "!hclObjectSpaceDeformer::LocalBlockPNT",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNT,
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockPNT));

static const hkInternalClassMember hclObjectSpaceDeformer_LocalBlockPNTBClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockPNTB, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockPNTB, m_localNormal), 0},
    {"localTangent", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockPNTB, m_localTangent), 0},
    {"localBiTangent", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 64, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockPNTB, m_localBiTangent), 0},
};

const hkClass hclObjectSpaceDeformerLocalBlockPNTBClass(
    "hclObjectSpaceDeformerLocalBlockPNTB",
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockPNTB),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_LocalBlockPNTBClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::LocalBlockPNTB::staticClass() {
    return hclObjectSpaceDeformerLocalBlockPNTBClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNTB(void *p) {
    static_cast<hclObjectSpaceDeformer::LocalBlockPNTB *>(p)->~LocalBlockPNTB();
}

const hkTypeInfo hclObjectSpaceDeformerLocalBlockPNTBTypeInfo(
    "hclObjectSpaceDeformerLocalBlockPNTB",
    "!hclObjectSpaceDeformer::LocalBlockPNTB",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockPNTB,
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockPNTB));

static const hkInternalClassMember hclObjectSpaceDeformer_LocalBlockUnpackedPClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedP, m_localPosition), 0},
};

const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPClass(
    "hclObjectSpaceDeformerLocalBlockUnpackedP",
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedP),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_LocalBlockUnpackedPClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::LocalBlockUnpackedP::staticClass() {
    return hclObjectSpaceDeformerLocalBlockUnpackedPClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedP(void *p) {
    static_cast<hclObjectSpaceDeformer::LocalBlockUnpackedP *>(p)->~LocalBlockUnpackedP();
}

const hkTypeInfo hclObjectSpaceDeformerLocalBlockUnpackedPTypeInfo(
    "hclObjectSpaceDeformerLocalBlockUnpackedP",
    "!hclObjectSpaceDeformer::LocalBlockUnpackedP",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedP,
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedP));

static const hkInternalClassMember hclObjectSpaceDeformer_LocalBlockUnpackedPNClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedPN, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedPN, m_localNormal), 0},
};

const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNClass(
    "hclObjectSpaceDeformerLocalBlockUnpackedPN",
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedPN),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_LocalBlockUnpackedPNClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::LocalBlockUnpackedPN::staticClass() {
    return hclObjectSpaceDeformerLocalBlockUnpackedPNClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPN(void *p) {
    static_cast<hclObjectSpaceDeformer::LocalBlockUnpackedPN *>(p)->~LocalBlockUnpackedPN();
}

const hkTypeInfo hclObjectSpaceDeformerLocalBlockUnpackedPNTypeInfo(
    "hclObjectSpaceDeformerLocalBlockUnpackedPN",
    "!hclObjectSpaceDeformer::LocalBlockUnpackedPN",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPN,
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedPN));

static const hkInternalClassMember hclObjectSpaceDeformer_LocalBlockUnpackedPNTClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedPNT, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedPNT, m_localNormal), 0},
    {"localTangent", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedPNT, m_localTangent), 0},
};

const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTClass(
    "hclObjectSpaceDeformerLocalBlockUnpackedPNT",
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedPNT),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_LocalBlockUnpackedPNTClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::LocalBlockUnpackedPNT::staticClass() {
    return hclObjectSpaceDeformerLocalBlockUnpackedPNTClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNT(void *p) {
    static_cast<hclObjectSpaceDeformer::LocalBlockUnpackedPNT *>(p)->~LocalBlockUnpackedPNT();
}

const hkTypeInfo hclObjectSpaceDeformerLocalBlockUnpackedPNTTypeInfo(
    "hclObjectSpaceDeformerLocalBlockUnpackedPNT",
    "!hclObjectSpaceDeformer::LocalBlockUnpackedPNT",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNT,
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedPNT));

static const hkInternalClassMember hclObjectSpaceDeformer_LocalBlockUnpackedPNTBClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, m_localNormal), 0},
    {"localTangent", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, m_localTangent), 0},
    {"localBiTangent", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 16, 0, HK_OFFSET_OF(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, m_localBiTangent), 0},
};

const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass(
    "hclObjectSpaceDeformerLocalBlockUnpackedPNTB",
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformer_LocalBlockUnpackedPNTBClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::LocalBlockUnpackedPNTB::staticClass() {
    return hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass;
}

static void cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNTB(void *p) {
    static_cast<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB *>(p)->~LocalBlockUnpackedPNTB();
}

const hkTypeInfo hclObjectSpaceDeformerLocalBlockUnpackedPNTBTypeInfo(
    "hclObjectSpaceDeformerLocalBlockUnpackedPNTB",
    "!hclObjectSpaceDeformer::LocalBlockUnpackedPNTB",
    0,
    cleanupLoadedObjecthclObjectSpaceDeformerLocalBlockUnpackedPNTB,
    0,
    sizeof(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB));

static const hkInternalClassEnumItem hclObjectSpaceDeformerControlByteEnumItems[] = {
    {0, "FOUR_BLEND"},
    {1, "THREE_BLEND"},
    {2, "TWO_BLEND"},
    {3, "ONE_BLEND"},
    {4, "NEXT_SPU_BATCH"},
};

static const hkInternalClassEnum hclObjectSpaceDeformerEnums[] = {
    {"ControlByte", hclObjectSpaceDeformerControlByteEnumItems, 5, 0, 0},
};

const hkClassEnum *hclObjectSpaceDeformerControlByteEnum = reinterpret_cast<const hkClassEnum *>(&hclObjectSpaceDeformerEnums[0]);

static const hkInternalClassMember hclObjectSpaceDeformerClass_Members[] = {
    {"fourBlendEntries", &hclObjectSpaceDeformerFourBlendEntryBlockClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceDeformer, m_fourBlendEntries), 0},
    {"threeBlendEntries", &hclObjectSpaceDeformerThreeBlendEntryBlockClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceDeformer, m_threeBlendEntries), 0},
    {"twoBlendEntries", &hclObjectSpaceDeformerTwoBlendEntryBlockClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceDeformer, m_twoBlendEntries), 0},
    {"oneBlendEntries", &hclObjectSpaceDeformerOneBlendEntryBlockClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceDeformer, m_oneBlendEntries), 0},
    {"controlBytes", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclObjectSpaceDeformer, m_controlBytes), 0},
    {"startVertexIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceDeformer, m_startVertexIndex), 0},
    {"endVertexIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceDeformer, m_endVertexIndex), 0},
    {"batchSizeSpu", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceDeformer, m_batchSizeSpu), 0},
    {"partialWrite", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceDeformer, m_partialWrite), 0},
};

const hkClass hclObjectSpaceDeformerClass(
    "hclObjectSpaceDeformer",
    0,
    sizeof(hclObjectSpaceDeformer),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclObjectSpaceDeformerEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceDeformerClass_Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceDeformer::staticClass() {
    return hclObjectSpaceDeformerClass;
}

static void finishLoadedObjecthclObjectSpaceDeformer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclObjectSpaceDeformer(f);
}

static void cleanupLoadedObjecthclObjectSpaceDeformer(void *p) {
    static_cast<hclObjectSpaceDeformer *>(p)->~hclObjectSpaceDeformer();
}

const hkTypeInfo hclObjectSpaceDeformerTypeInfo(
    "hclObjectSpaceDeformer",
    "!hclObjectSpaceDeformer",
    finishLoadedObjecthclObjectSpaceDeformer,
    cleanupLoadedObjecthclObjectSpaceDeformer,
    0,
    sizeof(hclObjectSpaceDeformer));
