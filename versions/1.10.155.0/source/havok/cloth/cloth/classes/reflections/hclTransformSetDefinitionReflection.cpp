#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"

extern hkClass hclTransformSetDefinitionClass;

const hkClass &hclTransformSetDefinition::staticClass() {
    return hclTransformSetDefinitionClass;
}
