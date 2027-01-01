#include "havok/cloth/cloth/operator/vertexcopy/hclcopyverticesoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclCopyVerticesOperatorClass;
extern const hkClass hclOperatorClass;
extern const hkTypeInfo hclCopyVerticesOperatorTypeInfo;

static const hkInternalClassMember hclCopyVerticesOperatorClass_Members[] = {
    {"inputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCopyVerticesOperator, m_inputBufferIdx), 0},
    {"outputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCopyVerticesOperator, m_outputBufferIdx), 0},
    {"numberOfVertices", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCopyVerticesOperator, m_numberOfVertices), 0},
    {"startVertexIn", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCopyVerticesOperator, m_startVertexIn), 0},
    {"startVertexOut", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCopyVerticesOperator, m_startVertexOut), 0},
    {"copyNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclCopyVerticesOperator, m_copyNormals), 0},
};

const hkClass hclCopyVerticesOperatorClass(
    "hclCopyVerticesOperator",
    &hclOperatorClass,
    sizeof(hclCopyVerticesOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclCopyVerticesOperatorClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hclCopyVerticesOperator::staticClass() {
    return hclCopyVerticesOperatorClass;
}

static void cleanupLoadedObjecthclCopyVerticesOperator(void *p) {
    static_cast<hclCopyVerticesOperator *>(p)->~hclCopyVerticesOperator();
}

static const void *getVtablehclCopyVerticesOperator() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclCopyVerticesOperator)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclCopyVerticesOperator(f);
    return u.pointer;
}

static void finishLoadedObjecthclCopyVerticesOperator(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclCopyVerticesOperator(f);
}

const hkTypeInfo hclCopyVerticesOperatorTypeInfo(
    "hclCopyVerticesOperator",
    "!hclCopyVerticesOperator",
    finishLoadedObjecthclCopyVerticesOperator,
    cleanupLoadedObjecthclCopyVerticesOperator,
    getVtablehclCopyVerticesOperator(),
    sizeof(hclCopyVerticesOperator));
