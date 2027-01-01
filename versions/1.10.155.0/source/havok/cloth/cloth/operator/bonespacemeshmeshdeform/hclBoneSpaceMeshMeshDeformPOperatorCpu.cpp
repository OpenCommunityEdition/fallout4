#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpoperator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBoneSpaceMeshMeshDeformPOperator::hclBoneSpaceMeshMeshDeformPOperator() :
                                                                         hclBoneSpaceMeshMeshDeformOperator(HCL_OPERATOR_BONESPACE_MESH_MESH_DEFORM_P) {
    m_name = "Bone-Space Mesh Mesh Deform Operator (P)";
}

hclBoneSpaceMeshMeshDeformPOperator::~hclBoneSpaceMeshMeshDeformPOperator() {}

unsigned int hclBoneSpaceMeshMeshDeformPOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclBoneSpaceMeshMeshDeformPOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hclBoneSpaceMeshMeshDeformOperator::spuSupported(apHclClothInstance);
}

void hclBoneSpaceMeshMeshDeformPOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    arHclBufferUsageTracker.flagTrianglesRead(m_inputBufferIdx);
    arHclBufferUsageTracker.flagAllVerticesRead(m_inputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
    m_boneSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
}
