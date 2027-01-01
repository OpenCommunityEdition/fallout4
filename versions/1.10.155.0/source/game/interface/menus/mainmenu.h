#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstset.h"
#include "bsmenu/bsscaleformexternaltexture.h"
#include "game/gameenums.h"
#include "game/interface/menus/startmenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class ButtonEvent;
class MenuOpenCloseEvent;
class UIMessage;
template <class T> class BSTEventSource;
template <class T> struct BSTScatterTableDefaultHashPolicy;

namespace nsMainMenu {

enum SWF_CODE_FUNCS {
    SCF_SHOW_CREDITS = 53,
    SCF_SHOW_CHANGE_USER,
    SCF_SHOW_PLATFORM_HELP,
    SCF_IS_MAIN_MENU_READY,
    SCF_IS_DLC_READY,
    SCF_POPULATE_DLC,
    SCF_PURCHASE_DLC,
    SCF_DELETE_DLC,
    SCF_RETURN_FROM_DLC,
    SCF_INIT_LOGIN,
    SCF_CCLUB_BLOCKED_BY_PERMISSIONS,
    SCF_CCLUB_BLOCKED_BY_BNET,
    SCF_MODS_BLOCKED_BY_BNET,
    LAST_MESSAGE_ID,
};

}  // namespace nsMainMenu

class MainMenu : public StartMenuBase, private BSTEventSink<MenuOpenCloseEvent> {
public:
    enum MAIN_MENU_EXIT_CONDITION {
        MMEC_NO_EXIT,
        MMEC_NEW_GAME,
        MMEC_CONTINUE,
        MMEC_LOAD_GAME,
    };
    MainMenu(const UIMessage &);
    virtual ~MainMenu();
    virtual void MapCodeObjectFunctions();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    static void UpdateProfileSpecificData();
    static void OpenMainMenu(bool abInitialMainMenu);
    static void OpenMainMenuAfterInstallScreen();
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void UpdateDLCList(bool aSelectedOnly);
    void ShowLoading(bool aShowBlack);
    static bool QNewGameSelected();
    static bool QLoadFromMainMenu();
    static void SetNewGameSelected(bool abFlag);
    static void SetLoadFromMainMenu(bool abFlag);
    static bool QAddonsMenuOpen();
protected:
    void NotifyMenuOfNewGame();
    void WarnMinimumDiskSpaceNotMet();
    virtual void InitMainList();
    virtual void DoLoadGame(int aiSaveIndex);
    virtual bool GetIsMenuReady() const;
    static void CreateContinueConfirmation();
    void ContinueLastSavedGame();
    void CloseMenuBink();
    void OnDisabledLoadPress();
    void OnNewPress();
    void StartNewGame();
    void OnNewUser();
    void OnUserRemoved();
    void ShowGamerTagAndIcon(bool abShow);
    static void UserValidatedCB(bool abOperationResult);
    static void LoadSavesCB(bool abOperationResult);
    void LoadSavesFinished();
    virtual void SaveSettings_Derived();
    void EnableModManagerMusic(bool abEnable);
private:
    static bool CheckSaveDevice();
    void RefreshUser();
    bool QUserEngaged() const;
    void ToggleUserEngaged(bool);
    bool QEngagementPrompt() const;
    void ShowEngagementPrompt();
    void ShowMenu();
    void InvokeSetAllowSkip(bool aSkip, bool aSplash);
    void PopulateEULA();
public:
    static const BSFixedString UserSignEventFS;
    static const BSFixedString RefreshUserNameAndIconFS;
    static const BSFixedString LaunchDurangoUserSignIn;
    static const BSFixedString ValidateUserFinishedFS;
    static const BSFixedString LoadSaveListFinishedFS;
private:
    static bool bNewGameSelected;
    static bool bLoadFromMainMenu;
    static bool bShowIntroBink;
    static bool AddonsMenuOpen;
    MainMenu::MAIN_MENU_EXIT_CONDITION eMainMenuExitCondition;  // 0x230
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> OwnedDLC;  // 0x238
    unsigned __int64 CreationTime;  // 0x268
    int iQueuedLoadIndex;  // 0x270
    bool bChoseContinue;  // 0x274
    bool bQueueStartNewGame;  // 0x275
    bool bQueueContinueGame;  // 0x276
    bool bCreditScreen;  // 0x277
    bool UserEngaged;  // 0x278
    bool bMainBinkShown;  // 0x279
    bool bAllowSkip;  // 0x27a
    bool DebounceMainListPress;  // 0x27b
    bool NativeConsolePanelIsOpen;  // 0x27c
    bool ShouldDebounceMainListPress;  // 0x27d
    BSScaleformExternalTexture GamerIconTexture;  // 0x280
    BSScaleformExternalTexture DLCImageTextures[14];  // 0x298
};
