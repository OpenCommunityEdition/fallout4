#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140b7a780
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140b7a790 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140b7a790

// @f4 0x140b7a7a0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140b7a7b0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140b7a7b0

// @f4 0x140b7a7e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140b7a7f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140b7a7f0

// @f4 0x140b7a7f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b7a800 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b7a800

// @f4 0x140b7a840
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b7a850 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(AssetRegistry* registry, Asset* asset);

bool lambda_4b841932_op_call(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kindStep = 0x10000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (((kind - kindStep) & ~kindStep) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_140b7a850

// @f4 0x140b7abe0
// MultiActivateManager::ProcessEvent   multiactivatemenu.cpp:119
namespace f4m_140b7abf0 {
class BSFixedString;

// src: modding community (UI: the menu manager; UI_GetMenuOpen is UI::GetMenuOpen)
class UI {
public:
    bool UI_GetMenuOpen(const BSFixedString& menu);
};

extern UI* DAT_1458d0898;  // the UI singleton (modding community: UI::GetSingleton)

// src: modding community (UIMessageQueue; UIMessageQueue_AddMessage is AddMessage)
class UIMessageQueue {
public:
    void UIMessageQueue_AddMessage(const BSFixedString& menu, uint32_t type);
};

extern UIMessageQueue* DAT_1458d0ac8;  // the UI message queue (modding community: UIMessageQueue::GetSingleton)

// src: reasoned layout from this function: the menu event (the menu's name first)
struct MultiActivateMenuEvent {
    const void* menuName;   // 00 (a BSFixedString)
};

class MultiActivateManager;
const BSFixedString& InterfaceStrings_QMultiActivateMenu();                 // the multi-activate menu's name
bool nsMultiActivateMenu_CanShowMenu();                                 // whether the menu stays up
void MultiActivateManager_ClearButtons(MultiActivateManager* manager);    // clears the manager's choices

// src: RTTI (slot 1 of MultiActivateManager's vtable, its event sink); the function's name is not known. For an
// event about another menu, unless the menu stays up, clears the choices and hides the open multi-activate menu
// (message 3). Continues the event chain (0).
uint32_t MultiActivateManager_ProcessEvent(MultiActivateManager* manager, const MultiActivateMenuEvent* event)
{
    if (event->menuName != *reinterpret_cast<const void* const*>(&InterfaceStrings_QMultiActivateMenu()) && !nsMultiActivateMenu_CanShowMenu()) {
        MultiActivateManager_ClearButtons(manager);
        UI* ui = DAT_1458d0898;
        if (ui->UI_GetMenuOpen(InterfaceStrings_QMultiActivateMenu())) {
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->UIMessageQueue_AddMessage(InterfaceStrings_QMultiActivateMenu(), 3);
        }
    }
    return 0;
}
}   // namespace f4m_140b7abf0

// @f4 0x140b7b550
// MultiActivateManager::ButtonInfo::ButtonInfo   multiactivatemenu.cpp:52
namespace f4m_140b7b560 {
struct BSStringT
{
    char* data;
    uint16_t length;
    uint16_t maxLength;

    void BSStringT_Set(const char* text, uint32_t size);
};

struct NamedEntry
{
    BSStringT name;
    void* unk10;
    uint32_t unk18;
    bool unk1C;

    NamedEntry* MultiActivateManager_ButtonInfo_ctor();
};

NamedEntry* NamedEntry::MultiActivateManager_ButtonInfo_ctor()
{
    name.data = 0;
    name.length = 0;
    name.maxLength = 0;
    name.BSStringT_Set("", 0);
    unk10 = 0;
    unk18 = 4;
    unk1C = true;
    return this;
}
}   // namespace f4m_140b7b560

// @f4 0x140b7b5a0
// MultiActivateManager::ButtonInfo::ButtonInfo   multiactivatemenu.cpp:61
namespace f4m_140b7b5b0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The empty string.  src: reasoned (.rdata)
extern const char DAT_142c4bb83[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) { BSStringT_Set(DAT_142c4bb83, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void BSStringT_Set(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace MultiActivateManager {
enum BUTTON_INDEX {
};
}

namespace MultiActivateManager {
// One button of a choice between several activations.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ButtonInfo {
public:
    ButtonInfo(BUTTON_INDEX index);

    BSStringT text;
    void* activation;
    BUTTON_INDEX index;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
ButtonInfo::ButtonInfo(BUTTON_INDEX index) : activation(0), index(index), enabled(true)
{
}
}
}   // namespace f4m_140b7b5b0

// @f4 0x140b7b5f0
// MultiActivateManager::ButtonInfo::operator==   multiactivatemenu.cpp:66
namespace f4m_140b7b600 {
extern const char DAT_142c4bb83[];
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

struct MultiActivateManager {
    struct ButtonInfo {
        const char* TextStr_ptr;
        uint8_t pad08[8];
        void* spCallbackObj;
        uint32_t eButtonIndex;
        bool IsEnabled;
        uint8_t pad1D[3];

        bool operator==(ButtonInfo const& aOther) const;
    };
};

// src: PC_PDB_2019 0x140b7b600
bool MultiActivateManager::ButtonInfo::operator==(ButtonInfo const& aOther) const
{
    if (eButtonIndex == aOther.eButtonIndex)
    {
        const char* otherText = aOther.TextStr_ptr;
        const char* emptyText = DAT_142c4bb83;
        if (otherText)
            emptyText = otherText;

        const char* thisText = TextStr_ptr;
        const char* cmpText = DAT_142c4bb83;
        if (thisText)
            cmpText = thisText;

        int cmpResult = 0;
        if (emptyText)
            cmpResult = _stricmp(cmpText, emptyText);
        else if (thisText)
            cmpResult = 1;

        if (cmpResult == 0)
        {
            if (IsEnabled == aOther.IsEnabled)
            {
                if (spCallbackObj == aOther.spCallbackObj)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140b7b600

// @f4 0x140b7b680
// MultiActivateManager::CopyOutButtonDataArray   multiactivatemenu.cpp:252
namespace f4m_140b7b690 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b7b690 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b7b690* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b7b690* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b7b690 {
    explicit ReadLockGuard140b7b690(ReadWriteLock140b7b690* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b7b690() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b7b690* lock;
};

struct Collection140b7b690 {
    char pad00[0x14];
    ReadWriteLock140b7b690 lock;  // 14
    char pad1c[0x1c];
    char items[0x20];             // 38

    void MultiActivateManager_CopyOutButtonDataArray(void* argument);
};
// Work on the items with `argument`.
void BSTArray_CopyTo(void* items, void* argument) throw();

// Run BSTArray_CopyTo on the items under the read lock.
void Collection140b7b690::MultiActivateManager_CopyOutButtonDataArray(void* argument)
{
    ReadLockGuard140b7b690 guard(&lock);
    BSTArray_CopyTo(items, argument);
}
}   // namespace f4m_140b7b690

// @f4 0x140b7b940
// MultiActivateMenu::~MultiActivateMenu   multiactivatemenu.cpp:290
namespace f4m_140b7b950 {
extern uint8_t DAT_142d20fc8;
extern uint8_t DAT_142d21078;
extern void* DAT_1459da210;
extern void* DAT_1459da218;

void ControlMap_PopInputContext(void* object, int index);
void SendHUDMessage_PopHudMode(void* object);
void PlayerControls_SetCameraAutoRotation(void* object, float a, float b);
void GameMenuBase_dtor(void* object);

void* HUDMode_QDialogueMode();

struct Object_140b7b950
{
    void* codeFunctionHandlerVtable;
    uint64_t unk08;
    void* inputEventUserVtable;
};

void MultiActivateMenu_dtor(Object_140b7b950* self)
{
    self->codeFunctionHandlerVtable = &DAT_142d20fc8;
    self->inputEventUserVtable = &DAT_142d21078;

    void* global210 = DAT_1459da210;
    if (global210 != 0)
        ControlMap_PopInputContext(global210, 0xf);

    void* created = HUDMode_QDialogueMode();
    SendHUDMessage_PopHudMode(created);

    void* global218 = DAT_1459da218;
    if (global218 != 0)
        PlayerControls_SetCameraAutoRotation(global218, 0.0f, 0.0f);

    return GameMenuBase_dtor(self);
}
}   // namespace f4m_140b7b950

// @f4 0x140b7b9b0
// MultiActivateMenu::ProcessMessage   multiactivatemenu.cpp:305
namespace f4m_140b7b9c0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    void* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Reshow = 2,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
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

// Keeps the choices of an object with several activations.  src: PC_PDB_2019 (class name)
class MultiActivateManager {
public:
    // src: PC_PDB_2019 (bound name)
    void SetButtonData(Scaleform::GFx::Value& menuObj) const;
};
// The multi-activate manager.  src: PC_PDB_2019 (MultiActivateManager* pinstanceS)
extern MultiActivateManager* DAT_145a65b00;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The menu of an object's several activations.  src: PC_PDB_2019 (class name)
class MultiActivateMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// Handles a message to the multi-activate menu: opening or reopening it fills its buttons from the manager; other
// messages go to the base menu.
// src: PC_PDB_2019 0x140b7b9c0
UI_MESSAGE_RESULTS MultiActivateMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
    case kMessage_Reshow:
        if (menuObj.IsDisplayObject()) {
            DAT_145a65b00->SetButtonData(menuObj);
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace f4m_140b7b9c0

// @f4 0x140b7ba00
// MultiActivateMenu::MapCodeObjectFunctions   multiactivatemenu.cpp:326
namespace f4m_140b7ba10 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void MultiActivateMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "registerObjects", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onButtonRelease", 1);
}
}   // namespace f4m_140b7ba10

// @f4 0x140b7ba40
// MultiActivateMenu::Call   multiactivatemenu.cpp:335
namespace f4m_140b7ba50 {
struct ActivationArgument_140b7ba50 {
    char unknown0[8];
    unsigned type;
    char unknown1[4];
    unsigned integer;
};

struct ActivationRequest_140b7ba50 {
    char unknown0[0x20];
    const ActivationArgument_140b7ba50* argument;
    unsigned argumentCount;
    char unknown1[4];
    unsigned command;
};

struct MultiActivateMenu;
extern MultiActivateMenu* DAT_145a65b00;
void MultiActivateManager_OnButtonRelease(MultiActivateMenu*, unsigned);

struct MultiActivateMenu {
    void MultiActivateMenu_Call(const ActivationRequest_140b7ba50& request);
};

void MultiActivateMenu::MultiActivateMenu_Call(const ActivationRequest_140b7ba50& request)
{
    switch (request.command) {
    case 1:
        if (request.argumentCount == 1 && (request.argument->type & 0x8f) == 4) {
            MultiActivateManager_OnButtonRelease(DAT_145a65b00, request.argument->integer);
        }
        break;
    }
}
}   // namespace f4m_140b7ba50

// @f4 0x140b7ba80
// MultiActivateMenu::ShouldHandleEvent   multiactivatemenu.cpp:368
namespace f4m_140b7ba90 {
struct Entry {
    char pad[0x10];
    int kind;
};
struct Owner;
struct Manager;

extern Manager* DAT_145a5f668;
bool BSInputDeviceManager_QUsingGamepad(Manager* m);
bool IMenu_ShouldHandleEvent(Owner* o, Entry* e);

bool MultiActivateMenu_ShouldHandleEvent(Owner* self, Entry* e) {
    if (e->kind != 2 || BSInputDeviceManager_QUsingGamepad(DAT_145a5f668)) {
        if (!IMenu_ShouldHandleEvent(self, e))
            return false;
    }
    return true;
}
}   // namespace f4m_140b7ba90

// @f4 0x140b7bae0
// MultiActivateMenu::HandleEvent   multiactivatemenu.cpp:377
namespace f4m_140b7baf0 {
class CursorMoveEvent
{
public:
    char inputEventData[0x24];
    mutable int handled;
    char cursorEventData[0x10];
    int x;
    int y;
};

class PlayerControls
{
public:
    void SetCameraAutoRotation(float horizontal, float vertical);
};

class MultiActivateMenu
{
public:
    virtual void HandleEvent(const CursorMoveEvent* event);
};

extern SettingT<INISettingCollection> bUseDialogueCursor;
extern SettingT<INISettingCollection> fDialogueScreenDivider;
extern SettingT<INISettingCollection> fDialogueScreenBottomDivider;
extern SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed;
extern unsigned int DAT_146541f70; // Screen width.
extern unsigned int DAT_146541f74; // Screen height.
extern PlayerControls* DAT_1459da218;

// src: PC_PDB_2019 (shared symbol map)
void MultiActivateMenu::HandleEvent(const CursorMoveEvent* event)
{
    if (bUseDialogueCursor.uValue.b) {
        const unsigned int width = DAT_146541f70;
        const int sideBorder = static_cast<int>(width * fDialogueScreenDivider.uValue.f);
        const int x = event->x;
        float horizontal;
        if (x <= sideBorder) {
            horizontal = static_cast<float>(sideBorder - x) / static_cast<float>(sideBorder) * -1.0f;
        } else if (x >= static_cast<int>(width) - sideBorder) {
            horizontal = static_cast<float>(x - static_cast<int>(width) + sideBorder) / static_cast<float>(sideBorder);
        } else {
            horizontal = 0.0f;
        }

        const float horizontalSpeed = fDialogueMaxCursorLookSpeed.uValue.f * horizontal;
        const unsigned int height = DAT_146541f74;
        const int topBorder = static_cast<int>(height * fDialogueScreenDivider.uValue.f);
        const int bottomBorder = static_cast<int>(height * fDialogueScreenBottomDivider.uValue.f);
        float vertical;
        const int y = event->y;
        if (y <= topBorder) {
            vertical = static_cast<float>(topBorder - y) / static_cast<float>(topBorder);
        } else if (y >= static_cast<int>(height) - bottomBorder) {
            vertical = static_cast<float>(y - static_cast<int>(height) + bottomBorder) / static_cast<float>(bottomBorder) * -1.0f;
        } else {
            vertical = 0.0f;
        }
        DAT_1459da218->SetCameraAutoRotation(horizontalSpeed, fDialogueMaxCursorLookSpeed.uValue.f * vertical);
    } else {
        DAT_1459da218->SetCameraAutoRotation(0.0f, 0.0f);
    }
    event->handled = 1;
}
}   // namespace f4m_140b7baf0

// @f4 0x140b7bc70
// nsMultiActivateMenu::CanShowMenu   multiactivatemenu.cpp:82
namespace f4m_140b7bc80 {
extern "C" void* DAT_1458d0898;
extern "C" void* InterfaceStrings_QDialogueMenu();
extern "C" void* InterfaceStrings_QVATSMenu();
extern "C" bool UI_GetMenuOpen(void* a, void* b);

struct Cls_1458d0898 {
    uint8_t unk00[0x1e0];
    uint32_t count1e0;
};

extern "C" bool nsMultiActivateMenu_CanShowMenu()
{
    Cls_1458d0898* obj = static_cast<Cls_1458d0898*>(DAT_1458d0898);
    if (!UI_GetMenuOpen(obj, InterfaceStrings_QDialogueMenu())) {
        obj = static_cast<Cls_1458d0898*>(DAT_1458d0898);
        if (!UI_GetMenuOpen(obj, InterfaceStrings_QVATSMenu())) {
            obj = static_cast<Cls_1458d0898*>(DAT_1458d0898);
            if (obj->count1e0 <= 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140b7bc80

// @f4 0x140b7bcf0
// <lambda_23f757a23e1a62f5eb9ff63cf067769b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b7bd00 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_23f757a2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b7bd00

// @f4 0x140b7bd70
// <lambda_27d1fb0e147496e6ea5d585a2e67df9d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b7bd80 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_27d1fb0e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b7bd80

// @f4 0x140b7be00
// <lambda_cd6cdcbe2f802328a58716c201a29bcd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b7be10 {
struct Item_140b7be10
{
    uint8_t  unk00[0x0C];
    volatile uint32_t flags; // 0x0C, bits 28-30: state
};

struct Manager_140b7be10
{
    uint8_t unk000[0x100];
    uint8_t queue[1]; // 0x100
};

extern Manager_140b7be10* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* queue, Item_140b7be10* item);

struct Visitor_140b7be10
{
    bool lambda_cd6cdcbe_op_call(Item_140b7be10* const& item);
};

// Queues items in state 1 or 2; always asks to continue.
bool Visitor_140b7be10::lambda_cd6cdcbe_op_call(Item_140b7be10* const& item)
{
    Item_140b7be10* current = item;
    Manager_140b7be10* manager = DAT_1438ccfd0;
    uint32_t state = current->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->queue, current);
        current->flags; // read again and dropped in the original
    }
    return true;
}
}   // namespace f4m_140b7be10

// @f4 0x140b7be50
// <lambda_cd6cdcbe2f802328a58716c201a29bcd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b7be60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cd6cdcbe(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b7be60

// @f4 0x140b7bed0
// <lambda_a3ddd793ef92d4d77a415a40a45cc397>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b7bee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a3ddd793_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b7bee0

// @f4 0x140b7bef0
// <lambda_a3ddd793ef92d4d77a415a40a45cc397>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b7bf00 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_a3ddd793(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b7bf00

// @f4 0x140b7bf70
// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add<ActivateChoiceListener *>   bstarray.inl:629
namespace f4m_140b7bf80 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140b7bf80

// @f4 0x140b7bfe0
// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add<CompanionListener *>   bstarray.inl:629
namespace f4m_140b7bff0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_2(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140b7bff0

// @f4 0x140b7c050
// UIUtils::ArraysEqual<BSTSmallArray<MultiActivateManager::ButtonInfo,4>,BSTSmallArray<MultiActivateManager::ButtonInfo,4> >   uiutils.h:86
namespace f4m_140b7c060 {
extern "C" char DAT_142c4bb83;
extern "C" int (*imp_stricmp)(const char*, const char*);

struct ButtonInfo_140b7c060
{
    const char* name;                      
    uint64_t unk08;                        
    uint64_t unk10;                        
    uint32_t unk18;                        
    uint8_t unk1c;                         
};

struct ButtonArray_140b7c060
{
    uint32_t flags;                        
    uint32_t unk04;                        
    union
    {
        ButtonInfo_140b7c060* heapItems;            
        ButtonInfo_140b7c060 inlineItems[4];        
    };                                     
    uint32_t count;                        

    __forceinline const ButtonInfo_140b7c060* data_140b7c060() const
    {
        if (flags & 0x80000000u)
            return inlineItems;
        return heapItems;
    }
};

bool UIUtils_ArraysEqual(const ButtonArray_140b7c060* lhs, const ButtonArray_140b7c060* rhs)
{
    uint32_t rightCount = rhs->count;
    bool equal = lhs->count == rightCount;
    uint32_t index = 0;

    while (equal && index < lhs->count)
    {
        const ButtonInfo_140b7c060* rhsData = rhs->data_140b7c060();
        const ButtonInfo_140b7c060* lhsData = lhs->data_140b7c060();
        const ButtonInfo_140b7c060* rhsItem = rhsData + index;
        const ButtonInfo_140b7c060* lhsItem = lhsData + index;

        if (lhsItem->unk18 == rhsItem->unk18)
        {
            const char* rhsText = rhsItem->name ? rhsItem->name : "";
            const char* lhsText = lhsItem->name ? lhsItem->name : "";

            if (rhsText)
            {
                if ((*imp_stricmp)(lhsText, rhsText) != 0)
                    goto mismatch_140b7c060;
            }
            else
            {
                if (lhsItem->name != 0)
                    goto mismatch_140b7c060;
            }

            if (lhsItem->unk1c == rhsItem->unk1c && lhsItem->unk10 == rhsItem->unk10)
            {
                equal = true;
                goto next_140b7c060;
            }
        }

    mismatch_140b7c060:
        equal = false;

    next_140b7c060:
        ++index;
    }

    return equal;
}
}   // namespace f4m_140b7c060

// @f4 0x140b7c260
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::CopyTo<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >   bstarray.inl:166
namespace f4m_140b7c270 {
// src: PC_PDB_2019 0x140b7c270

// A reference-counted object; the last release deletes it.
class NiRefObject {
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
};

class DynamicMemoryManagementPol {
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy {
public:
    bool Set(const CharT* apString, unsigned __int64 auiLength);
    const CharT* c_str() const { return pString ? pString : ""; }
    BSStringT& operator=(const BSStringT& arString) {
        Set(arString.c_str(), 0);
        return *this;
    }

    CharT* pString;
    unsigned short usLength;
    unsigned short usMaxLength;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& arPointer) {
        if (arPointer.pObject != pObject) {
            T* pOld = pObject;
            T* pNew = arPointer.pObject;
            if (pNew) _InterlockedIncrement((long*)&pNew->m_uiRefCount);
            pObject = pNew;
            if (pOld && !_InterlockedDecrement((long*)&pOld->m_uiRefCount)) delete pOld;
        }
        return *this;
    }

    T* pObject;
};

namespace MultiActivateManager {
    struct ButtonInfo {
        BSStringT<char, -1, DynamicMemoryManagementPol> sText;
        NiPointer<NiRefObject> spObject;
        unsigned int uiIndex;
        bool bEnabled;
    };
}

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return bLocal ? (void*)LocalBuffer : pHeapBuffer; }
    const void* QBuffer() const { return bLocal ? (const void*)LocalBuffer : pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;

    const_iterator begin() const { if (!size) return 0; return (const T*)this->QBuffer(); }
    const_iterator end() const { if (!size) return 0; return (const T*)this->QBuffer() + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->QBuffer())[auiIndex]; }

    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDestArray) const;
};

template <class T, class Allocator>
template <class T2, class A2>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<T2, A2>& arDestArray) const {
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t i = 0;
        for (const T& arItem : *this)
            arDestArray[i++] = arItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.uiCapacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<A2>(&arDestArray), uiCapacity, size, sizeof(T2))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t i = 0;
            for (const T& arItem : *this) {
                if (i < uiDestSize)
                    arDestArray[i++] = arItem;
                else
                    arDestArray.Add(arItem);
            }
            bResult = true;
        }
    }
    return bResult;
}

template bool BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128> >::CopyTo<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128> >(BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128> >& arDestArray) const;
}   // namespace f4m_140b7c270

// @f4 0x140b7c470
// BSTGlobalEvent::Notify<MultiActivateUseRolloverEvent>   bstglobalevent.h:86
namespace f4m_140b7c480 {
struct Manager140b7c480 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140b7c480 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140b7c480* DAT_145a66100;
extern Source140b7c480* DAT_1458cec18;
extern char DAT_145a661f0[];
Manager140b7c480* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140b7c480* manager = DAT_145a66100;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a661f0, DAT_1458cec18->data);
        DAT_145a66100 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140b7c480

// @f4 0x140b7c5a0
// BSTArray<BGSEntryPointFunctionDataActivateChoice *,BSTSmallArrayHeapAllocator<32> >::BSTArray<BGSEntryPointFunctionDataActivateChoice *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:43
namespace f4m_140b7c5b0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140b7c5b0

// @f4 0x140b7c5d0
// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocato   bstarray.inl:43
namespace f4m_140b7c5e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b7c5e0

// @f4 0x140b7c700
// BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *,4>::BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *,4>   bstsmallarray.inl:129
namespace f4m_140b7c710 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140b7c710

// @f4 0x140b7c770
// BSTValueEventSource<CompanionMenuEnabled>::BSTValueEventSource<CompanionMenuEnabled>   bstvalueevent.h:332
namespace f4m_140b7c780 {
// The event type the source holds.  src: RTTI
class CompanionMenuEnabled {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a66378;
extern char DAT_145a666c0;
extern HubKey* DAT_1458cec18;
EventHub* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* key);
void BSTEventSource_RegisterSink(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<CompanionMenuEnabled>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<CompanionMenuEnabled>::BSTValueEventSource(const CompanionMenuEnabled& initial)
    : current(initial)
{
    if (!DAT_145a66378)
        DAT_145a66378 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a666c0, DAT_1458cec18->key);
    BSTEventSource_RegisterSink(DAT_145a66378->dispatcher, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140b7c780

// @f4 0x140b7c7f0
// BSTValueEventSource<MultiActivateUseRolloverEvent>::BSTValueEventSource<MultiActivateUseRolloverEvent>   bstvalueevent.h:323
namespace f4m_140b7c800 {
// src: PC_PDB_2019 0x140b7c800
// BSTValueEventSource<MultiActivateUseRolloverEvent>::BSTValueEventSource (Game/Interface/Menus/MultiActivateMenu.cpp):
// starts with no value, listens for value requests on the global event source of
// BSTValueRequestEvent<MultiActivateUseRolloverEvent> (created on first use) and broadcasts its (empty) value.

enum MultiActivateRolloverMode
{
};

// src: PC_PDB_2019 (MultiActivateUseRolloverEvent)
class MultiActivateUseRolloverEvent
{
};

// src: PC_PDB_2019 (BSTValueRequestEvent<T>)
template <class T>
class BSTValueRequestEvent
{
};

// src: PC_PDB_2019 (BSTEventSink<T>, reduced)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// src: PC_PDB_2019 (BSTEventSource<T>, reduced)
template <class T>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<T>* apSink) throw();
};

// src: PC_PDB_2019 (BSTOptional<T>)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}

    T Value;          // 00
    bool bHasValue;   // 04
};

// src: PC_PDB_2019 (BSTGlobalEvent, reduced)
class BSTGlobalEvent
{
public:
    struct EventSourceList
    {
        void* pData;
    };

    template <class T>
    class EventSource
    {
    public:
        EventSource(void* apEventSources) throw();

        static EventSource* GetSingleton();

        char unk00[0x10];
        BSTEventSource<T> Source;   // 10
    };

    char unk00[0x10];
    EventSourceList EventSources;   // 10
};

extern BSTGlobalEvent* DAT_1458cec18;   // BSTGlobalEvent::pinstanceS
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >* DAT_145a66108;   // its pinstanceS
extern char DAT_145a66260[];   // its cBuffer (the singleton lives in this static buffer)

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >*
BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::GetSingleton()
{
    if (!DAT_145a66108) {
        DAT_145a66108 = new (DAT_145a66260) EventSource(&DAT_1458cec18->EventSources);
    }
    return DAT_145a66108;
}

// BSSpinLock as the game constructs it (its inline constructor clears both fields; include/BSSpinLock.h has no
// constructor, so it is supplied here by a derived type with the same layout).
struct ConstructedSpinLock : public BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    BSTValueEventSource();

    void BroadcastEvent() throw();

    BSTOptional<MultiActivateRolloverMode> OptionalValue;   // 08
    ConstructedSpinLock DataLock;                           // 10
};

template <class T>
BSTValueEventSource<T>::BSTValueEventSource()
{
    BSTGlobalEvent::EventSource<BSTValueRequestEvent<T> >::GetSingleton()->Source.RegisterSink(this);
    BroadcastEvent();
}

template BSTValueEventSource<MultiActivateUseRolloverEvent>::BSTValueEventSource();
}   // namespace f4m_140b7c800

// @f4 0x140b7c860
// TMenuFactory<MultiActivateMenu,&g_pMultiActivateMenuNameA>::TMenuFactory<MultiActivateMenu,&g_pMultiActivateMenuNameA>   tmenufactory.h:39
namespace f4m_140b7c870 {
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

// Registers the MultiActivateMenu creator with the UI, creating the UI on first use.  src: STRING "MultiActivateMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "MultiActivateMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b7c870

// @f4 0x140b7c8c0
// ActivateChoiceListener::ActivateChoiceListener   activatechoicelistener.h:26
namespace f4m_140b7c8d0 {
struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned int u10;
	char pad14[0x24];
	Member38 k38;
	volatile unsigned int u40;
};
extern void* DAT_142d21120[];
void BSTArrayBase_ctor(void* apThis);

Object* ActivateChoiceListener_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142d21120;
	apThis->u10 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k38);
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_140b7c8d0

// @f4 0x140b7c9d0
// BSTArray<BGSEntryPointFunctionDataActivateChoice *,BSTSmallArrayHeapAllocator<32> >::~BSTArray<BGSEntryPointFunctionDataActivateChoice *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:155
namespace f4m_140b7c9e0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x18];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_140b7c9e0

// @f4 0x140b7ca10
// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocat   bstarray.inl:155
namespace f4m_140b7ca20 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140b7ca20 {
    virtual ~RefCountedItem_140b7ca20();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140b7ca20 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_2(RefCountedItemArray_140b7ca20* array)
{
    RefCountedItem_140b7ca20** items = static_cast<RefCountedItem_140b7ca20**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140b7ca20* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140b7ca20

// @f4 0x140b7cb50
// BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *,4>::~BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *,4>
namespace f4m_140b7cb60 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140b7cb60 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140b7cb60 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_140b7cb60 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140b7cb60::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140b7cb60

// @f4 0x140b7cba0
// BSTValueEventSource<CompanionMenuEnabled>::~BSTValueEventSource<CompanionMenuEnabled>   bstvalueevent.h:343
namespace f4m_140b7cbb0 {
extern "C" void* DAT_142d210e0[];
extern "C" void* DAT_142d210c8[];
extern "C" uint8_t* DAT_145a66378;
extern "C" void BSTEventSource_UnregisterSink(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct AutoSpinLock_140b7cbb0 {
    BSSpinLock* lock;
    AutoSpinLock_140b7cbb0(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock_140b7cbb0() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140b7cbb0 {
    uint8_t val;
    ~FlagWrap_140b7cbb0() {
        if (val) val = 0;
    }
};

struct EventSink_140b7cbb0 {
    void* vtbl;
    ~EventSink_140b7cbb0() {
        vtbl = DAT_142d210c8;
    }
};

struct EventSource_140b7cbb0 : EventSink_140b7cbb0 {
    uint8_t pad08[0x1];
    FlagWrap_140b7cbb0 flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource_140b7cbb0();
};

// Unregisters and clears the VCompanionMenuEnabled value event source under spin-lock.
// src: reasoned name
EventSource_140b7cbb0::~EventSource_140b7cbb0()
{
    vtbl = DAT_142d210e0;
    if (DAT_145a66378) {
        BSTEventSource_UnregisterSink(DAT_145a66378 + 0x10, this);
    }
    {
        AutoSpinLock_140b7cbb0 guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_BroadcastEvent(this);
    }
}
}   // namespace f4m_140b7cbb0

// @f4 0x140b7cc30
// BSTValueEventSource<MultiActivateUseRolloverEvent>::~BSTValueEventSource<MultiActivateUseRolloverEvent>   bstvalueevent.h:343
namespace f4m_140b7cc40 {
extern "C" void* DAT_142d20f58[];
extern "C" void* DAT_142d20f40[];
extern "C" uint8_t* DAT_145a66108;
extern "C" void BSTEventSource_UnregisterSink_2(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_BroadcastEvent_2(void* self);

struct AutoSpinLock_140b7cc40 {
    BSSpinLock* lock;
    AutoSpinLock_140b7cc40(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock_140b7cc40() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140b7cc40 {
    uint8_t val;
    ~FlagWrap_140b7cc40() {
        if (val) val = 0;
    }
};

struct EventSink_140b7cc40 {
    void* vtbl;
    ~EventSink_140b7cc40() {
        vtbl = DAT_142d20f40;
    }
};

struct EventSource_140b7cc40 : EventSink_140b7cc40 {
    uint8_t pad08[0x4];
    FlagWrap_140b7cc40 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_140b7cc40();
};

// Unregisters and clears the VMultiActivateUseRolloverEvent value event source under spin-lock.
// src: reasoned name
EventSource_140b7cc40::~EventSource_140b7cc40()
{
    vtbl = DAT_142d20f58;
    if (DAT_145a66108) {
        BSTEventSource_UnregisterSink_2(DAT_145a66108 + 0x10, this);
    }
    {
        AutoSpinLock_140b7cc40 guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_BroadcastEvent_2(this);
    }
}
}   // namespace f4m_140b7cc40

// @f4 0x140b7cd20
// CompanionListener::~CompanionListener   companionlistener.h:24
namespace f4m_140b7cd30 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142d210f8[];
void BSTValueEventSource_dtor(void* apThis);
extern void* DAT_142d20fa0[];

void CompanionListener_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d210f8;
	BSTValueEventSource_dtor(&apThis->k18);
	apThis->pVtable = DAT_142d20fa0;
}
}   // namespace f4m_140b7cd30

// @f4 0x140b7ce90
// BSTEventSink<PickRefUpdateEvent>::`scalar deleting destructor'
namespace f4m_140b7cea0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PickRefUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPickRefUpdateEvent@@@@)
template <>
class BSTEventSink<PickRefUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PickRefUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PickRefUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PickRefUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7cea0

// @f4 0x140b7cee0
// BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled> >::`scalar deleting destructor'
namespace f4m_140b7cef0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CompanionMenuEnabled;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VCompanionMenuEnabled@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7cef0

// @f4 0x140b7cf30
// BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::`scalar deleting destructor'
namespace f4m_140b7cf40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MultiActivateUseRolloverEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VMultiActivateUseRolloverEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7cf40

// @f4 0x140b7cf80
// BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140b7cf90 {
// IMultiActivateUser: vtable at offset 0, refCount at offset 8 // src: PDB 1.10.155
struct IMultiActivateUser {
    volatile long refCount; // BSIntrusiveRefCounted::refCount at offset 8 // src: PDB 1.10.155

    virtual void dtr_IMultiActivateUser(int a1) {} // scalar deleting destructor at vtable slot 0 // src: PDB 1.10.155
};

struct BSTSmartPointer_IntrusiveRefCount { // src: PDB 1.10.155
    IMultiActivateUser* pPtr;
};

void __fastcall MemoryManager_UpdateInitState(char* a1, unsigned int* a2); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(void* a1, void* a2, int a3); // MemoryManager::Deallocate // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[]; // MemoryManager::Instance::`2'::cbuffer // src: PDB 1.10.155
extern unsigned int DAT_1438cce00; // MemoryManager::Instance::`2'::uiinitFence // src: PDB 1.10.155

// BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor' // src: PDB 1.10.155
BSTSmartPointer_IntrusiveRefCount* __fastcall BSTSmartPointer_scalar_deleting_destructor(
    BSTSmartPointer_IntrusiveRefCount* thisPtr, int a2)
{
    IMultiActivateUser* pPtr = thisPtr->pPtr;
    if (pPtr != nullptr) {
        long remaining = _InterlockedDecrement(&pPtr->refCount);
        if (remaining == 0) {
            pPtr->dtr_IMultiActivateUser(1);
        }
    }
    if (a2 & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((char*)DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_140b7cf90

// @f4 0x140b7cff0
// BSTValueEventSource<CompanionMenuEnabled>::`scalar deleting destructor'
namespace f4m_140b7d000 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CompanionMenuEnabled;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_dtor(BSTValueEventSource<CompanionMenuEnabled>* object);  // BSTValueEventSource<CompanionMenuEnabled>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<CompanionMenuEnabled>'s vtable, .?AV?$BSTValueEventSource@VCompanionMenuEnabled@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<CompanionMenuEnabled>* object, unsigned int flags)
{
    BSTValueEventSource_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7d000

// @f4 0x140b7d050
// BSTValueEventSource<MultiActivateUseRolloverEvent>::`scalar deleting destructor'
namespace f4m_140b7d060 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MultiActivateUseRolloverEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_dtor_2(BSTValueEventSource<MultiActivateUseRolloverEvent>* object);  // BSTValueEventSource<MultiActivateUseRolloverEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<MultiActivateUseRolloverEvent>'s vtable, .?AV?$BSTValueEventSource@VMultiActivateUseRolloverEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<MultiActivateUseRolloverEvent>* object, unsigned int flags)
{
    BSTValueEventSource_dtor_2(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7d060

// @f4 0x140b7d150
// CompanionListener::`scalar deleting destructor'
namespace f4m_140b7d160 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142d210f8[];
void BSTValueEventSource_dtor(void* apThis);
extern void* DAT_142d20fa0[];

Object* CompanionListener_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d210f8;
	BSTValueEventSource_dtor(&apThis->k18);
	apThis->pVtable = DAT_142d20fa0;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140b7d160

// @f4 0x140b7d1c0
// IMultiActivateUser::`scalar deleting destructor'
namespace f4m_140b7d1d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMultiActivateUser@@)
class IMultiActivateUser : public BSIntrusiveRefCounted {
public:
    virtual ~IMultiActivateUser() {}
};

// src: RTTI (slot 0 of IMultiActivateUser's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMultiActivateUser* object, unsigned int flags)
{
    object->IMultiActivateUser::~IMultiActivateUser();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7d1d0

// @f4 0x140b7d210
// MultiActivateManager::`scalar deleting destructor'
namespace f4m_140b7d220 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MultiActivateManager;

void MultiActivateManager_dtor(MultiActivateManager* object);  // MultiActivateManager's destructor

// src: RTTI (slot 0 of MultiActivateManager's vtable, .?AVMultiActivateManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MultiActivateManager* object, unsigned int flags)
{
    MultiActivateManager_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7d220

// @f4 0x140b7d270
// MultiActivateMenu::`scalar deleting destructor'
namespace f4m_140b7d280 {
extern "C" void MultiActivateMenu_dtor(void *obj);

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
    void *MultiActivateMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::MultiActivateMenu_scalar_deleting_destructor(unsigned int flag)
{
    MultiActivateMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b7d280

// @f4 0x140b7d2d0
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::Add   bstarray.inl:584
namespace f4m_140b7d2e0 {
extern void* DAT_142d19240;
extern uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);
extern void BSTArray_ConstructItems(void* arr, uint32_t idx, uint32_t count, void* src);

struct Functor_140b7d2e0 {
    void* vftable;
    void* alloc;
};

uint32_t BSTArray_Add_3(void* rcx, void* rdx) {
    uint32_t cap = *(uint32_t*)rcx & 0x7FFFFFFFu;
    Functor_140b7d2e0 functor;
    functor.vftable = &DAT_142d19240;
    functor.alloc = rcx;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)rcx + 0x88, &functor, cap, 0x20);
    if (idx != 0xFFFFFFFFu) {
        BSTArray_ConstructItems(rcx, idx, 1, rdx);
    }
    return idx;
}
}   // namespace f4m_140b7d2e0

// @f4 0x140b7d350
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::AddUninitialized   bstarray.inl:731
namespace f4m_140b7d360 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80> > functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace f4m_140b7d360

// @f4 0x140b7d390
// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b7d3a0 {
struct BSTSmartPointerIMultiActivateUserBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerIMultiActivateUserBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerIMultiActivateUserBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140b7d3a0

// @f4 0x140b7d4a0
// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b7d4b0 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140b7d4b0

// @f4 0x140b7d580
// BSTValueEventSource<MultiActivateUseRolloverEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140b7d590 {
extern "C" {
    void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
    void BSTValueEventSource_BroadcastEvent_2(void* obj);
}

struct _LockGuard_140b7d590 {
    BSSpinLock* lock;
    _LockGuard_140b7d590(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_LockGuard_140b7d590() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _Obj_140b7d590 {
    uint8_t pad00[0xc];
    uint8_t flag;
    uint8_t pad_mid[0x3];
    BSSpinLock lock;

    // Acquires the object spinlock, clears dirty flag, and calls reset helper.
    // src: reasoned name
    void LockedReset_140b7d590();
};

void _Obj_140b7d590::LockedReset_140b7d590() {
    _LockGuard_140b7d590 guard(&lock);
    if (flag) {
        flag = 0;
    }
    BSTValueEventSource_BroadcastEvent_2(this);
}
}   // namespace f4m_140b7d590

// @f4 0x140b7d5e0
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140b7d5f0 {
// src: reasoned name (BSTSmallArray construct-range shape): default-constructs count 32-byte records starting at
// index: an empty string (data/size cleared, then set to ""), no pointer, value 4, flag set.

extern const char DAT_142c4bb83[];   // ""

struct BSString140b7d5f0;
void BSStringT_Set(BSString140b7d5f0* string, const char* text, uint32_t length) throw();   // Set

// src: reasoned name (BSStringT-style: data pointer, size)
struct BSString140b7d5f0
{
    BSString140b7d5f0() : data(0), size(0) { BSStringT_Set(this, DAT_142c4bb83, 0); }

    char* data;       // 00
    uint32_t size;    // 08
};

struct Record140b7d5f0
{
    Record140b7d5f0() : object(0), value(4), enabled(true) {}

    BSString140b7d5f0 name;   // 00
    void* object;             // 10
    uint32_t value;           // 18
    bool enabled;             // 1c
};

struct RecordSmallArray140b7d5f0
{
    Record140b7d5f0* GetData() { return (capacity & 0x80000000) ? (Record140b7d5f0*)&inlineData : heapData; }
    void ConstructItems(uint32_t index, uint32_t count);

    uint32_t capacity;                  // 00
    union {
        Record140b7d5f0* heapData;      // 08
        char inlineData[0x20];          // 08
    };
};

void RecordSmallArray140b7d5f0::ConstructItems(uint32_t index, uint32_t count)
{
    Record140b7d5f0* item = GetData() + index;
    for (uint32_t i = 0; i < count; ++i) {
        ::new ((void*)item) Record140b7d5f0();
        ++item;
    }
}
}   // namespace f4m_140b7d5f0

// @f4 0x140b7d6e0
// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b7d6f0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140b7d6f0
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems(RefObjectPtrArray_140b7d6f0* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140b7d6f0

// @f4 0x140b7d730
// BSTEventSource<MultiActivateUseRolloverEvent>::Notify   bstevent.h:207
namespace f4m_140b7d740 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b7d740Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140b7d740Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140b7d740;
class Unknown140b7d740;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b7d740 {
public:
    virtual ~UnknownSink140b7d740();
    virtual int ProcessEvent(const UnknownEvent140b7d740* event, Unknown140b7d740* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b7d740 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b7d740*> sinks;
    BSTArray<UnknownSink140b7d740*> pendingRegisters;
    BSTArray<UnknownSink140b7d740*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140b7d740* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b7d740::BSTEventSource_Notify(const UnknownEvent140b7d740* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140b7d740

// @f4 0x140b7dbb0
// BSTEventSource<BSTValueRequestEvent<CompanionMenuEnabled> >::RegisterSink   bstevent.h:131
namespace f4m_140b7dbc0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b7dbc0

// @f4 0x140b7dd60
// BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140b7dd70 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b7dd70

// @f4 0x140b7df10
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::SetAllocSize   bstarray.inl:451
namespace f4m_140b7df20 {
struct MultiActivateManager_ButtonInfo;  // MultiActivateManager::ButtonInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>
struct MultiActivateManager_ButtonInfoArraySmall128 : BSTSmallArrayHeapAllocator<128>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void MultiActivateManager_ButtonInfoArraySmall128::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 32  /* sizeof(MultiActivateManager::ButtonInfo) */);
}
}   // namespace f4m_140b7df20

// @f4 0x140b7df50
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::SetSize   bstarray.inl:380
namespace f4m_140b7df60 {
namespace bst_ss_140b7df60 {

struct SmallAlloc {
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapData;
        uint64_t inlineData[16];
    };
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000u) ? static_cast<void*>(inlineData) : heapData;
    }
    __forceinline uint32_t Capacity() const {
        return capacityAndFlags & 0x7FFFFFFFu;
    }
};

struct Arr {
    SmallAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss_140b7df60

extern "C" bool BSTSmallArrayHeapAllocatorCore_Allocate(bst_ss_140b7df60::SmallAlloc* alloc, uint32_t count, uint32_t itemSize, uint32_t inlineBytes);
extern "C" bool BSTSmallArrayHeapAllocatorCore_Reallocate(bst_ss_140b7df60::SmallAlloc* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t inlineBytes);
extern "C" void BSTArray_DestructItems_2(bst_ss_140b7df60::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void BSTArray_ConstructDefaultItems(bst_ss_140b7df60::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_SetSize(bst_ss_140b7df60::Arr* self, uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (self->alloc.Data()) {
            BSTArray_DestructItems_2(self, 0, self->base.size);
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        uint32_t cap = self->alloc.Capacity();
        if (newSize > cap) {
            if (cap == 0) {
                ok = BSTSmallArrayHeapAllocatorCore_Allocate(&self->alloc, newSize, 32, 128);
            } else {
                ok = BSTSmallArrayHeapAllocatorCore_Reallocate(&self->alloc, newSize, oldSize, 0, 0, 32, 128);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize < oldSize) {
            BSTArray_DestructItems_2(self, newSize, oldSize - newSize);
        } else {
            BSTArray_ConstructDefaultItems(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace f4m_140b7df60

// @f4 0x140b7e040
// BSTValueEventSource<MultiActivateUseRolloverEvent>::SetValue   bstvalueevent.h:367
namespace f4m_140b7e050 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object keeping an optional 32-bit value at +8 (flag at +0xc) under its spin lock at
// +0x10.
struct LockedWordSource_10_c {
    char unk000[0x8];
    uint32_t value;  // 8
    bool present;  // C
    char unk00D[0x3];
    BSSpinLock lock;  // 10
};

void BSTValueEventSource_BroadcastEvent_2(LockedWordSource_10_c* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, stores the value (constructing the optional when it
// was empty) and tells the sinks.
void BSTValueEventSource_SetValue(LockedWordSource_10_c* source, const uint32_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    BSTValueEventSource_BroadcastEvent_2(source);
}
}   // namespace f4m_140b7e050

// @f4 0x140b7e0c0
// BSTEventSource<BSTValueRequestEvent<CompanionMenuEnabled> >::UnregisterSink   bstevent.h:166
namespace f4m_140b7e0d0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b7e0d0

// @f4 0x140b7e260
// BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140b7e270 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b7e270

// @f4 0x140b7e400
// IMultiActivateUser::UpdatePickRef   multiactivatemenu.h:92
namespace f4m_140b7e410 {
class IMultiActivateUser;

// src: RTTI (slot 1 of IMultiActivateUser's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMultiActivateUser_UpdatePickRef(IMultiActivateUser* object)
{
}
}   // namespace f4m_140b7e410

// @f4 0x140b7e410
// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140b7e420 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7e420 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_140b7e420* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7e420

// @f4 0x140b7e430
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::begin   bstarray.inl:286
namespace f4m_140b7e440 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x78];
    uint32_t unknown088;
};

uint64_t* BSTArray_begin_2(TaggedPointer* object, uint64_t* result)
{
    if (object->unknown088 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140b7e440

// @f4 0x140b7e460
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::begin   bstarray.inl:276
namespace f4m_140b7e470 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x78];
    uint32_t unknown088;
};

uint64_t* BSTArray_begin_3(TaggedPointer* object, uint64_t* result)
{
    if (object->unknown088 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140b7e470

// @f4 0x140b7e490
// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140b7e4a0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140b7e4a0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_4(Owner_140b7e4a0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140b7e4a0

// @f4 0x140b7e4b0
// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent> *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140b7e4c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140b7e4c0

// @f4 0x140b7e4e0
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::end   bstarray.inl:308
namespace f4m_140b7e4f0 {
// Resolves an element pointer from a small-array handle: writes the address
// of the indexed 32-byte element to the output slot and returns that slot.
// src: reasoned name from the small-array layout and stride

struct Element
{
    unsigned long long field00;
    unsigned long long field08;
    unsigned long long field10;
    unsigned long long field18;
};

struct ElementArray
{
    BSTArrayBase base; // +0x00
    union
    {
        void* data;                // +0x08, external storage
        Element inlineData[4];     // +0x08, four inline elements
    };
    unsigned int index; // +0x88
};

Element** BSTArray_end_2(ElementArray* array, Element** out)
{
    if (array->index == 0)
    {
        *out = 0;
        return out;
    }

    Element* base;
    if (array->base.size & 0x80000000u)
        base = array->inlineData;
    else
        base = (Element*)array->data;

    *out = base + array->index;
    return out;
}
}   // namespace f4m_140b7e4f0

// @f4 0x140b7e530
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::end   bstarray.inl:297
namespace f4m_140b7e540 {
struct Cls_140b7e540 {
    uint32_t flags;
    uint8_t unk04[4];
    void* data;
    uint8_t unk10[0x78];
    uint32_t size;
};

extern "C" void** BSTArray_end_3(Cls_140b7e540* self, void** result)
{
    uint32_t count = self->size;
    if (count == 0) {
        *result = nullptr;
        return result;
    }
    void* base;
    if (self->flags & 0x80000000U) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = self->data;
    }
    *result = static_cast<uint8_t*>(base) + (static_cast<uint64_t>(count) << 5);
    return result;
}
}   // namespace f4m_140b7e540

// @f4 0x140b7e580
// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140b7e590 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_4(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140b7e590

// @f4 0x142a86740
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a86750 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a86750

// @f4 0x142a86760
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a86770 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a86770

// @f4 0x142a86780
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a86790 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a86790

// @f4 0x142a86790
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a867a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a867a0

// @f4 0x142a867b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a867c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a867c0

// @f4 0x142a867d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a867e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a867e0

// @f4 0x142a867f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a86800 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a86800

// @f4 0x142a86810
// `dynamic initializer for 'g_MultiActivateMenuFactory''   multiactivatemenu.cpp:39
namespace f4m_142a86820 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_MultiActivateMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "MultiActivateMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a86820

// @f4 0x142a86850
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a86860 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a67d94;
extern float DAT_145a67d98;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a67d94 = fBS2HkScaleSC_f;
    DAT_145a67d98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a86860

// @f4 0x142a86880
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a86890 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a67d84;
extern float DAT_145a67d88;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a67d84 = fHk2BSScaleSC;
    DAT_145a67d88 = fHk2BSScaleSC;
}
}   // namespace f4m_142a86890

// @f4 0x142bce340
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bce350 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bce350
