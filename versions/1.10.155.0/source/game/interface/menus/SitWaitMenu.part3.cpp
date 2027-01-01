#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"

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
