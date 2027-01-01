#pragma once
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
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;
namespace Rumble { struct AutoRumblePause; }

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
    static void ResetTargetREFRDisplay();
    static NiAVObject *GetTargetNonRef3D();
    static void SetTargetNonRef3D(NiAVObject *ap3D) { spNonRefPick3D = ap3D; }
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargetREFR();
    static void SetTargetREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    static void SetScopeQuest(TESQuest *apQuest);
    static TESQuest *QScopeQuest() { return pScopeQuest; }
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PickNextRef(bool abActorsOnly);
    static void SetPrompt(const char *apPrompt);
    static const char *QPrompt() { return pPrompt; }
    static void ToggleOpenConsole();
    static void CreateConsoleMenu();
    static void ToggleOpenConsoleToggles();
    static void InitSDM();
    static void KillSDM();
    static void ProcessHotkeyManagerInput();
    static Console::VMBridge *GetVMBridge(bool abCreate);
    static void SetVMBridge(Console::VMBridge *apBridge);
    static void CalculateConsolePickRefs();
    void DisplayRef(NiPointer<TESObjectREFR> &aspREFR);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentPickREFR();
    void SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahREFR);
    void ProcessConsoleLog();
    static const char MenuName[0];
    static ScriptCompiler *pCompiler;
    static BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ConsolePickRefs;
    static NiPointer<NiAVObject> spNonRefPick3D;
    static int iCurrentPickIndex;
    static BSTArray<ConsoleCommand, BSTArrayHeapAllocator> QueuedCommandArray;
    static TESQuest *pScopeQuest;
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPickRef;
    static const char *pPrompt;
    static Console::VMBridge *pVMBridge;
    static bool bCreated;
private:
    Rumble::AutoRumblePause *pRumbleLock;
    bool bMinimized;
};
