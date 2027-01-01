#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/moveparticles/hclmoveparticlesoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hclMoveParticlesOperator::executeCpu(hclSimClothInstance *apHclSimClothInstance, const hclBuffer &arHclBuffer) const {
    if ((arHclBuffer.m_positions.m_flags & 1) != 0)
        _execute_simd(apHclSimClothInstance, arHclBuffer);
    else
        _execute_float(apHclSimClothInstance, arHclBuffer);
}

unsigned int hclMoveParticlesOperator::spuElfsSupported() const {
    return 1;
}

void hclMoveParticlesOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    for (int i = 0; i < m_vertexParticlePairs.getSize(); ++i)
        arHclBufferUsageTracker.flagVertexRead(m_refBufferIdx, m_vertexParticlePairs[i].m_vertexIndex, hclBufferUsage::COMPONENT_POSITION);
}

void hclMoveParticlesOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}
