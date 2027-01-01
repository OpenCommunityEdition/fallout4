#include "havok/cloth/cloth/operator/moveparticles/hclmoveparticlesoperator.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclMoveParticlesOperatorClass;
extern hkClass hclMoveParticlesOperatorVertexParticlePairClass;

const hkClass &hclMoveParticlesOperator::VertexParticlePair::staticClass() {
    return hclMoveParticlesOperatorVertexParticlePairClass;
}

const hkClass &hclMoveParticlesOperator::staticClass() {
    return hclMoveParticlesOperatorClass;
}
