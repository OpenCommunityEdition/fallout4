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
