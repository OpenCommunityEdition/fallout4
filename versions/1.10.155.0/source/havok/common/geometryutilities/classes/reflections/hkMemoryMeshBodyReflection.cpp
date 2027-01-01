#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshbody.h"

extern hkClass hkMemoryMeshBodyClass;

const hkClass &hkMemoryMeshBody::staticClass() {
    return hkMemoryMeshBodyClass;
}
