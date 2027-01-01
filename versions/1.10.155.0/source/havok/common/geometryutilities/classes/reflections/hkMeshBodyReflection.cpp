#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"

extern hkClass hkMeshBodyClass;

const hkClass &hkMeshBody::staticClass() {
    return hkMeshBodyClass;
}
