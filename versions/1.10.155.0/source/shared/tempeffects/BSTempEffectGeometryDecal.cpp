#include "bsmain/xinisetting.h"
#include "shared/tempeffects/bstempeffectgeometrydecal.h"

SettingT<INISettingCollection> bBackgroundInitializeGeometryDecals("bBackgroundInitializeGeometryDecals:Decals", true);

void BSTempEffectGeometryDecal::Setup() {
    Initialize();
}
