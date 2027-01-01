#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class BSFixedStringCS;
class BSSoundHandle;
class BSTArrayHeapAllocator;
class ButtonEvent;
class HolotapeDataManager;
class InputEvent;
class MenuOpenCloseEvent;
class TESForm;
class ThumbstickEvent;
class UIMessage;
struct HolotapeSaveData;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace Scaleform { namespace GFx { class Value; }}

struct HolotapeSaveData {
    BSFixedString strKey;
    BSFixedString strValue;
};

class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~HolotapeDataManager();
    HolotapeDataManager();
    bool QueryHolotapeData(const BSFixedString &astrKey, BSFixedString &val);
    void SetHolotapeData(const BSFixedString &astrKey, BSFixedString &val);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void Revert();
private:
    BSTArray<HolotapeSaveData, BSTArrayHeapAllocator> HolotapesDataA;
};

class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void ProcessCancel() = 0;
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params &) const {}
    HolotapeMenu(const UIMessage &);
    virtual ~HolotapeMenu();
    virtual bool OnButtonEventRelease(const BSFixedString &arEventName);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    static void ShowHolotapeInPipboy(const BSFixedString &astrHolotapePath);
    static void ShowHolotapeInTerminal(const BSFixedString &astrHolotapePath);
    void OnMinigameQuitCallback(bool);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual bool CanHandleWhenDisabled(const ButtonEvent *apEvent);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
protected:
    void ClearSounds();
    const TESForm *GetTextReplaceForm(const char *apStringKey);
    void GetTextReplaceFormID(const char *apStringKey, Scaleform::GFx::Value *apReturnVal);
    void GetTextReplaceValue(const char *apStringKey, Scaleform::GFx::Value *apReturnVal);
    static BSFixedString strHolotapePath;
    static const BSFixedStringCS QuitMinigameMenuTitleKeySC;
    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> RegisteredSoundsA;
    bool bUseOwnCursor;
    bool bIsMinigame;
};
