#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

void hkxVertexBuffer::VertexData::expandBy(int n) {
    m_numVerts += n;
    m_uint8Data.expandBy(m_uint8Stride * n);
    m_uint16Data.expandBy(m_uint16Stride * n / 2);
    m_uint32Data.expandBy(m_uint32Stride * n / 4);
    m_floatData.expandBy(m_floatStride * n / 4);
    m_vectorData.expandBy(m_vectorStride * n / 4);
}

hkxVertexBuffer::hkxVertexBuffer(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                                 m_data(aFinishLoadedObjectFlag), m_desc(aFinishLoadedObjectFlag) {}

void hkxVertexBuffer::expandNumVertices(int aiValue) {
    m_data.expandBy(aiValue);
}

const void *hkxVertexBuffer::getVertexDataPtr(const hkxVertexDescription::ElementDecl &arElementDecl) const {
    return const_cast<hkxVertexBuffer *>(this)->getVertexDataPtr(arElementDecl);
}

void hkxVertexBuffer::copy(const hkxVertexBuffer &other, bool resize) {
    hkxVertexBuffer *pHkxVertexBuffer = this;
    const hkxVertexBuffer *pOtherHkxVertexBuffer = &other;
    unsigned int uiValue;
    bool bResult = pHkxVertexBuffer->m_desc == pOtherHkxVertexBuffer->m_desc;
    if (resize)
        pHkxVertexBuffer->setNumVertices(pOtherHkxVertexBuffer->m_data.m_numVerts, pHkxVertexBuffer->m_desc);
    if (bResult) {
        uiValue = pHkxVertexBuffer->m_data.m_numVerts;
        if (pOtherHkxVertexBuffer->m_data.m_numVerts < pHkxVertexBuffer->m_data.m_numVerts)
            uiValue = pOtherHkxVertexBuffer->m_data.m_numVerts;
        if (pHkxVertexBuffer->m_data.m_uint8Stride)
            hkString::memCpy(pHkxVertexBuffer->m_data.m_uint8Data.begin(), pOtherHkxVertexBuffer->m_data.m_uint8Data.begin(),
                pHkxVertexBuffer->m_data.m_uint8Stride * uiValue);
        if (pHkxVertexBuffer->m_data.m_uint16Stride)
            hkString::memCpy(pHkxVertexBuffer->m_data.m_uint16Data.begin(), pOtherHkxVertexBuffer->m_data.m_uint16Data.begin(),
                pHkxVertexBuffer->m_data.m_uint16Stride * uiValue);
        if (pHkxVertexBuffer->m_data.m_uint32Stride)
            hkString::memCpy(pHkxVertexBuffer->m_data.m_uint32Data.begin(), pOtherHkxVertexBuffer->m_data.m_uint32Data.begin(),
                pHkxVertexBuffer->m_data.m_uint32Stride * uiValue);
        if (pHkxVertexBuffer->m_data.m_floatStride)
            hkString::memCpy(pHkxVertexBuffer->m_data.m_floatData.begin(), pOtherHkxVertexBuffer->m_data.m_floatData.begin(),
                pHkxVertexBuffer->m_data.m_floatStride * uiValue);
        if (pHkxVertexBuffer->m_data.m_vectorStride)
            hkString::memCpy(pHkxVertexBuffer->m_data.m_vectorData.begin(), pOtherHkxVertexBuffer->m_data.m_vectorData.begin(),
                pHkxVertexBuffer->m_data.m_vectorStride * uiValue);
    } else {
        for (uiValue = 0; uiValue < pOtherHkxVertexBuffer->m_data.m_numVerts; uiValue += 1)
            pHkxVertexBuffer->copyVertex(*pOtherHkxVertexBuffer, uiValue, uiValue);
    }
}
