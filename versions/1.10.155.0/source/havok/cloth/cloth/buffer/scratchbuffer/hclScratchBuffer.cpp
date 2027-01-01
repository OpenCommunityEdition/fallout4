#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/buffer/scratchbuffer/hclscratchbuffer.h"
#include "havok/source/cloth/cloth/buffer/scratchbuffer/hclscratchbufferdefinition.h"

hclScratchBuffer::~hclScratchBuffer() {
    m_definition->removeReference();
}
