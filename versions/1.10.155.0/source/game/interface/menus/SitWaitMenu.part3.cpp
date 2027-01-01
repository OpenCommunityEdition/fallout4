#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x1412afc50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412afc60 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412afc60

// @f4 0x1412afca0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412afcb0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412afcb0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412afcb0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412afcb0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412afcb0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1412afcb0** item)
{
    EntryManager1412afcb0* manager = DAT_1458cd0a0;
    Entry1412afcb0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412afcb0

// @f4 0x1412afed0
// SitWaitMenu::~SitWaitMenu   sitwaitmenu.cpp:70
namespace f4m_1412afee0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    unsigned char me0; // +0xe0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int BSUntypedPointerHandle_hNull;
extern int SitWaitMenu_hFurnitureRef;
extern unsigned char DAT_142d8c108[];
extern unsigned char DAT_142d8c1b8[];
void GameMenuBase_dtor(Object*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2*);
void* BSTArrayHeapAllocator_dtor(Object2*);
void* BSFixedString_dtor(void*);

void SitWaitMenu_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d8c108;
    apArg1->m10 = DAT_142d8c1b8;
    SitWaitMenu_hFurnitureRef = BSUntypedPointerHandle_hNull;
    Object2* sub = (Object2*)&apArg1->me0;
    void* value9 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            int value2 = sub->m10;
            void* value3 = sub->m0;
            void* cur = value3;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value9 = value7;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    GameMenuBase_dtor(apArg1);
}
}   // namespace f4m_1412afee0

// @f4 0x1412aff80
// SitWaitMenu::OnMenuStackChanged   sitwaitmenu.cpp:189
namespace f4m_1412aff90 {
void IMenu_OnMenuStackChanged();
void SitWaitMenu_UpdateSitWaitVisibility(char*);
void ControlMap_SetInputContext(char*, uint32_t, uint8_t);
extern char* DAT_1459da210;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SitWaitMenu_OnMenuStackChanged(char* arg0)
{
    IMenu_OnMenuStackChanged();
    uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x61));
    SitWaitMenu_UpdateSitWaitVisibility(arg0);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((arg0 + 0x61));
    if (value2 != value4) {
        char* value5 = DAT_1459da210;
        ControlMap_SetInputContext(value5, 0x12, value4);
        uint8_t value7 = *reinterpret_cast<uint8_t*>((arg0 + 0x61));
        uint32_t value8 = value7 != 0 ? 0x12 : 0x22;
        *reinterpret_cast<uint32_t*>((arg0 + 0x68)) = value8;
    }
}
}   // namespace f4m_1412aff90

// @f4 0x1412affe0
// SitWaitMenu::ProcessMessage   sitwaitmenu.cpp:165
namespace f4m_1412afff0 {
struct InputLayer;

// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// Message delivered to a menu.
struct UIMessage
{
    uint64_t unk00;
    FixedString menu;  // 0x08
    uint32_t type;     // 0x10
};

// The menu waiting/sitting screen.
struct SitWaitMenu
{
    uint8_t unk00[0x61];
    bool sitting;        // 0x61
    uint8_t unk62[0x6];
    uint32_t menuFlags;  // 0x68

    uint32_t SitWaitMenu_ProcessMessage(UIMessage* message);
};

extern InputLayer* DAT_1459da210;

uint32_t IMenu_ProcessMessage(SitWaitMenu* menu, UIMessage* message);
const FixedString* InterfaceStrings_QSitWaitMenu();
void SitWaitMenu_UpdateSitWaitVisibility(SitWaitMenu* menu);
void ControlMap_SetInputContext(InputLayer* layer, uint32_t context, bool enable);

// Handles a menu message: on update for this menu, refreshes the sitting state and the input context when it changed.
uint32_t SitWaitMenu::SitWaitMenu_ProcessMessage(UIMessage* message)
{
    if (message->type != 0)
    {
        if (sitting)
            return IMenu_ProcessMessage(this, message);
    }
    else if (message->menu.data == InterfaceStrings_QSitWaitMenu()->data)
    {
        bool wasSitting = sitting;
        SitWaitMenu_UpdateSitWaitVisibility(this);
        if (wasSitting != sitting)
        {
            ControlMap_SetInputContext(DAT_1459da210, 0x12, sitting);
            menuFlags = sitting ? 0x12 : 0x22;
        }
    }
    return 2;
}
}   // namespace f4m_1412afff0

// @f4 0x1412b0070
// SitWaitMenu::MapCodeObjectFunctions   sitwaitmenu.cpp:84
namespace f4m_1412b0080 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "StartWaiting" and 0.  src: STRING "StartWaiting"
void CallStartWaiting(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "StartWaiting", 0);
}
}   // namespace f4m_1412b0080

// @f4 0x1412b0090
// SitWaitMenu::Call   sitwaitmenu.cpp:92
namespace f4m_1412b00a0 {
struct WaitMenuEvent_1412b00a0 {
    char unknown[0x30];
    uint32_t type;
};

struct WaitMenuConditions_1412b00a0 {
    char unknown0[0x1a8];
    uint32_t blocked;
    char unknown1[0x1a];
    bool firstBlocker;
    bool secondBlocker;
};

struct MenuResource;
struct MenuResourceManager;

extern uint32_t BSUntypedPointerHandle_hNull;
extern uint32_t SitWaitMenu_hFurnitureRef;
extern WaitMenuConditions_1412b00a0* DAT_1459d9dd0;
extern MenuResourceManager* DAT_1458d0ac8;

MenuResource* InterfaceStrings_QSitWaitMenu();
void UIMessageQueue_AddMessage(MenuResourceManager* manager, MenuResource* resource, uint32_t operation);
void SleepWaitMenu_ToggleOpenSleepWaitMenu(uint32_t* handle, bool immediate);

struct SitWaitMenu {
    char unknown[0x61];
    bool menuReady;

    void SitWaitMenu_Call(const WaitMenuEvent_1412b00a0& event);
};

void SitWaitMenu_UpdateSitWaitVisibility(SitWaitMenu* menu);

void SitWaitMenu::SitWaitMenu_Call(const WaitMenuEvent_1412b00a0& event)
{
    if (event.type != 0 || SitWaitMenu_hFurnitureRef == BSUntypedPointerHandle_hNull) {
        return;
    }
    WaitMenuConditions_1412b00a0* conditions = DAT_1459d9dd0;
    if (conditions->firstBlocker || conditions->secondBlocker || conditions->blocked) {
        return;
    }
    SitWaitMenu_UpdateSitWaitVisibility(this);
    if (menuReady) {
        MenuResourceManager* manager = DAT_1458d0ac8;
        UIMessageQueue_AddMessage(manager, InterfaceStrings_QSitWaitMenu(), 3);
        uint32_t handle = SitWaitMenu_hFurnitureRef;
        SleepWaitMenu_ToggleOpenSleepWaitMenu(&handle, false);
    }
}
}   // namespace f4m_1412b00a0

// @f4 0x1412b02b0
// SitWaitMenu::OnExitFurniture   sitwaitmenu.cpp:153
namespace f4m_1412b02c0 {
extern uint32_t BSUntypedPointerHandle_hNull;
extern void* DAT_1458d0ac8;
extern uint32_t SitWaitMenu_hFurnitureRef;

void* InterfaceStrings_QSitWaitMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

uint32_t SitWaitMenu_OnExitFurniture()
{
    if (SitWaitMenu_hFurnitureRef != BSUntypedPointerHandle_hNull) {
        void* value = DAT_1458d0ac8;
        UIMessageQueue_AddMessage(value, InterfaceStrings_QSitWaitMenu(), 3);
        SitWaitMenu_hFurnitureRef = BSUntypedPointerHandle_hNull;
    }
    return BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1412b02c0

// @f4 0x1412b0300
// SitWaitMenu::UpdateSitWaitVisibility   sitwaitmenu.cpp:76
namespace f4m_1412b0310 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_UPDATE = 0,
    UI_MESSAGE_SHOW = 1
};

class UI
{
public:
    bool GetMenuOpen(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& aMenuNames);
};

class UIMessageQueue
{
public:
    bool HasMessage(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& aMenuNames, UI_MESSAGE_TYPE aType) const;
};

class PipboyManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint32_t unk1C0;
    uint16_t unk1C4;
    bool unk1C6;
};

extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern PipboyManager* DAT_1459d9dd0;

class IMenu
{
public:
    virtual ~IMenu();
    void SetMenuCanBeVisible(bool abVisible);

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
};

class GameMenuBase : public IMenu
{
};

class SitWaitMenu : public GameMenuBase
{
public:
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;

private:
    void UpdateSitWaitVisibility();
};

// src: PC_PDB_2019 0x1412b0310
void SitWaitMenu::UpdateSitWaitVisibility()
{
    bool visible = !(DAT_1458d0898->GetMenuOpen(OverridingMenusA) || DAT_1458d0ac8->HasMessage(OverridingMenusA, UI_MESSAGE_SHOW) || DAT_1459d9dd0->unk1C6);
    SetMenuCanBeVisible(visible);
}
}   // namespace f4m_1412b0310

// @f4 0x1412b0380
// SitWaitMenu::UpdateSitWaitVisibilityAndInputContext   sitwaitmenu.cpp:195
namespace f4m_1412b0390 {
extern void* DAT_1459da210;

void SitWaitMenu_UpdateSitWaitVisibility(void* obj);
void ControlMap_SetInputContext(void* a, uint32_t b, uint8_t c);

struct Target {
    uint8_t reserved[0x61];
    uint8_t flag;
    uint8_t pad[6];
    uint32_t state;
};

// SitWaitMenu_UpdateSitWaitVisibilityAndInputContext - src: reasoned name (flag-change state update at 0x61/0x68)
void SitWaitMenu_UpdateSitWaitVisibilityAndInputContext(Target* p) {
    uint8_t oldFlag = p->flag;
    SitWaitMenu_UpdateSitWaitVisibility(p);
    uint8_t curFlag = p->flag;
    if (oldFlag != curFlag) {
        ControlMap_SetInputContext(DAT_1459da210, 0x12, curFlag);
        p->state = p->flag ? 0x12 : 0x22;
    }
}
}   // namespace f4m_1412b0390

// @f4 0x1412b03f0
// <lambda_2b934b1a7101409ad0a468c82067646c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b0400 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_2b934b1a_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412b0400

// @f4 0x1412b0470
// <lambda_84fa61b1a16a2151710a2a13464ff1d3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b0480 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_84fa61b1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0480

// @f4 0x1412b04f0
// <lambda_2f416492c8cf038642b8f70a7045f65d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b0500 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2f416492_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0500

// @f4 0x1412b0570
// <lambda_d9ff2aa71bc3174a69e4ec5e3c396356>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b0580 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d9ff2aa7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0580

// @f4 0x1412b05f0
// <lambda_3720a9e089861e248bf50517a1ef7136>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412b0600 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3720a9e0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0600

// @f4 0x1412b0680
// <lambda_111a945d5efe971bed555d7204f7f472>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b0690 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_111a945d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412b0690

// @f4 0x1412b06a0
// <lambda_111a945d5efe971bed555d7204f7f472>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412b06b0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_111a945d(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412b06b0

// @f4 0x1412b06f0
// <lambda_943e87789c8888107b2c21ec7dcc342c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b0700 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412b0700 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412b0700 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412b0700* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1412b0700* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_943e8778_op_call(void* context, Entry1412b0700** item)
{
    EntryManager1412b0700* manager = DAT_1438ccfd0;
    Entry1412b0700* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412b0700

// @f4 0x1412b0740
// <lambda_943e87789c8888107b2c21ec7dcc342c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412b0750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_943e8778(ManagedObject* const& object)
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
}   // namespace f4m_1412b0750

// @f4 0x1412b07a0
// <lambda_b71f9a508a489842c67c73570a676941>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b07b0 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern char* DAT_1458cd0a0;
void BSResource_EntryDBBase_ForceLoadEntry(void* owner, RefTarget* target);

bool lambda_b71f9a50_op_call(void* unused, RefTarget** targetRef)
{
    RefTarget* target = *targetRef;
    char* owner = DAT_1458cd0a0;
    uint32_t kind = target->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(owner + 0x100, target);
        target->flags;
    }
    return true;
}
}   // namespace f4m_1412b07b0

// @f4 0x1412b07f0
// <lambda_b71f9a508a489842c67c73570a676941>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412b0800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b71f9a50(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412b0800

// @f4 0x1412b0850
// <lambda_b50bfb76faf3b14cd742d992874684db>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b0860 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_b50bfb76_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412b0860

// @f4 0x1412b0870
// <lambda_b50bfb76faf3b14cd742d992874684db>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412b0880 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* owner, void* entry);

bool lambda_b50bfb76(void* entry)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1412b0880

// @f4 0x1412b08a0
// <lambda_b0b87be1c32981610678dea0109083af>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412b08b0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_b0b87be1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412b08b0

// @f4 0x1412b08c0
// <lambda_b0b87be1c32981610678dea0109083af>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412b08d0 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_b0b87be1(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_1412b08d0

// @f4 0x1412b08f0
// TMenuFactory<SitWaitMenu,&g_pSitWaitMenuNameA>::TMenuFactory<SitWaitMenu,&g_pSitWaitMenuNameA>   tmenufactory.h:39
namespace f4m_1412b0900 {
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

// Registers the SitWaitMenu creator with the UI, creating the UI on first use.  src: STRING "SitWaitMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "SitWaitMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_1412b0900

// @f4 0x1412b0960
// SitWaitMenu::`scalar deleting destructor'
namespace f4m_1412b0970 {
extern "C" void SitWaitMenu_dtor(void *obj);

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
    void *SitWaitMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::SitWaitMenu_scalar_deleting_destructor(unsigned int flag)
{
    SitWaitMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1412b0970

// @f4 0x1412b09a0
// TMenuFactory<SitWaitMenu,&g_pSitWaitMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_1412b09b0 {
struct SitWaitMenu;
struct MenuCreationContext;
struct ScaleformHeap;

struct HeapDispatch
{
    void (*otherOperations[10])();
    void* (*allocate)(ScaleformHeap* heap, size_t bytes, uint32_t alignment);
};

struct ScaleformHeap
{
    const HeapDispatch* dispatch;
};

extern __declspec(thread) int32_t etMemContextS;
extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

SitWaitMenu* SitWaitMenu_ctor(void* storage, const MenuCreationContext* context);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

SitWaitMenu* TMenuFactory_CreateMenu(const MenuCreationContext* context)
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    ScaleformHeap* heap = Scaleform_Memory_pGlobalHeap;
    void* storage = heap->dispatch->allocate(heap, 0xf8, 0);
    if (storage)
    {
        SitWaitMenu* menu = SitWaitMenu_ctor(storage, context);
        scope.Leave();
        return menu;
    }
    scope.Leave();
    return 0;
}
}   // namespace f4m_1412b09b0

// @f4 0x142aceae0
// `dynamic initializer for 'SitWaitMenu::hFurnitureRef''   sitwaitmenu.cpp:30
namespace f4m_142aceaf0 {
extern int BSUntypedPointerHandle_hNull;
extern int SitWaitMenu_hFurnitureRef;

void init_hFurnitureRef()
{
	SitWaitMenu_hFurnitureRef = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_142aceaf0

// @f4 0x142aceaf0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aceb00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aceb00

// @f4 0x142aceb10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aceb20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aceb20

// @f4 0x142aceb30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aceb40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aceb40

// @f4 0x142aceb40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aceb50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aceb50

// @f4 0x142aceb60
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aceb70 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aceb70

// @f4 0x142aceb80
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aceb90 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aceb90

// @f4 0x142aceba0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142acebb0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142acebb0

// @f4 0x142acebc0
// `dynamic initializer for 'g_SitWaitMenuFactory''   sitwaitmenu.cpp:29
namespace f4m_142acebd0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_SitWaitMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "SitWaitMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142acebd0

// @f4 0x142acec00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142acec10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adc3d4;
extern float DAT_145adc3d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adc3d4 = fBS2HkScaleSC_f;
	DAT_145adc3d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142acec10

// @f4 0x142acec30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142acec40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adc3c4;
extern float DAT_145adc3c8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adc3c4 = fHk2BSScaleSC;
	DAT_145adc3c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142acec40

// @f4 0x142bf52b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf52c0 {
// src: RTTI BSHandleRefObject (reference count in the low 10 bits)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCountAndHandle;
};

// One slot of the handle table: the referenced object and its handle bits.
struct HandleTableEntry {
    BSHandleRefObject* object;
    uint64_t handleBits;
};

extern HandleTableEntry DAT_1438cd038[0x200000];   // the handle table

// src: reasoned name (exit-time destructor: releases every handle table slot, last to first)
void DestroyHandleTable()
{
    int remaining = 0x200000 - 1;
    HandleTableEntry* entry = DAT_1438cd038 + 0x200000;
    do {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object && (_InterlockedDecrement(&object->refCountAndHandle) & 0x3FF) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142bf52c0
