#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshsystem.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkmeshvertexbufferutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"

hkResult hkMeshVertexBufferUtil::getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                       float *apValue) {
    return getElementVectorArray(arLockedVertices.m_buffers[aiValue], apValue, arLockedVertices.m_numVertices);
}

hkResult hkMeshVertexBufferUtil::setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                       const float *apValue) {
    return setElementVectorArray(arLockedVertices.m_buffers[aiValue], apValue, arLockedVertices.m_numVertices);
}

void hkMeshVertexBufferUtil::copy(const hkMeshVertexBuffer::LockedVertices::Buffer &src,
    const hkMeshVertexBuffer::LockedVertices::Buffer &dst, int count) {
    int elemSize = src.m_element.m_dataType.val() == 8 ? 4 : hkVertexFormat::s_dataTypeToSize[src.m_element.m_dataType.val()] * src.m_element.m_numValues;
    unsigned int alignedSize = elemSize + 3 & 0xFFFFFFFC;
    stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, alignedSize, count);
}

void hkMeshVertexBufferUtil::convert(const hkMeshVertexBuffer::LockedVertices &srcVertices,
    const hkMeshVertexBuffer::LockedVertices &dstVertices) {
    int numVertices = srcVertices.m_numVertices;
    int numBuffers = srcVertices.m_numBuffers;
    if (dstVertices.m_numVertices != numVertices && numBuffers == dstVertices.m_numBuffers)
        return;
    for (int i = 0; i < numBuffers; ++i)
        convert(srcVertices.m_buffers[i], dstVertices.m_buffers[i], numVertices);
}

bool hkMeshVertexBufferUtil_orderBuffers(const hkMeshVertexBuffer::LockedVertices::Buffer &arBuffer,
                                         const hkMeshVertexBuffer::LockedVertices::Buffer &arBuffer2) {
    return arBuffer.m_start < arBuffer2.m_start;
}

bool hkMeshVertexBufferUtil::bufferIsSkinnable(hkMeshVertexBuffer *apMeshVertexBuffer) {
    hkVertexFormat kVertexFormat;
    apMeshVertexBuffer->getVertexFormat(kVertexFormat);
    return kVertexFormat.findElementIndex(hkVertexFormat::USAGE_POSITION, 0) >= 0 ||
        kVertexFormat.findElementIndex(hkVertexFormat::USAGE_NORMAL, 0) >= 0 ||
        kVertexFormat.findElementIndex(hkVertexFormat::USAGE_TANGENT, 0) >= 0 ||
        kVertexFormat.findElementIndex(hkVertexFormat::USAGE_BINORMAL, 0) >= 0;
}

bool hkMeshVertexBufferUtil::bufferHasWeights(hkMeshVertexBuffer *object) {
    hkVertexFormat state;
    object->getVertexFormat(state);
    int a = state.findElementIndex(hkVertexFormat::USAGE_BLEND_WEIGHTS, 0);
    int b = state.findElementIndex(hkVertexFormat::USAGE_BLEND_MATRIX_INDEX, 0);
    if (b < 0)
        b = state.findElementIndex(hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED, 0);
    return a >= 0 && b >= 0;
}

hkMeshVertexBuffer *hkMeshVertexBufferUtil::cloneBuffer(hkMeshSystem *apMeshSystem, hkMeshVertexBuffer *apMeshVertexBuffer) {
    hkVertexFormat kVertexFormat;
    apMeshVertexBuffer->getVertexFormat(kVertexFormat);
    int iNumVertices = apMeshVertexBuffer->getNumVertices();
    hkMeshVertexBuffer *pCreateVertexBuffer = apMeshSystem->createVertexBuffer(kVertexFormat, iNumVertices);
    convert(apMeshVertexBuffer, pCreateVertexBuffer);
    return pCreateVertexBuffer;
}
