#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/buffer/scratchbuffer/hclscratchbufferdefinition.h"

extern hkClass hclScratchBufferDefinitionClass;

const hkClass &hclScratchBufferDefinition::staticClass() {
    return hclScratchBufferDefinitionClass;
}
