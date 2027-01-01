#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/vertexgather/hclgathersomeverticesoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkBool hclGatherSomeVerticesOperator::spuSupported(const hclClothInstance *apHclClothInstance) const {
    return hkBool(true);
}

void hclGatherSomeVerticesOperator::getBufferUsage(hclBufferUsageTracker &tracker) const {
    for (int i = 0; i < m_vertexPairs.getSize(); ++i) {
        unsigned int a = m_vertexPairs[i].m_indexInput;
        unsigned int b = m_vertexPairs[i].m_indexOutput;
        tracker.flagVertexRead(m_inputBufferIdx, a, hclBufferUsage::COMPONENT_POSITION);
        tracker.flagVertexWritten(m_outputBufferIdx, b, hclBufferUsage::COMPONENT_POSITION);
        if (m_gatherNormals) {
            tracker.flagVertexRead(m_inputBufferIdx, a, hclBufferUsage::COMPONENT_NORMAL);
            tracker.flagVertexWritten(m_outputBufferIdx, b, hclBufferUsage::COMPONENT_NORMAL);
        }
    }
}

void hclGatherSomeVerticesOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}

unsigned int hclGatherSomeVerticesOperator::spuElfsSupported() const {
    return 1;
}
