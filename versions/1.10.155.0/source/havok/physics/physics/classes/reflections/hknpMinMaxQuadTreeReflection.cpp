#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"

extern hkClass hknpMinMaxQuadTreeMinMaxLevelClass;
extern hkClass hknpMinMaxQuadTreeClass;

const hkClass &hknpMinMaxQuadTree::MinMaxLevel::staticClass() {
    return hknpMinMaxQuadTreeMinMaxLevelClass;
}

const hkClass &hknpMinMaxQuadTree::staticClass() {
    return hknpMinMaxQuadTreeClass;
}
