#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"

extern hkClass hclBufferDefinitionClass;

const hkClass &hclBufferDefinition::staticClass() {
    return hclBufferDefinitionClass;
}
