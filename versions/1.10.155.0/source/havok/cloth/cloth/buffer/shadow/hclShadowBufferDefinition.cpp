#include "havok/cloth/cloth/buffer/shadow/hclshadowbufferdefinition.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"

hkBool hclShadowBufferDefinition::checkBufferValidity(const hclBuffer *apHclBuffer) const {
    return hclBufferDefinition::checkBufferValidity(apHclBuffer);
}
