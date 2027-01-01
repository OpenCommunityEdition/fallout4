#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hclSimulationSetupMeshClass;

const hkClass &hclSimulationSetupMesh::staticClass() {
    return hclSimulationSetupMeshClass;
}
