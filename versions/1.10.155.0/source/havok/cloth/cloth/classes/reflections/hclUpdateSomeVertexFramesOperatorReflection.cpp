#include "havok/cloth/cloth/operator/updatevertexframes/hclupdatesomevertexframesoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclUpdateSomeVertexFramesOperatorClass;
extern hkClass hclUpdateSomeVertexFramesOperatorTriangleClass;

const hkClass &hclUpdateSomeVertexFramesOperator::Triangle::staticClass() {
    return hclUpdateSomeVertexFramesOperatorTriangleClass;
}

const hkClass &hclUpdateSomeVertexFramesOperator::staticClass() {
    return hclUpdateSomeVertexFramesOperatorClass;
}
