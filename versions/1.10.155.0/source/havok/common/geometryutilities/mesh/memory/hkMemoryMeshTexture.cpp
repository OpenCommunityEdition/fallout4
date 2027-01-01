#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshtexture.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

extern hkClass hkMemoryMeshTextureClass;

void hkMemoryMeshTexture::getData(unsigned char *&data, int &size, hkMeshTexture::Format &format) {
    data = m_data.begin();
    size = m_data.getSize();
    format = static_cast<hkMeshTexture::Format>(m_format.val());
}

hkMeshTexture::Format hkMemoryMeshTexture::getFormat() const {
    return static_cast<hkMeshTexture::Format>(m_format.val());
}

void hkMemoryMeshTexture::setFilename(const char *apString) {
    m_filename = apString;
}

bool hkMemoryMeshTexture::getHasMipMaps() const {
    return m_hasMipMaps;
}

void hkMemoryMeshTexture::setHasMipMaps(bool abValue) {
    m_hasMipMaps = abValue;
}

hkMeshTexture::FilterMode hkMemoryMeshTexture::getFilterMode() const {
    return static_cast<hkMeshTexture::FilterMode>(m_filterMode.val());
}

hkMeshTexture::TextureUsageType hkMemoryMeshTexture::getUsageHint() const {
    return static_cast<hkMeshTexture::TextureUsageType>(m_usageHint.val());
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
