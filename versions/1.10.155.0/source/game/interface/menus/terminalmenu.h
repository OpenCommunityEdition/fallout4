#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmenu/bsscaleformexternaltexture.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/tesforms/objects/bgsterminal.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class ButtonEvent;
class IUIMessageData;
class InputEvent;
class NiAVObject;
class TerminalRunResultsCallback;
class UIMessage;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace REFREventCallbacks { class IEventCallback; }
namespace Scaleform { namespace GFx { class Movie; }}

class TerminalMenu : public GameMenuBase {
public:
    enum Mode {
        TMM_INIT,
        TMM_HACK,
        TMM_LOGIN,
        TMM_LIST,
        TMM_TEXT,
        TMM_IMAGE,
        TMM_HOLOTAPE,
        TMM_WAITING_FOR_PAPYRUS,
        TMM_NUM_MODES,
    };
    enum Element {
        TME_HEADER_TEXT,
        TME_WELCOME_TEXT,
        TME_DISPLAY_TEXT,
        TME_RESPONSE_TEXT,
        TME_MENUITEM_LIST,
        TME_DISPLAY_IMAGE,
        TME_NUM_ELEMENTS,
    };
    struct ListItem {
    private:
        ListItem(const TerminalMenu::ListItem &);
    public:
        ListItem(const BGSTerminal::MenuItem & arMenuItem, const BGSTerminal * apTerminal);
    private:
        TerminalMenu::ListItem & operator=(const TerminalMenu::ListItem &);
    public:
        const BGSTerminal::MenuItem & rMenuItem;  // 0x0
        const BGSTerminal * pTerminal;  // 0x8
    };
    TerminalMenu(const UIMessage &);
    virtual ~TerminalMenu();
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    void SetMode(TerminalMenu::Mode aeNewMode);
    bool CurrentModeIs(TerminalMenu::Mode aeMode) const;
    void InitMenu(IUIMessageData * apShowMessageData);
    void SetElementVisibility(TerminalMenu::Element aeElement, bool abVisible);
    void SetHeaderText();
    void SetWelcomeText();
    void SetBodyText();
    void UpdateBackButtonText();
    void PopulateList();
    void ActivateList(bool abActive);
    void SetDisplayMode(TerminalMenu::Mode aeMode);
    void SetDisplayText(const char * apText);
    void SetDisplayImage(const BSFixedString & arstrFilePath);
    void SetResponseText(const char * apText, unsigned int auiHowLongMS);
    void PushResponseLog(const char * apText, bool abPushResponseText);
    bool IsTextAnimating();
    bool HackingIsActive() const;
    unsigned int GetSelectedIndex() const;
    void OnMenuItemPress();
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString & arEventName);
    virtual bool CanHandleWhenDisabled(const ButtonEvent * apEvent);
    bool OnHolotapeActivate();
    void RemoveHolotape();
    TerminalRunResultsCallback & QTerminalRunCallback() const;
protected:
    void SwapMovies(Scaleform::GFx::Movie & arMovieToAdd, Scaleform::GFx::Movie & arMovieToRemove);
public:
    static const char MenuName[0];
private:
    Scaleform::GFx::Value gfxMenuElements[6];  // 0xe0
    BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator> MenuItemList;  // 0x1a0
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> CulledObjectsA;  // 0x1b8
    BSTArray<BGSTerminal *, BSTArrayHeapAllocator> HistoryA;  // 0x1d0
    BSTHashMap<void *, unsigned int, BSTDefaultScatterTable> LastSelectionMap;  // 0x1e8
    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> spTerminalRunResultsCallback;  // 0x218
    BSScaleformExternalTexture DisplayImage;  // 0x220
    BSSoundHandle hCharScrollLoop;  // 0x238
    TerminalMenu::Mode eMode;  // 0x240
    unsigned __int64 uiSoundMark;  // 0x248
    unsigned __int64 uiResponseTextTimeout;  // 0x250
    unsigned __int64 uiLoginTextTimeout;  // 0x258
    bool bAutoEjectHolotapeOnExit;  // 0x260
    bool CancelPressRegistered;  // 0x261
    bool AutoLoadHolotape;  // 0x262
};

class TerminalMenuButtons : public GameMenuBase {
public:
    TerminalMenuButtons(const UIMessage &);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
};
