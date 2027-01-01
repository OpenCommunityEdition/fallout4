#include <xmmintrin.h>
#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinoperator.h"
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpnoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.local.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBoneSpaceSkinPNOperator::hclBoneSpaceSkinPNOperator() : hclBoneSpaceSkinOperator(HCL_OPERATOR_BONESPACE_SKIN_PN) {
    m_name = "Bone-Space Skin Operator (PN)";
}

hclBoneSpaceSkinPNOperator::~hclBoneSpaceSkinPNOperator() {}

unsigned int hclBoneSpaceSkinPNOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclBoneSpaceSkinPNOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

void hclBoneSpaceSkinPNOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    m_boneSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_POSITION);
    m_boneSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_NORMAL);
}

namespace hclNSBoneSpaceDeformer {

void UnpackedBlockData::unpack(BaseComponent::BlendData &arBlendData) {
    arBlendData.m_component = *m_currentUnpacked;
}

}  // namespace hclNSBoneSpaceDeformer
