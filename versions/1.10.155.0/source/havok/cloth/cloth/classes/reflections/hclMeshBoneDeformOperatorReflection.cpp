#include "havok/cloth/cloth/operator/meshbonedeform/hclmeshbonedeformoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclMeshBoneDeformOperatorClass;
extern hkClass hclMeshBoneDeformOperatorTriangleBonePairClass;

const hkClass &hclMeshBoneDeformOperator::TriangleBonePair::staticClass() {
    return hclMeshBoneDeformOperatorTriangleBonePairClass;
}

const hkClass &hclMeshBoneDeformOperator::staticClass() {
    return hclMeshBoneDeformOperatorClass;
}
