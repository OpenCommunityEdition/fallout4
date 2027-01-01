#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/buffer/scratchbuffer/hclscratchbuffer.h"
#include "havok/source/cloth/cloth/buffer/scratchbuffer/hclscratchbufferdefinition.h"

unsigned int hclScratchBuffer::_getRuntimeBufferSize() {
    const hclScratchBufferDefinition *definition = m_definition;
    unsigned char channels = (definition->m_storeTangentsAndBiTangents ? 2 : 0) + (definition->m_storeNormals + 1);
    return channels * (definition->m_numVertices * 16 + 127 & 4294967168);
}

hclScratchBuffer::~hclScratchBuffer() {
    m_definition->removeReference();
}
