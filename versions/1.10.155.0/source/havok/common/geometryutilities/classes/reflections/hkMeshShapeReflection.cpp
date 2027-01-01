#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

extern hkClass hkMeshMaterialClass;
extern hkClass hkMeshSectionClass;
extern hkClass hkMeshSectionCinfoClass;
extern hkClass hkMeshShapeClass;

const hkClass &hkMeshMaterial::staticClass() {
    return hkMeshMaterialClass;
}

const hkClass &hkMeshSection::staticClass() {
    return hkMeshSectionClass;
}

const hkClass &hkMeshSectionCinfo::staticClass() {
    return hkMeshSectionCinfoClass;
}

const hkClass &hkMeshShape::staticClass() {
    return hkMeshShapeClass;
}
