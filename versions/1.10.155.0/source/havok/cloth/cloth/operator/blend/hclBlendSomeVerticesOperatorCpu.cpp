#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/blend/hclblendsomeverticesoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hclBlendSomeVerticesOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}

unsigned int hclBlendSomeVerticesOperator::spuElfsSupported() const {
    return 1;
}

hkBool hclBlendSomeVerticesOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

void hclBlendSomeVerticesOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    for (int i = 0; i < m_blendEntries.getSize(); ++i) {
        unsigned short usVertexIndex = m_blendEntries[i].m_vertexIndex;
        arHclBufferUsageTracker.flagVertexRead(m_bufferIdx_A, usVertexIndex, hclBufferUsage::COMPONENT_POSITION);
        arHclBufferUsageTracker.flagVertexRead(m_bufferIdx_B, usVertexIndex, hclBufferUsage::COMPONENT_POSITION);
        arHclBufferUsageTracker.flagVertexWritten(m_bufferIdx_C, usVertexIndex, hclBufferUsage::COMPONENT_POSITION);
    }
}
