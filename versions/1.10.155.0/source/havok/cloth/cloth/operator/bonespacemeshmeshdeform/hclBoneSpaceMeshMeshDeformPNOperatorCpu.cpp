#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpnoperator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBoneSpaceMeshMeshDeformPNOperator::hclBoneSpaceMeshMeshDeformPNOperator() :
                                                                           hclBoneSpaceMeshMeshDeformOperator(HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_PN) {
    m_name = "Bone-Space Mesh Mesh Deform Operator (PN)";
}

hclBoneSpaceMeshMeshDeformPNOperator::~hclBoneSpaceMeshMeshDeformPNOperator() {}

unsigned int hclBoneSpaceMeshMeshDeformPNOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclBoneSpaceMeshMeshDeformPNOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hclBoneSpaceMeshMeshDeformOperator::spuSupported(apHclClothInstance);
}

void hclBoneSpaceMeshMeshDeformPNOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    arHclBufferUsageTracker.flagTrianglesRead(m_inputBufferIdx);
    arHclBufferUsageTracker.flagAllVerticesRead(m_inputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
    m_boneSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
    m_boneSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIdx, hclBufferUsage::COMPONENT_NORMAL);
}
