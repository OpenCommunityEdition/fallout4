#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"

extern hkClass hkxMeshSectionClass;

const hkClass &hkxMeshSection::staticClass() {
    return hkxMeshSectionClass;
}
