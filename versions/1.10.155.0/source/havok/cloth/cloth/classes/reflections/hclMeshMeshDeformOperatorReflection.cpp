#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclMeshMeshDeformOperatorClass;
extern const hkClass hclMeshMeshDeformOperatorTriangleVertexPairClass;
extern const hkTypeInfo hclMeshMeshDeformOperatorTriangleVertexPairTypeInfo;
extern const hkClassEnum *hclMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern const hkClass hclOperatorClass;

extern const hkTypeInfo hclMeshMeshDeformOperatorTypeInfo;

static const hkInternalClassMember hclMeshMeshDeformOperator_TriangleVertexPairClass_Members[] = {
    {"localPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator::TriangleVertexPair, m_localPosition), 0},
    {"localNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator::TriangleVertexPair, m_localNormal), 0},
    {"triangleIndex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator::TriangleVertexPair, m_triangleIndex), 0},
    {"weight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator::TriangleVertexPair, m_weight), 0},
};

namespace {
struct hclMeshMeshDeformOperatorTriangleVertexPair_DefaultStruct {
    int s_defaultOffsets[4];
    float m_localNormal[4];
};
const hclMeshMeshDeformOperatorTriangleVertexPair_DefaultStruct hclMeshMeshDeformOperatorTriangleVertexPair_Default = {
    {-1, HK_OFFSET_OF(hclMeshMeshDeformOperatorTriangleVertexPair_DefaultStruct, m_localNormal), -1, -1},
    {0.0f, 0.0f, 1.0f, 0.0f},
};
}  // namespace

const hkClass hclMeshMeshDeformOperatorTriangleVertexPairClass(
    "hclMeshMeshDeformOperatorTriangleVertexPair",
    0,
    sizeof(hclMeshMeshDeformOperator::TriangleVertexPair),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclMeshMeshDeformOperator_TriangleVertexPairClass_Members),
    4,
    &hclMeshMeshDeformOperatorTriangleVertexPair_Default,
    0,
    0,
    0);

const hkClass &hclMeshMeshDeformOperator::TriangleVertexPair::staticClass() {
    return hclMeshMeshDeformOperatorTriangleVertexPairClass;
}

static void cleanupLoadedObjecthclMeshMeshDeformOperatorTriangleVertexPair(void *p) {
    static_cast<hclMeshMeshDeformOperator::TriangleVertexPair *>(p)->~TriangleVertexPair();
}

const hkTypeInfo hclMeshMeshDeformOperatorTriangleVertexPairTypeInfo(
    "hclMeshMeshDeformOperatorTriangleVertexPair",
    "!hclMeshMeshDeformOperator::TriangleVertexPair",
    0,
    cleanupLoadedObjecthclMeshMeshDeformOperatorTriangleVertexPair,
    0,
    sizeof(hclMeshMeshDeformOperator::TriangleVertexPair));

static const hkInternalClassEnumItem hclMeshMeshDeformOperatorScaleNormalBehaviourEnumItems[] = {
    {0, "SCALE_NORMAL_IGNORE"},
    {1, "SCALE_NORMAL_APPLY"},
    {2, "SCALE_NORMAL_INVERT"},
};

static const hkInternalClassEnum hclMeshMeshDeformOperatorEnums[] = {
    {"ScaleNormalBehaviour", hclMeshMeshDeformOperatorScaleNormalBehaviourEnumItems, 3, 0, 0},
};

const hkClassEnum *hclMeshMeshDeformOperatorScaleNormalBehaviourEnum = reinterpret_cast<const hkClassEnum *>(&hclMeshMeshDeformOperatorEnums[0]);

static const hkInternalClassMember hclMeshMeshDeformOperatorClass_Members[] = {
    {"inputTrianglesSubset", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_inputTrianglesSubset), 0},
    {"triangleVertexPairs", &hclMeshMeshDeformOperatorTriangleVertexPairClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_triangleVertexPairs), 0},
    {"triangleVertexStartForVertex", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_triangleVertexStartForVertex), 0},
    {"inputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_inputBufferIdx), 0},
    {"outputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_outputBufferIdx), 0},
    {"startVertex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_startVertex), 0},
    {"endVertex", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_endVertex), 0},
    {"scaleNormalBehaviour", 0, hclMeshMeshDeformOperatorScaleNormalBehaviourEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_scaleNormalBehaviour), 0},
    {"deformNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_deformNormals), 0},
    {"partialDeform", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclMeshMeshDeformOperator, m_partialDeform), 0},
};

namespace {
struct hclMeshMeshDeformOperator_DefaultStruct {
    int s_defaultOffsets[10];
};
const hclMeshMeshDeformOperator_DefaultStruct hclMeshMeshDeformOperator_Default = {
    {-1, -1, -1, -1, -1, -1, -1, -1, -2, -1},
};
}  // namespace

const hkClass hclMeshMeshDeformOperatorClass(
    "hclMeshMeshDeformOperator",
    &hclOperatorClass,
    sizeof(hclMeshMeshDeformOperator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclMeshMeshDeformOperatorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclMeshMeshDeformOperatorClass_Members),
    10,
    &hclMeshMeshDeformOperator_Default,
    0,
    0,
    2);

const hkClass &hclMeshMeshDeformOperator::staticClass() {
    return hclMeshMeshDeformOperatorClass;
}

static void cleanupLoadedObjecthclMeshMeshDeformOperator(void *p) {
    static_cast<hclMeshMeshDeformOperator *>(p)->~hclMeshMeshDeformOperator();
}


