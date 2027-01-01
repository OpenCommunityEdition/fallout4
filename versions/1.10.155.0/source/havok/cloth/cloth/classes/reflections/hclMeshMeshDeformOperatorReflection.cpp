#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclMeshMeshDeformOperatorClass;
extern hkClass hclMeshMeshDeformOperatorTriangleVertexPairClass;

const hkClass &hclMeshMeshDeformOperator::TriangleVertexPair::staticClass() {
    return hclMeshMeshDeformOperatorTriangleVertexPairClass;
}

const hkClass &hclMeshMeshDeformOperator::staticClass() {
    return hclMeshMeshDeformOperatorClass;
}
