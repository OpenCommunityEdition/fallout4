#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshmaterial.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

extern hkClass hkMemoryMeshVertexBufferClass;

hkMemoryMeshMaterial::hkMemoryMeshMaterial(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkMeshMaterial(aFinishLoadedObjectFlag),
                                           m_materialName(aFinishLoadedObjectFlag), m_textures(aFinishLoadedObjectFlag) {}

hkMemoryMeshMaterial::~hkMemoryMeshMaterial() {}

hkResult hkMemoryMeshMaterial::createCompatibleVertexFormat(const hkVertexFormat &arVertexFormat, hkVertexFormat &arVertexFormat2) {
    arVertexFormat2 = arVertexFormat;
    return hkResult(HK_SUCCESS);
}

hkMeshVertexBuffer *hkMemoryMeshMaterial::createCompatibleVertexBuffer(hkMeshVertexBuffer *apMeshVertexBuffer) {
    apMeshVertexBuffer->addReference();
    return apMeshVertexBuffer;
}

bool hkMemoryMeshMaterial::isCompatible(const hkMeshVertexBuffer *apMeshVertexBuffer) {
    return hkMemoryMeshVertexBufferClass.equals(apMeshVertexBuffer->getClassType());
}

void hkMemoryMeshMaterial::setName(const char *apString) {
    m_materialName = apString;
}

int hkMemoryMeshMaterial::getNumTextures() const {
    return m_textures.getSize();
}

hkMeshTexture *hkMemoryMeshMaterial::getTexture(int aiValue) const {
    return m_textures[aiValue];
}

void hkMemoryMeshMaterial::addTexture(hkMeshTexture *apMeshTexture) {
    int iReserveTextureSlot = reserveTextureSlot(apMeshTexture);
    setTexture(iReserveTextureSlot, apMeshTexture);
}

void hkMemoryMeshMaterial::setTexture(int aiValue, hkMeshTexture *apMeshTexture) {
    hkRefPtr<hkMeshTexture> *pRefPtr = &m_textures[0];
    pRefPtr[aiValue] = apMeshTexture;
}

void hkMemoryMeshMaterial::getColors(hkVector4f &arVector4f, hkVector4f &arVector4f2, hkVector4f &arVector4f3,
                                     hkVector4f &arVector4f4) const {
    arVector4f = m_diffuseColor;
    arVector4f2 = m_ambientColor;
    arVector4f3 = m_specularColor;
    arVector4f4 = m_emissiveColor;
}

void hkMemoryMeshMaterial::setColors(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, const hkVector4f &arVector4f3,
                                     const hkVector4f &arVector4f4) {
    m_diffuseColor = arVector4f;
    m_ambientColor = arVector4f2;
    m_specularColor = arVector4f3;
    m_emissiveColor = arVector4f4;
}
