#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshshape.h"

extern hkClass hkMemoryMeshShapeClass;
extern hkClass hkMemoryMeshShapeSectionClass;

const hkClass &hkMemoryMeshShape::Section::staticClass() {
    return hkMemoryMeshShapeSectionClass;
}

const hkClass &hkMemoryMeshShape::staticClass() {
    return hkMemoryMeshShapeClass;
}
