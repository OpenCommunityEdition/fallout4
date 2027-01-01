#include "havok/source/cloth/cloth/collide/hclcollidable.h"

hclCollidable *hclCollidable::createCopy() const {
    return new hclCollidable(this);
}
