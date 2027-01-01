#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"

extern hkClass hkMeshBoneIndexMappingClass;
extern hkClass hkIndexedTransformSetClass;

const hkClass &hkIndexedTransformSet::staticClass() {
    return hkIndexedTransformSetClass;
}

const hkClass &hkMeshBoneIndexMapping::staticClass() {
    return hkMeshBoneIndexMappingClass;
}
