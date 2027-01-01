#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/multiplevertexbuffer/hkmultiplevertexbuffer.h"
#include "havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkmeshvertexbufferutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkMeshVertexBuffer *hkMultipleVertexBuffer::clone() {
    if (!m_isSharable) {
        hkMultipleVertexBuffer *copy = new hkMultipleVertexBuffer(*this);
        copy->completeConstruction();
        return copy;
    }
    addReference();
    return this;
}

void hkMultipleVertexBuffer::getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                   float *apValue) {
    hkMeshVertexBufferUtil::getElementVectorArray(arLockedVertices, aiValue, apValue);
}

void hkMultipleVertexBuffer::setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                   const float *apValue) {
    hkMeshVertexBufferUtil::setElementVectorArray(arLockedVertices, aiValue, apValue);
}

void hkMultipleVertexBuffer::getElementIntArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue, int *apValue) {
    hkMeshVertexBufferUtil::getElementIntArray(arLockedVertices, aiValue, apValue);
}

void hkMultipleVertexBuffer::setElementIntArray(const hkMeshVertexBuffer::LockedVertices &arLockedVertices, int aiValue,
                                                const int *apValue) {
    hkMeshVertexBufferUtil::setElementIntArray(arLockedVertices, aiValue, apValue);
}

void hkMultipleVertexBuffer::addElement(int vertexBufferIndex, int elementIndex) {
    ElementInfo &info = m_elementInfos.expandOne();
    info.m_vertexBufferIndex = vertexBufferIndex;
    info.m_elementIndex = elementIndex;
}

void hkMultipleVertexBuffer::completeConstruction() {
    m_isSharable = true;
    for (int i = 0; i < m_vertexBufferInfos.getSize(); ++i) {
        if (!m_vertexBufferInfos[i].m_vertexBuffer->isSharable()) {
            m_isSharable = false;
            break;
        }
    }
    m_constructionComplete = true;
}
