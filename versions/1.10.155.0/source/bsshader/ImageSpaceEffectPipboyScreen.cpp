#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffectpipboyscreen.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

SettingT<INIPrefSettingCollection> fPipboyEffectColorR("fPipboyEffectColorR:Pipboy", 0.08f);
SettingT<INIPrefSettingCollection> fPipboyEffectColorG("fPipboyEffectColorG:Pipboy", 1.0f);
SettingT<INIPrefSettingCollection> fPipboyEffectColorB("fPipboyEffectColorB:Pipboy", 0.09f);
SettingT<INISettingCollection> fPAEffectColorR("fPAEffectColorR:Pipboy", 1.0f);
SettingT<INISettingCollection> fPAEffectColorG("fPAEffectColorG:Pipboy", 0.82f);
SettingT<INISettingCollection> fPAEffectColorB("fPAEffectColorB:Pipboy", 0.41f);

ImageSpaceEffectPipboyScreen::ImageSpaceEffectPipboyScreen() {}

void ImageSpaceEffectPipboyScreen::ReturnTextures() {}
