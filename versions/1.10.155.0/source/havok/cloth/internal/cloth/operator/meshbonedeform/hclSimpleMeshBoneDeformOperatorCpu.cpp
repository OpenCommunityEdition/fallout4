#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/operator/meshbonedeform/hclsimplemeshbonedeformoperator.h"

unsigned int hclSimpleMeshBoneDeformOperator::spuElfsSupported() const {
    return 1;
}

void hclSimpleMeshBoneDeformOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    arHclBufferUsageTracker.flagTrianglesRead(m_inputBufferIdx);
    arHclBufferUsageTracker.flagAllVerticesRead(m_inputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
}
