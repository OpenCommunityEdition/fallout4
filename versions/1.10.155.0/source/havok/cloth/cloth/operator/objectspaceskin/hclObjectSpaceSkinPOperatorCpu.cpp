#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.local.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"

namespace hclNSObjectSpaceDeformer {

void IgnoreComponent::BlendData::transformDirection(const hkMatrix4f &arMatrix4f) {}

IgnoreComponent::IgnoreComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) {}

void IgnoreComponent::store(unsigned short ausValue, IgnoreComponent::BlendData &arBlendData) const {}

void IgnoreComponent::nextBatch() {}

void PackedBlockData::unpack(IgnoreComponent::BlendData &arBlendData) {}

void UnpackedBlockData::unpack(BaseComponent::BlendData &arBlendData) {
    arBlendData.m_component = *m_currentUnpacked;
}

void UnpackedBlockData::unpack(IgnoreComponent::BlendData &arBlendData) {}

SIMDComponent::SIMDComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) : m_vectorBuffer(arHclVectorBuffer) {}

void SIMDComponent::nextBatch() {}

FloatComponent::FloatComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) : m_vectorBuffer(arHclVectorBuffer) {}

void FloatComponent::nextBatch() {}

}  // namespace hclNSObjectSpaceDeformer
