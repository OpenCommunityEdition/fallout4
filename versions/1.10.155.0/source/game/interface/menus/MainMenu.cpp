#include <stdio.h>
#include "bsaudio/bssoundcategoryhandle.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsrandom.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bsmovie/movieplayer.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bsbnetaccountinfo.h"
#include "bsplatform/bslegaldocument.h"
#include "bsplatform/bsplatformdefs.h"
#include "bsplatform/bsplatformenums.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/ai/playercharacter.h"
#include "game/gameenums.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/menus/loadingmenu.h"
#include "game/interface/menus/mainmenu.h"
#include "game/interface/menus/mainmenu.local.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uimessagedata.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/misc/main.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"

extern SettingT<INISettingCollection> sMainMenuMusic;
extern SettingT<INISettingCollection> uMainMenuMusicAttnmB;
extern SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS;
extern SettingT<INISettingCollection> uModMenuMusicAttnmB;
namespace nsMainMenu { extern BSSoundHandle hMainMenuMusicHandle; }
namespace nsMainMenu { extern BSStaticStringT<260> strMainMenuMusicFilename; }
namespace nsMainMenu { extern bool MusicCategoryApplied; }
namespace nsMainMenu { extern unsigned short MainMusicAttenuation; }
namespace nsMainMenu { extern bool MenuReadyForInput; }
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\MainMenu.cpp"
namespace LoginFunctions { extern Scaleform::GFx::Value LoginObj; }
namespace LoginFunctions { extern Scaleform::GFx::Value ManagerObj; }
namespace InterfaceStrings { const BSFixedString &QMainMenu(); }
namespace nsMainMenu { extern bool bInitialLoad; }
extern SettingT<INISettingCollection> sBNetDeveloperEmail;
namespace LoginFunctions { extern bool bAutoAcceptEula; }
namespace LoginFunctions { extern bool bDoUnamePassLoginAfterEula; }
namespace LoginFunctions { extern bool bIsAccountLinked; }
namespace LoginFunctions { void PopulateEmail(const char *apEmail); }
namespace LoginFunctions { void RequestEulaDocs(); }
namespace LoginFunctions { void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult); }
namespace LoginFunctions { void ShowSpinnerText(const char *astrText); }
namespace LoginFunctions { void SteamAuthLoginCallback(int __formal); }
extern BGSSaveLoadManager *pSaveLoadManager;
extern SettingT<INISettingCollection> sCharGenQuest_G;
namespace EyeTrackingService { extern bool bLookAtCamera; }
namespace SendHUDMessage { void ShowHUD(); }
namespace InterfaceStrings { const BSFixedString &QConsoleNativeUIMenu(); }
namespace InterfaceStrings { const BSFixedString &QCreationClubMenu(); }
extern MoviePlayer *pMoviePlayer;
namespace LoginFunctions { extern int iAuthResult; }
namespace AppResourceCaching { void Pause(); }
namespace LoginFunctions { extern BSStringT<char, -1, DynamicMemoryManagementPol> strEnteredText; }
namespace LoginFunctions { extern bool bUsingVirtualKeyboard; }
namespace LoginFunctions { void PopulateEmail(const char *); }
namespace LoginFunctions { extern bool bNeedEula; }
namespace LoginFunctions { void PopulateEULA(); }
namespace LoginFunctions { void DoLinkedLogin(); }
namespace BGSAudio { BGSSoundCategory *QMasterSoundCategory(); }
extern BSTimer appTimer;
extern SettingT<INISettingCollection> bAutoSkipMainMenuLogin;
extern SettingT<INISettingCollection> sBNetDeveloperUsername;
namespace AppResourceCaching { void Resume(); }
namespace InterfaceStrings { const BSFixedString &QClosingAllMenus(); }
namespace InterfaceStrings { const BSFixedString &QRefreshMenu(); }
namespace LoginFunctions { extern BSTArray<BSPlatform::BSLegalDocument> _LegalDocsA; }
namespace LoginFunctions { extern BSTArray<bool> _DocsAcceptedA; }
namespace LoginFunctions { extern BSString strLastUsername; }
namespace LoginFunctions { extern BSString strLastPassword; }
namespace LoginFunctions { extern float fEULATimeStamp; }
namespace LoginFunctions { extern bool bHasOpenedLogin; }
namespace LoginFunctions { extern bool bIsDownloadingEULA; }
namespace LoginFunctions { void BasicAuthCallback(int aResult); }
namespace LoginFunctions { void BeginLogin(); }
namespace LoginFunctions { void LoginCallback(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID); }
namespace LoginFunctions { void SteamAuthLinkCallback(int aResult); }
namespace LoginFunctions { void SteamAuthLoginCallback(int aResult); }
namespace LoginFunctions { bool AttemptLogin(const char *astrUsername, const char *astrPassword); }

const BSFixedString MainMenu::UserSignEventFS("UserSignEventFS");
const BSFixedString MainMenu::RefreshUserNameAndIconFS("RefreshUserNameAndIconFS");
const BSFixedString MainMenu::LaunchDurangoUserSignIn("LaunchDurangoUserSignIn");
const BSFixedString MainMenu::ValidateUserFinishedFS("ValidateUserFinishedFS");
const BSFixedString MainMenu::LoadSaveListFinishedFS("LoadSaveListFinishedFS");
SettingT<INISettingCollection> sCharGenQuest_G("sCharGenQuest:General", "0001ED86");
SettingT<INISettingCollection> bPlayMainMenuMusic("bPlayMainMenuMusic:General", true);
SettingT<INISettingCollection> sMainMenuMusic("sMainMenuMusic:General", "\\Data\\Music\\Special\\MUS_MainTheme.xwm");
SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS("uMainMenuMusicFadeTimeMS:General", 1500u);
SettingT<INISettingCollection> uMainMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 300u);
SettingT<INISettingCollection> uModMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 2000u);
SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip("uMainMenuDelayBeforeAllowSkip:General", 5000u);
SettingT<INISettingCollection> bTEMPEnableMainMenuBink("bEnableMainMenuBink:General", true);
SettingT<INISettingCollection> bShowCrewOnMainMenu("bShowCrewOnMainMenu", true);
SettingT<INISettingCollection> sGamerIconTextureName("sGamerIconTextureName:General", "BGSUserIcon");
SettingT<INISettingCollection> sMenuStartSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_01.wav");
SettingT<INISettingCollection> sMenuNewGameSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_NewGame_01.wav");
SettingT<INISettingCollection> sBNetDeveloperEmail("sDeveloperEmail:Bethesda.net", "");
SettingT<INISettingCollection> bAutoSkipMainMenuLogin("bAutoSkipMainMenuLogin:Bethesda.net", true);

namespace nsMainMenu {

void ApplyMainMenuMusicCategory() {
    hMainMenuMusicHandle.SetSoundCategory(BGSAudio::QMasterSoundCategory(), 1000);
    MusicCategoryApplied = true;
}

void DeviceSelectCallback::operator()(char acValue) {}

NoDurangoUserSignedInCallback::NoDurangoUserSignedInCallback() {}

void NoDurangoUserSignedInCallback::operator()(char acValue) {}

DLCChanged_ConfirmResetCallback::DLCChanged_ConfirmResetCallback(MainMenu *apThisMenu) : pThisMenu(apThisMenu) {}

}  // namespace nsMainMenu

void nsMainMenu::DLCChanged_ConfirmResetCallback::operator()(char acButtonPressed) {
    if (!acButtonPressed) {
        pThisMenu->ShowLoading(false);
        Main *settings = appMain;
        settings->ForceFullReset();
    }
}

namespace LoginFunctions {

BSTArray<BSPlatform::BSLegalDocument, BSTArrayHeapAllocator> _LegalDocsA;
BSTArray<bool, BSTArrayHeapAllocator> _DocsAcceptedA;

void PopulateEmailCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId, const char *apString1, const char *apString2) {
    if (aeResult == BSPlatform::BNET_SUCCESS)
        PopulateEmail(apString1);
    RequestEulaDocs();
}

void DoLinkedLogin() {
    BSPlatform::BSBethesdaPlatform::QInstance().Logout();
    ShowSpinnerText("$Logging you in...");
    BSSystemUtility::QInstance().SetUserAuthNotificationCallback(SteamAuthLoginCallback);
    BSSystemUtility::QInstance().AuthenticateUser();
}

void OnLoginFinished() {
    ManagerObj.Invoke("OnLoginSuccess", NULL);
}

void LinkedLoginCallback(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) {
    if (!aeResult) {
        bool match = ManagerObj.IsDisplayObject();
        bIsAccountLinked = true;
        ManagerObj.Invoke("OnLoginSuccess", 0);
        return;
    }
    if (aeResult == BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT) {
        bAutoAcceptEula = false;
        bDoUnamePassLoginAfterEula = false;
        RequestEulaDocs();
        return;
    }
    int diff = aeResult - 107;
    if (static_cast<unsigned int>(diff) > 1) {
        ReturnToLoginAfterFailure(aeResult);
        return;
    }
    const char *pcString = sBNetDeveloperEmail.uValue.str;
    bAutoAcceptEula = true;
    bIsAccountLinked = false;
    PopulateEmail(pcString);
    RequestEulaDocs();
}

void BnetServerStatusCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId,
    const BSPlatform::BSExternalServerStatusInfo &arStatusInfo) {
    if (!aeResult && ManagerObj.IsObject()) {
        Scaleform::GFx::Value args[2];
        args[0] = Scaleform::GFx::Value(!arStatusInfo.eCreationClubStatus);
        args[1] = Scaleform::GFx::Value(!arStatusInfo.eModsStatus);
        ManagerObj.Invoke("UpdateBnetStatus", 0, args, 2);
    }
}

bool ProcessAuthResult() {
    return (iAuthResult == 0) ? true : false;
}

void FirstPartyLinkCallback(BSPlatform::BNetResult aeBNetResult, unsigned __int64 aiValue) {
    if (aeBNetResult == BSPlatform::BNET_SUCCESS) {
        bIsAccountLinked = true;
        if (bNeedEula != static_cast<unsigned char>(aeBNetResult))
            PopulateEULA();
        else if (bAutoAcceptEula)
            DoLinkedLogin();
    }
}

void RequestEulaDocs() {
    ShowSpinnerText("$Loading EULA...");
    BSPlatform::BSBethesdaPlatform::QInstance().GetLegalDocumentsListAsync(
        true, [](BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID,
                 const BSTArray<BSPlatform::BSLegalDocument> &arDocumentList) {
            arDocumentList.CopyTo(_LegalDocsA);
            if (aeResult == BSPlatform::BNET_SUCCESS)
                PopulateEULA();
        });
    bIsDownloadingEULA = true;
    fEULATimeStamp = appTimer.GetTimeSeconds();
    bNeedEula = false;
}

void AcceptLegalDocument(int aiLegalDocIndex) {
    BSPlatform::BSBethesdaPlatform::QInstance().AcceptLegalDocumentAsync(
        aiLegalDocIndex, [aiLegalDocIndex](BSPlatform::BNetResult aeResult, unsigned __int64) {
            if (aeResult == BSPlatform::BNET_SUCCESS) {
                bool allAccepted = true;
                for (unsigned int i = 0; i < _LegalDocsA.QSize(); i++) {
                    if (aiLegalDocIndex == _LegalDocsA[i].QDocumentId())
                        _DocsAcceptedA[i] = true;
                }
                for (unsigned int i = 0; i < _DocsAcceptedA.QSize() && allAccepted; i++)
                    allAccepted = _DocsAcceptedA[i];

                if (allAccepted) {
                    char *strAuthID;
                    unsigned __int64 AuthIDSize;
                    BSSystemUtility::QInstance().GetAuthenticationInfo(strAuthID, AuthIDSize);
                    if (strAuthID && *strAuthID) {
                        if (bDoUnamePassLoginAfterEula)
                            AttemptLogin(strLastUsername.QString(), strLastPassword.QString());
                        else
                            DoLinkedLogin();
                    } else {
                        OnLoginFinished();
                    }
                }
            } else {
                ReturnToLoginAfterFailure(aeResult);
            }
        });
}

void LinkAccount() {
    BSSystemUtility::QInstance().SetUserAuthNotificationCallback(SteamAuthLinkCallback);
    BSSystemUtility::QInstance().AuthenticateUser();
}

void CreateQuickAccount(Scaleform::GFx::Value &astrEmailAddress, bool aCoppaChecked, bool aNewsChecked) {
    BSPlatform::BSBethesdaPlatform::QInstance().Logout();
    ShowSpinnerText("$Creating quick account...");

    BSPlatform::BSBNetAccountInfo quickAcctInfo;
    quickAcctInfo.SetEmailAddress(astrEmailAddress.GetString());
    quickAcctInfo.SetNewsOptIn(aNewsChecked);
    quickAcctInfo.SetCoppaCompliant(aCoppaChecked);
    for (unsigned int i = 0; i < _LegalDocsA.QSize(); i++)
        quickAcctInfo.AcceptLegalDocument(_LegalDocsA[i].QDocumentId());

    const unsigned __int64 requestId = BSPlatform::BSBethesdaPlatform::QInstance().CreateQuickAccountAsync(
        quickAcctInfo, [astrEmailAddress](BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) {
            if (aeResult == BSPlatform::BNET_SUCCESS) {
                LinkAccount();
            } else if (aeResult == BSPlatform::BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN) {
                bAutoAcceptEula = false;
                LoginObj.Invoke("HideSpinner", NULL);
                Scaleform::GFx::Value arg;
                arg = sBNetDeveloperUsername.String();
                LoginObj.Invoke("ShowLoginScreen", NULL, &arg, 1);
            } else if (aeResult == BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT) {
                bNeedEula = true;
                LinkAccount();
            } else {
                LoginObj.Invoke("HideSpinner", NULL);
                Scaleform::GFx::Value args[2];
                args[0] = astrEmailAddress;
                args[1] = BSPlatform::BSBethesdaPlatform::QInstance().GetBNetResultString(aeResult);
                LoginObj.Invoke("ShowNewAccountPage", NULL, args, 2);
            }
        });
    if (requestId == static_cast<unsigned __int64>(-1))
        OnLoginFinished();
}

void LinkFirstPartyToBnet(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) {
    if (!aeResult) {
        bIsAccountLinked = true;
        BSPlatform::BSBethesdaPlatform::QInstance().Logout();
        ShowSpinnerText("$Logging you in...");
        BSSystemUtility::QInstance().SetUserAuthNotificationCallback(SteamAuthLoginCallback);
        BSSystemUtility::QInstance().AuthenticateUser();
    } else {
        ReturnToLoginAfterFailure(aeResult);
    }
}

void InitLoginObject(Scaleform::GFx::Value &armanagerObj, Scaleform::GFx::Value &arloginObj) {
    LoginObj = arloginObj;
    LoginObj.SetMember("UseSkipInsteadOfCancel", Scaleform::GFx::Value(true));
}

void ShowSpinnerText(const char *astrText) {
    if (!LoginObj.IsUndefined() && !LoginObj.IsNull()) {
        Scaleform::GFx::Value spinnerTextVal(astrText);
        LoginObj.Invoke("ShowSpinner", NULL, &spinnerTextVal, 1);
    }
}

void VirtualKeyboardDone(void *apBuffer, const char *apString) {
    strEnteredText.Set(apString, 0);
    bUsingVirtualKeyboard = true;
}

}  // namespace LoginFunctions

void MainMenu::CloseMenuBink() {
    if (pMoviePlayer)
        pMoviePlayer->Stop();
}

void MainMenu::UserValidatedCB(bool abOperationResult) {
    BSUIMessageData::SendUIStringBoolMessage(InterfaceStrings::QMainMenu(), UIMT_USER_EVENT, ValidateUserFinishedFS, abOperationResult);
}

void MainMenu::LoadSavesCB(bool abOperationResult) {
    BSUIMessageData::SendUIStringBoolMessage(InterfaceStrings::QMainMenu(), UIMT_USER_EVENT, LoadSaveListFinishedFS, abOperationResult);
}

UI_MESSAGE_RESULTS MainMenu::ProcessMessage(UIMessage &arMessage) {
    AutoMemContext memContext(MC_UI_SYSTEM, true, BS_FILE, 1507);
    UI_MESSAGE_RESULTS eresult = StartMenuBase::ProcessMessage(arMessage);

    switch (arMessage.QType()) {
    case UIMT_SHOW:
        bCreditScreen = false;
        break;

    case UIMT_HIDE: {
        ShowGamerTagAndIcon(false);

        const unsigned short musicFadeMS = uMainMenuMusicFadeTimeMS.UInt();
        nsMainMenu::hMainMenuMusicHandle.FadeOutAndRelease(musicFadeMS);
        if (eMainMenuExitCondition == MMEC_NEW_GAME) {
            BGSSoundCategory *pcat = BGSAudio::QMasterSoundCategory();
            if (pcat) {
                BSSoundCategoryHandle catHndl(pcat);
                catHndl.Pause(false, musicFadeMS + 1000);
            }
        }

        if (arMessage.QData() && static_cast<BSUIMessageData *>(arMessage.QData())->FixedString == InterfaceStrings::QClosingAllMenus())
            BackgroundScreenModel::QInstance().Hide();

        const bool btestRunning = tes && tes->CellTestRunning();
        const bool bexitingGame = appMain->QQuit() || Main::CheckForExit() || appMain->QFullReset();
        if (eMainMenuExitCondition == MMEC_NO_EXIT && !btestRunning && !bexitingGame) {
            Main::DoBeforeNewOrLoad();
            SendHUDMessage::ShowHUD();
        }
        break;
    }

    case UIMT_UPDATE:
        if (bCreditScreen == true) {
            bCreditScreen = false;
            ShowMenu();
            BSUIMessageData::SendUIStringMessage(InterfaceStrings::QMainMenu(), UIMT_USER_EVENT, RefreshUserNameAndIconFS);
        }
        if (arMessage.QData() && static_cast<BSUIMessageData *>(arMessage.QData())->bData) {
            if (static_cast<BSUIMessageData *>(arMessage.QData())->FixedString == InterfaceStrings::QRefreshMenu()) {
                MenuObj.Invoke("BackOutFromLoadGame", NULL);
                eMainMenuExitCondition = MMEC_NO_EXIT;
                nsMainMenu::MenuReadyForInput = true;
                if (bChoseContinue) {
                    UISaveLoadManager::QInstance().ResetSaveList();
                    bChoseContinue = false;
                    pSaveLoadManager->QueueBuildSaveGameList([](bool aResult) { LoadSavesCB(aResult); });
                    ShowLoading(false);
                }
            } else {
                eresult = UIMR_PASS_ON;
            }
        }
        break;

    case UIMT_SCALEFORM_EVENT:
        if (BSSystemUtility::QInstance().QUserEngaged() && !NativeConsolePanelIsOpen) {
            Scaleform::GFx::Value ignoreInput;
            MenuObj.GetMember("shouldIgnoreInput", &ignoreInput);
            if (ignoreInput.IsBool() && ignoreInput.GetBool())
                eresult = UIMR_HANDLED;
            else
                eresult = IMenu::ProcessMessage(arMessage);
        }
        break;

    case UIMT_USER_EVENT:
        if (arMessage.QData()) {
            BSUIMessageData *pdata = static_cast<BSUIMessageData *>(arMessage.QData());
            if (pdata->FixedString == UserSignEventFS) {
                bool showSignInMsg = !HasModPluginOrderChanged();
                if (ShouldUpdateModManager())
                    AttemptCloseModManager();
                if (showSignInMsg) {
                    BSSystemUtility::QInstance().SetNoUserWarningCallback([]() {
                        MessageMenuManager::QInstance().CreateOKMessage("", "$NoProfileSelected",
                                                                        new nsMainMenu::NoDurangoUserSignedInCallback, WARN_SAVELOAD, false);
                    });
                }

                if (pdata->bData) {
                    BSSaveDataSystemUtility::QInstance().ValidateUserAsync(UserValidatedCB);
                } else {
                    BSPlatform::BSBethesdaPlatform::QInstance().HandleFirstPartyUserSignedOut();
                    if (BSSystemUtility::QInstance().QUserEngaged()) {
                        BSSystemUtility::QInstance().DisplayNoUserWarningDialog();
                        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QCreationClubMenu(), UIMT_HIDE);
                    }
                }
            } else if (pdata->FixedString == ValidateUserFinishedFS) {
                if (!BSPlatform::BSBethesdaPlatform::QInstance().IsInitialized())
                    BSPlatform::BSBethesdaPlatform::QInstance().Initialize(false, 0);
                BSPlatform::BSBethesdaPlatform::QInstance().GetBlacklistAsync(StartMenuBase::InitialGetBlacklistCallback);

                if (pdata->bData) {
                    BSPlatform::BSBethesdaPlatform::QInstance().HandleFirstPartyUserSignedIn();
                } else if (BSSystemUtility::QInstance().QUserEngaged()) {
                    nsMainMenu::MenuReadyForInput = true;
                    if (!bAutoSkipMainMenuLogin && !LoginFunctions::bHasOpenedLogin) {
                        LoginFunctions::BeginLogin();
                    } else {
                        BSSystemUtility::QInstance().SetUserAuthNotificationCallback(LoginFunctions::BasicAuthCallback);
                        BSSystemUtility::QInstance().AuthenticateUser();
                        LoginFunctions::OnLoginFinished();
                    }
                } else {
                    MenuObj.Invoke("ReturnToMainState", NULL);
                    ShowEngagementPrompt();
                }
            } else if (pdata->FixedString == LoadSaveListFinishedFS) {
                MenuObj.Invoke("InitMenu", NULL);
                InitMainList();
                nsMainMenu::MenuReadyForInput = true;
                if (!bAutoSkipMainMenuLogin && !LoginFunctions::bHasOpenedLogin) {
                    LoginFunctions::BeginLogin();
                } else {
                    BSSystemUtility::QInstance().SetUserAuthNotificationCallback(LoginFunctions::BasicAuthCallback);
                    BSSystemUtility::QInstance().AuthenticateUser();
                    LoginFunctions::OnLoginFinished();
                }
            } else if (pdata->FixedString == RefreshUserNameAndIconFS) {
                ShowGamerTagAndIcon(BSSystemUtility::QInstance().GetUserSignedIn());
            }
        }
        break;

    case UIMT_RESUME_CACHING:
        AppResourceCaching::Resume();
        break;

    default:
        eresult = IMenu::ProcessMessage(arMessage);
        break;
    }

    return eresult;
}

void MainMenu::OnNewUser() {}

void MainMenu::OnUserRemoved() {}

void MainMenu::MapCodeObjectFunctions() {
    StartMenuBase::MapCodeObjectFunctions();
    MapCodeMethodToASFunction("ShowCreditMenu", 53);
    MapCodeMethodToASFunction("ShowChangeUser", 54);
    MapCodeMethodToASFunction("ShowPlatformHelp", 55);
    MapCodeMethodToASFunction("IsDLCReady", 57);
    MapCodeMethodToASFunction("PopulateDLCList", 58);
    MapCodeMethodToASFunction("PurchaseDLC", 59);
    MapCodeMethodToASFunction("DeleteDLC", 60);
    MapCodeMethodToASFunction("ReturnFromDLC", 61);
    MapCodeMethodToASFunction("InitLoginObject", 62);
    MapCodeMethodToASFunction("CClubBlockedByPermissions", 63);
    MapCodeMethodToASFunction("CClubBlockedByBnet", 64);
    MapCodeMethodToASFunction("ModsBlockedByBnet", 65);
}

void MainMenu::WarnMinimumDiskSpaceNotMet() {}

void MainMenu::OnNewPress() {
    NotifyMenuOfNewGame();
}

void MainMenu::StartNewGame() {
    Main::DoBeforeNewOrLoad();
    Main::SetGameSystemsShouldUpdate(true);
    unsigned int uimainQuestID = 0;
    sscanf_s(sCharGenQuest_G.uValue.str, "%x", &uimainQuestID);
    TESForm *pmainQuestForm = TESForm::GetFormByNumericID(uimainQuestID);
    if (pmainQuestForm && pmainQuestForm->GetFormTypeAsChar() == QUST_ID) {
        bool bdelayed = false;
        if (static_cast<TESQuest *>(pmainQuestForm)->EnsureQuestStarted(bdelayed, true)) {
            PlayerCharacter *player = pPlayer;
            player->SetEverModded(TESDataHandler::QInstance().CheckModsLoaded(false));
            pSaveLoadManager->CreateNewPlayerID();
            SendHUDMessage::ShowHUD();
            eMainMenuExitCondition = MMEC_NEW_GAME;
        }
    }
    bNewGameSelected = true;
    EyeTrackingService::bLookAtCamera = true;
}

void MainMenu::DoLoadGame(int aiSaveIndex) {
    AppResourceCaching::Pause();
    eMainMenuExitCondition = MMEC_LOAD_GAME;
    Main::DoBeforeNewOrLoad();
    UISaveLoadManager::QInstance().LoadSavedGame(aiSaveIndex);
}

void MainMenu::OpenMainMenuAfterInstallScreen() {
    nsMainMenu::bInitialLoad = true;
    bShowIntroBink = false;
    if (!pMenu_S) {
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QMainMenu(), UIMT_SHOW);
        LoadingMenu::SetLoadingToMainMenu(true);
    }
}

bool MainMenu::GetIsMenuReady() const {
    return nsMainMenu::MenuReadyForInput;
}

void MainMenu::ShowLoading(bool aShowBlack) {
    nsMainMenu::MenuReadyForInput = false;
    AutoMemContext tempMemContext(MC_UI_SCALEFORM, false, __FILE__, __LINE__);
    Scaleform::GFx::Value showBlack(aShowBlack);
    MenuObj.Invoke("SetToLoading", 0, &showBlack, 1);
}

void MainMenu::InvokeSetAllowSkip(bool aSkip, bool aSplash) {
    AutoMemContext tempMemContext(MC_UI_SCALEFORM, true, BS_FILE, 2517);
    Scaleform::GFx::Value args[2];
    args[0] = Scaleform::GFx::Value(aSkip);
    args[1] = Scaleform::GFx::Value(aSplash);
    MenuObj.Invoke("SetAllowSkip", 0, args, 2);
}

BSEventNotifyControl MainMenu::ProcessEvent(const MenuOpenCloseEvent &arEvent, BSTEventSource<MenuOpenCloseEvent> *) {
    bool MVar;
    bool bResult;
    const BSFixedString *pFixedString;
    BSSystemUtility *pSystemUtility;
    pFixedString = &InterfaceStrings::QConsoleNativeUIMenu();
    if (arEvent.QMenuName() == *pFixedString) {
        MVar = arEvent.QMenuOpening();
        NativeConsolePanelIsOpen = MVar;
        if (!MVar) {
            UpdateDLCList(false);
            return Continue;
        }
    } else {
        pFixedString = &InterfaceStrings::QCreationClubMenu();
        if (arEvent.QMenuName() == *pFixedString) {
            if (arEvent.QMenuOpening() && (EnableModManagerMusic(true), arEvent.QMenuOpening()))
                return Continue;
            pSystemUtility = &BSSystemUtility::QInstance();
            bResult = pSystemUtility->GetUserSignedIn();
            if (bResult) {
                ShowGamerTagAndIcon(true);
                MenuObj.Invoke("ReturnToMainState", 0);
            }
            nsMainMenu::hMainMenuMusicHandle.FadeOutAndRelease(uMainMenuMusicFadeTimeMS.uValue.i);
            nsMainMenu::MusicCategoryApplied = false;
            nsMainMenu::strMainMenuMusicFilename.Set(sMainMenuMusic.uValue.str, 0);
            nsMainMenu::MainMusicAttenuation = uMainMenuMusicAttnmB.uValue.i;
            BSPlatform::BSBethesdaPlatform::QInstance().SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::OpenMainMenu);
        }
    }
    return Continue;
}

void MainMenu::EnableModManagerMusic(bool abEnable) {
    nsMainMenu::hMainMenuMusicHandle.FadeOutAndRelease(uMainMenuMusicFadeTimeMS.uValue.i);
    nsMainMenu::MusicCategoryApplied = false;
    if (abEnable) {
        unsigned int randMUSIndex = BSRandom::UnsignedInt(0, 13);
        nsMainMenu::strMainMenuMusicFilename.Set("\\Data\\Music\\", 0);
        switch (randMUSIndex) {
        case 0:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Coast_Day_01.xwm";
            break;
        case 1:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Coast_Day_02.xwm";
            break;
        case 2:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Coast_Day_03.xwm";
            break;
        case 3:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Day_01.xwm";
            break;
        case 4:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Day_02.xwm";
            break;
        case 5:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Day_03.xwm";
            break;
        case 6:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Day_04.xwm";
            break;
        case 7:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Foothills_Day_01.xwm";
            break;
        case 8:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Foothills_Day_02.xwm";
            break;
        case 9:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Night_01.xwm";
            break;
        case 10:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Night_02.xwm";
            break;
        case 11:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Urban_Day_01.xwm";
            break;
        case 12:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Urban_Day_02.xwm";
            break;
        case 13:
            nsMainMenu::strMainMenuMusicFilename += "MUS_Explore_Urban_Day_03.xwm";
            break;
        }
    } else {
        nsMainMenu::strMainMenuMusicFilename.Set(sMainMenuMusic.uValue.str, 0);
        nsMainMenu::MainMusicAttenuation = static_cast<unsigned short>(uMainMenuMusicAttnmB.uValue.i);
        BSPlatform::BSBethesdaPlatform::QInstance().SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::OpenMainMenu);
        return;
    }
    nsMainMenu::MainMusicAttenuation = uModMenuMusicAttnmB.uValue.i;
}
