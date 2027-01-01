#pragma once
#include "bscore/bscoremessage.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BSTArrayHeapAllocator;
class IMessageBoxCallback;
class MenuModeChangeEvent;
class MessageBoxData;
class MessageMenuManager;
class UIMessage;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace Scaleform { namespace GFx { class Value; }}

class MessageMenuManager : public BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer> {
public:
    MessageMenuManager();
    ~MessageMenuManager();
    void Create(const char *apHeaderText, const char *apBodyText, IMessageBoxCallback *apCallback, WARNING_TYPES aWarningContext,
                const char *apBtn1, const char *apBtn2, const char *apBtn3, const char *apBtn4, bool aEnsureUnique);
    void Create_VariableButtons(const char *apHeaderText, const char *apBodyText, IMessageBoxCallback *apCallback,
                                WARNING_TYPES aWarningContext,
                                const BSScrapArray<BSStringT<char, -1, DynamicMemoryManagementPol> > &arButtonNamesA, bool abModal,
                                bool aEnsureUnique);
    void CreateOKMessage(const char *apHeaderText, const char *apBodyText, IMessageBoxCallback *apCallback, WARNING_TYPES aWarningContext,
                         bool aEnsureUnique);
    void CreateYesNoMessage(const char *apHeaderText, const char *apBodyText, IMessageBoxCallback *apCallback,
                            WARNING_TYPES aWarningContext, bool abReverse, bool aEnsureUnique);
    bool CanShowMessage(WARNING_TYPES aWarningContext);
    void EnableMessageContext(WARNING_TYPES aWarningContext);
    void DisableMessageContext(WARNING_TYPES aWarningContext);
    WARNING_TYPES QCurrentWarningContext() const { return CurrentWarningContext; }
    void SetCurrentWarningContext(WARNING_TYPES aType) { CurrentWarningContext = aType; }
    void DisableCurrentWarningContext();
    void ShowMessages();
    MessageBoxData *GetNextMessage();
    bool QMessagesArrayEmpty() const { return MessagesA.QSize() == 0; }
    BSReadWriteLock &QReadWriteLock();
protected:
    static const unsigned int uiMaxNumMessagesC;
    BSReadWriteLock MessageRWLock;
    BSTArray<MessageBoxData *, BSTArrayHeapAllocator> MessagesA;
    WARNING_TYPES CurrentWarningContext;
    bool DisabledWarningsA[34];
};

class MessageBoxMenu : public GameMenuBase, public BSTEventSink<MenuModeChangeEvent> {
public:
    class FXMessageBoxMenu : public BSGFxShaderFXTarget {
    public:
        FXMessageBoxMenu(const Scaleform::GFx::Value &arValue);
    private:
        BSGFxShaderFXTarget BGRect_mc;
        BSGFxShaderFXTarget BGRectBlack_mc;
    };
    MessageBoxMenu(const UIMessage &);
    virtual ~MessageBoxMenu();
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual BSEventNotifyControl ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
protected:
    void ShowMessage();
    void OnButtonPress(unsigned int auiButtonIndex);
private:
    MessageBoxData *pCurrMessage;
};
