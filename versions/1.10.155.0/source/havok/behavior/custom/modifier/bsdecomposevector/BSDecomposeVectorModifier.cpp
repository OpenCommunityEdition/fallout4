#include <xmmintrin.h>
#include "havok/behavior/custom/modifier/bsdecomposevector/bsdecomposevectormodifier.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *BSDecomposeVectorModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSDecomposeVectorModifier(*this);
}

void BSDecomposeVectorModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_x = m_vector.m_quad.m128_f32[0];
    m_y = m_vector.m_quad.m128_f32[1];
    m_z = m_vector.m_quad.m128_f32[2];
    m_w = m_vector.m_quad.m128_f32[3];
}
