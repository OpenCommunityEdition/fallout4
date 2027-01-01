#include "havok/cloth/cloth/container/hclclothcontainer.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclClothContainerClass;

const hkClass &hclClothContainer::staticClass() {
    return hclClothContainerClass;
}
