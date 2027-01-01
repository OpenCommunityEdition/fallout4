#include "havok/cloth/setup/buffer/display/hcldisplaybuffersetupobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"

hclDisplayBufferSetupObject::~hclDisplayBufferSetupObject() {
}

const hclSetupMesh *hclDisplayBufferSetupObject::getSetupMesh() const {
    return m_setupMesh;
}

hkBool hclDisplayBufferSetupObject::hasTriangles() const {
    return hkBool(true);
}
