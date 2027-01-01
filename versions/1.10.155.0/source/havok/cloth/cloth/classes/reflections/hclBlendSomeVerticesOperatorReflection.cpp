#include "havok/cloth/cloth/operator/blend/hclblendsomeverticesoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBlendSomeVerticesOperatorClass;
extern const hkClass hclBlendSomeVerticesOperatorBlendEntryClass;
extern const hkTypeInfo hclBlendSomeVerticesOperatorBlendEntryTypeInfo;
extern const hkClass hclOperatorClass;
extern const hkTypeInfo hclBlendSomeVerticesOperatorTypeInfo;

static const hkInternalClassMember hclBlendSomeVerticesOperator_BlendEntryClass_Members[] = {
    {"vertexIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSomeVerticesOperator::BlendEntry, m_vertexIndex), 0},
    {"blendWeight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSomeVerticesOperator::BlendEntry, m_blendWeight), 0},
};

const hkClass hclBlendSomeVerticesOperatorBlendEntryClass(
    "hclBlendSomeVerticesOperatorBlendEntry",
    0,
    sizeof(hclBlendSomeVerticesOperator::BlendEntry),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBlendSomeVerticesOperator_BlendEntryClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclBlendSomeVerticesOperator::BlendEntry::staticClass() {
    return hclBlendSomeVerticesOperatorBlendEntryClass;
}

static void cleanupLoadedObjecthclBlendSomeVerticesOperatorBlendEntry(void *p) {
    static_cast<hclBlendSomeVerticesOperator::BlendEntry *>(p)->~BlendEntry();
}

const hkTypeInfo hclBlendSomeVerticesOperatorBlendEntryTypeInfo(
    "hclBlendSomeVerticesOperatorBlendEntry",
    "!hclBlendSomeVerticesOperator::BlendEntry",
    0,
    cleanupLoadedObjecthclBlendSomeVerticesOperatorBlendEntry,
    0,
    sizeof(hclBlendSomeVerticesOperator::BlendEntry));

static const hkInternalClassEnumItem hclBlendSomeVerticesOperatorVectorContextEnumItems[] = {
    {0, "VEC_POSITION"},
    {1, "VEC_DIRECTION"},
};

static const hkInternalClassEnum hclBlendSomeVerticesOperatorEnums[] = {
    {"VectorContext", hclBlendSomeVerticesOperatorVectorContextEnumItems, 2, 0, 0},
};

const hkClassEnum *hclBlendSomeVerticesOperatorVectorContextEnum = reinterpret_cast<const hkClassEnum *>(&hclBlendSomeVerticesOperatorEnums[0]);

static const hkInternalClassMember hclBlendSomeVerticesOperatorClass_Members[] = {
    {"blendEntries", &hclBlendSomeVerticesOperatorBlendEntryClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBlendSomeVerticesOperator, m_blendEntries), 0},
    {"bufferIdx_A", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSomeVerticesOperator, m_bufferIdx_A), 0},
    {"bufferIdx_B", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSomeVerticesOperator, m_bufferIdx_B), 0},
    {"bufferIdx_C", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSomeVerticesOperator, m_bufferIdx_C), 0},
    {"blendNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSomeVerticesOperator, m_blendNormals), 0},
    {"blendTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSomeVerticesOperator, m_blendTangents), 0},
    {"blendBitangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBlendSomeVerticesOperator, m_blendBitangents), 0},
};

const hkClass hclBlendSomeVerticesOperatorClass(
    "hclBlendSomeVerticesOperator",
    &hclOperatorClass,
    sizeof(hclBlendSomeVerticesOperator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclBlendSomeVerticesOperatorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclBlendSomeVerticesOperatorClass_Members),
    7,
    0,
    0,
    0,
    1);

const hkClass &hclBlendSomeVerticesOperator::staticClass() {
    return hclBlendSomeVerticesOperatorClass;
}

static void cleanupLoadedObjecthclBlendSomeVerticesOperator(void *p) {
    static_cast<hclBlendSomeVerticesOperator *>(p)->~hclBlendSomeVerticesOperator();
}

static const void *getVtablehclBlendSomeVerticesOperator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclBlendSomeVerticesOperator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclBlendSomeVerticesOperator(f);
    return u.pointer;
}

static void finishLoadedObjecthclBlendSomeVerticesOperator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclBlendSomeVerticesOperator(f);
}

const hkTypeInfo hclBlendSomeVerticesOperatorTypeInfo(
    "hclBlendSomeVerticesOperator",
    "!hclBlendSomeVerticesOperator",
    finishLoadedObjecthclBlendSomeVerticesOperator,
    cleanupLoadedObjecthclBlendSomeVerticesOperator,
    getVtablehclBlendSomeVerticesOperator(),
    sizeof(hclBlendSomeVerticesOperator));
