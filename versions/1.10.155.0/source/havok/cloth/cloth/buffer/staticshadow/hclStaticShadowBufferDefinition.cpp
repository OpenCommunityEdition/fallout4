#include "havok/cloth/cloth/buffer/staticshadow/hclstaticshadowbufferdefinition.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclStaticShadowBufferDefinition::hclStaticShadowBufferDefinition() {
    m_type = 8;
}

hkBool hclStaticShadowBufferDefinition::checkBufferValidity(const hclBuffer *apHclBuffer) const {
    return hclBufferDefinition::checkBufferValidity(apHclBuffer);
}
