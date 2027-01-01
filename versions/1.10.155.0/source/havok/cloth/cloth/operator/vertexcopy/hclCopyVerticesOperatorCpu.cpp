#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/vertexcopy/hclcopyverticesoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"

hkBool hclCopyVerticesOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

void hclCopyVerticesOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    for (unsigned int i = 0; i < m_numberOfVertices; ++i) {
        arHclBufferUsageTracker.flagVertexRead(m_inputBufferIdx, m_startVertexIn + i, hclBufferUsage::COMPONENT_POSITION);
        arHclBufferUsageTracker.flagVertexWritten(m_outputBufferIdx, m_startVertexOut + i, hclBufferUsage::COMPONENT_POSITION);
        if (m_copyNormals) {
            arHclBufferUsageTracker.flagVertexRead(m_inputBufferIdx, m_startVertexIn + i, hclBufferUsage::COMPONENT_NORMAL);
            arHclBufferUsageTracker.flagVertexWritten(m_outputBufferIdx, m_startVertexOut + i, hclBufferUsage::COMPONENT_NORMAL);
        }
    }
}

void hclCopyVerticesOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}

unsigned int hclCopyVerticesOperator::spuElfsSupported() const {
    return 1;
}
