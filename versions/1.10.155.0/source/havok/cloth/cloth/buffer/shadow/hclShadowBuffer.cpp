#include "havok/cloth/cloth/buffer/shadow/hclshadowbuffer.h"
#include "havok/cloth/cloth/buffer/shadow/hclshadowbufferdefinition.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"

hclShadowBuffer::~hclShadowBuffer() {
    m_definition->removeReference();
}
