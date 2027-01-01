#include "bsdevices/xprefsettings.h"

namespace BSShaderRenderTargets { extern unsigned int saoZMipCount; }

SettingT<INIPrefSettingCollection> uPipboyTargetWidth("uPipboyTargetWidth:Display", 876u);
SettingT<INIPrefSettingCollection> uPipboyTargetHeight("uPipboyTargetHeight:Display", 700u);
SettingT<INIPrefSettingCollection> iShadowMapResolution("iShadowMapResolution:Display", 2048);

namespace BSShaderRenderTargets {

unsigned int GetSAOZMipCount() {
    return saoZMipCount;
}

}  // namespace BSShaderRenderTargets
