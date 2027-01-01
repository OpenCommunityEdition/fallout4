#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"

extern hkClass hclCollidableClass;

const hkClass &hclCollidable::staticClass() {
    return hclCollidableClass;
}
