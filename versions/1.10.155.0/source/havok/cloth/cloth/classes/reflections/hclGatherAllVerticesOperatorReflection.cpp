#include "havok/cloth/cloth/operator/vertexgather/hclgatherallverticesoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclGatherAllVerticesOperatorClass;
extern const hkClass hclOperatorClass;
extern const hkTypeInfo hclGatherAllVerticesOperatorTypeInfo;

static const hkInternalClassMember hclGatherAllVerticesOperatorClass_Members[] = {
    {"vertexInputFromVertexOutput", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_INT16, 0, 0, HK_OFFSET_OF(hclGatherAllVerticesOperator, m_vertexInputFromVertexOutput), 0},
    {"inputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclGatherAllVerticesOperator, m_inputBufferIdx), 0},
    {"outputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclGatherAllVerticesOperator, m_outputBufferIdx), 0},
    {"gatherNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclGatherAllVerticesOperator, m_gatherNormals), 0},
    {"partialGather", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclGatherAllVerticesOperator, m_partialGather), 0},
};

const hkClass hclGatherAllVerticesOperatorClass(
    "hclGatherAllVerticesOperator",
    &hclOperatorClass,
    sizeof(hclGatherAllVerticesOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclGatherAllVerticesOperatorClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hclGatherAllVerticesOperator::staticClass() {
    return hclGatherAllVerticesOperatorClass;
}

static void cleanupLoadedObjecthclGatherAllVerticesOperator(void *p) {
    static_cast<hclGatherAllVerticesOperator *>(p)->~hclGatherAllVerticesOperator();
}

static const void *getVtablehclGatherAllVerticesOperator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclGatherAllVerticesOperator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclGatherAllVerticesOperator(f);
    return u.pointer;
}

static void finishLoadedObjecthclGatherAllVerticesOperator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclGatherAllVerticesOperator(f);
}

const hkTypeInfo hclGatherAllVerticesOperatorTypeInfo(
    "hclGatherAllVerticesOperator",
    "!hclGatherAllVerticesOperator",
    finishLoadedObjecthclGatherAllVerticesOperator,
    cleanupLoadedObjecthclGatherAllVerticesOperator,
    getVtablehclGatherAllVerticesOperator(),
    sizeof(hclGatherAllVerticesOperator));
