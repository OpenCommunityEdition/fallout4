#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshmaterial.h"

extern hkClass hkMemoryMeshMaterialClass;

const hkClass &hkMemoryMeshMaterial::staticClass() {
    return hkMemoryMeshMaterialClass;
}
