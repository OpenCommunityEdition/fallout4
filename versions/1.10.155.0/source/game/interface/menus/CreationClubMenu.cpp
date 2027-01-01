#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsmenu/ui.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bslegaldocument.h"
#include "bsplatform/bsusercontent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/gameenums.h"
#include "game/interface/menus/creationclubmenu.h"
#include "game/interface/menus/creationclubmenu.local.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/uimessagedata.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/fileio/tesdatahandler.h"

namespace CreationClub { extern CreationClub::DownloadedTextureData *DownloadedTexturesA; }
namespace CreationClub { extern bool bLoginNeedsLink; }
namespace CreationClub { extern bool bNeedEula; }
namespace CreationClub { extern unsigned int _QueuedActions; }
namespace CreationClub { void DoStandardLogin(bool gotoQuickAccount); }
namespace CreationClub { void InitCreationStagingFolders(); }
namespace CreationClub { void ShowSpinnerText(const char *astrText); }
namespace CreationClub { void SteamAuthLoginCallback(int __formal); }
namespace CreationClub { void onLoginSuccess(); }
extern SettingT<INISettingCollection> uNumFramesBeforeImageRelease;
namespace CreationClub { extern Scaleform::GFx::Value LoginObj; }
namespace CreationClub { extern Scaleform::GFx::Value ManagerObj; }
namespace CreationClub { extern unsigned int _NumFramesBeforeImageRelease; }
namespace CreationClub { void CleanupGFxValues(); }
namespace CreationClub { void CleanupRequests(); }
namespace CreationClub { extern BSReadWriteLock AsyncLogLock; }
namespace CreationClub { extern BSTArray<CreationClub::AsyncModRequest *> AsyncRequestLog; }
namespace CreationClub { extern BSTArray<CreationClub::AsyncModRequest *> PendingRequests; }
extern SettingT<INISettingCollection> sBNetDeveloperUsername;
namespace CreationClub { extern int _AuthResult; }
extern SettingT<INISettingCollection> fSteamPollDuration;
namespace CreationClub { extern float fSteamPollDurationTimer; }
namespace CreationClub { extern int _Credits; }
namespace CreationClub { extern bool bChangedPluginOrder; }
namespace CreationClub { extern bool bDeletingMod; }
namespace CreationClub { void PopulateLibraryPluginList(); }
namespace CreationClub { void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value &arModEntry); }
namespace CreationClub { void UninstallCreation_NoUpdate(Scaleform::GFx::Value &arModEntry); }
namespace CreationClubPluginUtility { void DeleteFilesUsingManifest(const char *strManifestFilename); }
namespace CreationClubPluginUtility { void GetManifestFilepath(Scaleform::GFx::Value &arModDataObj, BSFixedString &arManifestFile); }
namespace CreationClub { CreationClub::AsyncModRequest *GetAsyncRequestByID(unsigned __int64 aReqID); }
namespace CreationClub { void SteamAuthLinkCallback(int __formal); }
namespace LooksMenuUtils { void ResetLooksMenuUtilsOnModGameReset(); }
namespace CreationClub { void HandleAsyncCallbackResults(); }
namespace CreationClub { void HandleQueuedActions(); }
namespace CreationClub { void PollStoreDialog(); }
namespace CreationClub { void CleanupTextureData(); }
namespace CreationClub { void ProcessPendingImageLoads(); }
namespace CreationClub { void TryCleanUpTextureData(); }
namespace CreationClub { extern BSStringT<char, -1, DynamicMemoryManagementPol> strEnteredText; }
namespace CreationClub { AsyncModRequest *GetAsyncRequestByID(unsigned __int64); }
namespace CreationClub { extern bool bIsClosing; }
namespace CreationClub { void CloseCreationClub(); }
namespace CreationClub { void ShowSpinnerText(const char *); }
namespace InterfaceStrings { const BSFixedString &QConsoleNativeUIMenu(); }
namespace CreationClub { void HandleStorePurchasesComplete(); }
namespace CreationClub {
extern BSTArray<AsyncModRequest *> AsyncRequestLog;
}
namespace CreationClub {
extern BSTArray<AsyncModRequest *> PendingRequests;
}
namespace CreationClub {
extern Scaleform::GFx::Value ManagerObj;
}
namespace CreationClub {
extern unsigned int _QueuedActions;
}
namespace CreationClub {
extern bool bHasInitPurchaseCallback;
}

SettingT<INISettingCollection> sCreationsDownloadDirectory("sCreationsDownloadDirectory:Bethesda.net", "Creations");
SettingT<INISettingCollection> sCreationsInstallDirectory("sCreationsInstallDirectory:Bethesda.net", "");

#ifdef BETAVERSION
SettingT<INISettingCollection> bCreationClubSkipLogin("bCreationClubSkipLogin:General", false);
#endif

SettingT<INISettingCollection> sCClubOKSoundFile("sCClubOKSoundFile:General", "UIMenuOK");
SettingT<INISettingCollection> sCClubCancelSoundFile("sCClubCancelSoundFile:General", "UIMenuCancel");
SettingT<INISettingCollection> sCClubFocusSoundFile("sCClubFocusSoundFile:General", "UIMenuFocus");
SettingT<INISettingCollection> sCClubTabLeftSoundFile("sCClubTabLeftSoundFile:General", "UIPipBoyRotaryHorizontalLeft");
SettingT<INISettingCollection> sCClubTabRightSoundFile("sCClubTabRightSoundFile:General", "UIPipBoyRotaryHorizontalRight");
SettingT<INISettingCollection> sCClubPopupSoundFile("sCClubPopupSoundFile:General", "UIMenuPopUpGeneric");
SettingT<INISettingCollection> sCClubPurchaseSoundFile("sCClubPurchaseSoundFile:General", "UILevelUpTextPerkIcon");

#ifdef BETAVERSION
SettingT<INISettingCollection> iCClubSortOrder("iCClubSortOrder:Bethesda.net", 16);

SettingT<INISettingCollection> uCClubNumResults("uCClubNumResults:Bethesda.net", 500u);
#endif

SettingT<INISettingCollection> fSteamPollInterval("fSteamPollInterval:Bethesda.net", 10.0f);
SettingT<INISettingCollection> fSteamPollDuration("fSteamPollDuration:Bethesda.net", 90.0f);

namespace CreationClubPluginUtility {

unsigned int GetMaximumSimultaneousDownloadPermitted() {
    return 0xFFFFFFFF;
}

}  // namespace CreationClubPluginUtility

namespace CreationClub {

BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> _LegalDocsA;
BSTArray<bool, BSTArrayHeapAllocator> _DocsAcceptedA;
BSPlatform::BSCreation CurrentCreation;
BSTArray<CreationClub::DownloadCreationData *, BSTArrayHeapAllocator> QueuedDownloads;

DownloadedTextureData::DownloadedTextureData() : _Usage(U_NOT_IN_USE), _UserCount(0), _CurrAge(0) {}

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

AsyncModRequest::AsyncModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    _ID(aID), _Type(aType), _Result(BSPlatform::BNET_NONE), _AffectedContentID(aAffectedContent) {}

AsyncModRequest::~AsyncModRequest() {}

CreationListRequest::CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
                                         AsyncModRequest(aType, aID, aAffectedContent) {}

BundleChildrenRequest::BundleChildrenRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
                                             CreationListRequest(aType, aID, aAffectedContent) {}

CategorySearchRequest::CategorySearchRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
                                             CreationListRequest(aType, aID, aAffectedContent), _QueriedCategory(0) {}

GetIntRequest::GetIntRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    AsyncModRequest(aType, aID, aAffectedContent) {}

GetIntRequest::~GetIntRequest() {}

DownloadImageRequest::DownloadImageRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    AsyncModRequest(aType, aID, aAffectedContent), _ImageBuffer(nullptr), _ImageSize(0), _LoadState(TLS_NOT_LOADED) {}

StringStringRequest::StringStringRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    AsyncModRequest(aType, aID, aAffectedContent) {}

DownloadCreationRequest::DownloadCreationRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    AsyncModRequest(aType, aID, aAffectedContent) {}

CreationChanged_ConfirmResetCallback::CreationChanged_ConfirmResetCallback() {}

}  // namespace CreationClub

void CreationClub::CreationChanged_ConfirmResetCallback::operator()(char acButtonPressed) {
    if (!acButtonPressed) {
        CreationClub::ManagerObj.Invoke("onConfirmCloseManager", 0, 0, 0);
        LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset();
    } else {
        CreationClub::ManagerObj.Invoke("onDontCloseManager", 0, 0, 0);
    }
}

namespace CreationClub {

BSTArray<CreationClub::AsyncModRequest *, BSTArrayHeapAllocator> AsyncRequestLog;
BSTArray<CreationClub::AsyncModRequest *, BSTArrayHeapAllocator> PendingRequests;
BSReadWriteLock AsyncLogLock;
BSReadWriteLock LoadImageLock;
BSTArray<CreationClub::DownloadImageRequest *, BSTArrayHeapAllocator> PendingImageLoads;

unsigned int AsyncRequestFindByRequestIDFunc(unsigned __int64 aSearchID) {
    return Find(AsyncRequestLog, aSearchID, 0, [](AsyncModRequest *const &apRequest, unsigned __int64 aID) {
        return apRequest->_ID == aID;
    });
}

void StandardBnetCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) {
    AsyncLogLock.LockForRead();
    AsyncModRequest *pAsyncRequestByID = GetAsyncRequestByID(aRequestID);
    if (pAsyncRequestByID)
        pAsyncRequestByID->_Result = aeResult;
    AsyncLogLock.UnlockRead();
}

void BnetInt32CallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, int aiInt32) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(AsyncLogLock);
    AsyncModRequest *result = GetAsyncRequestByID(aRequestID);
    if (result) {
        result->_Result = aeResult;
        static_cast<GetIntRequest *>(result)->_Value = aiInt32;
    }
}

AsyncModRequest *GetAsyncRequestByID(unsigned __int64 aReqID) {
    AsyncModRequest *prequest = nullptr;
    unsigned int index = Find(AsyncRequestLog, aReqID, 0, [](AsyncModRequest *const &apRequest, unsigned __int64 aID) {
        return apRequest->_ID == aID;
    });
    if (index != 0xFFFFFFFF) {
        prequest = AsyncRequestLog[index];
    } else {
        index = Find(PendingRequests, aReqID, 0, [](AsyncModRequest *const &apRequest, unsigned __int64 aID) {
            return apRequest->_ID == aID;
        });
        if (index != 0xFFFFFFFF)
            prequest = PendingRequests[index];
    }
    return prequest;
}

void AddAsyncRequest_NoCreate(AsyncModRequest *apAddRequest) {
    bool bResult = AsyncLogLock.QLocked() && AsyncLogLock.IsWritingThread();
    if (bResult) {
        PendingRequests.Add(apAddRequest);
    } else {
        AsyncLogLock.LockForWrite();
        AsyncRequestLog.Add(apAddRequest);
        AsyncLogLock.UnlockWrite();
    }
}

void FinishInitCreationClubMenu() {
    _QueuedActions = 0;
    DownloadedTexturesA = new DownloadedTextureData[125];
    InitCreationStagingFolders();
    bNeedEula = false;
    bLoginNeedsLink = true;
    char *strAuthID;
    unsigned __int64 AuthIDSize;
    BSSystemUtility::QInstance().GetAuthenticationInfo(strAuthID, AuthIDSize);
    bool bResult = strAuthID && *strAuthID;
    if (bResult) {
        BSPlatform::BSBethesdaPlatform::QInstance().Logout();
        ShowSpinnerText("$Logging you in...");
        BSSystemUtility::QInstance().SetUserAuthNotificationCallback(SteamAuthLoginCallback);
        BSSystemUtility::QInstance().AuthenticateUser();
        if (BSPlatform::BSBethesdaPlatform::QInstance().IsLoggedIn(true))
            ShowSpinnerText("$Verifying Connection");
    } else if (BSPlatform::BSBethesdaPlatform::QInstance().IsLoggedIn(true)) {
        onLoginSuccess();
    } else {
        bLoginNeedsLink = false;
        DoStandardLogin(false);
    }
}

void DoStandardLogin(bool gotoQuickAccount) {
    LoginObj.SetMember("GetNewsByDefault",
        Scaleform::GFx::Value(BSPlatform::BSBethesdaPlatform::QInstance().GetDefaultNewsOptIn()));
    if (gotoQuickAccount) {
        LoginObj.Invoke("ShowNewAccountPage", 0, 0, 0);
    } else {
        Scaleform::GFx::Value usernameVal(sBNetDeveloperUsername.uValue.str);
        LoginObj.Invoke("ShowLoginScreen", 0, &usernameVal, 1);
    }
}

bool ProcessAuthResult() {
    Scaleform::GFx::Value errorString("BNET_UNKNOWN_ERROR");
    if (_AuthResult)
        LoginObj.Invoke("ShowLoginScreen_AfterFailure", 0, &errorString, 1);
    return !_AuthResult;
}

void BnetCreationCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, const BSPlatform::BSCreation &arCreation) {
    AsyncModRequest *result = GetAsyncRequestByID(aRequestID);
    if (result) {
        result->_Result = aeResult;
        static_cast<GetCreationRequest *>(result)->_Creation = arCreation;
    }
}

void BnetCreationListCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID,
    const BSTArray<BSPlatform::BSCreation> &arCreations) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(AsyncLogLock);
    AsyncModRequest *prequest = GetAsyncRequestByID(aRequestID);
    if (prequest) {
        arCreations.CopyTo(static_cast<CreationListRequest *>(prequest)->_ReturnedContentList);
        prequest->_Result = aeResult;
    }
}

void UpdateCreationCredits(int aiInt32) {
    if (aiInt32 > _Credits)
        fSteamPollDurationTimer = fSteamPollDuration.uValue.f;
    _Credits = aiInt32;
    ManagerObj.SetMember("Credits", Scaleform::GFx::Value(static_cast<double>(aiInt32)));
}

void ConfirmCloseCC() {
    if (bChangedPluginOrder)
        MessageMenuManager::QInstance().CreateYesNoMessage("", "$ChangedCreations_ConfirmReset",
            new CreationChanged_ConfirmResetCallback, WARN_MENUS, false, false);
    else
        ManagerObj.Invoke("onConfirmCloseManager", 0, 0, 0);
}

bool AttemptToCloseCreationClub() {
    bool bGameDataLoaded = Main::QGameDataLoaded();
    bIsClosing = true;
    if (!bGameDataLoaded) {
        if (!bChangedPluginOrder && !bDeletingMod) {
            CloseCreationClub();
            return true;
        }
        ShowSpinnerText("$Waiting for data...");
        _QueuedActions |= 4;
        return false;
    }
    if (!bDeletingMod) {
        CloseCreationClub();
        return true;
    }
    ShowSpinnerText("$Waiting for data...");
    _QueuedActions |= 4;
    return false;
}

void CloseCreationClub() {
    CleanupRequests();
    LoginObj.Invoke("HideSpinner", 0);
    ManagerObj.Invoke("BackToLogin", 0);
    CleanupGFxValues();
    _QueuedActions |= 0x10;
    _NumFramesBeforeImageRelease = uNumFramesBeforeImageRelease.uValue.i;
}

void QueueAction(QUEUED_ACTIONS aeQueueType) {
    _QueuedActions |= aeQueueType;
}

void UnqueueAction(QUEUED_ACTIONS aeQueueType) {
    _QueuedActions &= ~aeQueueType;
}

bool IsQueued(QUEUED_ACTIONS aeQueueType) {
    return (_QueuedActions & aeQueueType) != 0;
}

bool ShouldUpdateManager() {
    return ManagerObj.IsDisplayObject();
}

void LinkAccount() {
    BSSystemUtility::QInstance().SetUserAuthNotificationCallback(SteamAuthLinkCallback);
    BSSystemUtility::QInstance().AuthenticateUser();
}

void VirtualKeyboardDone(void *apBuffer, const char *apString) {
    strEnteredText.Set(apString, 0);
    _QueuedActions |= 8;
}

void InitThePurchaseCallback() {
    if (!bHasInitPurchaseCallback)
        bHasInitPurchaseCallback = true;
}

void EmergencyCloseCreationClub() {
    ManagerObj.Invoke("onConfirmCloseManager", 0);
    CleanupRequests();
    CleanupGFxValues();
    CleanupTextureData();
}

void DoDeleteCreation(Scaleform::GFx::Value &arModEntry) {
    bDeletingMod = true;
    bChangedPluginOrder = true;
    UninstallCreation_NoUpdate(arModEntry);
    BSFixedString strmanifestName;
    CreationClubPluginUtility::GetManifestFilepath(arModEntry, strmanifestName);
    CreationClubPluginUtility::DeleteFilesUsingManifest(strmanifestName.QString());
    PopulateLibraryPluginList();
    TESDataHandler::QInstance().SortAndLoadPluginsFromPluginsFile(true);
    bChangedPluginOrder = true;
    BSSystemFile::DeleteFileA(strmanifestName.QString());
    Scaleform::GFx::Value undefinedVal;
    if (arModEntry.GetMember("localVersion", &undefinedVal) && undefinedVal.IsInt())
        RemoveFromNeedsUpdateCategory(arModEntry);
    Scaleform::GFx::Value localVersionVal;
    arModEntry.SetMember("downloaded", Scaleform::GFx::Value(false));
    arModEntry.SetMember("installed", Scaleform::GFx::Value(false));
    arModEntry.SetMember("localVersion", localVersionVal);
    ManagerObj.Invoke("onDataObjectChange", 0, &arModEntry, 1);
}

void SetLoadedPlugins(bool abRefreshData) {
    if (abRefreshData)
        PopulateLibraryPluginList();
    TESDataHandler::QInstance().SortAndLoadPluginsFromPluginsFile(true);
    if (!abRefreshData)
        PopulateLibraryPluginList();
    bChangedPluginOrder = true;
}

}  // namespace CreationClub

void CreationClubMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("InitCreationClub", 0);
    MapCodeMethodToASFunction("confirmCloseManager", 1);
    MapCodeMethodToASFunction("attemptCloseManager", 2);
    MapCodeMethodToASFunction("startEditText", 3);
    MapCodeMethodToASFunction("endEditText", 4);
    MapCodeMethodToASFunction("onLoginScreenOpen", 5);
    MapCodeMethodToASFunction("onLoginScreenClose", 6);
    MapCodeMethodToASFunction("attemptLogin", 7);
    MapCodeMethodToASFunction("PopulateEULA", 8);
    MapCodeMethodToASFunction("AcceptLegalDoc", 9);
    MapCodeMethodToASFunction("createQuickAccount", 10);
    MapCodeMethodToASFunction("EnterDetailsScreen", 11);
    MapCodeMethodToASFunction("EnterCreditsScreen", 12);
    MapCodeMethodToASFunction("PurchaseMod", 13);
    MapCodeMethodToASFunction("PlayCancelSound", 14);
    MapCodeMethodToASFunction("PlayOKSound", 15);
    MapCodeMethodToASFunction("PlayFocusSound", 16);
    MapCodeMethodToASFunction("PlayTabLeftSound", 17);
    MapCodeMethodToASFunction("PlayTabRightSound", 18);
    MapCodeMethodToASFunction("PlayPopupSound", 19);
    MapCodeMethodToASFunction("LoadThumbnail", 20);
    MapCodeMethodToASFunction("UnregisterImage", 21);
    MapCodeMethodToASFunction("onDisplayImage", 22);
    MapCodeMethodToASFunction("DownloadCreation", 23);
}

void CreationClubMenu::HandleEvent(const ThumbstickEvent *apEvent) {
    if (apEvent->QIDCode() == 12) {
        float fValue = apEvent->QXValue();
        float fOtherValue = apEvent->QYValue();
        OnRightStickInput(fValue, fOtherValue);
    }
    apEvent->SetHandled_Stop();
}

void CreationClubMenu::UpdateCreationClub_RenderLock() {
    CreationClub::ProcessPendingImageLoads();
    CreationClub::TryCleanUpTextureData();
}

void CreationClubMenu::PreDisplay() {
    CreationClub::ProcessPendingImageLoads();
    CreationClub::TryCleanUpTextureData();
}

void CreationClubMenu::UpdateCreationClub() {
    if (CreationClub::ManagerObj.IsDisplayObject()) {
        CreationClub::HandleAsyncCallbackResults();
        CreationClub::HandleQueuedActions();
        CreationClub::PollStoreDialog();
    }
}

BSEventNotifyControl CreationClubMenu::ProcessEvent(const MenuOpenCloseEvent &arMenuOpenCloseEvent,
                                                    BSTEventSource<MenuOpenCloseEvent> *apTEventSource) {
    if (pUIMovie && arMenuOpenCloseEvent.QMenuName() == InterfaceStrings::QConsoleNativeUIMenu() && !arMenuOpenCloseEvent.QMenuOpening())
        CreationClub::HandleStorePurchasesComplete();
    return Continue;
}
