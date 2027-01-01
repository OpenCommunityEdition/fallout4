#include "havok/cloth/cloth/operator/updatevertexframes/hclupdatesomevertexframesoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclUpdateSomeVertexFramesOperatorClass;
extern const hkClass hclUpdateSomeVertexFramesOperatorTriangleClass;
extern const hkTypeInfo hclUpdateSomeVertexFramesOperatorTriangleTypeInfo;
extern const hkClass hclOperatorClass;

extern const hkTypeInfo hclUpdateSomeVertexFramesOperatorTypeInfo;

static const hkInternalClassMember hclUpdateSomeVertexFramesOperator_TriangleClass_Members[] = {
    {"indices", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 3, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator::Triangle, m_indices), 0},
};

const hkClass hclUpdateSomeVertexFramesOperatorTriangleClass(
    "hclUpdateSomeVertexFramesOperatorTriangle",
    0,
    sizeof(hclUpdateSomeVertexFramesOperator::Triangle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclUpdateSomeVertexFramesOperator_TriangleClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hclUpdateSomeVertexFramesOperator::Triangle::staticClass() {
    return hclUpdateSomeVertexFramesOperatorTriangleClass;
}

static void cleanupLoadedObjecthclUpdateSomeVertexFramesOperatorTriangle(void *p) {
    static_cast<hclUpdateSomeVertexFramesOperator::Triangle *>(p)->~Triangle();
}

const hkTypeInfo hclUpdateSomeVertexFramesOperatorTriangleTypeInfo(
    "hclUpdateSomeVertexFramesOperatorTriangle",
    "!hclUpdateSomeVertexFramesOperator::Triangle",
    0,
    cleanupLoadedObjecthclUpdateSomeVertexFramesOperatorTriangle,
    0,
    sizeof(hclUpdateSomeVertexFramesOperator::Triangle));

static const hkInternalClassMember hclUpdateSomeVertexFramesOperatorClass_Members[] = {
    {"involvedTriangles", &hclUpdateSomeVertexFramesOperatorTriangleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_involvedTriangles), 0},
    {"involvedVertices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_involvedVertices), 0},
    {"selectionVertexToInvolvedVertex", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_selectionVertexToInvolvedVertex), 0},
    {"involvedVertexToNormalID", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_involvedVertexToNormalID), 0},
    {"triangleFlips", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_triangleFlips), 0},
    {"referenceVertices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_referenceVertices), 0},
    {"tangentEdgeCosAngle", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_tangentEdgeCosAngle), 0},
    {"tangentEdgeSinAngle", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_tangentEdgeSinAngle), 0},
    {"biTangentFlip", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_biTangentFlip), 0},
    {"bufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_bufferIdx), 0},
    {"numUniqueNormalIDs", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_numUniqueNormalIDs), 0},
    {"updateNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_updateNormals), 0},
    {"updateTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_updateTangents), 0},
    {"updateBiTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateSomeVertexFramesOperator, m_updateBiTangents), 0},
};

const hkClass hclUpdateSomeVertexFramesOperatorClass(
    "hclUpdateSomeVertexFramesOperator",
    &hclOperatorClass,
    sizeof(hclUpdateSomeVertexFramesOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclUpdateSomeVertexFramesOperatorClass_Members),
    14,
    0,
    0,
    0,
    3);

const hkClass &hclUpdateSomeVertexFramesOperator::staticClass() {
    return hclUpdateSomeVertexFramesOperatorClass;
}

static void cleanupLoadedObjecthclUpdateSomeVertexFramesOperator(void *p) {
    static_cast<hclUpdateSomeVertexFramesOperator *>(p)->~hclUpdateSomeVertexFramesOperator();
}


