#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_loaderimpl.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/kernel/sf_refcount.h"

void GFx_ValidateEvaluation();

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

}}  // namespace Scaleform::GFx

void Scaleform::GFx::Loader::InitLoader(const Scaleform::GFx::Loader::LoaderConfig &cfg) {
    GFx_ValidateEvaluation();
    bool debugHeap = (cfg.DefLoadFlags & 0x10000000) != 0;
    DefLoadFlags = cfg.DefLoadFlags;
    pStrongResourceLib = new ResourceLib(debugHeap);
    pImpl = new LoaderImpl(pStrongResourceLib, debugHeap);
    if (pImpl) {
        SetState(State::State_FileOpener, cfg.pFileOpener);
        SetState(State::State_ParseControl, Scaleform::Ptr<ParseControl>(*new ParseControl(0)));
        SetState(State::State_ZlibSupport, cfg.pZLibSupport);
    }
}

namespace Scaleform { namespace GFx {

StateBag *Loader::GetStateBagImpl() const {
    if (pImpl)
        return pImpl;
    return 0;
}

ResourceLib *Loader::GetResourceLib() const {
    return pStrongResourceLib;
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::Loader::GetMovieInfo(const char *name, Scaleform::GFx::MovieInfo *a, bool b, unsigned int extra) {
    if (name && *name && a)
        return static_cast<unsigned char>(pImpl ? pImpl->GetMovieInfo(name, a, b, DefLoadFlags | extra) : 0);
    return false;
}

namespace Scaleform { namespace GFx {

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
