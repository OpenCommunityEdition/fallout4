#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "game/interface/menus/startmenu_settings.local.h"
#include "scaleform/gfx/gfx_player.h"

SettingT<INIPrefSettingCollection> bShowQuestMarkers("bShowQuestMarkers:GamePlay", true);
SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers("bShowFloatingQuestMarkers:GamePlay", true);
SettingT<INIPrefSettingCollection> bSaveOnRest("bSaveOnRest", true);
SettingT<INIPrefSettingCollection> bSaveOnWait("bSaveOnWait", true);
SettingT<INIPrefSettingCollection> bSaveOnTravel("bSaveOnTravel", true);
SettingT<INIPrefSettingCollection> bSaveOnPause("bSaveOnPause", true);
SettingT<INIPrefSettingCollection> fHUDOpacity("fHUDOpacity", 1.0f);
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 5.0f);
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 30.0f);
SettingT<INISettingCollection> fMeshLODFadeScalarMin("fMeshLODFadeScalarMin:LOD", 1.0f);
SettingT<INISettingCollection> fMeshLODFadeScalarMax("fMeshLODFadeScalarMax:LOD", 3.0f);
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.5f);
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 10.0f);
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 5.0f);
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);
SettingT<INISettingCollection> fLightLODFadeMin("fLightLODFadeMin:LOD", 0.0f);
SettingT<INISettingCollection> fLightLODFadeMax("fLightLODFadeMax:LOD", 3000.0f);
SettingT<INISettingCollection> fSpecularLODFadeMin("fSpecularLODFadeMin:LOD", 0.0f);
SettingT<INISettingCollection> fSpecularLODFadeMax("fSpecularLODFadeMax:LOD", 0.2f);
SettingT<INIPrefSettingCollection> bCrosshairEnabled("bCrosshairEnabled", true);
SettingT<INISettingCollection> fMouseHeadingSensitivityMin("fMouseHeadingSensitivityMin:Controls", 0.01f);
SettingT<INISettingCollection> fMouseHeadingSensitivityMax("fMouseHeadingSensitivityMax:Controls", 0.06f);
SettingT<INISettingCollection> fGamepadHeadingSensitivityMin("fGamepadHeadingSensitivityMin:Controls", 0.4445f);
SettingT<INISettingCollection> fGamepadHeadingSensitivityMax("fGamepadHeadingSensitivityMax:Controls", 1.5556f);
SettingT<INISettingCollection> bInvertMovementThumbstick("bInvertMovementThumbstick:Controls", false);

namespace nsStartMenu_Settings {

MarkAsShownFunctor::MarkAsShownFunctor(Scaleform::GFx::Movie &arUIMovie, Scaleform::GFx::Value &arEntryList) : rUIMovie(arUIMovie),
                                       rEntryList(arEntryList) {}

}  // namespace nsStartMenu_Settings
