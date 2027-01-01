#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkmeshvertexbufferutil.h"

hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer(const hkVertexFormat &format, int numVertices) : m_locked(false) {
    setVertexFormat(format);
    setNumVerticesAndZero(numVertices);
    m_isBigEndian = false;
}

hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer() : m_locked(false), m_numVertices(0), m_isBigEndian(false), m_isSharable(true) {
    m_vertexStride = 0;
}

hkMemoryMeshVertexBuffer::~hkMemoryMeshVertexBuffer() {}

hkMeshVertexBuffer::LockResult hkMemoryMeshVertexBuffer::lock(const hkMeshVertexBuffer::LockInput &arLockInput,
                                                              hkMeshVertexBuffer::LockedVertices &arLockedVertices) {
    if (m_locked)
        return hkMeshVertexBuffer::RESULT_FAILURE;
    getLockedVertices(arLockInput.m_startVertex, arLockInput.m_numVertices, arLockedVertices);
    m_locked = true;
    return hkMeshVertexBuffer::RESULT_SUCCESS;
}

void hkMemoryMeshVertexBuffer::unlock(const hkMeshVertexBuffer::LockedVertices &arLockedVertices) {
    m_locked = false;
}

void hkMemoryMeshVertexBuffer::getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                     float *apValue) {
    hkMeshVertexBufferUtil::getElementVectorArray(arLockedVertices, aiValue, apValue);
}

void hkMemoryMeshVertexBuffer::setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                     const float *apValue) {
    hkMeshVertexBufferUtil::setElementVectorArray(arLockedVertices, aiValue, apValue);
}

void hkMemoryMeshVertexBuffer::getElementIntArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue, int *apValue) {
    hkMeshVertexBufferUtil::getElementIntArray(arLockedVertices, aiValue, apValue);
}

void hkMemoryMeshVertexBuffer::setElementIntArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                  const int *apValue) {
    hkMeshVertexBufferUtil::setElementIntArray(arLockedVertices, aiValue, apValue);
}
