#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedmeshshape.h"

extern hkClass hkSkinnedMeshShapeClass;
extern hkClass hkSkinnedMeshShapeBoneSetClass;
extern hkClass hkSkinnedMeshShapeBoneSectionClass;
extern hkClass hkSkinnedMeshShapePartClass;
extern hkClass hkStorageSkinnedMeshShapeClass;

const hkClass &hkSkinnedMeshShape::BoneSet::staticClass() {
    return hkSkinnedMeshShapeBoneSetClass;
}

const hkClass &hkSkinnedMeshShape::BoneSection::staticClass() {
    return hkSkinnedMeshShapeBoneSectionClass;
}

const hkClass &hkSkinnedMeshShape::Part::staticClass() {
    return hkSkinnedMeshShapePartClass;
}

const hkClass &hkSkinnedMeshShape::staticClass() {
    return hkSkinnedMeshShapeClass;
}

const hkClass &hkStorageSkinnedMeshShape::staticClass() {
    return hkStorageSkinnedMeshShapeClass;
}
