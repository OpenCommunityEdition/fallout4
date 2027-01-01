#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectrainsplash.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

SettingT<INISettingCollection> bRainSplash("bRainSplash", false);
SettingT<INISettingCollection> uMaxRainSplashPerFrame("uMaxRainSplashPerFrame", 32u);
SettingT<INISettingCollection> uRainSplashBufferSize("uRainSplashBufferSize", 16u);
SettingT<INISettingCollection> fMinSplashSize("fMinSplashSize", 3.0f);
SettingT<INISettingCollection> fMaxSplashSize("fMaxSplashSize", 8.0f);
SettingT<INISettingCollection> fDensityDistModifier("fDensityDistModifier", 0.089f);

ImageSpaceEffectRainSplash::ImageSpaceEffectRainSplash() : NextSlot(0) {
    pTextures.SetSize(3);
    pEffectOn.SetSize(3);
}

void ImageSpaceEffectRainSplash::Render(BSTriShape *apTriShape, ImageSpaceEffectParam *apImageSpaceEffectParam) {}

#ifdef BETAVERSION
const char *ImageSpaceEffectRainSplash::GetEffectName() {
    return "ImageSpaceEffectRainSplash";
}
#endif
