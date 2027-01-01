#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1412ad030
// MessageMenuManager::MessageMenuManager   messageboxmenu.cpp:53
namespace f4m_1412ad040 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock
{
    volatile uint32_t writerThread;  // 00
    volatile uint32_t lockCount;     // 04
};

BSReadWriteLock* BSReadWriteLock_ctor(BSReadWriteLock* a_lock);        // BSReadWriteLock ctor
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);           // BSTArrayHeapAllocator ctor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                         // BSTArrayBase ctor

class MessageMenuManager;
extern MessageMenuManager* DAT_1458d0ae8;  // the singleton

// src: reasoned name (singleton next to MessageBoxDataPtrArray's functions; lock + array of message boxes)
class MessageMenuManager
{
public:
    MessageMenuManager();

    uint8_t singletonFlag;               // 00
    BSReadWriteLock lock;                // 04
    struct MessageArray
    {
        BSTArrayHeapAllocator allocator; // 00
        BSTArrayBase base;               // 10
    } messages;                          // 10
    uint32_t bufferLength;               // 28
    char buffer[0x22];                   // 2C
};

MessageMenuManager::MessageMenuManager()
{
    DAT_1458d0ae8 = this;
    *BSReadWriteLock_ctor(&lock);  // the original reads the constructed lock back (its fields are volatile)
    BSTArrayHeapAllocator_ctor(&messages.allocator);
    BSTArrayBase_ctor(&messages.base);
    bufferLength = sizeof(buffer);
    char* p = buffer;
    char* end = p + sizeof(buffer);
    for (; p != end; ++p)
        *p = 0;
}
}   // namespace f4m_1412ad040

// @f4 0x1412ada00
// MessageMenuManager::CreateOKMessage   messageboxmenu.cpp:187
namespace f4m_1412ada10 {
// src: PDB 1.10.155
enum WARNING_TYPES
{
	WARNING_TYPE_NONE = 0
};

class IMessageBoxCallback;

// src: PDB 1.10.155
class MessageMenuManager
{
public:
	void CreateOKMessage(const char *apHeaderText, const char *apBodyText, IMessageBoxCallback *apCallback,
						 WARNING_TYPES aWarningContext, bool aEnsureUnique);
};

extern const char DAT_142d1aa70[];

void MessageMenuManager_Create(MessageMenuManager *apManager, const char *apHeaderText, const char *apBodyText,
				   IMessageBoxCallback *apCallback, WARNING_TYPES aWarningContext, const char *apButton1,
				   const char *apButton2, const char *apButton3, const char *apButton4, bool aEnsureUnique);

// src: PDB 1.10.155
void MessageMenuManager::CreateOKMessage(const char *apHeaderText, const char *apBodyText,
										 IMessageBoxCallback *apCallback, WARNING_TYPES aWarningContext,
										 bool aEnsureUnique)
{
	MessageMenuManager_Create(this, apHeaderText, apBodyText, apCallback, aWarningContext, DAT_142d1aa70, nullptr, nullptr,
				  nullptr, aEnsureUnique);
}
}   // namespace f4m_1412ada10

// @f4 0x1412ada50
// MessageMenuManager::CreateYesNoMessage   messageboxmenu.cpp:200
namespace f4m_1412ada60 {
class IMessageBoxCallback;
enum WARNING_TYPES { kWarningDefault = 0 };

class MessageMenuManager {
public:
    void Create(const char* header, const char* body, IMessageBoxCallback* cb, WARNING_TYPES warn,
                const char* btn1, const char* btn2, const char* btn3, const char* btn4, bool flag);
};

extern "C" {
extern const char DAT_142d217c8[];
extern const char DAT_142d217d0[];
}

extern "C" void MessageMenuManager_CreateYesNoMessage(MessageMenuManager* self, const char* header, const char* body,
                              IMessageBoxCallback* cb, WARNING_TYPES warn, bool swapYesNo, bool flag) {
    if (!swapYesNo) {
        self->Create(header, body, cb, warn, DAT_142d217c8, DAT_142d217d0, 0, 0, flag);
    } else {
        self->Create(header, body, cb, warn, DAT_142d217d0, DAT_142d217c8, 0, 0, flag);
    }
}
}   // namespace f4m_1412ada60

// @f4 0x1412adac0
// MessageMenuManager::CanShowMessage   messageboxmenu.cpp:69
namespace f4m_1412adad0 {
struct BSReadWriteLock_1412adad0
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1412adad0
{
    explicit BSAutoWriteLock_1412adad0(BSReadWriteLock_1412adad0* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_1412adad0() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_1412adad0* lock;
};

struct Global_1412adad0
{
    char pad00[0xc5];
    uint8_t flagA;     // 0xc5
    uint8_t flagB;     // 0xc6
};

extern Global_1412adad0* tes_f;
extern void* DAT_1458d0ac8;

struct Table_1412adad0
{
    bool MessageMenuManager_CanShowMessage(int index);

    char pad00[4];
    BSReadWriteLock_1412adad0 lock;   // 0x04
    char pad0c[0x20 - 0xc];
    uint32_t count;                   // 0x20
    char pad24[0x2c - 0x24];
    uint8_t flags[1];                 // 0x2c
};

bool Table_1412adad0::MessageMenuManager_CanShowMessage(int index)
{
    BSAutoWriteLock_1412adad0 guard(&lock);
    Global_1412adad0* g = tes_f;
    if (g && !g->flagA && !g->flagB)
        return true;
    if (DAT_1458d0ac8 && (count < 0x14 || index == 0x1a) && index != 0x22 && !flags[index])
        return true;
    return false;
}
}   // namespace f4m_1412adad0

// @f4 0x1412adba0
// MessageMenuManager::DisableCurrentWarningContext   messageboxmenu.cpp:255
namespace f4m_1412adbb0 {
struct SelectionState {
    uint8_t selectionContext[0x28];
    int32_t activeIndex;
};

extern SelectionState* DAT_1458d0ae8;

struct SelectionFlags {
    uint8_t selectionContext[0x2c];
    bool marked[34];

    void MessageMenuManager_DisableCurrentWarningContext();
};

void SelectionFlags::MessageMenuManager_DisableCurrentWarningContext() {
    const int32_t index = DAT_1458d0ae8->activeIndex;
    if (index != 34) {
        marked[index] = true;
    }
}
}   // namespace f4m_1412adbb0

// @f4 0x1412adbc0
// MessageMenuManager::ShowMessages   messageboxmenu.cpp:230
namespace f4m_1412adbd0 {
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1458d0ac8;
extern "C" void* InterfaceStrings_QLoadingMenu();
extern "C" bool UI_GetMenuOpen(void* a, void* b);
extern "C" void* InterfaceStrings_QMessageBoxMenu();
extern "C" void UIMessageQueue_AddMessage(void* a, void* b, uint32_t c);

extern "C" void MessageMenuManager_ShowMessages(void* self)
{
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x20) == 0) {
        return;
    }
    void* rbx = DAT_1458d0898;
    void* rax = InterfaceStrings_QLoadingMenu();
    if (UI_GetMenuOpen(rbx, rax)) {
        return;
    }
    void* rbx2 = DAT_1458d0ac8;
    void* rax2 = InterfaceStrings_QMessageBoxMenu();
    UIMessageQueue_AddMessage(rbx2, rax2, 1);
}
}   // namespace f4m_1412adbd0

// @f4 0x1412adc20
// MessageMenuManager::GetNextMessage   messageboxmenu.cpp:210
namespace f4m_1412adc30 {
void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);

class QueuedEvent
{
public:
    virtual ~QueuedEvent();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    int32_t type;
};

struct EventArray : BSTArrayHeapAllocator, BSTArrayBase
{
    QueuedEvent* PopBack()
    {
        uint32_t last = size - 1;
        QueuedEvent* item = static_cast<QueuedEvent**>(data)[last];
        size = last;
        return item;
    }
};

struct SpinLockScope
{
    BSSpinLock* lock;
};

struct EventQueue
{
    QueuedEvent* MessageMenuManager_GetNextMessage();

    uint32_t unk00;
    BSSpinLock lock;
    EventArray events;
    uint32_t unk28;
    bool discarded[0x22];
};

// Pops queued events until one whose type is not discarded; discarded ones are deleted.
QueuedEvent* EventQueue::MessageMenuManager_GetNextMessage()
{
    SpinLockScope scope = { &lock };
    BSReadWriteLock_LockForWrite(scope.lock);
    QueuedEvent* item = 0;
    while (!item && events.size != 0) {
        item = events.PopBack();
        if (item) {
            int32_t kind = item->type;
            if (kind != 0x22 && discarded[kind]) {
                delete item;
                item = 0;
            }
        }
    }
    if (scope.lock) {
        BSReadWriteLock_UnlockWrite(scope.lock);
    }
    return item;
}
}   // namespace f4m_1412adc30

// @f4 0x1412addc0
// MessageBoxMenu::~MessageBoxMenu   messageboxmenu.cpp:286
namespace f4m_1412addd0 {
void BSTEventSource_UnregisterSink(char*, char*);
void GameMenuBase_dtor(char*);
extern char DAT_142d189b0[];
extern char DAT_142d8bcf8[];
extern char DAT_142d8bda8[];
extern char DAT_142d8bdf8[];
extern char* DAT_1458d0898;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void MessageBoxMenu_dtor(char* p0)
{
    *reinterpret_cast<char**>(p0) = DAT_142d8bcf8;
    *reinterpret_cast<char**>((p0 + 0x10)) = DAT_142d8bda8;
    *reinterpret_cast<char**>((p0 + 0xE0)) = DAT_142d8bdf8;
    char* v1 = DAT_1458d0898;
    BSTEventSource_UnregisterSink((v1 + 0x70), (p0 + 0xE0));
    *reinterpret_cast<char**>((p0 + 0xE0)) = DAT_142d189b0;
    GameMenuBase_dtor(p0);
}
}   // namespace f4m_1412addd0

// @f4 0x1412ade30
// MessageBoxMenu::MapCodeObjectFunctions   messageboxmenu.cpp:336
namespace f4m_1412ade40 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void MessageBoxMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onButtonPress", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlayFocusSound", 1);
}
}   // namespace f4m_1412ade40

// @f4 0x1412ade70
// MessageBoxMenu::Call   messageboxmenu.cpp:345
namespace f4m_1412ade80 {
// src: PC_PDB_2019 0x1412ade80 (Scaleform::GFx::Value, layout reduced to the fields read)
struct GFxValue_1412ade80 {
    void* pObjectInterface;  // src: reasoned
    uint32_t Type;           // src: reasoned
    uint32_t pad;            // src: reasoned
    uint32_t mValue;         // src: reasoned
};

// src: PC_PDB_2019 0x1412ade80 (Scaleform::GFx::FunctionHandler::Params)
struct Params_1412ade80 {
    void* pRetVal;
    void* pMovie;
    void* pThis;
    void* pArgsWithThisRef;
    GFxValue_1412ade80* pArgs;
    uint32_t ArgCount;
    uint32_t pad;
    uint32_t pUserData;  // src: reasoned (only the low dword is read)
};

extern const char* DAT_1437823e8;
extern uint32_t DAT_143782400;

struct MessageBoxMenu_1412ade80;
void MessageBoxMenu_OnButtonPress(MessageBoxMenu_1412ade80* menu, uint32_t buttonIndex);  // src: PC_PDB_2019 MessageBoxMenu::OnButtonPress
void UIUtils_PlayMenuSound_PreESM(const char* name, uint32_t flags);                      // src: PC_PDB_2019 UIUtils::PlayMenuSound_PreESM

struct MessageBoxMenu_1412ade80 {
    void MessageBoxMenu_Call(const Params_1412ade80& params);
};

// src: PC_PDB_2019 0x1412ade80 (MessageBoxMenu::Call)
void MessageBoxMenu_1412ade80::MessageBoxMenu_Call(const Params_1412ade80& params) {
    switch (params.pUserData) {
    case 0:
        if (params.ArgCount == 1) {
            GFxValue_1412ade80* arg = params.pArgs;
            uint32_t type = arg->Type & 0x8f;
            if (type == 4) {
                MessageBoxMenu_OnButtonPress(this, arg->mValue);
            } else if (type == 3) {
                MessageBoxMenu_OnButtonPress(this, arg->mValue);
            }
        }
        break;
    case 1:
        UIUtils_PlayMenuSound_PreESM(DAT_1437823e8, DAT_143782400);
        break;
    }
}
}   // namespace f4m_1412ade80

// @f4 0x1412aded0
// MessageBoxMenu::ProcessMessage   messageboxmenu.cpp:294
namespace f4m_1412adee0 {
// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// A kind of HUD mode.  src: PC_PDB_2019 (class name)
class HUDModeType;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QMessageMode();
}

// SendHUDMessage::PushHudMode  // src: modding community (Buffout 4 PDB) 0x140ae1ff0
void SendHUDMessage_PushHudMode(const HUDModeType& mode);
// SendHUDMessage::PopHudMode  // src: modding community (Buffout 4 PDB) 0x140ae2030
void SendHUDMessage_PopHudMode(const HUDModeType& mode);

// Keeps the message boxes waiting to be shown.  src: PC_PDB_2019 (class name); layout src: reasoned (the count at +20)
class MessageMenuManager {
public:
    uint8_t pad00[0x20];
    unsigned int count;           // +20: how many messages wait
};
// The message menu manager.  src: PC_PDB_2019 (MessageMenuManager* pinstanceS)
extern MessageMenuManager* DAT_1458d0ae8;
// Whether message boxes are held back.  src: reasoned
extern bool TES_bLoadingMenuOpen;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The message box.  src: PC_PDB_2019 (class name)
class MessageBoxMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound name)
    void ShowMessage();
};

// Handles a message to the message box: opening it, when a message waits and boxes are not held back, sets the HUD's
// message mode and shows the message; closing it shows the next message instead while one waits, or ends the
// message mode.
// src: PC_PDB_2019 0x1412adee0
UI_MESSAGE_RESULTS MessageBoxMenu::ProcessMessage(UIMessage& arMessage)
{
    switch (arMessage.eType) {
    case kMessage_Show:
        if (DAT_1458d0ae8->count == 0 || TES_bLoadingMenuOpen) {
            return kMessageResult_Ignore;
        }
        SendHUDMessage_PushHudMode(HUDMode::QMessageMode());
        ShowMessage();
        return kMessageResult_Handled;
    case kMessage_Hide:
        if (DAT_1458d0ae8->count != 0) {
            ShowMessage();
            return kMessageResult_Ignore;
        }
        SendHUDMessage_PopHudMode(HUDMode::QMessageMode());
        return kMessageResult_Handled;
    default:
        return IMenu::ProcessMessage(arMessage);
    }
}
}   // namespace f4m_1412adee0

// @f4 0x1412adf60
// MessageBoxMenu::ProcessEvent   messageboxmenu.cpp:483
namespace f4m_1412adf70 {
struct MovieInterface;
struct MovieValue;
struct MovieEventSource;

struct MenuObject
{
    MovieInterface* movie;
    uint32_t valueType;
    void* object;
};

struct MessageBoxMenuBase
{
    MenuObject root;
    uint8_t menuState[0xa8];
};

struct MenuInvalidationEvent
{
    uint64_t eventId;
    bool refresh;
};

struct MenuInvalidationSink
{
    const void* dispatch;

    uint32_t MessageBoxMenu_ProcessEvent(const MenuInvalidationEvent& event, MovieEventSource* source);
};

struct MessageBoxMenu
{
    MessageBoxMenuBase menu;
    MenuInvalidationSink sink;
};

bool Value_ObjectInterface_Invoke(MovieInterface* movie, void* object, MovieValue* result,
                   const char* method, const MovieValue* arguments, size_t count,
                   bool displayObject);

uint32_t MenuInvalidationSink::MessageBoxMenu_ProcessEvent(const MenuInvalidationEvent& event, MovieEventSource* source)
{
    if (event.refresh)
    {
        const char* menuAddress = reinterpret_cast<const char*>(this) - offsetof(MessageBoxMenu, sink);
        const MenuObject& root = reinterpret_cast<const MessageBoxMenu*>(menuAddress)->menu.root;
        const bool displayObject = (root.valueType & 0x8f) == 0x0a;
        Value_ObjectInterface_Invoke(root.movie, root.object, 0, "InvalidateMenu", 0, 0, displayObject);
    }
    return 0;
}
}   // namespace f4m_1412adf70

// @f4 0x1412ae710
// nsMessageBoxMenu::MessageDataCompare   messageboxmenu.cpp:38
namespace f4m_1412ae720 {
struct FUN_1412ae720_Item
{
    uint8_t unk00[0x60];
    int32_t order; // 0x60
};

// Reasoned: three-way comparison by order (0x60).
int32_t nsMessageBoxMenu_MessageDataCompare(const FUN_1412ae720_Item* a, const FUN_1412ae720_Item* b)
{
    if (a->order > b->order)
        return 1;
    return b->order > a->order ? -1 : 0;
}
}   // namespace f4m_1412ae720

// @f4 0x1412ae740
// `anonymous namespace'::GetMenuModeMenuNames   messageboxmenu.cpp:393
namespace f4m_1412ae750 {
extern "C" void atexit_f(void(*)());
extern uint32_t DAT_145adc380;
extern uint8_t UseMenuModeIfOpenA_S_f[];
extern uint32_t DAT_145adc370;
extern uint8_t DAT_145adc378[];
extern uint8_t DAT_142c4a948[];
extern uint8_t DAT_142c496c8;
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
extern "C" void BSFixedString_ctor(void* dest, const void* src);
void GetMenuModeMenuNames_2_destroy_UseMenuModeIfOpenA_S();
extern "C" void* InterfaceStrings_QBarterMenu();
extern "C" void* InterfaceStrings_QContainerMenu();
extern "C" void* InterfaceStrings_QExamineMenu();
extern "C" void* InterfaceStrings_QLockpickingMenu();
extern "C" void* InterfaceStrings_QMainMenu();
extern "C" void* InterfaceStrings_QPauseMenu();
extern "C" void* InterfaceStrings_QSPECIALMenu();
extern "C" void* InterfaceStrings_QSleepWaitMenu();
extern "C" void* InterfaceStrings_QTerminalMenu() throw();
extern "C" void* InterfaceStrings_QWorkshopMenu();

void* GetMenuModeMenuNames_f()
{
    uint32_t init = DAT_145adc380;
    void** vftable = (void**)&DAT_142c4a948;
    if ((init & 1) == 0) {
        DAT_145adc380 = init | 1;
        BSTArrayHeapAllocator_ctor(&UseMenuModeIfOpenA_S_f);
        BSTArrayBase_ctor(&DAT_145adc378);
        void* functor[2];
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        BSTArrayBase_InitialReserve(&DAT_145adc378, functor, 10, 8);
        atexit_f(GetMenuModeMenuNames_2_destroy_UseMenuModeIfOpenA_S);
    }
    if (*(uint32_t*)&DAT_145adc378 == 0) {
        void* name;
        uint32_t index;
        void* functor[2];
        void* base;

        name = InterfaceStrings_QBarterMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }

        name = InterfaceStrings_QContainerMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }

        name = InterfaceStrings_QExamineMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }

        name = InterfaceStrings_QLockpickingMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }

        name = InterfaceStrings_QMainMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }

        name = InterfaceStrings_QPauseMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }

        name = InterfaceStrings_QSPECIALMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }

        name = InterfaceStrings_QSleepWaitMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }

        name = InterfaceStrings_QTerminalMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }

        name = InterfaceStrings_QWorkshopMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S_f;
        index = BSTArrayBase_AddUninitialized(&DAT_145adc378, functor, DAT_145adc370, 8);
        functor[0] = (void*)&DAT_142c496c8;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S_f + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor(base, name);
        }
    }
    return &UseMenuModeIfOpenA_S_f;
}
}   // namespace f4m_1412ae750

// @f4 0x1412aeb40
// <lambda_3330387d58c7890a287dfbf1a4aa1090>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412aeb50 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3330387d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412aeb50

// @f4 0x1412aebc0
// <lambda_2d7773e03b738bb82f449fe4d727e3c1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412aebd0 {
struct Entry;
struct EntryTable;

struct Registry
{
    uint8_t registryState[0x200];
    EntryTable* GetTable()
    {
        return reinterpret_cast<EntryTable*>(this + 1);
    }
};

extern Registry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(EntryTable* table, Entry* entry, uint32_t key);

bool lambda_2d7773e0_op_call(const uint32_t* key, Entry* const* entry)
{
    Entry* value = *entry;
    if (value)
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->GetTable(), value, *key);
    return false;
}
}   // namespace f4m_1412aebd0

// @f4 0x1412aec50
// <lambda_5d3e0a15dfd133cff16f46168b944bcf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412aec60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5d3e0a15_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412aec60

// @f4 0x1412aeca0
// <lambda_5d3e0a15dfd133cff16f46168b944bcf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412aecb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5d3e0a15(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412aecb0

// @f4 0x1412aed20
// <lambda_148d110e9074cd1b0ed1232c73e701b6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412aed30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_148d110e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412aed30

// @f4 0x1412aed40
// <lambda_148d110e9074cd1b0ed1232c73e701b6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412aed50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_148d110e(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412aed50

// @f4 0x1412aee90
// ClearArray<MessageBoxData,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1412aeea0 {
// ClearArray_f: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void ClearArray_f(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_f(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1412aeea0

// @f4 0x1412aef50
// FindFirstGreaterEqualSorted<MessageBoxData *,int __cdecl(MessageBoxData const *,MessageBoxData const *),BSTArrayHeapAllocator,MessageBoxData *>   bstarrayalg.inl:262
namespace f4m_1412aef60 {
// addr: 0x140cf51f0
// src: Fallout 4 PC_PDB_2019 0x140cf51f0 (FindFirstGreaterEqualSorted, BGSSaveLoadFileEntry pointer array with a comparison function)

class BGSSaveLoadFileEntry;

struct BSTArray_140cf51f0 {
    BGSSaveLoadFileEntry** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    BGSSaveLoadFileEntry* const& operator[](uint32_t auiIndex) const { return data[auiIndex]; }
};

// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_f(const BSTArray_140cf51f0& arArray, BGSSaveLoadFileEntry* const& arValue,
                           int (&arFunctor)(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*))
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace f4m_1412aef60

// @f4 0x1412aeff0
// FindFirstGreaterEqualSorted<MessageBoxData *,int __cdecl(MessageBoxData const *,MessageBoxData const *),BSTArrayHeapAllocator,MessageBoxData *>   bstarrayalg.inl:210
namespace f4m_1412af000 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadFileEntry;
typedef int CompareSaveEntries(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

// src: PC_PDB_2019 0x1412af000
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted_1412af000(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted_1412af000<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
    BGSSaveLoadFileEntry* const& arValue, CompareSaveEntries& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1412af000

// @f4 0x1412af090
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<MessageBoxData> >   bstarray.h:676
namespace f4m_1412af0a0 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1412af0a0

// @f4 0x1412af0f0
// SortedInsert<MessageBoxData *,int __cdecl(MessageBoxData const *,MessageBoxData const *),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_1412af100 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_1412af100

// @f4 0x1412af130
// BSGFxObject::make_unique_ptr<MessageBoxMenu::FXMessageBoxMenu,BSGFxShaderFXTarget,Scaleform::GFx::Value>   bsgfxobject.h:73
namespace f4m_1412af140 {
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a3, bool a4);
extern "C" void* MessageBoxMenu_FXMessageBoxMenu_ctor(void* object, void* arg2);
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// A reference-counted object.  src: reasoned name
struct RefObject
{
    void (**m_pVtable)(void* self, int flags);  // 0x00
};

// A pointer that owns a reference.  src: reasoned name
struct RefPtr
{
    RefObject* m_pObject;

    RefPtr(RefObject* p = NULL) : m_pObject(p) {}

    RefPtr& operator=(const RefPtr& rhs)
    {
        if (this != &rhs)
        {
            RefObject* p = rhs.m_pObject;
            if (p != m_pObject)
            {
                if (m_pObject)
                    m_pObject->m_pVtable[0](m_pObject, 1);
                m_pObject = p;
            }
        }
        else
        {
            if (rhs.m_pObject)
                rhs.m_pObject->m_pVtable[0](rhs.m_pObject, 1);
        }
        return *this;
    }
};

// src: reasoned name — creates the object and stores it in the pointer.
void BSGFxObject_make_unique_ptr(RefPtr* self, void* arg2)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    RefObject* object = (RefObject*)MemoryManager_Allocate(DAT_1438cc980, 0x210, 0, false);
    if (object)
        object = (RefObject*)MessageBoxMenu_FXMessageBoxMenu_ctor(object, arg2);
    else
        object = NULL;

    RefPtr temp(object);
    *self = temp;
}
}   // namespace f4m_1412af140

// @f4 0x1412af1f0
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::BSTArray<MessageBoxData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412af200 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412af200

// @f4 0x1412af2b0
// TMenuFactory<MessageBoxMenu,&g_pMessageBoxMenuNameA>::TMenuFactory<MessageBoxMenu,&g_pMessageBoxMenuNameA>   tmenufactory.h:39
namespace f4m_1412af2c0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the MessageBoxMenu creator with the UI, creating the UI on first use.  src: STRING "MessageBoxMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "MessageBoxMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_1412af2c0

// @f4 0x1412af310
// MessageBoxData::MessageBoxData   uimessagedata.h:169
namespace f4m_1412af320 {
extern const char DAT_142c4bb83[];
struct BSStringT_1412af320;
void BSStringT_Set(BSStringT_1412af320* text, const char* source, unsigned int maxLen) throw();
struct BSStringT_1412af320 {
    BSStringT_1412af320() throw() {}
    BSStringT_1412af320(const BSStringT_1412af320* source) throw() : pString(0), sLen(0) { BSStringT_Set(this, source->pString ? source->pString : DAT_142c4bb83, 0); }
    char* pString;      // 0x00
    uint32_t sLen;      // 0x08
};

class UIDataBase_FUN_1420502b0
{
public:
    UIDataBase_FUN_1420502b0() throw();
    virtual ~UIDataBase_FUN_1420502b0() throw();
    uint8_t pad[0x10];
};

struct ButtonList_1412af320 {
    void* data;
    uint64_t pad[2];
    void BSTArray_ctor_2(const ButtonList_1412af320* other) throw();
};

struct RefObject_1412af320 {
    uint32_t pad[2];
    volatile long refCount;     // 0x08
};

struct SmartRef_1412af320 {
    RefObject_1412af320* object;
};

class MessageBoxData : public UIDataBase_FUN_1420502b0
{
public:
    MessageBoxData(const BSStringT_1412af320* title, const BSStringT_1412af320* message, const ButtonList_1412af320* buttons,
        const SmartRef_1412af320& callback, int a, int b, uint8_t c, uint8_t d) throw();
    virtual ~MessageBoxData() throw();

    BSStringT_1412af320 title;      // 0x18
    BSStringT_1412af320 message;    // 0x28
    ButtonList_1412af320 buttons;   // 0x38
    int a;                          // 0x50
    SmartRef_1412af320 callback;    // 0x58
    int b;                          // 0x60
    uint8_t c;                      // 0x64
    uint8_t d;                      // 0x65
};

MessageBoxData::MessageBoxData(const BSStringT_1412af320* titleText, const BSStringT_1412af320* messageText,
    const ButtonList_1412af320* buttonList, const SmartRef_1412af320& cb, int aa, int bb, uint8_t cc, uint8_t dd) throw()
    : title(titleText), message(messageText)
{
    buttons.BSTArray_ctor_2(buttonList);
    a = aa;
    callback.object = cb.object;
    if (cb.object)
        _InterlockedIncrement(&cb.object->refCount);
    b = bb;
    c = cc;
    d = dd;
}
}   // namespace f4m_1412af320

// @f4 0x1412af3f0
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::~BSTArray<MessageBoxData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412af400 {
void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// A BSTArray whose elements need no destruction.
struct Array_1412af400 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor();
};

// Destructor: frees the storage.
void Array_1412af400::BSTArray_dtor()
{
    if (data)
    {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1412af400

// @f4 0x1412af480
// MessageBoxMenu::FXMessageBoxMenu::~FXMessageBoxMenu
namespace f4m_1412af490 {
struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

void MessageBoxMenu_FXMessageBoxMenu_dtor(Object* apThis)
{
	BSGFxShaderFXTarget_dtor(&apThis->k160);
	BSGFxShaderFXTarget_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
}
}   // namespace f4m_1412af490

// @f4 0x1412af4b0
// MessageBoxData::~MessageBoxData
namespace f4m_1412af4c0 {
extern const unsigned char DAT_142c9c110[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern void BSTArray_dtor_2(void* array);                                      // BSTArray<BSStringT>::~BSTArray  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);                // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* buffer, void* ptr, bool zero);               // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void UIMessage_dtor(void* thisPtr);                                    // UIMessage::~UIMessage  // src: PDB 1.10.155

struct IMessageBoxCallback {
    virtual void Destroy(unsigned int flags);
    volatile long refCount;
};

template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

struct BSString {
    char* pString;
    uint16_t length;
    uint16_t maxLength;
};

struct MessageBoxData {
    const void* vtable;                                                      // 0x00
    char pad08[0x10];                                                        // 0x08
    BSString strHeaderText;                                                  // 0x18
    BSString strBodyText;                                                    // 0x28
    char kButtonText[0x18];                                                  // 0x38
    uint32_t warningContext;                                                 // 0x50
    BSTSmartPointer<IMessageBoxCallback> pCallback;                          // 0x58
};

// MessageBoxData::~MessageBoxData  // src: PDB 1.10.155
void MessageBoxData_dtor(MessageBoxData* thisPtr)
{
    IMessageBoxCallback* callback = thisPtr->pCallback.pPtr;
    if (callback != nullptr && _InterlockedDecrement(&callback->refCount) == 0) {
        callback->Destroy(1);
    }

    BSTArray_dtor_2(&thisPtr->kButtonText);

    char* bodyString = thisPtr->strBodyText.pString;
    if (bodyString != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, bodyString, false);
        thisPtr->strBodyText.pString = nullptr;
    }

    char* headerString = thisPtr->strHeaderText.pString;
    if (headerString != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, headerString, false);
        thisPtr->strHeaderText.pString = nullptr;
    }

    thisPtr->vtable = DAT_142c9c110;
    UIMessage_dtor(thisPtr);
}
}   // namespace f4m_1412af4c0

// @f4 0x1412af580
// BSTSmartPointer<IMessageBoxCallback,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1412af590 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1412af590 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1412af590 {
    RefCounted1412af590* object;

    SmartPointer1412af590* BSTSmartPointer_op_assign(const SmartPointer1412af590& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1412af590* SmartPointer1412af590::BSTSmartPointer_op_assign(const SmartPointer1412af590& other)
{
    RefCounted1412af590* newObject = other.object;
    RefCounted1412af590* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1412af590

// @f4 0x1412af640
// BSContainer::ArrayElementDeleter<MessageBoxData>::operator()   bstarrayalg.h:114
namespace f4m_1412af650 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1412af650

// @f4 0x1412af690
// MessageBoxMenu::FXMessageBoxMenu::`scalar deleting destructor'
namespace f4m_1412af6a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

Object* MessageBoxMenu_FXMessageBoxMenu_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->k160);
	BSGFxShaderFXTarget_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1412af6a0

// @f4 0x1412af700
// MessageBoxData::`scalar deleting destructor'
namespace f4m_1412af710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MessageBoxData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MessageBoxData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MessageBoxData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412af710

// @f4 0x1412af760
// MessageBoxMenu::`scalar deleting destructor'
namespace f4m_1412af770 {
extern "C" void MessageBoxMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *MessageBoxMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::MessageBoxMenu_scalar_deleting_destructor(unsigned int flag)
{
    MessageBoxMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1412af770

// @f4 0x1412af7b0
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412af7c0 {
struct MessageBoxData;  // MessageBoxData

// BSTArray<MessageBoxData*, BSTArrayHeapAllocator>
struct MessageBoxDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MessageBoxDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412af7c0

// @f4 0x1412af880
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1412af890 {
struct PtrArray_1412af890 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(PtrArray_1412af890* array, uint32_t index, void** value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, array->capacity, index, sizeof(void*));
    if (inserted)
        new (&((void**)array->data)[index]) (void*)(*value);
    return inserted;
}
}   // namespace f4m_1412af890

// @f4 0x1412af8f0
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1412af900 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1412af900

// @f4 0x142ace870
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ace880 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ace880

// @f4 0x142ace8a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ace8b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ace8b0

// @f4 0x142ace8b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ace8c0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ace8c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ace8c0

// @f4 0x142ace900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ace910 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ace910

// @f4 0x142ace910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ace920 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ace920

// @f4 0x142ace920
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ace930 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ace930

// @f4 0x142ace930
// `dynamic initializer for 'g_MessageBoxMenuFactory''   messageboxmenu.cpp:27
namespace f4m_142ace940 {
struct MenuRegistry_142ace940;

extern MenuRegistry_142ace940* DAT_1458d0898;
extern char DAT_145a66dd0;

MenuRegistry_142ace940* UI_ctor(void* source);
void TMenuFactory_CreateMenu();
void UI_RegisterMenu(MenuRegistry_142ace940* registry, const char* name, void (*creator)(), void* arg);

// Registers the "MessageBoxMenu" creator with the lazily fetched registry.
void init_g_MessageBoxMenuFactory()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "MessageBoxMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ace940

// @f4 0x142bf51c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf51d0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bf51d0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf51d0

// @f4 0x142bf5220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf5230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf5230

// @f4 0x142bf5230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf5240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf5240

// @f4 0x142bf5240
// ``anonymous namespace'::GetMenuModeMenuNames'::`2'::`dynamic atexit destructor for 'UseMenuModeIfOpenA_S''
namespace f4m_142bf5250 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void* UseMenuModeIfOpenA_S_f;
extern "C" uint32_t DAT_145adc378;

extern "C" void GetMenuModeMenuNames_2_destroy_UseMenuModeIfOpenA_S()
{
    void* data = UseMenuModeIfOpenA_S_f;
    if (data != nullptr) {
        uint32_t size = DAT_145adc378;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&UseMenuModeIfOpenA_S_f)->Deallocate();
        DAT_145adc378 = 0;
    }
    BSTArrayBase_dtor(&DAT_145adc378);
    BSTArrayHeapAllocator_dtor(&UseMenuModeIfOpenA_S_f);
}
}   // namespace f4m_142bf5250
