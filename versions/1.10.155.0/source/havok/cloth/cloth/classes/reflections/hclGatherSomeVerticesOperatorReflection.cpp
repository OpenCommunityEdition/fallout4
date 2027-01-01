#include "havok/cloth/cloth/operator/vertexgather/hclgathersomeverticesoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclGatherSomeVerticesOperatorClass;
extern hkClass hclGatherSomeVerticesOperatorVertexPairClass;

const hkClass &hclGatherSomeVerticesOperator::VertexPair::staticClass() {
    return hclGatherSomeVerticesOperatorVertexPairClass;
}

const hkClass &hclGatherSomeVerticesOperator::staticClass() {
    return hclGatherSomeVerticesOperatorClass;
}
