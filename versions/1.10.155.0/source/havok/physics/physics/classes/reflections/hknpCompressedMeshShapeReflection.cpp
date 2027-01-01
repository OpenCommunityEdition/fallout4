#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"

extern hkClass hknpCompressedMeshShapeClass;

const hkClass &hknpCompressedMeshShape::staticClass() {
    return hknpCompressedMeshShapeClass;
}
