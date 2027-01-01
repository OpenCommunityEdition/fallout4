#include "bsdevices/xprefsettings.h"
#include "bsshader/shaders/bsdflightshader.h"

SettingT<INIPrefSettingCollection> uiShadowFilter("uiShadowFilter:Display", 3u);
SettingT<INIPrefSettingCollection> uiOrthoShadowFilter("uiOrthoShadowFilter:Display", 3u);

unsigned int BSDFLightShader::GetTechniqueCount() {
    return 0x10000000;
}
