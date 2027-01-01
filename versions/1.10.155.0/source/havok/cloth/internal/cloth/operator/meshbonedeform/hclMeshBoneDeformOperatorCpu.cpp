#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/meshbonedeform/hclmeshbonedeformoperator.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"

unsigned int hclMeshBoneDeformOperator::spuElfsSupported() const {
    return 1;
}

void hclMeshBoneDeformOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    arHclBufferUsageTracker.flagTrianglesRead(m_inputBufferIdx);
    arHclBufferUsageTracker.flagAllVerticesRead(m_inputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
}
