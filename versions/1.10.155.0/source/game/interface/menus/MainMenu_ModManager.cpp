#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bslegaldocument.h"
#include "bsplatform/bsplatformenums.h"
#include "bsplatform/bsusercontent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemdir.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bsgamedatasystemutility.h"
#include "game/gameenums.h"
#include "game/interface/menus/mainmenu_modmanager.local.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uimessagedata.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"

namespace ModManager { extern Scaleform::GFx::Value ManagerObj; }
namespace ModManager { extern bool _ChangedPluginOrder; }
namespace ModManager { extern bool _DeletingMod; }
namespace ModManager { extern unsigned int _QueuedActions; }
namespace ModManager { void CloseModManager(); }
namespace ModManager { void ShowSpinnerText(const char *astrText); }
namespace ModManager { extern BSReadWriteLock AsyncLogLock; }
namespace ModManager { extern BSTArray<ModManager::AsyncModRequest *> AsyncRequestLog; }
namespace ModManager { extern BSTArray<ModManager::AsyncModRequest *> PendingRequests; }
namespace ModManager { void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value &arModEntry); }
namespace ModManager { void SetLoadedPlugins(bool abRefreshData); }
namespace ModManager { void StartModDownload(Scaleform::GFx::Value &arModEntry); }
namespace ModManagerPluginUtility { void DeleteFilesUsingManifest(const char *strManifestFilename); }
namespace ModManagerPluginUtility { void GetManifestFilepath(Scaleform::GFx::Value &arModDataObj, BSFixedString &arManifestFile); }
namespace ModManager { void FixModDependencies(); }
namespace ModManager { void UninstallMod_NoUpdate(Scaleform::GFx::Value &arModEntry); }
namespace ModManager { void UnsubscribeFromMod(Scaleform::GFx::Value &arModEntry); }
extern SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit;
extern SettingT<INISettingCollection> fModLimitVisibilityThreshold;
namespace ModManager { extern unsigned int NumEffectiveDownloadsG; }
namespace ModManagerPluginUtility { unsigned int GetNumberOfModsInDataFolder(); }
namespace ModManager { bool AttemptToCloseManager(Scaleform::GFx::Value &arMenuObj); }
namespace ModManager { extern ModManager::INIT_STATE ModDataInitState; }
namespace ModManager { extern Scaleform::GFx::Value LibraryPluginArray; }
namespace ModManager { extern Scaleform::GFx::Value LoginObj; }
extern SettingT<INISettingCollection> sModsDownloadDirectory;
namespace ModManager { extern BSStringT<char, -1, DynamicMemoryManagementPol> strCKMDownloadFolder; }
namespace ModManager { bool WaitingOnAsyncTask(ModManager::ASYNC_REQUEST_TYPE aType); }
namespace LooksMenuUtils { void ResetLooksMenuUtilsOnModGameReset(); }
extern SettingT<INISettingCollection> sBNetDeveloperUsername;
namespace ModManager { extern int _AuthResult; }
namespace ModManager { bool InstallMod_NoUpdate(Scaleform::GFx::Value &arModEntry); }
namespace ModManager { void ProcessPendingImageLoads(); }
namespace ModManager { void CleanUpTextureData(); }
namespace ModManager { void DoReportMod(Scaleform::GFx::Value &, BSPlatform::BSUserContent::AbuseType); }
namespace ModManager { void DoDeleteMod(Scaleform::GFx::Value &); }
namespace ModManager { void ShowSpinnerText(const char *); }
namespace ModManager { extern BSStringT<char, -1, DynamicMemoryManagementPol> strEnteredText; }
namespace ModManager { void DoDeleteModFromLibrary(Scaleform::GFx::Value &); }
namespace ModManager { void DoDeleteAllMods(); }
namespace ModManager {
extern BSTArray<AsyncModRequest *> AsyncRequestLog;
}
namespace ModManager {
extern BSTArray<AsyncModRequest *> PendingRequests;
}
namespace ModManager {
extern Scaleform::GFx::Value ManagerObj;
}
namespace ModManager {
extern unsigned int _QueuedActions;
}

SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");

#ifdef BETAVERSION
SettingT<INISettingCollection> sBNetDeveloperPassword("sDeveloperPassword:Bethesda.net", "");
#endif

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

unsigned int GetNumberOfModsInDataFolder() {
    unsigned int filecount = 0;
    for (BSSimpleList<TESFile *> *plist = TESDataHandler::QInstance().GetFileList(); plist; plist = plist->GetNext()) {
        if (plist->IsEmpty())
            break;
        if (!BSGameDataSystemUtility::IsDLCMasterOrCCFile(plist->GetItem()->GetFilename()))
            ++filecount;
    }
    if (filecount)
        --filecount;
    return filecount;
}

}  // namespace ModManagerPluginUtility

namespace ModManager {

BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> _LegalDocsA;
BSTArray<bool, BSTArrayHeapAllocator> _DocsAcceptedA;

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

BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> _BlacklistedModsA;
BSTArray<BSFixedString, BSTArrayHeapAllocator> _BlacklistedPluginFiles;

AsyncModRequest::AsyncModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    _ID(aID), _Type(aType), _Result(BSPlatform::BNET_NONE), _AffectedContentID(aAffectedContent) {}

AsyncModRequest::~AsyncModRequest() {}

DownloadModRequest::DownloadModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    AsyncModRequest(aType, aID, aAffectedContent) {}

DownloadImageRequest::DownloadImageRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    AsyncModRequest(aType, aID, aAffectedContent), _ImageBuffer(nullptr), _ImageSize(0), _LoadState(TLS_NOT_LOADED) {}

GetIntRequest::GetIntRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    AsyncModRequest(aType, aID, aAffectedContent) {}

GetIntRequest::~GetIntRequest() {}

StringStringRequest::StringStringRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 aID, const char *aAffectedContent) :
    AsyncModRequest(aType, aID, aAffectedContent) {}

BSReadWriteLock LoadImageLock;
BSTArray<ModManager::DownloadImageRequest *, BSTArrayHeapAllocator> PendingImageLoads;
BSTArray<ModManager::AsyncModRequest *, BSTArrayHeapAllocator> AsyncRequestLog;
BSTArray<ModManager::AsyncModRequest *, BSTArrayHeapAllocator> PendingRequests;
BSReadWriteLock AsyncLogLock;

unsigned int AsyncRequestFindByRequestIDFunc(unsigned __int64 aSearchID) {
    return Find(AsyncRequestLog, aSearchID, 0, [](AsyncModRequest *const &apRequest, unsigned __int64 aID) {
        return apRequest->_ID == aID;
    });
}

void AddAsyncRequest_NoCreate(AsyncModRequest *apAddRequest) {
    if (AsyncLogLock.QLocked() && AsyncLogLock.IsWritingThread()) {
        unsigned int iindex = PendingRequests.QAllocSize();
        PendingRequests.Add(apAddRequest);
    } else {
        AsyncLogLock.LockForWrite();
        unsigned int currentCapacity = AsyncRequestLog.QAllocSize();
        AsyncRequestLog.Add(apAddRequest);
        AsyncLogLock.UnlockWrite();
    }
}

void StringStringBnetCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, const char *apString1,
    const char *apString2) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(AsyncLogLock);
    unsigned int requestIdx = 0xFFFFFFFF;
    for (unsigned int i = 0; i < AsyncRequestLog.QSize(); ++i) {
        if (requestIdx != 0xFFFFFFFF)
            break;
        if (AsyncRequestLog[i]->_ID == aRequestID)
            requestIdx = i;
    }
    if (requestIdx != 0xFFFFFFFF) {
        AsyncModRequest *request = AsyncRequestLog[requestIdx];
        request->_Result = aeResult;
        static_cast<StringStringRequest *>(request)->_Value1 = apString1;
        static_cast<StringStringRequest *>(request)->_Value2 = apString2;
    }
}

void GetUGCCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, const BSPlatform::BSUserContent &arContent) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(AsyncLogLock);
    unsigned int requestIdx = 0xFFFFFFFF;
    for (unsigned int i = 0; i < AsyncRequestLog.QSize(); ++i) {
        if (requestIdx != 0xFFFFFFFF)
            break;
        if (AsyncRequestLog[i]->_ID == aRequestID)
            requestIdx = i;
    }
    if (requestIdx != 0xFFFFFFFF) {
        static_cast<GetDetailsRequest *>(AsyncRequestLog[requestIdx])->_ContentUGC = arContent;
        AsyncRequestLog[requestIdx]->_Result = aeResult;
    }
}

bool ProcessAuthResult() {
    Scaleform::GFx::Value errorString("BNET_UNKNOWN_ERROR");
    if (_AuthResult)
        LoginObj.Invoke("ShowLoginScreen_AfterFailure", 0, &errorString, 1);
    return !_AuthResult;
}

ModsChanged_ConfirmResetCallback::ModsChanged_ConfirmResetCallback() {}

}  // namespace ModManager

void ModManager::ModsChanged_ConfirmResetCallback::operator()(char acButtonPressed) {
    if (!acButtonPressed) {
        LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset();
        Main *settings = appMain;
        settings->ForceFullReset();
    }
}

namespace ModManager {

void InitModsStagingFolders() {
    const char *prefix = sModsDownloadDirectory.String();
    BSStringT<char, 260, FixedLengthMemoryManagementPol> path;
    path.SPrintF("%s%s", BSGameDataSystemUtility::QInstance().QModsStagingDir(), prefix);
    BSSystemDir::MakeDir(path.QString());
    path.SPrintF("%sdata", BSGameDataSystemUtility::QInstance().QModsStagingDir());
    BSSystemDir::MakeDir(path.QString());
    prefix = sModsDownloadDirectory.String();
    strCKMDownloadFolder.SPrintF("%s%s/", BSGameDataSystemUtility::QInstance().QModsStagingDir(), prefix);
}

void StartInitModManager(Scaleform::GFx::Value &arManagerObj, Scaleform::GFx::Value &arLoginObj, Scaleform::GFx::Value &arPluginArray) {
    BSPlatform::BSBethesdaPlatform::QInstance().SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::OpenModsMenu);
    if (!BSPlatform::BSBethesdaPlatform::QInstance().IsInitialized())
        BSPlatform::BSBethesdaPlatform::QInstance().Initialize(false, 0);
    ManagerObj = arManagerObj;
    LoginObj = arLoginObj;
    LibraryPluginArray = arPluginArray;
    ModDataInitState = IS_NONE;
    ShowSpinnerText("$Initializing...");
    _QueuedActions |= 1;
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

void onLoginSuccess() {
    ShowSpinnerText("$Waiting for data...");
    _QueuedActions |= 2;
}

void ShowPlatformModLimit(Scaleform::GFx::Value *apCategoryObject) {
    bool shouldShowLimit = false;
    if (apCategoryObject) {
        double numberOfModsInDataFolder;
        if (bModShowDownloadInsteadOfInstallLimit.uValue.b)
            numberOfModsInDataFolder = NumEffectiveDownloadsG;
        else
            numberOfModsInDataFolder = ModManagerPluginUtility::GetNumberOfModsInDataFolder();
        if (bModShowDownloadInsteadOfInstallLimit.uValue.b)
            shouldShowLimit = true;
        else
            shouldShowLimit = numberOfModsInDataFolder / 4294967295.0 >= fModLimitVisibilityThreshold.uValue.f;
        if (shouldShowLimit) {
            apCategoryObject->SetMember("modCount", numberOfModsInDataFolder);
            apCategoryObject->SetMember("modLimit", 4294967295.0);
        }
    }
    apCategoryObject->SetMember("modLimitExist", shouldShowLimit);
}

void onInitEULAAccepted() {
    ShowSpinnerText("$Waiting for data...");
    _QueuedActions |= 2;
}

}  // namespace ModManager

ModManager::ReportMod_CategoryCallback::ReportMod_CategoryCallback(Scaleform::GFx::Value &aReportMod) : reportMod(aReportMod) {
}

namespace ModManager {

void ReportMod_CategoryCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 7)
        DoReportMod(reportMod, BSPlatform::BSUserContent::UGC_GENERAL_ABUSE);
    else if (acButtonPressed != 8)
        DoReportMod(reportMod, static_cast<BSPlatform::BSUserContent::AbuseType>(acButtonPressed + 1));
}

}  // namespace ModManager

ModManager::ReportMod_ConfirmCallback::ReportMod_ConfirmCallback(Scaleform::GFx::Value &aReportMod) : reportMod(aReportMod) {
}

namespace ModManager {

void ReportMod(Scaleform::GFx::Value &arModEntry) {
    Scaleform::GFx::Value syncingVal;
    Scaleform::GFx::Value contentIdVal;
    arModEntry.GetMember("contentId", &syncingVal);
    arModEntry.GetMember("reportSyncing", &contentIdVal);
    if (syncingVal.IsString() && !(contentIdVal.IsBool() && contentIdVal.GetBool()))
        MessageMenuManager::QInstance().CreateYesNoMessage("", "$ReportMod_Confirm",
            new ReportMod_ConfirmCallback(arModEntry), WARN_MENUS, true, false);
}

void UpdateMod(Scaleform::GFx::Value &arModEntry) {
    Scaleform::GFx::Value installedVal;
    if (!arModEntry.GetMember("installed", &installedVal) || !installedVal.IsBool() || !installedVal.GetBool())
        arModEntry.SetMember("update_wasDisabled", true);
    BSFixedString strmanifestName;
    ModManagerPluginUtility::GetManifestFilepath(arModEntry, strmanifestName);
    ModManagerPluginUtility::DeleteFilesUsingManifest(strmanifestName.QString());
    BSSystemFile::DeleteFileA(strmanifestName.QString());
    SetLoadedPlugins(true);
    Scaleform::GFx::Value undefinedVal;
    arModEntry.SetMember("localVersion", undefinedVal);
    StartModDownload(arModEntry);
    RemoveFromNeedsUpdateCategory(arModEntry);
}

void InstallMod(Scaleform::GFx::Value &arModEntry) {
    if (InstallMod_NoUpdate(arModEntry)) {
        ManagerObj.Invoke("onDataObjectChange", 0, &arModEntry, 1);
        SetLoadedPlugins(true);
    }
}

void UninstallMod(Scaleform::GFx::Value &arModEntry) {
    UninstallMod_NoUpdate(arModEntry);
    ManagerObj.Invoke("onDataObjectChange", 0, &arModEntry, 1);
    SetLoadedPlugins(true);
}

void InstallMod_NonBNet(Scaleform::GFx::Value &arModEntry) {
    Scaleform::GFx::Value pluginNameVal;
    arModEntry.GetMember("filename", &pluginNameVal);
    TESFile *pfile = TESDataHandler::QInstance().GetListFile(pluginNameVal.GetString());
    if (pfile)
        pfile->SetChecked(true);
    SetLoadedPlugins(true);
}

void DoDeleteMod(Scaleform::GFx::Value &arModEntry) {
    _DeletingMod = true;
    _ChangedPluginOrder = true;
    Scaleform::GFx::Value isSubscribedVal;
    Scaleform::GFx::Value isSubscribeSyncingVal;
    arModEntry.GetMember("subscribed", &isSubscribedVal);
    arModEntry.GetMember("subscribeSyncing", &isSubscribeSyncingVal);
    if (isSubscribedVal.IsBool() && !isSubscribedVal.GetBool() && !(isSubscribeSyncingVal.IsBool() && isSubscribeSyncingVal.GetBool())) {
        BSFixedString strmanifestName;
        ModManagerPluginUtility::GetManifestFilepath(arModEntry, strmanifestName);
        ModManagerPluginUtility::DeleteFilesUsingManifest(strmanifestName.QString());
        SetLoadedPlugins(true);
        Scaleform::GFx::Value installedVal;
        Scaleform::GFx::Value undefinedVal;
        arModEntry.GetMember("installed", &installedVal);
        arModEntry.GetMember("installQueued", &undefinedVal);
        BSSystemFile::DeleteFileA(strmanifestName.QString());
        FixModDependencies();
        Scaleform::GFx::Value installQueuedVal;
        if (arModEntry.GetMember("localVersion", &installQueuedVal) && installQueuedVal.IsInt())
            RemoveFromNeedsUpdateCategory(arModEntry);
        Scaleform::GFx::Value localVersionVal;
        arModEntry.SetMember("downloaded", false);
        arModEntry.SetMember("installed", false);
        arModEntry.SetMember("localVersion", localVersionVal);
        ManagerObj.Invoke("onDataObjectChange", 0, &arModEntry, 1);
        _DeletingMod = false;
    } else {
        UninstallMod_NoUpdate(arModEntry);
        UnsubscribeFromMod(arModEntry);
    }
}

void DeleteMod_ConfirmCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 1)
        DoDeleteMod(deleteMod);
}

}  // namespace ModManager

ModManager::DeleteLibraryMod_ConfirmCallback::DeleteLibraryMod_ConfirmCallback(Scaleform::GFx::Value &aDeleteMod) : deleteMod(aDeleteMod) {
}

namespace ModManager {

void DeleteLibraryMod_ConfirmCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 1)
        DoDeleteModFromLibrary(deleteMod);
}

DeleteAllMods_ConfirmCallback::DeleteAllMods_ConfirmCallback() {}

void DeleteAllMods_ConfirmCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 1)
        DoDeleteAllMods();
}

void DeleteAllMods() {
    DeleteAllMods_ConfirmCallback *r = new DeleteAllMods_ConfirmCallback;
    MessageMenuManager::QInstance().CreateYesNoMessage("", "$DeleteAllMods_Confirm", r, WARN_MENUS, true, false);
}

void DisableAllMods() {
    Scaleform::GFx::Value pluginDataEntry;
    unsigned int pluginArraySize = LibraryPluginArray.IsArray() ? LibraryPluginArray.GetArraySize() : 0;
    for (unsigned int pluginCt = 0; pluginCt < pluginArraySize; ++pluginCt) {
        Scaleform::GFx::Value dataObjVal;
        LibraryPluginArray.GetElement(pluginCt, &pluginDataEntry);
        pluginDataEntry.GetMember("dataObj", &dataObjVal);
        if (dataObjVal.IsObject()) {
            UninstallMod_NoUpdate(dataObjVal);
            ManagerObj.Invoke("onDataObjectChange", 0, &dataObjVal, 1);
        } else {
            Scaleform::GFx::Value filename;
            pluginDataEntry.GetMember("filename", &filename);
            TESFile *file = TESDataHandler::QInstance().GetListFile(filename.GetString());
            if (file)
                file->SetChecked(false);
            SetLoadedPlugins(true);
        }
    }
    SetLoadedPlugins(true);
}

void VirtualKeyboardDone(void *apBuffer, const char *apString) {
    strEnteredText.Set(apString, 0);
    _QueuedActions |= 8;
}

CloseModManager_ConfirmCallback::CloseModManager_ConfirmCallback() {}

}  // namespace ModManager

void ModManager::CloseModManager_ConfirmCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 1)
        ModManager::ManagerObj.Invoke("onConfirmCloseManager", 0);
}

namespace ModManager {

void ConfirmCloseManager() {
    if (WaitingOnAsyncTask(ART_DOWNLOAD))
        MessageMenuManager::QInstance().CreateYesNoMessage("", "$CloseModManager_Confirm",
            new CloseModManager_ConfirmCallback, WARN_MENUS, true, false);
    else
        ManagerObj.Invoke("onConfirmCloseManager", 0, 0, 0);
}

bool AttemptToCloseManager(Scaleform::GFx::Value &arMenuObj) {
    if ((Main::QGameDataLoaded() || !_ChangedPluginOrder) && !_DeletingMod) {
        ManagerObj.Invoke("BackToLogin", 0);
        arMenuObj.Invoke("onCancelPress", 0);
        CloseModManager();
        return true;
    }
    ShowSpinnerText("$Waiting for data...");
    _QueuedActions |= 4;
    return false;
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

}  // namespace ModManager

void StartMenuBase::ModManager_MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("InitModManager", 67);
    MapCodeMethodToASFunction("FollowMod", 68);
    MapCodeMethodToASFunction("UnfollowMod", 69);
    MapCodeMethodToASFunction("RateMod", 70);
    MapCodeMethodToASFunction("DownloadMod", 72);
    MapCodeMethodToASFunction("UpdateMod", 73);
    MapCodeMethodToASFunction("DeleteMod", 74);
    MapCodeMethodToASFunction("DeleteModFromLibrary", 75);
    MapCodeMethodToASFunction("onDisabledLibraryPress", 76);
    MapCodeMethodToASFunction("onBlacklistLibraryPress", 77);
    MapCodeMethodToASFunction("ReportMod", 71);
    MapCodeMethodToASFunction("InstallMod", 78);
    MapCodeMethodToASFunction("UninstallMod", 79);
    MapCodeMethodToASFunction("InstallMod_NonBnet", 80);
    MapCodeMethodToASFunction("UninstallMod_NonBnet", 81);
    MapCodeMethodToASFunction("searchForMods", 82);
    MapCodeMethodToASFunction("onInitEULAAccepted", 84);
    MapCodeMethodToASFunction("StartCategoryRefresh", 85);
    MapCodeMethodToASFunction("populateDetails", 86);
    MapCodeMethodToASFunction("confirmCloseManager", 90);
    MapCodeMethodToASFunction("attemptCloseManager", 91);
    MapCodeMethodToASFunction("LoadThumbnail", 92);
    MapCodeMethodToASFunction("UnregisterImage", 93);
    MapCodeMethodToASFunction("onDisplayImage", 94);
    MapCodeMethodToASFunction("DeleteAllMods", 87);
    MapCodeMethodToASFunction("DisableAllMods", 88);
    MapCodeMethodToASFunction("UnlinkFromThirdParty", 89);
    MapCodeMethodToASFunction("onLibraryReorderComplete", 95);
}

void StartMenuBase::UpdateModManager_RenderLock() {
    ModManager::ProcessPendingImageLoads();
    ModManager::CleanUpTextureData();
}

bool StartMenuBase::ShouldUpdateModManager() {
    return ModManager::ManagerObj.IsDisplayObject();
}

void StartMenuBase::AttemptCloseModManager() {
    if (MenuObj.IsDisplayObject())
        ModManager::AttemptToCloseManager(MenuObj);
}

bool StartMenuBase::HasModPluginOrderChanged() {
    return ModManager::_ChangedPluginOrder;
}
