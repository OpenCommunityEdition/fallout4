#include "havok/cloth/setup/setupmesh/extendeduser/hclextendedusersetupmeshsection.h"
#include "havok/source/cloth/setup/setupmesh/extendeduser/hclextendedusersetupmesh.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"

hclExtendedUserSetupMeshSection::~hclExtendedUserSetupMeshSection() {
}

const hclSetupMesh *hclExtendedUserSetupMeshSection::getMeshInterface() const {
    return m_setupMesh;
}
