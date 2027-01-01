#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/mainmenu_modmanager.local.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uimessagedata.h"

namespace ModManager { void ProcessPendingImageLoads(); }
namespace ModManager { void CleanUpTextureData(); }
namespace ModManager { extern bool _ChangedPluginOrder; }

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

unsigned int DownloadedTextureData::GetAge() {
    return _CurrAge;
}

void DownloadedTextureData::ClearAgeCounter() {
    _AgeCounter_S = 0;
}

AsyncModRequest::AsyncModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) : _ID(aID), _Type(aType),
                                 _Result(BSPlatform::BNET_NONE), _AffectedContentID(aAffectedContent) {}

AsyncModRequest::~AsyncModRequest() {}

GetIntRequest::~GetIntRequest() {}

ModsChanged_ConfirmResetCallback::ModsChanged_ConfirmResetCallback() {}

DeleteAllMods_ConfirmCallback::DeleteAllMods_ConfirmCallback() {}

CloseModManager_ConfirmCallback::CloseModManager_ConfirmCallback() {}

}  // namespace ModManager

void StartMenuBase::UpdateModManager_RenderLock() {
    ModManager::ProcessPendingImageLoads();
    ModManager::CleanUpTextureData();
}

bool StartMenuBase::HasModPluginOrderChanged() {
    return ModManager::_ChangedPluginOrder;
}
