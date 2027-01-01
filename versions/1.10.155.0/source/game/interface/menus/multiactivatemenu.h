#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSTArrayHeapAllocator;
class CursorMoveEvent;
class IMultiActivateUser;
class InputEvent;
class MenuOpenCloseEvent;
class MultiActivateManager;
class MultiActivateUseRolloverEvent;
class UIMessage;
struct PickRefUpdateEvent;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace Scaleform { namespace GFx { class Value; }}

class MultiActivateManager : public BSTSingletonSDM<MultiActivateManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<PickRefUpdateEvent> {
public:
    enum BUTTON_INDEX {
        BTN_A,
        BTN_B,
        BTN_SECONDARYACTIVATE = 1,
        BTN_X,
        BTN_Y,
        BTN_COUNT,
    };
    struct ButtonInfo {
        ButtonInfo(MultiActivateManager::BUTTON_INDEX aeButtonIndex);
        ButtonInfo();
        bool operator==(const MultiActivateManager::ButtonInfo & aOther) const;
        bool IsPopulated() const;
        BSStringT<char, -1, DynamicMemoryManagementPol> TextStr;  // 0x0
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;  // 0x10
        MultiActivateManager::BUTTON_INDEX eButtonIndex;  // 0x18
        bool IsEnabled;  // 0x1c
    };
    typedef BSTSmallArray<MultiActivateManager::ButtonInfo, 4> ButtonsDataArray;
    MultiActivateManager();
    virtual ~MultiActivateManager();
    bool QActive() const;
    virtual BSEventNotifyControl ProcessEvent(const PickRefUpdateEvent &, BSTEventSource<PickRefUpdateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void SetButtonData(Scaleform::GFx::Value & arMenuObj) const;
    void OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex);
    void CopyOutButtonDataArray(BSTSmallArray<MultiActivateManager::ButtonInfo, 4> & arOutButtonsA) const;
    unsigned int QActiveButtons() const;
private:
    void ClearButtons();
    bool SetButtonArrayIfDifferent(const BSTSmallArray<MultiActivateManager::ButtonInfo, 4> & arButtonsA);
    BSReadWriteLock RWLock;  // 0x14
    BSTArray<BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> UsersList;  // 0x20
    BSTSmallArray<MultiActivateManager::ButtonInfo, 4> ButtonsDataA;  // 0x38
    BSTValueEventSource<MultiActivateUseRolloverEvent> UseRollover;  // 0xc8
    bool ButtonsActive;  // 0xe0
    bool ButtonsDirty;  // 0xe1
};

class IMultiActivateUser : public BSIntrusiveRefCounted {
public:
    virtual ~IMultiActivateUser();
    virtual void UpdatePickRef(const PickRefUpdateEvent &);
    virtual void PopulateData(MultiActivateManager::BUTTON_INDEX, MultiActivateManager::ButtonInfo &) = 0;
    virtual void OnButtonRelease(MultiActivateManager::BUTTON_INDEX) = 0;
private:
    IMultiActivateUser(const IMultiActivateUser &);
public:
    IMultiActivateUser();
private:
    IMultiActivateUser & operator=(const IMultiActivateUser &);
};

class MultiActivateMenu : public GameMenuBase {
public:
    MultiActivateMenu(const UIMessage &);
    virtual ~MultiActivateMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    virtual void HandleEvent(const CursorMoveEvent * apEvent);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
protected:
    void SetButtonText();
};
