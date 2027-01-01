#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/meshbonedeform/hclmeshbonedeformoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

unsigned int hclMeshBoneDeformOperator::spuElfsSupported() const {
    return 1;
}

void hclMeshBoneDeformOperator::getBufferUsage(hclBufferUsageTracker &arHclBufferUsageTracker) const {
    arHclBufferUsageTracker.flagTrianglesRead(m_inputBufferIdx);
    arHclBufferUsageTracker.flagAllVerticesRead(m_inputBufferIdx, hclBufferUsage::COMPONENT_POSITION);
}

void hclMeshBoneDeformOperator::getTransformSetUsage(hclTransformSetUsageTracker &tracker) const {
    int numBones = m_triangleBoneStartForBone.getSize() - 1;
    for (unsigned int i = 0; i < numBones; ++i) {
        if (m_triangleBoneStartForBone[i + 1] - m_triangleBoneStartForBone[i] > 0)
            tracker.flagTransformWritten(m_outputTransformSetIdx, i, hclTransformSetUsage::COMPONENT_TRANSFORM);
    }
}
