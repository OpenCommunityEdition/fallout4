#include "havok/cloth/setup/buffer/scratchbuffer/hclscratchbuffersetupobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/setup/execution/hclclothsetupexecution.h"
#include "havok/source/cloth/setup/setupmesh/hclsetupmesh.h"

hclScratchBufferSetupObject::~hclScratchBufferSetupObject() {
}

const hclSetupMesh *hclScratchBufferSetupObject::getSetupMesh() const {
    return m_setupMesh;
}

hkBool hclScratchBufferSetupObject::hasNormals(const hclClothSetupExecution &arHclClothSetupExecution, int aiValue) const {
    return m_storeNormals;
}

hkBool hclScratchBufferSetupObject::hasTangents(const hclClothSetupExecution &arHclClothSetupExecution, int aiValue) const {
    return m_storeTangentsAndBiTangents;
}

hkBool hclScratchBufferSetupObject::hasBiTangents(const hclClothSetupExecution &arHclClothSetupExecution, int aiValue) const {
    return m_storeTangentsAndBiTangents;
}

hkBool hclScratchBufferSetupObject::hasTriangles() const {
    return m_storeTriangles;
}
