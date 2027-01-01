#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshsystem.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkmeshvertexbufferutil.h"

hkResult hkMeshVertexBufferUtil::getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                       float *apValue) {
    return getElementVectorArray(arLockedVertices.m_buffers[aiValue], apValue, arLockedVertices.m_numVertices);
}

hkResult hkMeshVertexBufferUtil::setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                       const float *apValue) {
    return setElementVectorArray(arLockedVertices.m_buffers[aiValue], apValue, arLockedVertices.m_numVertices);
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

hkMeshVertexBuffer *hkMeshVertexBufferUtil::cloneBuffer(hkMeshSystem *apMeshSystem, hkMeshVertexBuffer *apMeshVertexBuffer) {
    hkVertexFormat kVertexFormat;
    apMeshVertexBuffer->getVertexFormat(kVertexFormat);
    int iNumVertices = apMeshVertexBuffer->getNumVertices();
    hkMeshVertexBuffer *pCreateVertexBuffer = apMeshSystem->createVertexBuffer(kVertexFormat, iNumVertices);
    convert(apMeshVertexBuffer, pCreateVertexBuffer);
    return pCreateVertexBuffer;
}
