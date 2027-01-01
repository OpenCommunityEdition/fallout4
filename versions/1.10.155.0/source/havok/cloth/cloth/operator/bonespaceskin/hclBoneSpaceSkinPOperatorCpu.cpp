#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.local.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"

namespace hclNSBoneSpaceDeformer {

void IgnoreComponent::VertexData::initBlend() {}

void IgnoreComponent::VertexData::blend(IgnoreComponent::BlendData &arBlendData) {}

void IgnoreComponent::BlendData::transform(const hkMatrix4f &arMatrix4f) {}

IgnoreComponent::IgnoreComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) {}

void IgnoreComponent::store(unsigned int auiValue, IgnoreComponent::VertexData &arVertexData) const {}

void IgnoreComponent::store(unsigned int auiValue, IgnoreComponent::BlendData &arBlendData) const {}

void IgnoreComponent::nextBatch() {}

void PackedBlockData::unpack(IgnoreComponent::BlendData &arBlendData) {}

void UnpackedBlockData::unpack(IgnoreComponent::BlendData &arBlendData) {}

SIMDComponent::SIMDComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) : m_vectorBuffer(arHclVectorBuffer) {}

void SIMDComponent::nextBatch() {}

FloatComponent::FloatComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) : m_vectorBuffer(arHclVectorBuffer) {}

void FloatComponent::nextBatch() {}

}  // namespace hclNSBoneSpaceDeformer
