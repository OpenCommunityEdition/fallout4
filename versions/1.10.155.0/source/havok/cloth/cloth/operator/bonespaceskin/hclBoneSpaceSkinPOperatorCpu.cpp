#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinoperator.h"
#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.local.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBoneSpaceSkinPOperator::hclBoneSpaceSkinPOperator() : hclBoneSpaceSkinOperator(HCL_OPERATOR_BONESPACE_SKIN_P) {
    m_name = "Bone-Space Skin Operator (P)";
}

hclBoneSpaceSkinPOperator::~hclBoneSpaceSkinPOperator() {}

unsigned int hclBoneSpaceSkinPOperator::spuElfsSupported() const {
    return 1;
}

namespace hclNSBoneSpaceDeformer {

void IgnoreComponent::VertexData::initBlend() {}

void IgnoreComponent::VertexData::blend(IgnoreComponent::BlendData &arBlendData) {}

}  // namespace hclNSBoneSpaceDeformer

hkBool hclBoneSpaceSkinPOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

namespace hclNSBoneSpaceDeformer {

void IgnoreComponent::BlendData::transform(const hkMatrix4f &arMatrix4f) {}

IgnoreComponent::IgnoreComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) {}

void IgnoreComponent::store(unsigned int auiValue, IgnoreComponent::VertexData &arVertexData) const {}

void IgnoreComponent::store(unsigned int auiValue, IgnoreComponent::BlendData &arBlendData) const {}

void IgnoreComponent::nextBatch() {}

}  // namespace hclNSBoneSpaceDeformer

void hclBoneSpaceSkinPOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    m_boneSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_POSITION);
}

namespace hclNSBoneSpaceDeformer {

void PackedBlockData::unpack(IgnoreComponent::BlendData &arBlendData) {}

void UnpackedBlockData::unpack(IgnoreComponent::BlendData &arBlendData) {}

SIMDComponent::SIMDComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) :
                             m_vectorBuffer(arHclVectorBuffer) {}

void SIMDComponent::nextBatch() {}

FloatComponent::FloatComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) :
                               m_vectorBuffer(arHclVectorBuffer) {}

void FloatComponent::nextBatch() {}

}  // namespace hclNSBoneSpaceDeformer
