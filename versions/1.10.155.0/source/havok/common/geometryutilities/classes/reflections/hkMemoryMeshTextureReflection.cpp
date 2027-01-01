#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshtexture.h"

extern hkClass hkMemoryMeshTextureClass;

const hkClass &hkMemoryMeshTexture::staticClass() {
    return hkMemoryMeshTextureClass;
}
