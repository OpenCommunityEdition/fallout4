#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"

extern hkClass hclClothStateClass;
extern hkClass hclClothStateBufferAccessClass;
extern hkClass hclClothStateTransformSetAccessClass;

const hkClass &hclClothState::BufferAccess::staticClass() {
    return hclClothStateBufferAccessClass;
}

const hkClass &hclClothState::TransformSetAccess::staticClass() {
    return hclClothStateTransformSetAccessClass;
}

const hkClass &hclClothState::staticClass() {
    return hclClothStateClass;
}
