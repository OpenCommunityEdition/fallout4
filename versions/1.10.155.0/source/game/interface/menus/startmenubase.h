#pragma once
#include <memory>
#include "bscore/bstoptional.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/ai/actorvalue.h"

class BSGFxShaderFXTarget;
class BSTArrayHeapAllocator;
class InputEvent;
class StartMenuBase;
class ThumbstickEvent;
class UIMessage;
template <class T, class U> class BSTArray;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

namespace nsStartMenuBase {

enum SWF_CODE_FUNCS {
    SCF_ON_CONTINUE_PRESS,
    SCF_ON_NEW_PRESS,
    SCF_CONTINUE_GAME,
    SCF_NEW_GAME,
    SCF_REGISTER_SAVE_LOAD_PANEL,
    SCF_INITIAL_POPULATE_LOADS,
    SCF_POPULATE_SAVES,
    SCF_POPULATE_CHARACTERLIST,
    SCF_POPULATE_LOADS,
    SCF_FINISH_SAVE_GAME,
    SCF_SHOW_CONTINUE_SECOND_PANEL,
    SCF_FINISH_LOAD_GAME,
    SCF_PREP_SAVE_GAME_SCREENSHOT,
    SCF_IS_OK_TO_LOAD,
    SCF_ON_DISABLED_LOAD_PRESS,
    SCF_ON_QUIT_PRESS,
    SCF_PLAY_OK_SOUND,
    SCF_PLAY_CANCEL_SOUND,
    SCF_PLAY_FOCUS_SOUND,
    SCF_DELETE_SAVE,
    SCF_SET_BACKGROUND_VISIBLE,
    SCF_REQUEST_GAMEPLAY_OPTIONS,
    SCF_REQUEST_DISPLAY_OPTIONS,
    SCF_REQUEST_AUDIO_OPTIONS,
    SCF_REQUEST_INPUT_MAPPINGS,
    SCF_RESET_CONTROLS_TO_DEFAULT,
    SCF_START_REMAP_MODE,
    SCF_SAVE_SETTINGS,
    SCF_ON_SETTINGS_VALUE_CHANGE,
    SCF_ON_HUD_COLOR_UPDATE,
    SCF_ON_PIPBOY_COLOR_UPDATE,
    SCF_GET_SHOW_BETHESDA_NET,
    SCF_GET_SHOW_CREATION_CLUB,
    SCF_SET_TO_MENU,
    SCF_SET_CURRENT_CHARACTER,
    SCF_IS_MAIN_MENU_READY,
    SCF_GET_HAS_SAVED_GAMES,
    SCF_GET_CURRENT_CHARACTER,
    SCF_GET_HAS_MORE_THAN_ONE_CHARACTER,
    SCF_FINISH_MOD_INIT,
    SCF_END_MOD_MUSIC,
    SCF_ARE_MODS_LOADED,
    SCF_USE_MINIMAL_MOD_MENU,
    SCF_ENTER_CREATION_CLUB,
    SCF_ON_LOGIN_OPEN,
    SCF_ON_LOGIN_CLOSE,
    SCF_ATTEMPT_LOGIN,
    SCF_POPULATE_EULA,
    SCF_START_EDIT_TEXT,
    SCF_END_EDIT_TEXT,
    SCF_CREATE_QUICK_ACCT,
    SCF_ACCEPT_LEGAL_DOC,
    LAST_MESSAGE_ID,
};

}  // namespace nsStartMenuBase

class StartMenuBase : public GameMenuBase {
protected:
    virtual void DoLoadGame(int) = 0;
    virtual void InitMainList() = 0;
    virtual bool GetIsMenuReady() const;
    virtual void SaveSettings_Derived() = 0;
    virtual void SetMenuColor();
public:
    StartMenuBase();
    virtual ~StartMenuBase();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual void PreDisplay();
    static bool QQuittingToMainMenu();
    static void InitialGetBlacklistCallback(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID,
                                            const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arBlacklist);
protected:
    bool GetHasSavedGames() const;
    void OnSaveLoadPress(Scaleform::GFx::Value &arSaveList, unsigned char auiBatchSize, bool aSetContinueCharacter);
    static void PopulateSaveLoadList();
    static void PopulateSaveLoadListForContinueCharacter();
    void PrepSaveGameScreenshot(int aiSaveIndex, Scaleform::GFx::Value &arSaveEntry);
    void CheckForValidSavedGame(Scaleform::GFx::Value &arSavePanel, int aiSaveIndex);
    void OnDisabledLoadPress();
    bool QGameDataReady() const { return GameDataReady; }
    void SendGameplayOptions(Scaleform::GFx::Value &arOptionArray);
    void SendDisplayOptions(Scaleform::GFx::Value &arOptionArray);
    void SendAudioOptions(Scaleform::GFx::Value &arOptionArray);
    void OnSettingsValueChange(unsigned int auiSettingID, double adNewValue);
    void SendInputMappings(Scaleform::GFx::Value &arEntryList);
    void StartRemapMode(const char *astrRemapEventName, Scaleform::GFx::Value &arEntryList);
    void StopRemapMode();
    void UpdateRemapMode();
    void CleanUpInputMapping();
    void SaveControls();
    void ResetControlsToDefaults();
    static bool QIsInRemapMode();
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    void OnRightStickInput(float afXDelta, float afYDelta);
    void ModManager_MapCodeObjectFunctions();
    void ModManager_Call(const Scaleform::GFx::FunctionHandler::Params &params);
    void UpdateModManager();
    void UpdateModManager_RenderLock();
    bool ShouldUpdateModManager();
    void AttemptCloseModManager();
    bool HasModPluginOrderChanged();
    void QuitToDesktop();
    void SaveSettings();
    DifficultyLevel GetMenuDifficultyLevel();
    void InitializeMovie();
    void SetUpPanelBackground(BSGFxShaderFXTarget &arPanel);
    HUDColorTypes GetColorType() const { return HUDColorTypes::PLAYER_SET_COLOR; }
    BackgroundColorTypes GetBackgroundColorType() const { return BackgroundColorTypes::PLAYER_SET_COLOR; }
    static StartMenuBase *pMenu_S;
private:
    static bool QuittingToMainMenu;
    static unsigned int DLC_DataVersion;
protected:
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pMainPanel;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pVersionText;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pMainPanelBackground;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLoadPanelBackground;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLoadPanelBrackets;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLoadPanelList;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLoadPanelPlayerInfo;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pConfirmText;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLevelText;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pPlaytimeText;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLocationText;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLevelMeter;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pModsLoadedText;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pSettingsCategoryList;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pSettingsList;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pDLCList;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLoadingIcon;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pColorReference;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pSplashScreenText;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pControlsPanel;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHelpPanelBackground;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHelpListBackground;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pGamerTagPanel;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pGamerTagText;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pGamerTagIcon;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pBethesdaLogo;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pCharacterSelectList;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pRemapPrompt;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pSettingGuideText;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pBlackBackground;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pModManager;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pDLCImageSizer;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pDLCPanelBrackets;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pLoginObj;
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pMotD;
    BSTOptional<DifficultyLevel> CurrentDisplayDifficultyLevel;
private:
    Scaleform::GFx::Value SaveLoadPanelObj;
    bool GameDataReady;
    bool bControlsChanged;
};
