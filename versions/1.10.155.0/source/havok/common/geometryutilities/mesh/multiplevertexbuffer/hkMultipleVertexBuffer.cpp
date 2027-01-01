#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/multiplevertexbuffer/hkmultiplevertexbuffer.h"
#include "havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkmeshvertexbufferutil.h"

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
