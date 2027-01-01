#include "havok/cloth/cloth/operator/updatevertexframes/hclupdateallvertexframesoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclUpdateAllVertexFramesOperatorClass;
extern const hkClass hclOperatorClass;

extern const hkTypeInfo hclUpdateAllVertexFramesOperatorTypeInfo;

static const hkInternalClassMember hclUpdateAllVertexFramesOperatorClass_Members[] = {
    {"vertToNormalID", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_vertToNormalID), 0},
    {"triangleFlips", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_triangleFlips), 0},
    {"referenceVertices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_referenceVertices), 0},
    {"tangentEdgeCosAngle", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_tangentEdgeCosAngle), 0},
    {"tangentEdgeSinAngle", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_tangentEdgeSinAngle), 0},
    {"biTangentFlip", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_REAL, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_biTangentFlip), 0},
    {"bufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_bufferIdx), 0},
    {"numUniqueNormalIDs", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_numUniqueNormalIDs), 0},
    {"updateNormals", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_updateNormals), 0},
    {"updateTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_updateTangents), 0},
    {"updateBiTangents", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclUpdateAllVertexFramesOperator, m_updateBiTangents), 0},
};

const hkClass hclUpdateAllVertexFramesOperatorClass(
    "hclUpdateAllVertexFramesOperator",
    &hclOperatorClass,
    sizeof(hclUpdateAllVertexFramesOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclUpdateAllVertexFramesOperatorClass_Members),
    11,
    0,
    0,
    0,
    3);

const hkClass &hclUpdateAllVertexFramesOperator::staticClass() {
    return hclUpdateAllVertexFramesOperatorClass;
}

static void cleanupLoadedObjecthclUpdateAllVertexFramesOperator(void *p) {
    static_cast<hclUpdateAllVertexFramesOperator *>(p)->~hclUpdateAllVertexFramesOperator();
}


