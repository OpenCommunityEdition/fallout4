#include "bscore/bsreadwritelock.h"
#include "bscore/bsstring.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/creationclubmenu.h"
#include "game/interface/menus/creationclubmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace CreationClub { void ProcessPendingImageLoads(); }
namespace CreationClub { void TryCleanUpTextureData(); }
namespace CreationClub { extern BSStringT<char, -1, DynamicMemoryManagementPol> strEnteredText; }
namespace CreationClub { extern unsigned int _QueuedActions; }
namespace CreationClub { extern BSReadWriteLock AsyncLogLock; }
namespace CreationClub { AsyncModRequest *GetAsyncRequestByID(unsigned __int64); }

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

CreationListRequest::CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
                                         AsyncModRequest(aType, aID, aAffectedContent) {}

BundleChildrenRequest::BundleChildrenRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
                                             CreationListRequest(aType, aID, aAffectedContent) {}

CategorySearchRequest::CategorySearchRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
                                             CreationListRequest(aType, aID, aAffectedContent), _QueriedCategory(0) {}

GetIntRequest::~GetIntRequest() {}

CreationChanged_ConfirmResetCallback::CreationChanged_ConfirmResetCallback() {}

void StandardBnetCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) {
    AsyncLogLock.LockForRead();
    AsyncModRequest *pAsyncRequestByID = GetAsyncRequestByID(aRequestID);
    if (pAsyncRequestByID)
        pAsyncRequestByID->_Result = aeResult;
    AsyncLogLock.UnlockRead();
}

void VirtualKeyboardDone(void *apBuffer, const char *apString) {
    strEnteredText.Set(apString, 0);
    _QueuedActions |= 8;
}

}  // namespace CreationClub

void CreationClubMenu::UpdateCreationClub_RenderLock() {
    CreationClub::ProcessPendingImageLoads();
    CreationClub::TryCleanUpTextureData();
}

void CreationClubMenu::PreDisplay() {
    CreationClub::ProcessPendingImageLoads();
    CreationClub::TryCleanUpTextureData();
}
