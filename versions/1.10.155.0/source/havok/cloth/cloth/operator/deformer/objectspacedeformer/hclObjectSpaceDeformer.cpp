#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hclObjectSpaceDeformer::flagVerticesWritten(hclBufferUsageTracker &tracker, unsigned int bufferIndex,
    hclBufferUsage::Component component) const {
    for (int i = 0; i < m_fourBlendEntries.getSize(); ++i) {
        for (int j = 0; j < 16; ++j)
            tracker.flagVertexWritten(bufferIndex, m_fourBlendEntries[i].m_vertexIndices[j], component);
    }
    for (int k = 0; k < m_threeBlendEntries.getSize(); ++k) {
        for (int l = 0; l < 16; ++l)
            tracker.flagVertexWritten(bufferIndex, m_threeBlendEntries[k].m_vertexIndices[l], component);
    }
    for (int m = 0; m < m_twoBlendEntries.getSize(); ++m) {
        for (int n = 0; n < 16; ++n)
            tracker.flagVertexWritten(bufferIndex, m_twoBlendEntries[m].m_vertexIndices[n], component);
    }
    for (int iValue = 0; iValue < m_oneBlendEntries.getSize(); ++iValue) {
        for (int otherJ = 0; otherJ < 16; ++otherJ)
            tracker.flagVertexWritten(bufferIndex, m_oneBlendEntries[iValue].m_vertexIndices[otherJ], component);
    }
}

void hclObjectSpaceDeformer::flagTransformsRead(hclTransformSetUsageTracker &tracker, unsigned int transformSetIndex) const {
    for (int i = 0; i < m_fourBlendEntries.getSize(); ++i) {
        for (int j = 0; j < 64; ++j)
            tracker.flagTransformRead(transformSetIndex, m_fourBlendEntries[i].m_boneIndices[j], hclTransformSetUsage::COMPONENT_TRANSFORM);
    }
    for (int k = 0; k < m_threeBlendEntries.getSize(); ++k) {
        for (int l = 0; l < 48; ++l)
            tracker.flagTransformRead(transformSetIndex, m_threeBlendEntries[k].m_boneIndices[l],
                hclTransformSetUsage::COMPONENT_TRANSFORM);
    }
    for (int m = 0; m < m_twoBlendEntries.getSize(); ++m) {
        for (int n = 0; n < 32; ++n)
            tracker.flagTransformRead(transformSetIndex, m_twoBlendEntries[m].m_boneIndices[n], hclTransformSetUsage::COMPONENT_TRANSFORM);
    }
    for (int iValue = 0; iValue < m_oneBlendEntries.getSize(); ++iValue) {
        for (int otherJ = 0; otherJ < 16; ++otherJ)
            tracker.flagTransformRead(transformSetIndex, m_oneBlendEntries[iValue].m_boneIndices[otherJ],
                hclTransformSetUsage::COMPONENT_TRANSFORM);
    }
}
