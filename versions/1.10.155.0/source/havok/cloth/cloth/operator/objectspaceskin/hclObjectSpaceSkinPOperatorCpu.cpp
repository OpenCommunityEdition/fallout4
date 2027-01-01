#include <xmmintrin.h>
#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.local.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinoperator.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpoperator.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclObjectSpaceSkinPOperator::hclObjectSpaceSkinPOperator() : hclObjectSpaceSkinOperator(HCL_OPERATOR_OBJECTSPACE_SKIN_P) {
    m_name = "Object-Space Skin Operator (P)";
}

hclObjectSpaceSkinPOperator::~hclObjectSpaceSkinPOperator() {}

unsigned int hclObjectSpaceSkinPOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclObjectSpaceSkinPOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

void hclObjectSpaceSkinPOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    m_objectSpaceDeformer.flagVerticesWritten(arHclBufferUsageTracker, m_outputBufferIndex, hclBufferUsage::COMPONENT_POSITION);
}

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

SIMDComponent::SIMDComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) :
                             m_vectorBuffer(arHclVectorBuffer) {}

void SIMDComponent::nextBatch() {}

FloatComponent::FloatComponent(const hclVectorBuffer &arHclVectorBuffer, unsigned short ausValue, unsigned short ausValue2) :
                               m_vectorBuffer(arHclVectorBuffer) {}

void FloatComponent::nextBatch() {}

}  // namespace hclNSObjectSpaceDeformer
