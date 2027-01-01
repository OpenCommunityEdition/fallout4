#include "bsmain/xinisetting.h"

namespace {

SettingT<INISettingCollection> fPortalFadeMultiplier("fPortalFadeMultiplier:LOD", 1000.0f);
SettingT<INISettingCollection> bFadePortals("bFadePortals:LOD", true);

}  // namespace
