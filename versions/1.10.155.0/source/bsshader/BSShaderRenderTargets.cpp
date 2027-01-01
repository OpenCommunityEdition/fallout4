#include "bsdevices/xprefsettings.h"
#ifdef BETAVERSION
#include "bscore/bsassert.h"
#endif

namespace BSShaderRenderTargets { extern unsigned int saoZMipCount; }

#ifdef BETAVERSION
#undef BS_FILE
#define BS_FILE "BSShaderRenderTargets.cpp"
namespace { extern const wchar_t *RenderTargetNamesA[100]; }
namespace { extern const wchar_t *RenderTargetCubeMapNamesA[1]; }
namespace { extern const wchar_t *DepthStencilTargetNamesA[12]; }
#endif

SettingT<INIPrefSettingCollection> uPipboyTargetWidth("uPipboyTargetWidth:Display", 876u);
SettingT<INIPrefSettingCollection> uPipboyTargetHeight("uPipboyTargetHeight:Display", 700u);
SettingT<INIPrefSettingCollection> iShadowMapResolution("iShadowMapResolution:Display", 2048);

namespace BSShaderRenderTargets {

unsigned int GetSAOZMipCount() {
    return saoZMipCount;
}

#ifdef BETAVERSION
const wchar_t *GetRenderTargetName(unsigned int aTarget) {
    BSASSERT(779, aTarget < 100, "aTarget < RENDER_TARGET_COUNT");
    return RenderTargetNamesA[aTarget];
}

const wchar_t *GetRenderTargetCubeMapName(unsigned int aTarget) {
    BSASSERT(790, aTarget < 1, "aTarget < RENDER_TARGET_CUBEMAP_COUNT");
    return RenderTargetCubeMapNamesA[aTarget];
}

const wchar_t *GetDepthStencilTargetName(unsigned int aTarget) {
    BSASSERT(801, aTarget < 12, "aTarget < DEPTH_STENCIL_COUNT");
    return DepthStencilTargetNamesA[aTarget];
}
#endif

}  // namespace BSShaderRenderTargets
