#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/hkmeshtexture.h"

extern hkClass hkMeshTextureClass;
extern hkClass hkMeshTextureRawBufferDescriptorClass;

const hkClass &hkMeshTexture::RawBufferDescriptor::staticClass() {
    return hkMeshTextureRawBufferDescriptorClass;
}

const hkClass &hkMeshTexture::staticClass() {
    return hkMeshTextureClass;
}
