#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpoperator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclObjectSpaceMeshMeshDeformPOperator::hclObjectSpaceMeshMeshDeformPOperator() :
                                                                             hclObjectSpaceMeshMeshDeformOperator(HCL_OPERATOR_OBJECTSPACE_MESH_MESH_DEFORM_P) {
    m_name = "Object-Space Mesh Mesh Deform Operator (P)";
}

hclObjectSpaceMeshMeshDeformPOperator::~hclObjectSpaceMeshMeshDeformPOperator() {}

unsigned int hclObjectSpaceMeshMeshDeformPOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclObjectSpaceMeshMeshDeformPOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hclObjectSpaceMeshMeshDeformOperator::spuSupported(apHclClothInstance);
}

void hclObjectSpaceMeshMeshDeformPOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    arHclBufferUsageTracker.flagTrianglesRead(m_inputBufferIdx);
    arHclBufferUsageTracker.flagAllVerticesRead(m_inputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
    m_objectSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
}
