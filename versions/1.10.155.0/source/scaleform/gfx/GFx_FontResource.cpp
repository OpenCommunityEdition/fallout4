#include "scaleform/gfx/gfx_fontresource.local.h"
#include "scaleform/gfx/gfx_resource.h"

namespace Scaleform { namespace GFx {

Normalizer::Normalizer(unsigned int auiValue) : NominalSize(auiValue) {}

TextureGlyphBinder::TextureGlyphBinder(ResourceBinding *apResourceBinding) : ResBinding(apResourceBinding) {}

void GFxSystemFontResourceKeyInterface::AddRef(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->AddRef();
}

void GFxSystemFontResourceKeyInterface::Release(void *apBuffer) {
    static_cast<RefCountImpl *>(apBuffer)->Release();
}

ResourceKey::KeyType GFxSystemFontResourceKeyInterface::GetKeyType(void *apBuffer) const {
    return ResourceKey::Key_None;
}

}}  // namespace Scaleform::GFx
