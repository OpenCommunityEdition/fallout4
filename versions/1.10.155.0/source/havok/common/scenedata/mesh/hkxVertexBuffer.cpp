#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"

void hkxVertexBuffer::expandNumVertices(int aiValue) {
    m_data.expandBy(aiValue);
}
