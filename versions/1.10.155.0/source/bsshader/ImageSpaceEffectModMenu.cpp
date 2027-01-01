#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffectmodmenu.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

SettingT<INISettingCollection> fModMenuEffectScanlineFrequency("fModMenuEffectScanlineFrequency:VATS", 180.0f);
SettingT<INIPrefSettingCollection> fModMenuEffectColorR("fModMenuEffectColorR:VATS", 0.49f);
SettingT<INIPrefSettingCollection> fModMenuEffectColorG("fModMenuEffectColorG:VATS", 0.99f);
SettingT<INIPrefSettingCollection> fModMenuEffectColorB("fModMenuEffectColorB:VATS", 0.42f);
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorR("fModMenuEffectHighlightColorR:VATS", 0.0706f);
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorG("fModMenuEffectHighlightColorG:VATS", 1.0f);
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorB("fModMenuEffectHighlightColorB:VATS", 0.0824f);
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorR("fModMenuEffectPAColorR:VATS", 1.0f);
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorG("fModMenuEffectPAColorG:VATS", 0.82f);
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorB("fModMenuEffectPAColorB:VATS", 0.41f);
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorR("fModMenuEffectHighlightPAColorR:VATS", 1.0f);
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorG("fModMenuEffectHighlightPAColorG:VATS", 0.82f);
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorB("fModMenuEffectHighlightPAColorB:VATS", 0.41f);

ImageSpaceEffectModMenu::ImageSpaceEffectModMenu() {}

void ImageSpaceEffectModMenu::ReturnTextures() {}
