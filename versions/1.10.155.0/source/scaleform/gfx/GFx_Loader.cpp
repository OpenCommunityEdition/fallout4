#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_resource.h"

namespace Scaleform { namespace GFx {

void URLBuilder::BuildURL(String *apString, const URLBuilder::LocationInfo &arLocationInfo) {
    DefaultBuildURL(apString, arLocationInfo);
}

Loader::Loader(const Loader::LoaderConfig &arLoaderConfig) {
    InitLoader(arLoaderConfig);
}

Loader::~Loader() {
    if (pImpl)
        pImpl->Release();
    if (pStrongResourceLib)
        pStrongResourceLib->Release();
}

StateBag *Loader::GetStateBagImpl() const {
    if (pImpl)
        return pImpl;
    return 0;
}

ResourceLib *Loader::GetResourceLib() const {
    return pStrongResourceLib;
}

MovieDef *Loader::CreateMovie(const char *apString, unsigned int auiValue, unsigned __int64 aiValue) {
    if (apString && *apString != 0 && pImpl)
        return pImpl->CreateMovie(apString, DefLoadFlags | auiValue, aiValue);
    return 0;
}

void Loader::UnpinAll() {
    if (pStrongResourceLib)
        pStrongResourceLib->GetWeakLib()->UnpinAll();
}

void Loader::CancelLoading() {
    pImpl->CancelLoading();
}

void ImagePackParamsBase::SetTextureConfig(const ImagePackParamsBase::TextureConfig &arTextureConfig) {
    PackTextureConfig = arTextureConfig;
}

System::~System() {}

}}  // namespace Scaleform::GFx
