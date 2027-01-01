#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshtexture.h"

extern hkClass hkMemoryMeshTextureClass;

void hkMemoryMeshTexture::setFilename(const char *apString) {
    m_filename = apString;
}

bool hkMemoryMeshTexture::getHasMipMaps() const {
    return m_hasMipMaps;
}

void hkMemoryMeshTexture::setHasMipMaps(bool abValue) {
    m_hasMipMaps = abValue;
}

int hkMemoryMeshTexture::getTextureCoordChannel() const {
    return m_textureCoordChannel;
}

void hkMemoryMeshTexture::setTextureCoordChannel(int aiValue) {
    m_textureCoordChannel = aiValue;
}

hkMemoryMeshTexture::Sampler::Sampler(const hkStringPtr &arStringPtr) : m_imgFilename(arStringPtr) {}

void hkMemoryMeshTexture::Sampler::sample(const hkVector4f &arVector4f, hkVector4f &arVector4f2) const {}

hkMeshTexture::Sampler *hkMemoryMeshTexture::createSampler() const {
    return new hkMemoryMeshTexture::Sampler(m_filename);
}

const hkClass *hkMemoryMeshTexture::getClassType() const {
    return &hkMemoryMeshTextureClass;
}
