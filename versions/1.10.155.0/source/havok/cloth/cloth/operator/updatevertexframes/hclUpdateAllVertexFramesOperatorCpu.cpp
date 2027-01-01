#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/updatevertexframes/hclupdateallvertexframesoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"

void hclUpdateAllVertexFramesOperator::getBufferUsage(hclBufferUsageTracker &usage) const {
    if (m_updateNormals) {
        usage.flagTrianglesRead(m_bufferIdx);
        usage.flagAllVerticesRead(m_bufferIdx, hclBufferUsage::COMPONENT_POSITION);
        usage.flagAllVerticesWritten(m_bufferIdx, hclBufferUsage::COMPONENT_NORMAL);
    }
    if (m_updateTangents) {
        usage.flagAllVerticesRead(m_bufferIdx, hclBufferUsage::COMPONENT_POSITION);
        usage.flagAllVerticesRead(m_bufferIdx, hclBufferUsage::COMPONENT_NORMAL);
        usage.flagAllVerticesWritten(m_bufferIdx, hclBufferUsage::COMPONENT_TANGENT);
    }
    if (m_updateBiTangents) {
        usage.flagAllVerticesRead(m_bufferIdx, hclBufferUsage::COMPONENT_POSITION);
        usage.flagAllVerticesRead(m_bufferIdx, hclBufferUsage::COMPONENT_NORMAL);
        usage.flagAllVerticesWritten(m_bufferIdx, hclBufferUsage::COMPONENT_BITANGENT);
    }
}

void hclUpdateAllVertexFramesOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}

unsigned int hclUpdateAllVertexFramesOperator::spuElfsSupported() const {
    return 1;
}
