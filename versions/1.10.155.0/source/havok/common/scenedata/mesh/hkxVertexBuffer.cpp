#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

hkxVertexBuffer::hkxVertexBuffer(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkReferencedObject(aFinishLoadedObjectFlag),
                                 m_data(aFinishLoadedObjectFlag), m_desc(aFinishLoadedObjectFlag) {}

void hkxVertexBuffer::expandNumVertices(int aiValue) {
    m_data.expandBy(aiValue);
}

const void *hkxVertexBuffer::getVertexDataPtr(const hkxVertexDescription::ElementDecl &arElementDecl) const {
    return const_cast<hkxVertexBuffer *>(this)->getVertexDataPtr(arElementDecl);
}
