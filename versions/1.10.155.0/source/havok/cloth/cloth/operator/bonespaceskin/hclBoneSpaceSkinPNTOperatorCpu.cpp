#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinoperator.h"
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpntoperator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBoneSpaceSkinPNTOperator::hclBoneSpaceSkinPNTOperator() : hclBoneSpaceSkinOperator(HCL_OPERATOR_BONESPACE_SKIN_PNT) {
    m_name = "Bone-Space Skin Operator (PNT)";
}

hclBoneSpaceSkinPNTOperator::~hclBoneSpaceSkinPNTOperator() {}

unsigned int hclBoneSpaceSkinPNTOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclBoneSpaceSkinPNTOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

void hclBoneSpaceSkinPNTOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    m_boneSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_POSITION);
    m_boneSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_NORMAL);
    m_boneSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_TANGENT);
}
