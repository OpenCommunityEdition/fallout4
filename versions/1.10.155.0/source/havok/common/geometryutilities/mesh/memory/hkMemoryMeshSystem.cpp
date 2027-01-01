#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/qtransform/hkqtransform.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/geometryutilities/mesh/default/hkdefaultcompoundmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshmaterialregistry.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshsystem.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshmaterial.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshsystem.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshtexture.h"

hkMeshMaterialRegistry *hkMemoryMeshSystem::getMaterialRegistry() const {
    return m_materialRegistry;
}

hkMeshShape *hkMemoryMeshSystem::createCompoundShape(hkMeshShape const *const *apMeshShapeconstconst, const hkMatrix4f *apMatrix4f,
                                                     int aiValue) {
    return new hkDefaultCompoundMeshShape(apMeshShapeconstconst, apMatrix4f, aiValue);
}

hkMeshShape *hkMemoryMeshSystem::createCompoundShape(hkMeshShape const *const *apMeshShapeconstconst, const hkQTransform *apQTransform,
                                                     int aiValue) {
    return hkMeshSystem::createCompoundShape(apMeshShapeconstconst, apQTransform, aiValue);
}

hkMeshVertexBuffer *hkMemoryMeshSystem::createVertexBuffer(const hkMeshVertexBuffer *apMeshVertexBuffer, int aiValue) {
    return hkMeshSystem::createVertexBuffer(apMeshVertexBuffer, aiValue);
}

void hkMemoryMeshSystem::setMaterialRegistry(hkMeshMaterialRegistry *apMeshMaterialRegistry) {
    m_materialRegistry = apMeshMaterialRegistry;
}

void hkMemoryMeshSystem::findSuitableVertexFormat(const hkVertexFormat &arVertexFormat, hkVertexFormat &arVertexFormat2) {
    arVertexFormat2 = arVertexFormat;
}

hkMeshMaterial *hkMemoryMeshSystem::createMaterial() {
    return new hkMemoryMeshMaterial(0);
}

hkMeshTexture *hkMemoryMeshSystem::createTexture() {
    return new hkMemoryMeshTexture;
}
