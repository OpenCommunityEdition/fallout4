#include "havok/cloth/setup/buffer/staticdisplay/hclstaticdisplaybuffersetupobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"

hclStaticDisplayBufferSetupObject::~hclStaticDisplayBufferSetupObject() {
}

const hclSetupMesh *hclStaticDisplayBufferSetupObject::getSetupMesh() const {
    return m_setupMesh;
}

hkBool hclStaticDisplayBufferSetupObject::hasTriangles() const {
    return hkBool(true);
}
