#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedrefmeshshape.h"

extern hkClass hkSkinnedRefMeshShapeClass;

const hkClass &hkSkinnedRefMeshShape::staticClass() {
    return hkSkinnedRefMeshShapeClass;
}
