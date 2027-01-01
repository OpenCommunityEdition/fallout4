#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resource.h"

namespace Scaleform { namespace GFx {

void Loader::UnpinAll() {
    if (pStrongResourceLib)
        pStrongResourceLib->GetWeakLib()->UnpinAll();
}

void ImagePackParamsBase::SetTextureConfig(const ImagePackParamsBase::TextureConfig &arTextureConfig) {
    PackTextureConfig = arTextureConfig;
}

System::~System() {}

}}  // namespace Scaleform::GFx
