#include "bsshader/bsshaderutil.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectweaponblood.h"

SettingT<GameSettingCollection> fWeaponBloodLifetime("fWeaponBloodLifetime", 10.0f);
SettingT<GameSettingCollection> fWeaponBloodFadeDuration("fWeaponBloodFadeDuration", 2.0f);
SettingT<GameSettingCollection> fWeaponBloodFalloffThreshold("fWeaponBloodFalloffThreshold", 0.3f);
SettingT<GameSettingCollection> fWeaponBloodAlphaToRGBScale("fWeaponBloodAlphaToRGBScale", 0.85f);

BSTempEffectWeaponBlood::BSTempEffectWeaponBlood(float afLifetime, NiAVObject *apWeapon) : BSTempEffect(0, afLifetime), spWeapon(apWeapon),
                                                 fBloodAmount(0.0f) {
    BSShaderUtil::EnableBloodDecalGeometry(spWeapon, true);
    BSShaderUtil::SetWeaponBloodAmount(spWeapon, 0.0f);
    ProcessLists::QInstance().AddTempEffect(this);
}

BSTempEffectWeaponBlood::~BSTempEffectWeaponBlood() {
    BSShaderUtil::EnableBloodDecalGeometry(spWeapon, false);
    spWeapon = 0;
}

TEMP_EFFECT_TYPE BSTempEffectWeaponBlood::GetType() const {
    return TEMP_EFFECT_WEAPON_BLOOD;
}
