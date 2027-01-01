#include "havok/common/geometryutilities/mesh/default/hkdefaultmeshmaterialregistry.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

hkMeshMaterial *hkDefaultMeshMaterialRegistry::loadMaterial(const char *apString) {
    return findMaterial(apString);
}
