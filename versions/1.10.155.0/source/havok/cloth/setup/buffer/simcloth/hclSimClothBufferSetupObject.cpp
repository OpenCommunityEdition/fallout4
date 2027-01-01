#include "havok/cloth/setup/buffer/simcloth/hclsimclothbuffersetupobject.h"
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/cloth/setup/simcloth/hclsimclothsetupobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"

hclSimClothBufferSetupObject::~hclSimClothBufferSetupObject() {
}

const hclSetupMesh *hclSimClothBufferSetupObject::getSetupMesh() const {
    return m_simClothSetupObject->getSetupMesh();
}

hkBool hclSimClothBufferSetupObject::hasTriangles() const {
    return hkBool(true);
}
