#include "bscore/bsstring.h"
#include "bsmain/xinisetting.h"
#include "bsplatform/bsusercontent.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/mainmenu_modmanager.local.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "scaleform/gfx/gfx_player.h"

namespace ModManager { void ProcessPendingImageLoads(); }
namespace ModManager { void CleanUpTextureData(); }
namespace ModManager { extern bool _ChangedPluginOrder; }
namespace ModManager { void DoReportMod(Scaleform::GFx::Value &, BSPlatform::BSUserContent::AbuseType); }
namespace ModManager { void DoDeleteMod(Scaleform::GFx::Value &); }
namespace ModManager { void ShowSpinnerText(const char *); }
namespace ModManager { extern unsigned int _QueuedActions; }
namespace ModManager { extern BSStringT<char, -1, DynamicMemoryManagementPol> strEnteredText; }
namespace ModManager { void DoDeleteModFromLibrary(Scaleform::GFx::Value &); }
namespace ModManager { void DoDeleteAllMods(); }

SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");
SettingT<INISettingCollection> uNumFramesBeforeImageRelease("uNumFramesBeforeImageRelease:Bethesda.net", 2u);
SettingT<INISettingCollection> fEULATimeOutSeconds("fEULATimeOutSeconds:Bethesda.net", 30.0f);
SettingT<INISettingCollection> fModLimitVisibilityThreshold("fModLimitVisibilityThreshold:Bethesda.net", 0.85f);
SettingT<INISettingCollection> uModLimitRefreshFrameCount("uModLimitRefreshFrameCount:Bethesda.net", 30u);
SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit("bModShowDownloadInsteadOfInstallLimit:Bethesda.net", false);

namespace ModManagerPluginUtility {

unsigned int GetMaximumModForPlatform() {
    return 0xFFFFFFFF;
}

unsigned int GetMaximumSimultaneousDownloadPermitted() {
    return 0xFFFFFFFF;
}

}  // namespace ModManagerPluginUtility

namespace ModManager {

void DownloadedTextureData::RegisterUse() {
    _Usage = U_IN_USE;
    _CurrAge = _AgeCounter_S;
    ++_AgeCounter_S;
}

void DownloadedTextureData::UnregisterUse() {
    if (_UserCount != 0)
        --_UserCount;
    if (_UserCount == 0)
        _Usage = U_CACHED;
}

void DownloadedTextureData::PrepareToUse() {
    ++_UserCount;
    _Usage = U_LOADING;
}

DownloadedTextureData::USAGE DownloadedTextureData::GetUsage() const {
    return _Usage;
}

unsigned int DownloadedTextureData::GetAge() {
    return _CurrAge;
}

void DownloadedTextureData::SetTexture(NiTexture *apNewTexture) {
    _SFTexture.SetTexture(apNewTexture);
    _SFTexture.QGamebryoTexture();
}

void DownloadedTextureData::ClearAgeCounter() {
    _AgeCounter_S = 0;
}

AsyncModRequest::AsyncModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) : _ID(aID), _Type(aType),
                                 _Result(BSPlatform::BNET_NONE), _AffectedContentID(aAffectedContent) {}

AsyncModRequest::~AsyncModRequest() {}

GetIntRequest::~GetIntRequest() {}

ModsChanged_ConfirmResetCallback::ModsChanged_ConfirmResetCallback() {}

void onLoginSuccess() {
    ShowSpinnerText("$Waiting for data...");
    _QueuedActions |= 2;
}

void onInitEULAAccepted() {
    ShowSpinnerText("$Waiting for data...");
    _QueuedActions |= 2;
}

void ReportMod_CategoryCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 7)
        DoReportMod(reportMod, BSPlatform::BSUserContent::UGC_GENERAL_ABUSE);
    else if (acButtonPressed != 8)
        DoReportMod(reportMod, static_cast<BSPlatform::BSUserContent::AbuseType>(acButtonPressed + 1));
}

void DeleteMod_ConfirmCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 1)
        DoDeleteMod(deleteMod);
}

void DeleteLibraryMod_ConfirmCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 1)
        DoDeleteModFromLibrary(deleteMod);
}

DeleteAllMods_ConfirmCallback::DeleteAllMods_ConfirmCallback() {}

void DeleteAllMods_ConfirmCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 1)
        DoDeleteAllMods();
}

void VirtualKeyboardDone(void *apBuffer, const char *apString) {
    strEnteredText.Set(apString, 0);
    _QueuedActions |= 8;
}

CloseModManager_ConfirmCallback::CloseModManager_ConfirmCallback() {}

}  // namespace ModManager

void StartMenuBase::UpdateModManager_RenderLock() {
    ModManager::ProcessPendingImageLoads();
    ModManager::CleanUpTextureData();
}

bool StartMenuBase::HasModPluginOrderChanged() {
    return ModManager::_ChangedPluginOrder;
}
