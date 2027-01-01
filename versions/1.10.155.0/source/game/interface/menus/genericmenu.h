#pragma once
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class ScriptCompiler;
class TESObjectREFR;
class TESQuest;
class UIMessage;
template <class T> class NiPointer;

extern char g_pGenericMenuNameA[];

class GenericMenu : public GameMenuBase {
public:
    enum SWF_GENERIC_CODE_FUNCS {
        SGCF_HIDE_MENU,
        SGCF_EXECUTE_COMMAND,
        SGCF_SET_GLOW,
        SGCF_PLAY_SOUND,
    };
    virtual void HideGenericMenu();
    GenericMenu(const UIMessage &);
    virtual ~GenericMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual void PreDisplay();
    static void ShowGenericMenu(const char *apFileName, const char *apAnimName);
    static void ShowGenericMenu(const char *apFileName, const char *apAnimName, const char *apAnimCloseName, unsigned int auiOnPipboyFlag,
                                unsigned int auiScaleMode, TESObjectREFR *apObjectREFR, const char *apMenuName,
                                bool abSkipPipboyDefaultOpen, bool abSkipPipboyDefaultClose);
    static void ShowPipboyPlugin();
    static void ShowPipboyBootSequence(const BSFixedString &astrAnimName);
    static void ProcessConsoleLog();
protected:
    void ExecuteCommand(const char *apCommand);
public:
    static const char MenuName[0];
protected:
    static TESQuest *pScopeQuest;
    static NiPointer<TESObjectREFR> spPickRef;
    static BSFixedString strPath;
    static BSFixedString strAnim;
    static BSFixedString strAnimClose;
    static unsigned int uiScaleMode;
    static unsigned int uiOverrideFlags;
    static bool bRendersOnGeometry;
    static bool bSkipPipboyDefaultClose_S;
    ScriptCompiler *pCompiler;
    bool bInitGeometry;
};

extern char g_pPipboyOpeningSequenceMenuNameA[];

class PipboyOpeningSequenceMenu : public GenericMenu {
public:
    PipboyOpeningSequenceMenu(const UIMessage &arMessage) : GenericMenu(arMessage) {}
    virtual ~PipboyOpeningSequenceMenu();
    virtual void HideGenericMenu();
};
