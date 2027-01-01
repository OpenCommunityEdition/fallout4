#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.local.h"
#include "havok/common/base/math/vector/hkvector4f.h"

namespace hclNSBoneSpaceDeformer {

void UnpackedBlockData::unpack(BaseComponent::BlendData &arBlendData) {
    arBlendData.m_component = *m_currentUnpacked;
}

}  // namespace hclNSBoneSpaceDeformer
