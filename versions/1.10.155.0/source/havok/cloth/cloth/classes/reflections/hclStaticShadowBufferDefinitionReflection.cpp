#include "havok/cloth/cloth/buffer/staticshadow/hclstaticshadowbufferdefinition.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclStaticShadowBufferDefinitionClass;

const hkClass &hclStaticShadowBufferDefinition::staticClass() {
    return hclStaticShadowBufferDefinitionClass;
}
