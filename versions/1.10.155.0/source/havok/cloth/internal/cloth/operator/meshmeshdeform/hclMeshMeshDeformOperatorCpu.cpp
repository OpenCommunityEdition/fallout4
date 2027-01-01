#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/cloth/internal/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperatorcpu.local.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

unsigned int hclMeshMeshDeformOperator::spuElfsSupported() const {
    return 1;
}

void MethodAPPLY::apply(hkVector4f &arVector4f) {}

void hclMeshMeshDeformOperator::getBufferUsage(hclBufferUsageTracker &context) const {
    context.flagTrianglesRead(m_inputBufferIdx);
    context.flagAllVerticesRead(m_inputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
    int count = m_endVertex - m_startVertex + 1;
    for (int i = 0; static_cast<unsigned int>(i) < count; ++i) {
        unsigned int index = i;
        if (m_triangleVertexStartForVertex[index + 1] - m_triangleVertexStartForVertex[index] > 0) {
            context.flagVertexWritten(m_outputBufferIdx, index, hclBufferUsage::COMPONENT_POSITION);
            if (m_deformNormals)
                context.flagVertexWritten(m_outputBufferIdx, index, hclBufferUsage::COMPONENT_NORMAL);
        }
    }
}

void hclMeshMeshDeformOperator::getTransformSetUsage(hclTransformSetUsageTracker &arHclTransformSetUsageTracker) const {}
