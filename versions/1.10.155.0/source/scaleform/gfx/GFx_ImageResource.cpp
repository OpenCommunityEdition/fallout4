#include "scaleform/gfx/gfx_imageresource.local.h"
#include "scaleform/gfx/gfx_resource.h"

namespace Scaleform { namespace GFx {

void ImageFileKeyInterface::AddRef(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->AddRef();
}

void ImageFileKeyInterface::Release(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->Release();
}

ResourceKey::KeyType ImageFileKeyInterface::GetKeyType(void *apBuffer) const {
    return ResourceKey::Key_File;
}

}}  // namespace Scaleform::GFx
