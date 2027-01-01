#include "havok/cloth/cloth/operator/vertexgather/hclgathersomeverticesoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclGatherSomeVerticesOperatorClass;
extern const hkClass hclGatherSomeVerticesOperatorVertexPairClass;
extern const hkTypeInfo hclGatherSomeVerticesOperatorVertexPairTypeInfo;
extern const hkClass hclOperatorClass;
extern const hkTypeInfo hclGatherSomeVerticesOperatorTypeInfo;

static const hkInternalClassMember hclGatherSomeVerticesOperator_VertexPairClass_Members[] = {
    {"indexInput", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclGatherSomeVerticesOperator::VertexPair, m_indexInput), 0},
    {"indexOutput", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclGatherSomeVerticesOperator::VertexPair, m_indexOutput), 0},
};

const hkClass hclGatherSomeVerticesOperatorVertexPairClass(
    "hclGatherSomeVerticesOperatorVertexPair",
    0,
    sizeof(hclGatherSomeVerticesOperator::VertexPair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclGatherSomeVerticesOperator_VertexPairClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclGatherSomeVerticesOperator::VertexPair::staticClass() {
    return hclGatherSomeVerticesOperatorVertexPairClass;
}

static void cleanupLoadedObjecthclGatherSomeVerticesOperatorVertexPair(void *p) {
    static_cast<hclGatherSomeVerticesOperator::VertexPair *>(p)->~VertexPair();
}

const hkTypeInfo hclGatherSomeVerticesOperatorVertexPairTypeInfo(
    "hclGatherSomeVerticesOperatorVertexPair",
    "!hclGatherSomeVerticesOperator::VertexPair",
    0,
    cleanupLoadedObjecthclGatherSomeVerticesOperatorVertexPair,
    0,
    sizeof(hclGatherSomeVerticesOperator::VertexPair));

static const hkInternalClassMember hclGatherSomeVerticesOperatorClass_Members[] = {
    {"vertexPairs", &hclGatherSomeVerticesOperatorVertexPairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclGatherSomeVerticesOperator, m_vertexPairs), 0},
    {"inputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclGatherSomeVerticesOperator, m_inputBufferIdx), 0},
    {"outputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclGatherSomeVerticesOperator, m_outputBufferIdx), 0},
    {"gatherNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclGatherSomeVerticesOperator, m_gatherNormals), 0},
};

const hkClass hclGatherSomeVerticesOperatorClass(
    "hclGatherSomeVerticesOperator",
    &hclOperatorClass,
    sizeof(hclGatherSomeVerticesOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclGatherSomeVerticesOperatorClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hclGatherSomeVerticesOperator::staticClass() {
    return hclGatherSomeVerticesOperatorClass;
}

static void cleanupLoadedObjecthclGatherSomeVerticesOperator(void *p) {
    static_cast<hclGatherSomeVerticesOperator *>(p)->~hclGatherSomeVerticesOperator();
}

static const void *getVtablehclGatherSomeVerticesOperator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclGatherSomeVerticesOperator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclGatherSomeVerticesOperator(f);
    return u.pointer;
}

static void finishLoadedObjecthclGatherSomeVerticesOperator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclGatherSomeVerticesOperator(f);
}

const hkTypeInfo hclGatherSomeVerticesOperatorTypeInfo(
    "hclGatherSomeVerticesOperator",
    "!hclGatherSomeVerticesOperator",
    finishLoadedObjecthclGatherSomeVerticesOperator,
    cleanupLoadedObjecthclGatherSomeVerticesOperator,
    getVtablehclGatherSomeVerticesOperator(),
    sizeof(hclGatherSomeVerticesOperator));
