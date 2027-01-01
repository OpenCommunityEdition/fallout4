#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/creationclubmenu.h"
#include "game/interface/menus/creationclubmenu.local.h"
#include "game/interface/uimessagedata.h"

namespace CreationClub { void ProcessPendingImageLoads(); }
namespace CreationClub { void TryCleanUpTextureData(); }

SettingT<INISettingCollection> sCreationsDownloadDirectory("sCreationsDownloadDirectory:Bethesda.net", "Creations");
SettingT<INISettingCollection> sCreationsInstallDirectory("sCreationsInstallDirectory:Bethesda.net", "");
SettingT<INISettingCollection> sCClubOKSoundFile("sCClubOKSoundFile:General", "UIMenuOK");
SettingT<INISettingCollection> sCClubCancelSoundFile("sCClubCancelSoundFile:General", "UIMenuCancel");
SettingT<INISettingCollection> sCClubFocusSoundFile("sCClubFocusSoundFile:General", "UIMenuFocus");
SettingT<INISettingCollection> sCClubTabLeftSoundFile("sCClubTabLeftSoundFile:General", "UIPipBoyRotaryHorizontalLeft");
SettingT<INISettingCollection> sCClubTabRightSoundFile("sCClubTabRightSoundFile:General", "UIPipBoyRotaryHorizontalRight");
SettingT<INISettingCollection> sCClubPopupSoundFile("sCClubPopupSoundFile:General", "UIMenuPopUpGeneric");
SettingT<INISettingCollection> sCClubPurchaseSoundFile("sCClubPurchaseSoundFile:General", "UILevelUpTextPerkIcon");
SettingT<INISettingCollection> fSteamPollInterval("fSteamPollInterval:Bethesda.net", 10.0f);
SettingT<INISettingCollection> fSteamPollDuration("fSteamPollDuration:Bethesda.net", 90.0f);

namespace CreationClubPluginUtility {

unsigned int GetMaximumSimultaneousDownloadPermitted() {
    return 0xFFFFFFFF;
}

}  // namespace CreationClubPluginUtility

namespace CreationClub {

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

AsyncModRequest::~AsyncModRequest() {}

GetIntRequest::~GetIntRequest() {}

CreationChanged_ConfirmResetCallback::CreationChanged_ConfirmResetCallback() {}

}  // namespace CreationClub

void CreationClubMenu::UpdateCreationClub_RenderLock() {
    CreationClub::ProcessPendingImageLoads();
    CreationClub::TryCleanUpTextureData();
}

void CreationClubMenu::PreDisplay() {
    CreationClub::ProcessPendingImageLoads();
    CreationClub::TryCleanUpTextureData();
}
