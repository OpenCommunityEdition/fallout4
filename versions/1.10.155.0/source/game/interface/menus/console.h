#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class NiAVObject;
class ScriptCompiler;
class TESObjectREFR;
class TESQuest;
class UIMessage;
struct ConsoleCommand;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;
namespace Rumble { struct AutoRumblePause; }

extern char g_pConsoleNameA[];

class Console : public GameMenuBase {
public:
    class VMBridge {
    public:
        virtual void SetOn(bool) = 0;
        virtual void SetPrompt() = 0;
        virtual bool GetOn() = 0;
        virtual void Kill() = 0;
        virtual bool ProcessCommand(const char *) = 0;
    };
    Console(const UIMessage &);
    virtual ~Console();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual bool OnButtonEventRelease(const BSFixedString &arEventName);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    static void ExecuteCommand(const char *apCommand);
    static void ExecuteQueuedCommand();
    static void ResetTargetREFRDisplay() { SetTargetREFR(hPickRef); }
    static NiAVObject *GetTargetNonRef3D() { return spNonRefPick3D; }
    static void SetTargetNonRef3D(NiAVObject *ap3D) { spNonRefPick3D = ap3D; }
    static BSPointerHandle<TESObjectREFR> GetTargetREFR() { return hPickRef; }
    static void SetTargetREFR(BSPointerHandle<TESObjectREFR> ahRef);
    static void SetScopeQuest(TESQuest *apQuest);
    static TESQuest *QScopeQuest() { return pScopeQuest; }
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abActorsOnly);
    static void SetPrompt(const char *apPrompt) { pPrompt = apPrompt; }
    static const char *QPrompt() { return pPrompt; }
    static void ToggleOpenConsole();
    static void CreateConsoleMenu();
    static void ToggleOpenConsoleToggles();
    static void InitSDM();
    static void KillSDM();
    static void ProcessHotkeyManagerInput();
    static Console::VMBridge *GetVMBridge(bool abCreate);
    static void SetVMBridge(Console::VMBridge *apBridge) { pVMBridge = apBridge; }
    static void CalculateConsolePickRefs();
    void DisplayRef(NiPointer<TESObjectREFR> &aspREFR);
    BSPointerHandle<TESObjectREFR> GetCurrentPickREFR();
    void SetCurrentPickREFR(BSPointerHandle<TESObjectREFR> ahREFR);
    void ProcessConsoleLog();
    static const char MenuName[0];
    static ScriptCompiler *pCompiler;
    static BSTArray<BSPointerHandle<TESObjectREFR> > ConsolePickRefs;
    static NiPointer<NiAVObject> spNonRefPick3D;
    static int iCurrentPickIndex;
    static BSTArray<ConsoleCommand> QueuedCommandArray;
    static TESQuest *pScopeQuest;
    static BSPointerHandle<TESObjectREFR> hPickRef;
    static const char *pPrompt;
    static Console::VMBridge *pVMBridge;
    static bool bCreated;
private:
    Rumble::AutoRumblePause *pRumbleLock;
    bool bMinimized;
};
