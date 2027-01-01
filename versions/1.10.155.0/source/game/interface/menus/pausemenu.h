#pragma once
#include <memory>
#include "bsdevices/bsrumble.h"
#include "game/gameenums.h"
#include "game/interface/menus/startmenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSGFxShaderFXTarget;
class UIMessage;
namespace Scaleform { namespace GFx { class Value; }}

namespace nsPauseMenu {

enum SWF_CODE_FUNCS {
    SCF_POPULATE_HELP_TOPICS = 53,
    SCF_REQUEST_HELP_TITLE,
    SCF_REQUEST_HELP_TEXT,
    SCF_DO_QUICKSAVE,
    SCF_ON_QUIT_TO_DESKTOP_PRESS,
};

}  // namespace nsPauseMenu

class PauseMenu : public StartMenuBase {
public:
    PauseMenu(const UIMessage &);
    virtual ~PauseMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    static void TogglePauseMenu();
protected:
    virtual void InitMainList();
    void CheckIfSaveLoadPossible();
    virtual void DoLoadGame(int aiSaveIndex);
    void DoSaveGame(int aiSaveIndex);
    void QuitToMainMenu();
    void OnBackOutFromLoadGame(bool aToMainState);
    virtual void SaveSettings_Derived();
    void PopulateHelpTopics(Scaleform::GFx::Value & arHelpList);
    void GetHelpTitle(unsigned int auiIndex, Scaleform::GFx::Value * apReturnVal);
    void GetHelpText(unsigned int auiIndex, Scaleform::GFx::Value * apReturnVal);
private:
    static bool bNewGameSelected;
    static bool bLoadFromPauseMenu;
protected:
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHelpTopicList;  // 0x228
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHelpPanelBrackets;  // 0x230
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHelpListBrackets;  // 0x238
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHelpText;  // 0x240
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHelpTitleText;  // 0x248
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHelpScrollUp;  // 0x250
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pHelpScrollDown;  // 0x258
private:
    Rumble::AutoRumblePause RumbleLock;  // 0x260
    bool HideScreen3D;  // 0x261
    bool ModMenuShaderWasEnabled;  // 0x262
    bool VATSWasEnabled;  // 0x263
    bool VATSDepthTestMask;  // 0x264
    bool QuitToMainMenuQueued;  // 0x265
    bool QuitToDesktopQueued;  // 0x266
    bool NoProfileSelected;  // 0x267
};
