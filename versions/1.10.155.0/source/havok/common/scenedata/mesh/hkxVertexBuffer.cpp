#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"

hkxVertexBuffer::hkxVertexBuffer(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                                 m_data(aFinishLoadedObjectFlag), m_desc(aFinishLoadedObjectFlag) {}

void hkxVertexBuffer::expandNumVertices(int aiValue) {
    m_data.expandBy(aiValue);
}
