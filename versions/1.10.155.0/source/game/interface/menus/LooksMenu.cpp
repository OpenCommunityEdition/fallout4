#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/looksmenu.h"
#include "game/interface/menus/looksmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace LooksMenuUtils { extern TESObjectREFR *pTarget2; }
namespace LooksMenuUtils { extern TESObjectREFR *pTarget1; }
namespace BSFaceGenUtils { void AddBoneTint(TESObjectREFR *, int); }

SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateShort("fLooksMenuDirectionRepeatRateShort:Interface", 0.05f);
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateLong("fLooksMenuDirectionRepeatRateLong:Interface", 0.2f);
SettingT<INISettingCollection> fLooksMenuBoneTintPulseRate("fLooksMenuBoneTintPulseRate:Interface", 0.005f);
SettingT<INISettingCollection> fLooksMenuBoneTintColorR("fLooksMenuBoneTintColorR:Interface", 0.0f);
SettingT<INISettingCollection> fLooksMenuBoneTintColorG("fLooksMenuBoneTintColorG:Interface", 1.0f);
SettingT<INISettingCollection> fLooksMenuBoneTintColorB("fLooksMenuBoneTintColorB:Interface", 0.0f);
SettingT<INISettingCollection> fLooksMenuLookAtHeadOnGain("fLooksMenuLookAtHeadOnGain:Interface", 0.1f);
SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale("fLooksMenuHeadTrackYawScale:Interface", 70.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchScale("fLooksMenuHeadTrackPitchScale:Interface", 70.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMin("fLooksMenuHeadTrackYawMin:Interface", -60.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMin("fLooksMenuHeadTrackPitchMin:Interface", -30.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMax("fLooksMenuHeadTrackYawMax:Interface", 60.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMax("fLooksMenuHeadTrackPitchMax:Interface", 30.0f);
SettingT<INISettingCollection> fLooksMenuBodyMouseScale("fLooksMenuBodyMouseScale:Interface", 0.001f);
SettingT<INISettingCollection> fLooksMenuHeadMouseYawScale("fLooksMenuHeadMouseYawScale:Interface", 0.11f);
SettingT<INISettingCollection> fLooksMenuHeadMousePitchScale("fLooksMenuHeadMousePitchScale:Interface", 0.11f);
SettingT<INISettingCollection> fLooksMenuHeadMouseSculptScale("fLooksMenuHeadMouseSculptScale:Interface", 0.1f);
SettingT<INISettingCollection> uMaxLooksMenuFaceUpdateRate("uMaxLooksMenuFaceUpdateRate:Interface", 100u);
SettingT<GameSettingCollection> sFaceRegionMaskMale("sFaceRegionMaskMale", "Interface\\CharacterGen\\MaleHeadMask.dds");
SettingT<GameSettingCollection> sFaceRegionMaskFemale("sFaceRegionMaskFemale", "Interface\\CharacterGen\\FemaleHeadMask.dds");
SettingT<INISettingCollection> fGamepadCursorSpeedLooksMenu_G("fGamepadCursorSpeedLooksMenu_G:Interface", 650.0f);

namespace LooksMenuUtils {

ExitConfirmCallback::ExitConfirmCallback(bool *apChangesCanceled) : pChangesCanceled(apChangesCanceled) {}

ChangePresetConfirmCallback::ChangePresetConfirmCallback(LooksMenu &arThisMenu, unsigned int aNewPresetIndex) : rThisMenu(arThisMenu), NewPresetIndex(aNewPresetIndex) {}

}  // namespace LooksMenuUtils

void LooksMenu::ClearBoneRegionTint() {
    BSFaceGenUtils::AddBoneTint(uiSelectedCharacter == 0 ? LooksMenuUtils::pTarget1 : LooksMenuUtils::pTarget2, 0x7FFFFFFF);
}
