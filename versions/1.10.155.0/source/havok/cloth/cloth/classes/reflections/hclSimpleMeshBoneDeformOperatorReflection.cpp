#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/operator/meshbonedeform/hclsimplemeshbonedeformoperator.h"

extern hkClass hclSimpleMeshBoneDeformOperatorClass;
extern hkClass hclSimpleMeshBoneDeformOperatorTriangleBonePairClass;

const hkClass &hclSimpleMeshBoneDeformOperator::TriangleBonePair::staticClass() {
    return hclSimpleMeshBoneDeformOperatorTriangleBonePairClass;
}

const hkClass &hclSimpleMeshBoneDeformOperator::staticClass() {
    return hclSimpleMeshBoneDeformOperatorClass;
}
