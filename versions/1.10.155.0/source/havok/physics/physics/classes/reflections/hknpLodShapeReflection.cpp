#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/lod/hknplodshape.h"

extern hkClass hknpLodShapeLevelOfDetailInfoClass;
extern hkClass hknpLodShapeClass;

const hkClass &hknpLodShape::LevelOfDetailInfo::staticClass() {
    return hknpLodShapeLevelOfDetailInfoClass;
}

const hkClass &hknpLodShape::staticClass() {
    return hknpLodShapeClass;
}
