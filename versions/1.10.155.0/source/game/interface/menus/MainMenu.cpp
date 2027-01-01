#include "bsaudio/bssoundcategoryhandle.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bsmovie/movieplayer.h"
#include "bsplatform/bsbethesdaplatform.h"
#include "bsplatform/bsbnetaccountinfo.h"
#include "bsplatform/bslegaldocument.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssystemutility.h"
#include "game/gameenums.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/menus/mainmenu.h"
#include "game/interface/menus/mainmenu.local.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/uimessagedata.h"
#include "game/interface/uisaveloadmanager.h"
#include "game/misc/main.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/fileio/tes.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"

extern MoviePlayer *pMoviePlayer;
namespace LoginFunctions { extern int iAuthResult; }
namespace AppResourceCaching { void Pause(); }
namespace nsMainMenu { extern bool MenuReadyForInput; }
namespace InterfaceStrings { const BSFixedString &QMainMenu(); }
namespace LoginFunctions { extern BSStringT<char, -1, DynamicMemoryManagementPol> strEnteredText; }
namespace LoginFunctions { extern bool bUsingVirtualKeyboard; }
namespace LoginFunctions { void PopulateEmail(const char *); }
namespace LoginFunctions { void RequestEulaDocs(); }
namespace LoginFunctions { extern bool bNeedEula; }
namespace LoginFunctions { extern bool bIsAccountLinked; }
namespace LoginFunctions { void PopulateEULA(); }
namespace LoginFunctions { extern bool bAutoAcceptEula; }
namespace LoginFunctions { void DoLinkedLogin(); }
namespace BGSAudio { BGSSoundCategory *QMasterSoundCategory(); }
namespace nsMainMenu { extern BSSoundHandle hMainMenuMusicHandle; }
namespace nsMainMenu { extern bool MusicCategoryApplied; }
extern BSTimer appTimer;
extern BGSSaveLoadManager *pSaveLoadManager;
extern SettingT<INISettingCollection> bAutoSkipMainMenuLogin;
extern SettingT<INISettingCollection> sBNetDeveloperUsername;
extern SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS;
namespace AppResourceCaching { void Resume(); }
namespace SendHUDMessage { void ShowHUD(); }
namespace InterfaceStrings { const BSFixedString &QClosingAllMenus(); }
namespace InterfaceStrings { const BSFixedString &QCreationClubMenu(); }
namespace InterfaceStrings { const BSFixedString &QRefreshMenu(); }
namespace LoginFunctions { extern Scaleform::GFx::Value ManagerObj; }
namespace LoginFunctions { extern Scaleform::GFx::Value LoginObj; }
namespace LoginFunctions { extern BSTArray<BSPlatform::BSLegalDocument> _LegalDocsA; }
namespace LoginFunctions { extern BSTArray<bool> _DocsAcceptedA; }
namespace LoginFunctions { extern BSString strLastUsername; }
namespace LoginFunctions { extern BSString strLastPassword; }
namespace LoginFunctions { extern float fEULATimeStamp; }
namespace LoginFunctions { extern bool bDoUnamePassLoginAfterEula; }
namespace LoginFunctions { extern bool bHasOpenedLogin; }
namespace LoginFunctions { extern bool bIsDownloadingEULA; }
namespace LoginFunctions { void BasicAuthCallback(int aResult); }
namespace LoginFunctions { void BeginLogin(); }
namespace LoginFunctions { void LoginCallback(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID); }
namespace LoginFunctions { void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult); }
namespace LoginFunctions { void SteamAuthLinkCallback(int aResult); }
namespace LoginFunctions { void SteamAuthLoginCallback(int aResult); }
namespace LoginFunctions { bool AttemptLogin(const char *astrUsername, const char *astrPassword); }
namespace LoginFunctions { void ShowSpinnerText(const char *astrText); }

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

namespace LoginFunctions {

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

void MainMenu::WarnMinimumDiskSpaceNotMet() {}

void MainMenu::OnNewPress() {
    NotifyMenuOfNewGame();
}

void MainMenu::DoLoadGame(int aiSaveIndex) {
    AppResourceCaching::Pause();
    eMainMenuExitCondition = MMEC_LOAD_GAME;
    Main::DoBeforeNewOrLoad();
    UISaveLoadManager::QInstance().LoadSavedGame(aiSaveIndex);
}

bool MainMenu::GetIsMenuReady() const {
    return nsMainMenu::MenuReadyForInput;
}
