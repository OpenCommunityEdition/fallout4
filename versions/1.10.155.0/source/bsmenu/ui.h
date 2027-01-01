#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstimer.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsmenu/uidefs.h"
#include "bssystem/bsfixedstring.h"

class BGSMessage;
class BSFixedString;
class BSTArrayHeapAllocator;
class IMenu;
class InputEvent;
class MenuModeChangeEvent;
class MenuModeCounterChangedEvent;
class MenuOpenCloseEvent;
class TutorialEvent;
class UI;
class UIMessage;
struct UIMenuEntry;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTArrayIterator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace Scaleform { template <class T> class Ptr; }

struct BlurEvent {
    enum BlurEventType {
        Increment,
        Decrement,
    };
    BlurEvent(BlurEvent::BlurEventType aeEventType);
    BlurEvent::BlurEventType eEventType;  // 0x0
};

struct UIAdvanceMenusFunctionCompleteEvent {
};

class MenuOpenCloseEvent {
public:
    MenuOpenCloseEvent(const BSFixedString & arName, bool abOpening);
    MenuOpenCloseEvent();
    const BSFixedString & QMenuName() const;
    bool QMenuOpening() const;
    bool QMenuClosing() const;
protected:
    BSFixedString MenuName;  // 0x0
    bool bOpening;  // 0x8
};

class TutorialEvent {
public:
    TutorialEvent(const BSFixedString & arName, const BGSMessage * apAssocMsg);
    const BSFixedString & QEventName() const;
    const BGSMessage * QAssocMsg() const;
protected:
    BSFixedString EventName;  // 0x0
    const BGSMessage * pAssocMsg;  // 0x8
};

class MenuModeChangeEvent {
public:
    MenuModeChangeEvent(const BSFixedString & arName, bool abEnteringMenuMode);
    const BSFixedString & QMenuName() const;
    bool QEnteringMenuMode() const;
    bool QExitingMenuMode() const;
protected:
    BSFixedString MenuName;  // 0x0
    bool bEnteringMenuMode;  // 0x8
};

class MenuModeCounterChangedEvent {
public:
    MenuModeCounterChangedEvent(const BSFixedString & arName, bool aIncrementing);
    const BSFixedString & QMenuName() const;
    bool QIncrementing() const;
protected:
    BSFixedString MenuName;  // 0x0
    bool Incrementing;  // 0x8
};

class UI : public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>, public BSInputEventReceiver, public BSTEventSource<MenuOpenCloseEvent>, public BSTEventSource<MenuModeChangeEvent>, public BSTEventSource<MenuModeCounterChangedEvent>, public BSTEventSource<TutorialEvent> {
public:
    typedef BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable> MapType;
    virtual ~UI();
    UI();
    void PreShutdown_ForceCloseAllMenus();
    bool QMenuMode() const;
    bool QItemMenuOpen() const;
    void OnEnterExitItemMenu(bool aEntered);
    unsigned int QMenuModeCount() const;
    bool IsMenuVisible(const BSFixedString & aMenuName);
protected:
    bool GetMenuOpen(IMenu * apMenu);
    bool GetMenuOpen(IMenu * apMenu, BSTArrayIterator<Scaleform::Ptr<IMenu> > & arIter);
public:
    bool GetMenuOpen(const BSTArray<BSFixedString, BSTArrayHeapAllocator> & apMenu);
    bool GetMenuOpen(const BSFixedString & apMenu);
    bool UseFreezeFrameMenuBackground() const;
    bool UseFreezeFrameDuringGamePause() const;
    bool GetSavingAllowed() const;
    bool QCompanionDisabled() const;
    bool QClosingAllMenus() const;
    bool QPauseMenuDisabled() const;
    bool QUseLargeCacheRenderMode() const;
    bool QMovementToDirectional() const;
    void GetTopMenu(Scaleform::Ptr<IMenu> & aspMenu, UI_DEPTH_PRIORITY aeIgnorePriority);
    void ProcessMessages();
    void AdvanceMenus();
    void BeginRender();
    bool CustomRendererHasQuads(const BSFixedString & arCustomRenderName);
    bool CustomRenderHasMenus(const BSFixedString & arCustomRenderName);
    bool CopyQuadsToCustomRenderer(const BSFixedString & arCustomRenderName);
    bool ImageSpace_RenderMenus(const BSFixedString & arCustomRenderName, bool abRenderMenu);
    void ScreenSpace_SetRenderTarget();
    void ScreenSpace_RenderMenus();
    void EndRender();
    void BeginMenuStateChange();
    void EndMenuStateChange();
    void RegisterMenu(const char * apMenu, IMenu * (*afCreate)(const UIMessage &), void (*afStaticUpdate)());
    bool IsMenuRegistered(const BSFixedString & aMenuName);
    void UpdateControllerType();
    void CloseAllMenus();
    void UpdateMenuMode(const BSFixedString & aMenuName, bool abFlag);
    void ToggleMenuSystemVisible();
    void SetMenuSystemVisible(bool abVisible);
    bool QMenuSystemVisible();
    void EnableMovementToDirectional(bool abFlag);
    static void DisplayLoadingText(const char * apFormat, ...);
    const BSTimer & QUITimer() const;
    BSSpinLock & QProcessMessagesLock();
    void RefreshCursor();
    bool QFreezeFrameScreenshotReady() const;
    void SetFreezeFrameScreenshotReady(bool abReady);
protected:
    void AddToMenuStack(UIMenuEntry & menuEntry);
    bool RemoveFromMenuStack(Scaleform::Ptr<IMenu> spcurrMenu);
    void OnMenuStackChanged();
    virtual void PerformInputProcessing(const InputEvent * apQueueHead);
    void RemoveMenuEntry(const BSFixedString & arMenuName);
    void RemoveMoviesQueuedForRemoval();
    bool ShouldPassToAllMenus(const UIMessage & aMessage);
private:
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ReleasedMoviesA;  // 0x178
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuStack;  // 0x190
    BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable> MenuMap;  // 0x1a8
    BSSpinLock ProcessMessagesLock;  // 0x1d8
    unsigned int uiMenuMode;  // 0x1e0
    BSTAtomicValue<unsigned int> uiItemMenuMode;  // 0x1e4
    BSTAtomicValue<unsigned int> _PauseMenuDisableCt;  // 0x1e8
    unsigned int uiFreezeFrameMenuBG;  // 0x1ec
    unsigned int uiFreezeFramePause;  // 0x1f0
    unsigned int uiSavingDisabled;  // 0x1f4
    unsigned int uiDisablesCompanion;  // 0x1f8
    unsigned int uiLargeCacheRenderModeCount;  // 0x1fc
    unsigned int MovementToDirectionalCount;  // 0x200
    BSTimer UITimer;  // 0x208
    bool bMenuSystemVisible;  // 0x248
    bool bClosingAllMenus;  // 0x249
    bool bFreezeFrameScreenshotReady;  // 0x24a
};
