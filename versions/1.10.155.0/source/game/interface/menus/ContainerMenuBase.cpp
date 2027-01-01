#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <cstdint>
#include <stdint.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <memory>

// @f4 0x140b095e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b095f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b095f0

// @f4 0x140b09630
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b09640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b09640

// @f4 0x140b096a0
// DisableHeavyItemsFunc::SetContainerRef   containermenubase.cpp:68
namespace f4m_140b096b0 {
void DisableHeavyItemsFunc_FindEncumbrance(void*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DisableHeavyItemsFunc_SetContainerRef(void* p0, char* p1)
{
    uint32_t l38;
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    l38 = v1;
    DisableHeavyItemsFunc_FindEncumbrance(p0, &l38);
}
}   // namespace f4m_140b096b0

// @f4 0x140b096c0
// DisableHeavyItemsFunc::IsItemTooHeavy   containermenubase.cpp:77
namespace f4m_140b096d0 {
// src: PC_PDB_2019 0x140b096d0
// DisableHeavyItemsFunc::IsItemTooHeavy (Game/Interface/Menus/ContainerMenuBase.cpp): an item stack is too heavy when
// moving all of it would push the destination over its carry weight; auiValidAmount gets how many still fit.

class TESForm;
class TESBoundObject;
class TBO_InstanceData;

// src: PC_PDB_2019 (BGSInventoryItem, reduced)
class BGSInventoryItem
{
public:
    TBO_InstanceData* GetInstanceData(unsigned int auiStackID) const;

    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESWeightForm, reduced)
class TESWeightForm
{
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

// src: PC_PDB_2019
class DisableHeavyItemsFunc
{
public:
    bool IsItemTooHeavy(const BGSInventoryItem& arItem, unsigned int auiStackID, unsigned int auiAmount,
                        unsigned int& auiValidAmount, bool abIsDestPlayer) const;

    float fPlayerCurrEncumbrance;
    float fPlayerMaxEncumbrance;
    float fContainerCurrEncumbrance;
    float fContainerMaxEncumbrance;
};

bool DisableHeavyItemsFunc::IsItemTooHeavy(const BGSInventoryItem& arItem, unsigned int auiStackID,
                                           unsigned int auiAmount, unsigned int& auiValidAmount,
                                           bool abIsDestPlayer) const
{
    float fCurrEncumbrance;
    float fMaxEncumbrance;
    if (abIsDestPlayer) {
        fCurrEncumbrance = fPlayerCurrEncumbrance;
        fMaxEncumbrance = fPlayerMaxEncumbrance;
    } else {
        fCurrEncumbrance = fContainerCurrEncumbrance;
        fMaxEncumbrance = fContainerMaxEncumbrance;
    }

    const TESForm* pForm = (const TESForm*)arItem.pObject;
    float fWeight = TESWeightForm::GetFormWeight(pForm, arItem.GetInstanceData(auiStackID));
    bool bTooHeavy = fWeight > 0.0f && (float)auiAmount * fWeight + fCurrEncumbrance > fMaxEncumbrance;
    if (bTooHeavy)
        auiValidAmount = (unsigned int)((fMaxEncumbrance - fCurrEncumbrance) / fWeight);
    else
        auiValidAmount = auiAmount;
    return bTooHeavy;
}
}   // namespace f4m_140b096d0

// @f4 0x140b0a080
// ContainerMenuBase::~ContainerMenuBase   containermenubase.cpp:640
namespace f4m_140b0a090 {
struct VObject {
    virtual void Unk_00(int);
};
struct VObject2 {
    virtual void Unk_00(int);
};
struct VObject3 {
    virtual void Unk_00(int);
};
struct VObject4 {
    virtual void Unk_00(int);
};
struct VObject5 {
    virtual void Unk_00(int);
};
struct VObject6 {
    virtual void Unk_00(int);
};
struct VObject7 {
    virtual void Unk_00(int);
};

extern unsigned char QEmptyString_2_destroy_empty[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142cb9d28[];
extern unsigned char DAT_142d1b0f0[];
extern unsigned char DAT_142d1b138[];
extern unsigned char DAT_142d1b248[];
extern unsigned char DAT_142d1b298[];
extern unsigned char DAT_142d1b2b0[];
extern int BSUntypedPointerHandle_hNull;
extern __int64 DAT_1458d0898;
extern __int64 DAT_1458d0ac8;
extern unsigned char DAT_1458d4170[];
extern int DAT_1458d4178;
extern __int64 DAT_1459da210;
extern unsigned char strContainer3D_f[];
void BSTEventSource_UnregisterSink(__int64, __int64);
__int64 HUDMode_QContainerMode();
void BSTEventSource_dtor(__int64);
void BSTArray_Clear(__int64, unsigned char);
void SendHUDMessage_PopHudMode(__int64);
void Interface3D_Renderer_Release(__int64);
__int64 Interface3D_Renderer_GetByName(__int64);
void InventoryUserUIInterface_ClearEntries(__int64);
void BSTEventSource_UnregisterSink_2(__int64, __int64);
void GameMenuBase_dtor(__int64);
void Inventory3DManager_dtor(__int64);
void Inventory3DManager_End3D(__int64);
void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);
void Rumble_AutoRumblePause_dtor(__int64);
void ControlMap_PopInputContext(__int64, int);
void BSFixedString_ctor(__int64, __int64);
void BSFixedString_op_assign(__int64, __int64);
__int64 InterfaceStrings_QVignetteMenu();
void UIMessageQueue_AddMessage(__int64, __int64, int);
void atexit_f(__int64);

void ContainerMenuBase_dtor(__int64 obj)
{
    *(__int64*)obj = (__int64)DAT_142d1b138;
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_142d1b248;
    *(__int64*)((char*)obj + 0xe0) = (__int64)DAT_142d1b298;
    *(__int64*)((char*)obj + 0xe8) = (__int64)DAT_142d1b2b0;
    __int64 value = DAT_1459da210;
    ControlMap_PopInputContext(value, 3);
    __int64 value2 = obj + 416;
    BSTEventSource_UnregisterSink_2(value2, obj + 224);
    __int64 value3 = obj + 544;
    BSTEventSource_UnregisterSink_2(value3, obj + 224);
    __int64 value4 = DAT_1458d0898;
    BSTEventSource_UnregisterSink(value4 + 24, obj + 232);
    InventoryUserUIInterface_ClearEntries(value2);
    InventoryUserUIInterface_ClearEntries(value3);
    SendHUDMessage_PopHudMode(HUDMode_QContainerMode());
    Inventory3DManager_End3D(obj + 672);
    unsigned int value5 = DAT_1458d4178;
    if (((unsigned char)value5 & 1) == 0) {
        DAT_1458d4178 = value5 | 1;
        BSFixedString_ctor((__int64)DAT_1458d4170, (__int64)DAT_142c4bb83);
        atexit_f((__int64)QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(obj + 864, (__int64)DAT_1458d4170);
    __int64 value6 = Interface3D_Renderer_GetByName((__int64)strContainer3D_f);
    if (value6 != 0) {
        Interface3D_Renderer_Release(value6);
    }
    *(int*)((char*)obj + 0x428) = (unsigned int)BSUntypedPointerHandle_hNull;
    __int64 value7 = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value7, InterfaceStrings_QVignetteMenu(), 3);
    Rumble_AutoRumblePause_dtor(obj + 1044);
    if (*(__int64*)((char*)obj + 0x3f8) != 0) {
        BSTArrayHeapAllocator_Deallocate(obj + 1016);
        *(int*)((char*)obj + 0x408) = 0;
    }
    BSTArrayBase_dtor(obj + 1032);
    BSTArrayHeapAllocator_dtor(obj + 1016);
    if (*(__int64*)((char*)obj + 0x3e0) != 0) {
        BSTArrayHeapAllocator_Deallocate(obj + 992);
        *(int*)((char*)obj + 0x3f0) = 0;
    }
    BSTArrayBase_dtor(obj + 1008);
    BSTArrayHeapAllocator_dtor(obj + 992);
    Inventory3DManager_dtor(obj + 672);
    BSTArray_Clear(value3 + 96, 1);
    BSTArrayBase_dtor(value3 + 112);
    BSTArrayHeapAllocator_dtor(value3 + 96);
    BSTEventSource_dtor(value3);
    BSTArray_Clear(value2 + 96, 1);
    BSTArrayBase_dtor(value2 + 112);
    BSTArrayHeapAllocator_dtor(value2 + 96);
    BSTEventSource_dtor(value2);
    __int64 ptr = *(__int64*)((char*)obj + 0x198);
    if (ptr != 0) {
        *(__int64*)ptr;
        ((VObject*)ptr)->Unk_00(1);
    }
    __int64 ptr2 = *(__int64*)((char*)obj + 0x190);
    if (ptr2 != 0) {
        *(__int64*)ptr2;
        ((VObject2*)ptr2)->Unk_00(1);
    }
    __int64 ptr3 = *(__int64*)((char*)obj + 0x188);
    if (ptr3 != 0) {
        *(__int64*)ptr3;
        ((VObject3*)ptr3)->Unk_00(1);
    }
    __int64 ptr4 = *(__int64*)((char*)obj + 0x180);
    if (ptr4 != 0) {
        *(__int64*)ptr4;
        ((VObject4*)ptr4)->Unk_00(1);
    }
    __int64 ptr5 = *(__int64*)((char*)obj + 0x178);
    if (ptr5 != 0) {
        *(__int64*)ptr5;
        ((VObject5*)ptr5)->Unk_00(1);
    }
    __int64 ptr6 = *(__int64*)((char*)obj + 0x170);
    if (ptr6 != 0) {
        *(__int64*)ptr6;
        ((VObject6*)ptr6)->Unk_00(1);
    }
    __int64 ptr7 = *(__int64*)((char*)obj + 0x168);
    if (ptr7 != 0) {
        *(__int64*)ptr7;
        ((VObject7*)ptr7)->Unk_00(1);
    }
    *(__int64*)((char*)obj + 0xe8) = (__int64)DAT_142cb9d28;
    *(__int64*)((char*)obj + 0xe0) = (__int64)DAT_142d1b0f0;
    GameMenuBase_dtor(obj);
}
}   // namespace f4m_140b0a090

// @f4 0x140b0a7f0
// ContainerMenuBase::PreDisplay   containermenubase.cpp:679
namespace f4m_140b0a800 {
struct Object;

struct Object
{
    uint8_t pad0[0x2a0];
    unsigned char m8; // +0x8
};

void Inventory3DManager_Display(void*);

void ContainerMenuBase_PreDisplay(Object* apArg1)
{
    Inventory3DManager_Display(&apArg1->m8);
}
}   // namespace f4m_140b0a800

// @f4 0x140b0a810
// ContainerMenuBase::AdvanceMovie   containermenubase.cpp:667
namespace f4m_140b0a820 {
struct FrameUpdate_140b0a820 {
    float elapsed;
    float reserved;
};

struct BarterMenuState_140b0a820 { char unknown; };
extern const float DAT_1437815e0;
extern float nsContainerMenuBase_FrameTimeDelta;
void Inventory3DManager_RotateModel(BarterMenuState_140b0a820* state, const FrameUpdate_140b0a820& update);

class GameMenuBase {
    char unknown[0x2a0];
public:
    void AdvanceMovie(float elapsed, unsigned frame);
};

struct BarterMenu : GameMenuBase {
    BarterMenuState_140b0a820 state;

    void ContainerMenuBase_AdvanceMovie(float elapsed, unsigned frame);
};

void BarterMenu::ContainerMenuBase_AdvanceMovie(float elapsed, unsigned frame)
{
    AdvanceMovie(elapsed, frame);
    nsContainerMenuBase_FrameTimeDelta = elapsed;
    FrameUpdate_140b0a820 update = { DAT_1437815e0 * elapsed, 0.0f };
    Inventory3DManager_RotateModel(&state, update);
}
}   // namespace f4m_140b0a820

// @f4 0x140b0a870
// ContainerMenuBase::MapCodeObjectFunctions   containermenubase.cpp:685
namespace f4m_140b0a880 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ContainerMenuBase_MapCodeObjectFunctions(char* arg0)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "PlaySound", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "transferItem", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "onIntroAnimComplete", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "show3D", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "exitMenu", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "takeAllItems", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getItemValue", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "updateItemPickpocketInfo", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getSelectedItemEquippable", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "getSelectedItemEquipped", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "toggleSelectedItemEquipped", 0xA);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "confirmInvest", 0xB);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "sendXButton", 0xC);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "sendYButton", 0xD);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "updateSortButtonLabel", 0xF);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "sortItems", 0x10);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(arg0, "inspectItem", 0x11);
}
}   // namespace f4m_140b0a880

// @f4 0x140b0a9f0
// ContainerMenuBase::ShouldHandleEvent   containermenubase.cpp:811
namespace f4m_140b0aa00 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t UserEvents_QRightStick(void);
extern uint64_t IMenu_ShouldHandleEvent(uint64_t, uint64_t);

uint8_t ContainerMenuBase_ShouldHandleEvent(int64_t argument1,int64_t *argument2)
{
  int64_t *value1;
  int64_t *value2;
  char value3;

  if ((*(char *)(argument1 + 0x41d) != '\0') || (*(char *)(argument1 + 0x41c) != '\0')) {
    return 0;
  }
  value1 = (int64_t *)UserEvents_QRightStick();
  value2 = (int64_t *)((Callback1R)(*(uint64_t *)(*argument2 + 0x10)))((uint64_t)(argument2));
  if ((*value2 == *value1) || (value3 = (char)(IMenu_ShouldHandleEvent((uint64_t)(argument1), (uint64_t)(argument2))), value3 != '\0')) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_140b0aa00

// @f4 0x140b0af50
// ContainerMenuBase::ItemSorter::IncrementSort   containermenubase.cpp:171
namespace f4m_140b0af60 {
class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        enum SORT_ON_FIELD {
            SOF_COUNT = 7
        };

        void IncrementSort();

        SORT_ON_FIELD CurrentSortA[14];
        unsigned int CurrentTab;
    };
};

// Mask per CurrentTab index (initialized data in .dataapr): 0xffffffff, 2, 4, 8, 0x200, 0x400, 0x800, 0x1000, ...
extern unsigned int nsContainerMenuUtils_ContainerFilterTabsA[];

static inline unsigned int GetSortFieldTabMask(ContainerMenuBase::ItemSorter::SORT_ON_FIELD aeField) {
    unsigned int uiMask = 0;
    switch (aeField) {
    case 0:
    case 5:
    case 6:
        uiMask = 0xFFFFFFFF;
        break;
    case 1:
        uiMask = 6;
        break;
    case 2:
    case 4:
        uiMask = 2;
        break;
    }
    return uiMask;
}

// src: PC_PDB_2019 0x140b0af60
void ContainerMenuBase::ItemSorter::IncrementSort() {
    unsigned int uiNewSort = SOF_COUNT;
    unsigned int uiField = CurrentSortA[CurrentTab];
    do {
        uiField = (uiField + 1) % SOF_COUNT;
        if ((GetSortFieldTabMask(static_cast<SORT_ON_FIELD>(uiField)) & nsContainerMenuUtils_ContainerFilterTabsA[CurrentTab]) > 0) {
            uiNewSort = uiField;
        }
    } while (uiNewSort == SOF_COUNT);
    CurrentSortA[CurrentTab] = static_cast<SORT_ON_FIELD>(uiNewSort);
}
}   // namespace f4m_140b0af60

// @f4 0x140b0b000
// ContainerMenuBase::ItemSorter::operator()   containermenubase.cpp:191
namespace f4m_140b0b010 {
class InventoryUserUIInterfaceEntry {
public:
    unsigned int itemID;

    const unsigned short* GetStackIDs() const {
        return stackIDs.capacity & kInlineStackIDs ? stackIDs.local : stackIDs.heap;
    }

private:
    enum { kInlineStackIDs = 0x80000000u };

    struct StackIndexArray {
        unsigned int capacity;
        union {
            unsigned short local[4];
            unsigned short* heap;
        };
        unsigned int count;
    } stackIDs;
};

class ContainerMenuBase {
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry& lhs, const InventoryUserUIInterfaceEntry& rhs) const;

    private:
        enum SORT_ON_FIELD {
            kSortByName,
        };

        static int Sort(unsigned int lhsItemID, unsigned int rhsItemID, unsigned int lhsStackID,
                        unsigned int rhsStackID, SORT_ON_FIELD sortField);

        SORT_ON_FIELD sortFields[14];
        unsigned int activeList;
    };
};

// src: PC_PDB_2019 0x140b0b010
int ContainerMenuBase::ItemSorter::operator()(const InventoryUserUIInterfaceEntry& lhs,
                                              const InventoryUserUIInterfaceEntry& rhs) const {
    const unsigned int rhsStackID = rhs.GetStackIDs()[0];
    const unsigned int lhsStackID = lhs.GetStackIDs()[0];
    const SORT_ON_FIELD field = sortFields[activeList];
    const unsigned int rhsItemID = rhs.itemID;
    return Sort(lhs.itemID, rhsItemID, lhsStackID, rhsStackID, field);
}
}   // namespace f4m_140b0b010

// @f4 0x140b0b790
// ContainerMenuBase::SetContainerRef   containermenubase.cpp:631
namespace f4m_140b0b7a0 {
void InventoryUserUIInterface_SetInventoryRef(char*, uint32_t*);
void DisableHeavyItemsFunc_FindEncumbrance(void*, uint32_t*);
void BSTEventSource_RegisterSink(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ContainerMenuBase_SetContainerRef(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x428)) = value1;
    {
        uint32_t out1 = value1;
        DisableHeavyItemsFunc_FindEncumbrance((arg0 + 0x418), &out1);
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x428));
    {
        uint32_t out1 = value3;
        InventoryUserUIInterface_SetInventoryRef((arg0 + 0x220), &out1);
    }
    BSTEventSource_RegisterSink((arg0 + 0x220), (arg0 + 0xE0));
}
}   // namespace f4m_140b0b7a0

// @f4 0x140b0b800
// ContainerMenuBase::SetContainerMenuMode   containermenubase.cpp:624
namespace f4m_140b0b810 {
void BSGFxShaderFXTarget_SetToHUDColor(char*, bool);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ContainerMenuBase_SetContainerMenuMode(char* arg0, uint32_t arg1)
{
    uint32_t value1 = arg1 - 1;
    *reinterpret_cast<uint32_t*>((arg0 + 0x410)) = arg1;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x178));
    bool value3 = value1 <= 1;
    BSGFxShaderFXTarget_SetToHUDColor(value2, value3);
}
}   // namespace f4m_140b0b810

// @f4 0x140b0b9f0
// ContainerMenuBase::GetPlayerOwnsItem   containermenubase.cpp:1030
namespace f4m_140b0ba00 {
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Entry_140b0ba00
{
    void* first;
    void* second;
};

struct Holder_140b0ba00
{
    char pad00[0x58];
    Entry_140b0ba00* entries;           // 0x58
    uint32_t capacity;                  // 0x60
    char pad64[4];
    uint32_t count;                     // 0x68
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;     // 0x78

    Entry_140b0ba00* begin() const { return count == 0 ? 0 : entries; }
    Entry_140b0ba00* end() const { return count == 0 ? 0 : entries + count; }
};

struct Player_140b0ba00
{
    char pad00[0xf8];
    Holder_140b0ba00* holder;           // 0xf8
};

struct Closure_140b0ba00
{
    Entry_140b0ba00* target;
    bool* found;
};

struct Visitor_140b0ba00
{
    void* context;
    Closure_140b0ba00* closure;
};

struct Manager_140b0ba00;

extern Player_140b0ba00* pPlayer;

Manager_140b0ba00* TESObjectREFR_HasContainer(Player_140b0ba00* ref) throw();
void* BGSInventoryItem_GetScratchItem() throw();
void TESContainer_ForEachContainerObject(Manager_140b0ba00* manager, Visitor_140b0ba00* visitor) throw();

bool ContainerMenuBase_GetPlayerOwnsItem(Entry_140b0ba00* target)
{
    bool found = false;
    Closure_140b0ba00 closure = { target, &found };
    Player_140b0ba00* player = pPlayer;
    Holder_140b0ba00* holder = player->holder;
    if (holder)
    {
        BSAutoReadLock guard(&holder->lock);
        Entry_140b0ba00* it = holder->begin();
        Entry_140b0ba00* last = holder->end();
        for (; it != last; ++it)
        {
            if (it == closure.target)
                *closure.found = true;
            if (*closure.found)
                break;
        }
    }
    else
    {
        Manager_140b0ba00* manager = TESObjectREFR_HasContainer(player);
        if (manager)
        {
            Visitor_140b0ba00 visitor = { BGSInventoryItem_GetScratchItem(), &closure };
            TESContainer_ForEachContainerObject(manager, &visitor);
        }
    }
    return found;
}
}   // namespace f4m_140b0ba00

// @f4 0x140b0bad0
// ContainerMenuBase::ProcessEvent   containermenubase.cpp:1061
namespace f4m_140b0bae0 {
extern "C" void* InterfaceStrings_QExamineMenu();

extern "C" uint32_t ContainerMenuBase_ProcessEvent(void* self, void* arg)
{
    void* result = InterfaceStrings_QExamineMenu();
    uint64_t value = *reinterpret_cast<uint64_t*>(result);
    if (*reinterpret_cast<uint64_t*>(arg) == value && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(arg) + 8) == 0) {
        uint8_t* obj = reinterpret_cast<uint8_t*>(self) - 0xE8;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, void*);
        Func func = reinterpret_cast<Func>(vtable[0xE8 / 8]);
        func(obj, nullptr);
    }
    return 0;
}
}   // namespace f4m_140b0bae0

// @f4 0x140b0bb20
// ContainerMenuBase::ConfirmInvestment   containermenubase.cpp:980
namespace f4m_140b0bb30 {
class ContainerMenuBase;

// src: RTTI (slot 20 of ContainerMenuBase's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ContainerMenuBase_ConfirmInvestment(ContainerMenuBase* object)
{
}
}   // namespace f4m_140b0bb30

// @f4 0x140b0bb30
// ContainerMenuBase::GetDisplayBarterValues   containermenubase.cpp:986
namespace f4m_140b0bb40 {
class ContainerMenuBase;

bool ContainerMenuBase_GetDisplayBarterValues(const ContainerMenuBase*)
{
    return false;
}
}   // namespace f4m_140b0bb40

// @f4 0x140b0bb40
// ContainerMenuBase::GetCanEquipItem   containermenubase.cpp:1010
namespace f4m_140b0bb50 {
class BarterMenu;

bool ContainerMenuBase_GetCanEquipItem(const BarterMenu*)
{
    return false;
}
}   // namespace f4m_140b0bb50

// @f4 0x140b0bb50
// ContainerMenuBase::GetIsItemEquipped   containermenubase.cpp:1016
namespace f4m_140b0bb60 {
class BarterMenu;

bool ContainerMenuBase_GetIsItemEquipped(const BarterMenu*)
{
    return false;
}
}   // namespace f4m_140b0bb60

// @f4 0x140b0bb60
// ContainerMenuBase::ToggleItemEquipped   containermenubase.cpp:1022
namespace f4m_140b0bb70 {
class BarterMenu;

// src: RTTI (slot 25 of BarterMenu's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ContainerMenuBase_ToggleItemEquipped(BarterMenu* object)
{
}
}   // namespace f4m_140b0bb70

// @f4 0x140b0bb70
// ContainerMenuBase::GetItemValue   containermenubase.cpp:1002
namespace f4m_140b0bb80 {
// A small array that keeps up to N elements in place; the top bit of the first word marks local storage.
template <class T, int N> class BSTSmallArray
{
public:
	uint32_t uiCapacity;
	union
	{
		T* pHeap;
		T Local[N];
	};
	uint32_t uiSize;

	const T* GetData() const { return (uiCapacity & 0x80000000) ? Local : pHeap; }
	const T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }
};

struct InventoryUserUIInterfaceEntry
{
	uint32_t uiHandleID;
	BSTSmallArray<uint16_t, 1> StackIndex;
};

extern const InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

class InventoryUserUIInterface
{
public:
	const InventoryUserUIInterfaceEntry* EntryData() const
	{
		return *(const InventoryUserUIInterfaceEntry* const*)((const char*)this + 0x60);
	}
	uint32_t EntryCount() const { return *(const uint32_t*)((const char*)this + 0x70); }
	bool Suppressed() const { return *(const bool*)((const char*)this + 0x78); }

	const InventoryUserUIInterfaceEntry& GetEntry(int aiIndex) const
	{
		if (!Suppressed() && aiIndex >= 0 && (uint32_t)aiIndex < EntryCount())
			return EntryData()[(uint32_t)aiIndex];
		return InventoryUserUIInterface_INVALID_ENTRY;
	}
};

class BGSInventoryItem
{
public:
	int GetInventoryValue(uint32_t auiStackID, bool abUseBaseValue) const;
};

class BGSInventoryInterface
{
public:
	const BGSInventoryItem* RequestInventoryItem(const uint32_t& auiHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

class ContainerMenuBase
{
public:
	virtual ~ContainerMenuBase();

	const InventoryUserUIInterface& PlayerInv() const { return *(const InventoryUserUIInterface*)((const char*)this + 0x1a0); }
	const InventoryUserUIInterface& ContainerInv() const { return *(const InventoryUserUIInterface*)((const char*)this + 0x220); }

protected:
	virtual unsigned int GetItemValue(int aItemIndex, bool aInContainer);
};

// src: PC_PDB_2019 0x140b0bb80
unsigned int ContainerMenuBase::GetItemValue(int aItemIndex, bool aInContainer)
{
	const InventoryUserUIInterfaceEntry& entry = aInContainer ? ContainerInv().GetEntry(aItemIndex) : PlayerInv().GetEntry(aItemIndex);
	const BGSInventoryItem* pitem = DAT_1458d4980->RequestInventoryItem(entry.uiHandleID);
	if (pitem)
		return pitem->GetInventoryValue(entry.StackIndex[0], false);
	return 0;
}
}   // namespace f4m_140b0bb80

// @f4 0x140b0bc30
// ContainerMenuBase::GetInventoryItemByListIndex   containermenubase.cpp:994
namespace f4m_140b0bc40 {
extern "C" uint8_t InventoryUserUIInterface_INVALID_ENTRY[];

void* ContainerMenuBase_GetInventoryItemByListIndex(uint8_t* self, uint8_t flag, int32_t idx)
{
    if (flag) {
        if (!self[0x298] && idx >= 0 && static_cast<uint32_t>(idx) < *reinterpret_cast<uint32_t*>(self + 0x290)) {
            return *reinterpret_cast<uint8_t**>(self + 0x280) + static_cast<uint32_t>(idx) * 0x20ULL;
        }
    } else {
        if (!self[0x218] && idx >= 0 && static_cast<uint32_t>(idx) < *reinterpret_cast<uint32_t*>(self + 0x210)) {
            return *reinterpret_cast<uint8_t**>(self + 0x200) + static_cast<uint32_t>(idx) * 0x20ULL;
        }
    }
    return InventoryUserUIInterface_INVALID_ENTRY;
}
}   // namespace f4m_140b0bc40

// @f4 0x140b0c0f0
// ContainerMenuBase::UpdateItemPickpocketInfo   containermenubase.cpp:903
namespace f4m_140b0c100 {
class BarterMenu;

// src: RTTI (slot 31 of BarterMenu's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ContainerMenuBase_UpdateItemPickpocketInfo(BarterMenu* object)
{
}
}   // namespace f4m_140b0c100

// @f4 0x140b0c2c0
// ContainerMenuBase::ClampItemAmountByWeight   containermenubase.cpp:847
namespace f4m_140b0c2d0 {
struct FUN_140b0c2d0_Part
{
    void DisableHeavyItemsFunc_IsItemTooHeavy(void* a, void* b, void* c, void* d, bool flag);
    uint8_t data[8];
};

// Reasoned: forwards to the part at 0x418.
struct FUN_140b0c2d0_Owner
{
    void ContainerMenuBase_ClampItemAmountByWeight(void* a, void* b, void* c, void* d, bool flag);

    uint8_t            unk000[0x418];
    FUN_140b0c2d0_Part part; // 0x418
};

void FUN_140b0c2d0_Owner::ContainerMenuBase_ClampItemAmountByWeight(void* a, void* b, void* c, void* d, bool flag)
{
    part.DisableHeavyItemsFunc_IsItemTooHeavy(a, b, c, d, flag);
}
}   // namespace f4m_140b0c2d0

// @f4 0x140b0c2e0
// ContainerMenuBase::UpdateList_Helper   containermenubase.cpp:909
namespace f4m_140b0c2f0 {
struct Target_140b0c2f0 {
    uint8_t unk00[0x78];
    uint8_t dirty;                  // 78
};

struct Source_140b0c2f0 {
    void* first;                    // 00
    uint64_t unk08;
    uint64_t second;                // 10
};

struct PointerArray_140b0c2f0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;              // 10
};

struct Context_140b0c2f0 {
    uint8_t unk000[0xf0];
    uint8_t first[0x3c];            // f0
    uint8_t second[4];              // 12c
};

void InventoryUserUIInterface_UpdateInventory_Partial(Target_140b0c2f0* target, PointerArray_140b0c2f0* array, uint64_t key, void* slot);
void Value_ObjectInterface_RemoveElements(void* first, uint64_t second, uint32_t a, uint32_t b);
void InventoryUserUIInterface_ClearEntries(Target_140b0c2f0* target);
void InventoryUserUIInterface_AddEntries(Target_140b0c2f0* target, uint64_t key, void* slot);

void ContainerMenuBase_UpdateList_Helper(Context_140b0c2f0* context, Target_140b0c2f0* target, PointerArray_140b0c2f0* array, Source_140b0c2f0* source, uint64_t key, bool useFirst)
{
    if (array->base.size != 0) {
        InventoryUserUIInterface_UpdateInventory_Partial(target, array, key, useFirst ? context->first : context->second);
        if (array->allocator.data) {
            array->allocator.Deallocate();
            array->base.size = 0;
        }
    } else {
        Value_ObjectInterface_RemoveElements(source->first, source->second, 0, 0xffffffff);
        void* slot = useFirst ? context->first : context->second;
        InventoryUserUIInterface_ClearEntries(target);
        InventoryUserUIInterface_AddEntries(target, key, slot);
        target->dirty = 0;
    }
}
}   // namespace f4m_140b0c2f0

// @f4 0x140b0c3b0
// ContainerMenuBase::ShowCurrent3D   containermenubase.cpp:965
namespace f4m_140b0c3c0 {
extern "C" void Inventory3DManager_StoreModelXRotation(void* self);
extern "C" void Inventory3DManager_LoadInventoryItem(void* self, void* ptr);
extern "C" float nsContainerMenuBase_CurrentZoom;

struct Cls_140b0c3c0 {
    void* vtable;
};

extern "C" void ContainerMenuBase_ShowCurrent3D(Cls_140b0c3c0* self, int index, uint8_t flag)
{
    void* rbx;
    if (index != -1) {
        void** vtbl = *reinterpret_cast<void***>(self);
        rbx = reinterpret_cast<void*(*)(Cls_140b0c3c0*, uint8_t, int)>(vtbl[0x1b])(self, flag, index);
    } else {
        rbx = nullptr;
    }
    Inventory3DManager_StoreModelXRotation(reinterpret_cast<uint8_t*>(self) + 0x2a0);
    if (rbx != nullptr) {
        Inventory3DManager_LoadInventoryItem(reinterpret_cast<uint8_t*>(self) + 0x2a0, rbx);
    }
    nsContainerMenuBase_CurrentZoom = 0.0f;
}
}   // namespace f4m_140b0c3c0

// @f4 0x140b0c620
// <lambda_0635c13ca4ea74a2914321fed04fd962>::operator()   aiprocess.h:1380
namespace f4m_140b0c630 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_0635c13c_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140b0c630

// @f4 0x140b0c650
// <lambda_6f7e1503b8f339ee9fde9ef257ecba0c>::operator()   aiprocess.h:1395
namespace f4m_140b0c660 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6f7e1503_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140b0c660

// @f4 0x140b0c670
// <lambda_de12c324500ba2a2cb8497cbea757223>::operator()   bgsbasealias.h:166
namespace f4m_140b0c680 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_de12c324_op_call: notify the optional object, then report success.
int lambda_de12c324_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140b0c680

// @f4 0x140b0c6a0
// <lambda_de12c324500ba2a2cb8497cbea757223>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140b0c6b0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_de12c324(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140b0c6b0

// @f4 0x140b0c6d0
// <lambda_617a4a1434408401969de3f78520dbed>::operator()   containermenubase.cpp:206
namespace f4m_140b0c6e0 {
uint64_t BGSInventoryItem_GetDisplayFullName(uint64_t, uint32_t);

uint32_t lambda_617a4a14_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    uint32_t result;
    const uint64_t callResult191 = BGSInventoryItem_GetDisplayFullName(arg2, static_cast<uint32_t>(arg3));
    const uint64_t callResult341 = BGSInventoryItem_GetDisplayFullName(arg4, static_cast<uint32_t>(arg5));
    if (!(callResult191 == 0)) {
        if (!(callResult341 == 0)) {
            result = static_cast<uint32_t>(strncmp(reinterpret_cast<const char*>(callResult191), reinterpret_cast<const char*>(callResult341), static_cast<size_t>(0x104)));
        } else {
            result = (static_cast<uint32_t>(callResult341) | 0xffffffffu);
        }
    } else {
        result = static_cast<uint32_t>(callResult341 != 0);
    }
    return result;
}
}   // namespace f4m_140b0c6e0

// @f4 0x140b0c750
// <lambda_617a4a1434408401969de3f78520dbed>::<helper_func_cdecl>   containermenubase.cpp:214
namespace f4m_140b0c760 {
// Returns the display text stored in an extra-data list at the given index, or NULL.
extern "C" const char* BGSInventoryItem_GetDisplayFullName(const void* list, int index);

// lambda_617a4a14: compare the display text of two extra-data entries.
// A missing left entry is ordered by whether the right entry has text; a missing
// right entry sorts after a present left entry; otherwise compare up to 260 chars.
int lambda_617a4a14(const void* left, int leftIndex, const void* right, int rightIndex)
{
    const char* leftText = BGSInventoryItem_GetDisplayFullName(left, leftIndex);
    const char* rightText = BGSInventoryItem_GetDisplayFullName(right, rightIndex);
    if (leftText)
    {
        if (rightText)
            return strncmp(leftText, rightText, 260);
        return -1;
    }
    return rightText != 0;
}
}   // namespace f4m_140b0c760

// @f4 0x140b0c7f0
// <lambda_0a5a10cbf81523f07a93cef07864ebd7>::operator()   containermenubase.cpp:218
namespace f4m_140b0c800 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned int m20;
};

Object* BGSInventoryItem_GetStackAt(void*, uint32_t);

int lambda_0a5a10cb_op_call(void* apArg1, void* apArg2, uint32_t apArg3, void* apArg4, uint32_t apArg5)
{
    int result = 0;
    Object* stack1 = BGSInventoryItem_GetStackAt(apArg2, apArg3);
    Object* stack2 = BGSInventoryItem_GetStackAt(apArg4, apArg5);
    if (stack1 != 0 && stack2 != 0)
    {
        unsigned int count2 = stack2->m20;
        unsigned int count1 = stack1->m20;
        if (count2 > count1)
        {
            result = result + 1;
        }
        else
        {
            int neg = -1;
            if (count1 > count2)
            {
                result = neg;
            }
        }
    }
    return result;
}
}   // namespace f4m_140b0c800

// @f4 0x140b0c870
// <lambda_0a5a10cbf81523f07a93cef07864ebd7>::<helper_func_cdecl>   containermenubase.cpp:235
namespace f4m_140b0c880 {
struct Item_140b0c880 { char pad00[0x20]; uint32_t value; };
Item_140b0c880* BGSInventoryItem_GetStackAt(void* container, uint32_t key);
int lambda_0a5a10cb(void* a, uint32_t keyA, void* b, uint32_t keyB)
{
    int result = 0;
    Item_140b0c880* first = BGSInventoryItem_GetStackAt(a, keyA);
    Item_140b0c880* second = BGSInventoryItem_GetStackAt(b, keyB);
    if (first && second) { if (second->value > first->value) result = 1; else if (first->value > second->value) result = -1; }
    return result;
}
}   // namespace f4m_140b0c880

// @f4 0x140b0c960
// <lambda_0310f5cbfdeb9a5d5c44c7004bcb675c>::operator()   containermenubase.cpp:252
namespace f4m_140b0c970 {
extern "C" int BGSInventoryItem_GetInventoryValue(void* self, uint32_t a, uint32_t b);

extern "C" int lambda_0310f5cb_op_call(void* self, void* a, uint32_t b, void* c, uint32_t d)
{
    int r1 = BGSInventoryItem_GetInventoryValue(a, b, 0);
    int r2 = BGSInventoryItem_GetInventoryValue(c, d, 0);
    if (r2 > r1) {
        return 1;
    }
    return (r1 <= r2) ? 0 : -1;
}
}   // namespace f4m_140b0c970

// @f4 0x140b0c9c0
// <lambda_0310f5cbfdeb9a5d5c44c7004bcb675c>::<helper_func_cdecl>   containermenubase.cpp:260
namespace f4m_140b0c9d0 {
// lambda_0310f5cb: sort comparator. Looks up the value of each side under its own key and orders
// by descending value: 1 when the right side's value is greater, -1 when the left side's is,
// and 0 when they are equal.

struct ValueSource;

int BGSInventoryItem_GetInventoryValue(ValueSource* a_source, unsigned int a_key, int a_unk);

int lambda_0310f5cb(ValueSource* a_lhs, unsigned int a_lhsKey, ValueSource* a_rhs, unsigned int a_rhsKey)
{
    int lhs = BGSInventoryItem_GetInventoryValue(a_lhs, a_lhsKey, 0);
    int rhs = BGSInventoryItem_GetInventoryValue(a_rhs, a_rhsKey, 0);
    if (rhs > lhs) {
        return 1;
    }
    return lhs > rhs ? -1 : 0;
}
}   // namespace f4m_140b0c9d0

// @f4 0x140b0cc30
// <lambda_45b371ad993ba56e1ce6873f7b340668>::<helper_func_cdecl>   containermenubase.cpp:281
namespace f4m_140b0cc40 {
void lambda_45b371ad_op_call(uint32_t, void*, uint32_t, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void lambda_45b371ad(void* p0, uint32_t p1, void* p2, uint32_t p3)
{
    lambda_45b371ad_op_call(0, p0, p1, p2, p3);
}
}   // namespace f4m_140b0cc40

// @f4 0x140b0cc70
// <lambda_6b86165f639c1abbb81283524aaf2bc8>::operator()   containermenubase.cpp:285
namespace f4m_140b0cc80 {
// addr: 0x140b0cc80
// src: reasoned, PC_PDB_2019 0x140b0cc80
// ContainerMenuBase sort comparator lambda, orders two inventory items by an instance data value


class TBO_InstanceData_140b0cc80
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual uint32_t GetValue() const;   // 0x78
};

class BGSInventoryItem_140b0cc80
{
public:
    TBO_InstanceData_140b0cc80* BGSInventoryItem_GetInstanceData(uint32_t auiStackID) const;
};

struct ContainerMenuBaseLambda_140b0cc80
{
    int lambda_6b86165f_op_call(const BGSInventoryItem_140b0cc80* apItem1, uint32_t auiStackID1, const BGSInventoryItem_140b0cc80* apItem2, uint32_t auiStackID2) const;
};

int ContainerMenuBaseLambda_140b0cc80::lambda_6b86165f_op_call(const BGSInventoryItem_140b0cc80* apItem1, uint32_t auiStackID1, const BGSInventoryItem_140b0cc80* apItem2, uint32_t auiStackID2) const
{
    TBO_InstanceData_140b0cc80* pData1 = apItem1 ? apItem1->BGSInventoryItem_GetInstanceData(auiStackID1) : 0;
    TBO_InstanceData_140b0cc80* pData2 = apItem2 ? apItem2->BGSInventoryItem_GetInstanceData(auiStackID2) : 0;
    int iResult = 0;
    if (pData1 && pData2)
    {
        uint32_t uiValue1 = pData1->GetValue();
        uint32_t uiValue2 = pData2->GetValue();
        if (uiValue2 > uiValue1)
            return 1;
        if (uiValue1 > uiValue2)
            iResult = -1;
    }
    return iResult;
}
}   // namespace f4m_140b0cc80

// @f4 0x140b0cd10
// <lambda_6b86165f639c1abbb81283524aaf2bc8>::<helper_func_cdecl>   containermenubase.cpp:306
namespace f4m_140b0cd20 {
void lambda_6b86165f_op_call(uint32_t, void*, uint32_t, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void lambda_6b86165f(void* p0, uint32_t p1, void* p2, uint32_t p3)
{
    lambda_6b86165f_op_call(0, p0, p1, p2, p3);
}
}   // namespace f4m_140b0cd20

// @f4 0x140b0cda0
// <lambda_3a6dacf16d4e6e26b3aa18f10f00ac65>::operator()   containermenubase.cpp:1089
namespace f4m_140b0cdb0 {
namespace BSContainer {
	enum ForEachResult {
		kStop = 0,
		kContinue = 1
	};
}

bool ExtraDataList_HasQuestObjectAlias(const ExtraDataList* a_list);

struct Stack {
	void* dispatch;
	uint64_t referenceState;
	Stack* next;
	ExtraDataList* extra;
};

struct ComponentCount;
class MiscItem;

template<class T>
T* CheckedCast(TESForm* form)
{
	if (form && form->cFormType == T::kFormType)
		return static_cast<T*>(form);
	return nullptr;
}

class MiscItem : public TESForm {
public:
	static const uint8_t kFormType = 0x23;
	uint8_t pad20[0x138];
	BSTArray<ComponentCount, BSTArrayHeapAllocator>* componentData;
};

struct InventoryItem {
	TESForm* object;
	Stack* extraDataList;
};

struct ContainerItemLambda {
	bool* result;

	BSContainer::ForEachResult operator()(const InventoryItem& arItem);
};

// src: PC_PDB_2019 0x140b0cdb0
BSContainer::ForEachResult ContainerItemLambda::operator()(const InventoryItem& arItem)
{
	bool* flag = result;
	Stack* entry = arItem.extraDataList;
	while (entry) {
		if (!ExtraDataList_HasQuestObjectAlias(entry->extra)) {
			TESForm* form = arItem.object;
			MiscItem* misc = (form && form->cFormType == 0x23) ? CheckedCast<MiscItem>(form) : nullptr;
			if (misc && misc->componentData && misc->componentData->size != 0)
				*flag = true;
		}
		entry = entry->next;
		if (*flag == false)
			continue;
		break;
	}
	return *result ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140b0cdb0

// @f4 0x140b0ce70
// <lambda_007edd8bc19650df6939ae95c9b3146a>::operator()   containermenubase.cpp:1090
namespace f4m_140b0ce80 {
// addr: 0x140b0ce80
// src: public symbol PC_PDB_2019 0x140b0ce80
// <lambda_007edd8bc19650df6939ae95c9b3146a>::operator()
// ContainerMenuBase: flags a misc item that carries components unless the
// stack is a quest object alias, and keeps iterating while the flag is clear.

class ExtraDataList_140b0ce80
{
public:
    // ExtraDataList::HasQuestObjectAlias
    bool ExtraDataList_HasQuestObjectAlias() const;
};

// component array header of a misc item
struct ComponentArray_140b0ce80
{
    char pad00[0x10];
    unsigned int uiSize;
};

struct TESForm_140b0ce80
{
    char pad00[0x1a];
    unsigned char ucFormType;
};

struct TESObjectMISC_140b0ce80 : TESForm_140b0ce80
{
    char pad1b[0x158 - 0x1b];
    ComponentArray_140b0ce80* pComponents;
};

// null-preserving downcast
inline TESObjectMISC_140b0ce80* StaticCastMisc_140b0ce80(TESForm_140b0ce80* apForm)
{
    if (!apForm)
        return 0;
    return (TESObjectMISC_140b0ce80*)apForm;
}

struct ItemStack_140b0ce80
{
    char pad00[0x18];
    ExtraDataList_140b0ce80* pExtra;
};

// lambda capture block
struct ContainerLambda_140b0ce80
{
    TESForm_140b0ce80** ppForm;
    bool* pbFound;

    unsigned int lambda_007edd8b_op_call(ItemStack_140b0ce80* arStack);
};

unsigned int ContainerLambda_140b0ce80::lambda_007edd8b_op_call(ItemStack_140b0ce80* arStack)
{
    if (!arStack->pExtra->ExtraDataList_HasQuestObjectAlias())
    {
        TESForm_140b0ce80* pForm = *ppForm;
        TESObjectMISC_140b0ce80* pMisc = (pForm && pForm->ucFormType == 0x23) ? StaticCastMisc_140b0ce80(pForm) : 0;
        if (pMisc && pMisc->pComponents && pMisc->pComponents->uiSize != 0)
            *pbFound = true;
    }
    return *pbFound == false;
}
}   // namespace f4m_140b0ce80

// @f4 0x140b0cef0
// <lambda_c3cf15059085d8c6ed9e2701679a2dce>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b0cf00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c3cf1505_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0cf00

// @f4 0x140b0cf70
// <lambda_a34cd73c05b1844869f1830a02a30ee1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b0cf80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a34cd73c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0cf80

// @f4 0x140b0cff0
// <lambda_a0dd75eb55433ff6189dd20aa1abacd6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b0d000 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a0dd75eb_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0d000

// @f4 0x140b0d070
// <lambda_ebad1f3690cddad6b3298dfec0c21ea5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b0d080 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ebad1f36_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0d080

// @f4 0x140b0d0f0
// <lambda_9c02b029150096a900879fca33b66e67>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b0d100 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9c02b029_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0d100

// @f4 0x140b0d180
// <lambda_c0ded55a5cd259ed694164fd5c0e53c4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b0d190 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c0ded55a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b0d190

// @f4 0x140b0d1a0
// <lambda_c0ded55a5cd259ed694164fd5c0e53c4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b0d1b0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_c0ded55a(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b0d1b0

// @f4 0x140b0d1f0
// <lambda_78ce9aba84b8c17cf08c350825a9b651>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b0d200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_78ce9aba_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b0d200

// @f4 0x140b0d240
// <lambda_78ce9aba84b8c17cf08c350825a9b651>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b0d250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_78ce9aba(ManagedObject* const& object)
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
}   // namespace f4m_140b0d250

// @f4 0x140b0d2a0
// <lambda_d778071fa44755b8cf16382bb2cebe5a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b0d2b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d778071f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b0d2b0

// @f4 0x140b0d2f0
// <lambda_d778071fa44755b8cf16382bb2cebe5a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b0d300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d778071f(ManagedObject* const& object)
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
}   // namespace f4m_140b0d300

// @f4 0x140b0d350
// <lambda_750f171f98c891b3b0cf23ccb089619a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b0d360 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_750f171f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b0d360

// @f4 0x140b0d370
// <lambda_750f171f98c891b3b0cf23ccb089619a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b0d380 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_750f171f(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b0d380

// @f4 0x140b0d3a0
// <lambda_1406d8959c1182ce917bc0ebf34f454b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b0d3b0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_1406d895_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b0d3b0

// @f4 0x140b0d3c0
// <lambda_1406d8959c1182ce917bc0ebf34f454b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b0d3d0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_1406d895(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b0d3d0

// @f4 0x140b0d430
// <lambda_5dd57bdfa22087c5c13ad92eba25dd86>::operator()   aiprocess.h:1441
namespace f4m_140b0d440 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_5dd57bdf_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b0d440

// @f4 0x140b0d470
// <lambda_3421db501d7a4e79c29e480c87a370b1>::operator()   aiprocess.h:1453
namespace f4m_140b0d480 {
void BSTArray_Add_2(void* apArg1);

int lambda_3421db50_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140b0d480

// @f4 0x140b0d490
// <lambda_d2e32f9e07836fa4e9cc213fea9c4862>::operator()   inventoryuseruiinterface.h:253
namespace f4m_140b0d4a0 {
char* BGSInventoryInterface_GetObjectA(char*);
extern char* DAT_1458d4980;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool lambda_d2e32f9e_op_call()
{
    char* value1 = DAT_1458d4980;
    char* result2 = BGSInventoryInterface_GetObjectA(value1);
    bool value3 = result2 == 0;
    return value3;
}
}   // namespace f4m_140b0d4a0

// @f4 0x140b0d4c0
// <lambda_d2e32f9e07836fa4e9cc213fea9c4862>::<helper_func_cdecl>   inventoryuseruiinterface.h:253
namespace f4m_140b0d4d0 {
extern void* DAT_1458d4980;

void* BGSInventoryInterface_GetObjectA(void* singleton, void* object);

bool lambda_d2e32f9e(void* object)
{
    return BGSInventoryInterface_GetObjectA(DAT_1458d4980, object) == nullptr;
}
}   // namespace f4m_140b0d4d0

// @f4 0x140b0d520
// <lambda_1726fa33ba5fe02f2861e3f0136c0e87>::operator()   inventoryuseruiinterface.h:263
namespace f4m_140b0d530 {
extern "C" void* DAT_1458d4980;
extern "C" void* BGSInventoryInterface_GetObjectA(void* self);
extern "C" void InventoryUserUIUtils_ShouldPerformPartialUpdate(void* self, void* a, uint32_t b, uint32_t c);

extern "C" void lambda_1726fa33_op_call(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = *reinterpret_cast<uint8_t**>(p + 0x10);
    uint8_t* rdi = *reinterpret_cast<uint8_t**>(p + 0x8);
    void* obj = BGSInventoryInterface_GetObjectA(DAT_1458d4980);
    uint32_t r9 = *rbx;
    uint32_t r8 = *rdi;
    void* rdx = *reinterpret_cast<void**>(p);
    InventoryUserUIUtils_ShouldPerformPartialUpdate(obj, rdx, r8, r9);
}
}   // namespace f4m_140b0d530

// @f4 0x140b0d590
// <lambda_7fe1c1d2ea0b83bb8783bb95b160ac89>::operator()   inventoryuseruiinterface.h:269
namespace f4m_140b0d5a0 {
// Lambda comparing an inventory item with its successor (src: PDB 1.10.155).

// src: PDB 1.10.155 - BGSInventoryItem::Stack
struct InventoryStack
{
    virtual bool dtr_Stack(const void** auiStackID, unsigned int a3) = 0; // src: PDB 1.10.155
};

// Two consecutive BGSInventoryItem records: item[0] then item[1].
struct InventoryItemPair
{
    const void* pObject;        // +0x00 item[0].pObject
    InventoryStack* pStack;     // +0x08 item[0].spStackData.pPtr
    const void* pNextObject;    // +0x10 item[1].pObject
    InventoryStack* pNextStack; // +0x18 item[1].spStackData.pPtr
};

extern "C" bool InventoryUserUIUtils_ShouldPerformPartialUpdate(const void* aStackID, const void* aItems, bool aStackHasVtable,
                              bool aNextHasVtable);

bool lambda_7fe1c1d2_op_call(InventoryItemPair* arItem, const void** auiStackID, unsigned int a3)
{
    if (InventoryUserUIUtils_ShouldPerformPartialUpdate(*auiStackID, arItem->pObject, *(const bool*)arItem->pStack,
                      *(const bool*)arItem->pNextObject))
    {
        if (arItem->pNextStack->dtr_Stack(auiStackID, a3))
            return true;
    }
    return false;
}
}   // namespace f4m_140b0d5a0

// @f4 0x140b0d720
// <lambda_a18ae24345c8d820a2cd8b4591f5efcc>::operator()   aiprocess.h:1441
namespace f4m_140b0d730 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_a18ae243_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b0d730

// @f4 0x140b0d780
// <lambda_ae555a8627ab86319699225258c7636f>::operator()   inventoryuseruiinterface.h:213
namespace f4m_140b0d790 {
struct Registry_140b0d790;
struct Target_140b0d790;

// A pair handed to the target: a kind (1) and a running count.
struct CountEntry_140b0d790
{
	int m_kind;   // 00
	int m_count;  // 04

	CountEntry_140b0d790(int a_kind, int a_count) : m_kind(a_kind), m_count(a_count) {}
};

extern Registry_140b0d790* DAT_1458d4980;
void* BGSInventoryInterface_GetObjectA(Registry_140b0d790* a_registry, void* a_item);
void BSTEventSource_Notify(Target_140b0d790* a_target, const CountEntry_140b0d790& a_entry);

// A visitor over items: a running count and the target that receives an entry for each item not yet registered.
struct CountingVisitor_140b0d790
{
	void* m_unk00;                // 00
	int* m_count;                 // 08
	Target_140b0d790* m_target;   // 10

	int lambda_ae555a86_op_call(void* a_item, bool* a_notRegistered);
};

// Looks a_item up in the registry DAT_1458d4980 and reports whether it is missing; a missing item hands the target an
// entry of kind 1 with the current count, a registered one bumps the count. Always returns 1 (go on).
int CountingVisitor_140b0d790::lambda_ae555a86_op_call(void* a_item, bool* a_notRegistered)
{
	*a_notRegistered = BGSInventoryInterface_GetObjectA(DAT_1458d4980, a_item) == 0;
	int*& count = m_count;
	if (*a_notRegistered) {
		BSTEventSource_Notify(m_target, CountEntry_140b0d790(1, *count));
	} else {
		++*count;
	}
	return 1;
}
}   // namespace f4m_140b0d790

// @f4 0x140b0d810
// <lambda_59b55d5bba330fe11a2a16768c922b88>::operator()   inventoryuseruiinterface.h:213
namespace f4m_140b0d820 {
// src: PC_PDB_2019 0x140b0d820

struct InvInterfaceStateChangeEvent {
    uint32_t type;
    uint32_t count;
};

struct SubContext {
    void* array;
    bool* flag1;
    bool* flag2;
};

struct CaptureContext {
    SubContext* sub;
    uint32_t* counter;
    void* eventSource;

    uint32_t operator()(const uint32_t& iter, bool& abRemove) const;
};

extern void* DAT_1458d4980;

void* BGSInventoryInterface_GetObjectA(void* inventory, const uint32_t& iter);
bool InventoryUserUIUtils_ShouldPerformPartialUpdate(void* boundObject, void* array, bool flag1, bool flag2);
void BSTEventSource_Notify(void* eventSource, const InvInterfaceStateChangeEvent& event);

uint32_t CaptureContext::operator()(const uint32_t& iter, bool& abRemove) const
{
    if (abRemove = InventoryUserUIUtils_ShouldPerformPartialUpdate(BGSInventoryInterface_GetObjectA(DAT_1458d4980, iter), sub->array, *sub->flag1, *sub->flag2)) {
        InvInterfaceStateChangeEvent newRemoveEvent;
        newRemoveEvent.count = *counter;
        newRemoveEvent.type = 1;
        BSTEventSource_Notify(eventSource, newRemoveEvent);
    } else {
        ++(*counter);
    }
    return 1;
}
}   // namespace f4m_140b0d820

// @f4 0x140b0dfe0
// <lambda_24ffc3563a4f51455df628a8d59cdda0>::operator()   inventoryuseruiinterface.h:311
namespace f4m_140b0dff0 {
class ExtraDataList {
public:
  bool CompareListForUI(const ExtraDataList &) const;
};
class TESBoundObject;
struct Stack {
  ExtraDataList *GetExtra() const { return extra; }
  char stackState[0x18];
  ExtraDataList *extra;
};
struct InventoryItem {
  TESBoundObject *object;
};
struct StackFilter {
  virtual bool Accept(InventoryItem &, unsigned);
};
extern bool InventoryUserUIUtils_ShouldPerformPartialUpdate(const TESBoundObject *, void *, bool, bool);
struct UpdateFilter {
  void *items;
  bool *updateWeapons, *updateArmor;
  StackFilter *filter;
  bool accept(InventoryItem &item, unsigned index) const {
    const TESBoundObject *object = item.object;
    return InventoryUserUIUtils_ShouldPerformPartialUpdate(object, items, *updateWeapons, *updateArmor) &&
           filter->Accept(item, index);
  }
};
extern char DAT_142c4b9d0[], DAT_142c496c8[], DAT_142c49db8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *);
struct AllocFunctor {
  const void *vtable;
  void *allocator;
};
struct StackIndices {
  unsigned capacity : 31, local : 1;
  union {
    unsigned short buffer[4];
    unsigned short *heap;
  };
  BSTArrayBase base;
  StackIndices() : capacity(0), local(1) { BSTArrayBase_ctor(&base); }
  void push(const unsigned short &value) {
    AllocFunctor grow = {DAT_142c4b9d0, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity, 2);
    grow.vtable = DAT_142c496c8;
    if (index != ~0u)
      new ((local ? buffer : heap) + index) unsigned short(value);
  }
};
extern void BSTArray_ctor(StackIndices *, const StackIndices *);
struct EntryInfo {
  Stack *stack;
  StackIndices indices;
};
struct EntryList {
  void *scrapHeap;
  EntryInfo *data;
  unsigned capacity;
  unsigned allocatorState;
  BSTArrayBase base;
  void append(const EntryInfo &newEntryInfo) {
    AllocFunctor grow = {DAT_142c49db8, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity,
        sizeof(EntryInfo));
    grow.vtable = DAT_142c496c8;
    if (index != ~0u) {
      EntryInfo *dest = data + index;
      if (dest) {
        dest->stack = newEntryInfo.stack;
        BSTArray_ctor(&dest->indices, &newEntryInfo.indices);
      }
    }
  }
};
enum VisitControl { Continue = 1 };
struct CollectInventoryStacks {
  EntryList &entries;
  unsigned short &stackIndex;
  UpdateFilter &update;
  InventoryItem &item;
  VisitControl operator()(Stack &arStack) const;
};
// src: PC_PDB_2019 0x140b0dff0
VisitControl CollectInventoryStacks::operator()(Stack &arStack) const {
  bool found = false;
  EntryInfo *entry = !entries.base.size ? 0 : entries.data;
  EntryInfo *end = !entries.base.size ? 0 : entries.data + entries.base.size;
  for (; entry != end; ++entry) {
    if (!arStack.GetExtra()->CompareListForUI(*entry->stack->GetExtra())) {
      entry->indices.push(stackIndex);
      found = true;
    }
  }
  if (!found && update.accept(item, stackIndex)) {
    EntryInfo newEntryInfo;

    newEntryInfo.stack = &arStack;
    newEntryInfo.indices.push(stackIndex);
    entries.append(newEntryInfo);
    if (newEntryInfo.indices.local || newEntryInfo.indices.heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(&newEntryInfo.indices);
      newEntryInfo.indices.base.size = 0;
    }
    BSTArrayBase_dtor(&newEntryInfo.indices.base);
  }
  ++stackIndex;
  return Continue;
}
}   // namespace f4m_140b0dff0

// @f4 0x140b0e570
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<ContainerMenuBase::FXQuantityMenu *>   bstarray.inl:629
namespace f4m_140b0e580 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140b0e580 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(PointerArray_140b0e580* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b0e580

// @f4 0x140b0ec00
// BGSInventoryList::ForEach<<lambda_18b0deeb6dce24ae103725028c6d8b7c> >   bgsinventorylist.h:151
namespace f4m_140b0ec10 {
// One entry of the array scanned below.  src: reasoned name
struct ArrayItem {
    void* first;   // +0x00
    void* second;  // +0x08
};

// What the scan reports on: the item it looks for and where to record a hit.
// src: reasoned name
struct ScanRequest {
    ArrayItem* target;  // +0x00
    uint8_t* found;     // +0x08
};

// The table that owns the array and the lock that guards it.  src: reasoned name
struct ItemTable {
    char pad000[0x58];
    ArrayItem* items;    // +0x58
    char pad060[8];
    uint32_t count;      // +0x68
    char pad06c[0x0c];
    BSSpinLock lock;     // +0x78
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(m_lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// Takes the table's lock, records whether the requested item is in the array,
// and releases the lock again.  src: reasoned name
void ScanItems(ItemTable* self, ScanRequest* request)
{
    LockGuard guard(self->lock);

    ArrayItem* begin, *end;
    begin = end = NULL;
    if (self->count != 0) {
        begin = self->items;
        end = begin + self->count;
    }

    for (ArrayItem* item = begin; item != end; ++item) {
        if (item == request->target)
            *request->found = 1;
        if (*request->found)
            break;
    }
}
}   // namespace f4m_140b0ec10

// @f4 0x140b0ec80
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_3a6dacf16d4e6e26b3aa18f10f00ac65> >   bstarray.h:712
namespace f4m_140b0ec90 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_3a6dacf1_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_3a6dacf1_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b0ec90

// @f4 0x140b0ecf0
// BGSInventoryList::ForEach<<lambda_3a6dacf16d4e6e26b3aa18f10f00ac65> >   bgsinventorylist.h:151
namespace f4m_140b0ed00 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b0ed00 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b0ed00* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b0ed00* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b0ed00 {
    explicit ReadLockGuard140b0ed00(ReadWriteLock140b0ed00* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b0ed00() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b0ed00* lock;
};

struct Collection140b0ed00 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b0ed00 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection140b0ed00::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140b0ed00 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_140b0ed00

// @f4 0x140b0ed40
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_3dafc9562918b247d90c56c317a96471> >   bstarray.h:712
namespace f4m_140b0ed50 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_3dafc956_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_2(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_3dafc956_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b0ed50

// @f4 0x140b0edb0
// BGSInventoryList::ForEach<<lambda_3dafc9562918b247d90c56c317a96471> >   bgsinventorylist.h:151
namespace f4m_140b0edc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b0edc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b0edc0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b0edc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b0edc0 {
    explicit ReadLockGuard140b0edc0(ReadWriteLock140b0edc0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b0edc0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b0edc0* lock;
};

struct Collection140b0edc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b0edc0 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection140b0edc0::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140b0edc0 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_140b0edc0

// @f4 0x140b0ee00
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_dfe16f1f34cd310db60cc908a919e8a2> >   bstarray.h:712
namespace f4m_140b0ee10 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_dfe16f1f_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_3(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_dfe16f1f_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b0ee10

// @f4 0x140b0ee70
// BGSInventoryList::ForEach<<lambda_dfe16f1f34cd310db60cc908a919e8a2> >   bgsinventorylist.h:151
namespace f4m_140b0ee80 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b0ee80 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b0ee80* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b0ee80* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b0ee80 {
    explicit ReadLockGuard140b0ee80(ReadWriteLock140b0ee80* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b0ee80() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b0ee80* lock;
};

struct Collection140b0ee80 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b0ee80 lock;  // 78

    void BGSInventoryList_ForEach_3(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_3(void* items, void* argument) throw();

// Run BSTArray_ForEach_3 on the items under the read lock.
void Collection140b0ee80::BGSInventoryList_ForEach_3(void* argument)
{
    ReadLockGuard140b0ee80 guard(&lock);
    BSTArray_ForEach_3(items, argument);
}
}   // namespace f4m_140b0ee80

// @f4 0x140b0eec0
// TESContainer::ForEachContainerObject<<lambda_26f6d9d00014b2d3e72e1f0ddb1e83a6> >   tescontainer.h:183
namespace f4m_140b0eed0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_dfe16f1f_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_dfe16f1f_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_2(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b0eed0

// @f4 0x140b0ef50
// TESContainer::ForEachContainerObject<<lambda_3e64961ef0b3cc92bcfddeb5b640db01> >   tescontainer.h:183
namespace f4m_140b0ef60 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_3a6dacf1_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_3a6dacf1_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_3(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b0ef60

// @f4 0x140b0efe0
// TESContainer::ForEachContainerObject<<lambda_b3c08ac7cc6a124ae307ee5e9b253a9d> >   tescontainer.h:183
namespace f4m_140b0eff0 {
// addr: 0x140b0eff0
// src: PC_PDB_2019 0x140b0eff0
// src: public symbol name, PC_PDB_2019 0x140b0eff0
// TESContainer::ForEachContainerObject, instantiated for a functor that
// records each object into an entry and stops once the entry is found.

enum ForEachResult_140b0eff0 { kStop_140b0eff0 = 0, kContinue_140b0eff0 = 1 };

struct ContainerObject_140b0eff0 {
    uint32_t iCount;
    void* pObj;
};

struct StackData_140b0eff0 {
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct ItemEntry_140b0eff0 {
    void* pObject;
    StackData_140b0eff0* pStack;
};

struct FoundCheck_140b0eff0 {
    ItemEntry_140b0eff0* pTarget;
    bool* pbFound;
};

struct ContainerFunc_140b0eff0 {
    ItemEntry_140b0eff0* pEntry;
    FoundCheck_140b0eff0* pCheck;
};

struct TESContainer_140b0eff0 {
    void* vtbl;
    ContainerObject_140b0eff0** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

ForEachResult_140b0eff0 TESContainer_ForEachContainerObject(TESContainer_140b0eff0* self, ContainerFunc_140b0eff0& arFunc) {
    ForEachResult_140b0eff0 eResult = kContinue_140b0eff0;
    for (uint32_t i = 0; i < self->uiNumContainerObjects; ++i) {
        ContainerObject_140b0eff0* pObject = self->pContainerObjectsA[i];
        ForEachResult_140b0eff0 eLocal = kContinue_140b0eff0;
        if (pObject) {
            uint32_t uiCount = pObject->iCount;
            ItemEntry_140b0eff0* pEntry = arFunc.pEntry;
            pEntry->pObject = pObject->pObj;
            if (pEntry->pStack) pEntry->pStack->uiCount = uiCount < 1u ? 1u : uiCount;
            FoundCheck_140b0eff0* pCheck = arFunc.pCheck;
            if (arFunc.pEntry == pCheck->pTarget) *pCheck->pbFound = true;
            eLocal = (ForEachResult_140b0eff0)!*pCheck->pbFound;
        }
        eResult = eLocal;
        if (eLocal != kContinue_140b0eff0) i = self->uiNumContainerObjects;
    }
    return eResult;
}
}   // namespace f4m_140b0eff0

// @f4 0x140b0f070
// TESContainer::ForEachContainerObject<<lambda_d8c9897b6dfc6e2966f3268e43ab85fa> >   tescontainer.h:183
namespace f4m_140b0f080 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_3dafc956_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_3dafc956_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_4(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b0f080

// @f4 0x140b0f100
// TESObjectREFR::ForEachInventoryItem<<lambda_18b0deeb6dce24ae103725028c6d8b7c> >   tesobjectrefr.h:1031
namespace f4m_140b0f110 {
extern "C" void BGSInventoryList_ForEach_4(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject(void* self, void* param);

struct FUN_140225990_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void TESObjectREFR_ForEachInventoryItem(FUN_140225990_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        BGSInventoryList_ForEach_4(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = TESObjectREFR_HasContainer(self);
    if (obj != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        TESContainer_ForEachContainerObject(obj, local);
    }
}
}   // namespace f4m_140b0f110

// @f4 0x140b0f320
// BGSInventoryItem::ForEachStack<<lambda_007edd8bc19650df6939ae95c9b3146a> >   bgsinventoryitem.h:265
namespace f4m_140b0f330 {
// src: PC_PDB_2019 0x140b0f330 (declaration types; members are read and written at byte offsets)

struct TESForm140b0f330
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject140b0f330 : TESForm140b0f330
{
};

// BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>
struct ComponentArray140b0f330 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct TESObjectMISC140b0f330 : TESBoundObject140b0f330
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    ComponentArray140b0f330* componentData;  // 158
};

// src: symbol registry (0x1400989a0)
class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

// BGSInventoryItem::Stack
struct InventoryStack140b0f330
{
    uint8_t unk00[0x10];
    InventoryStack140b0f330* nextStack;  // 10
    ExtraDataList* extra;                // 18
};

// Lambda: note whether a stack that is not a quest item belongs to a misc item with components.
struct FindScrappableStack140b0f330
{
    TESBoundObject140b0f330*& object;
    bool& found;

    uint32_t operator()(InventoryStack140b0f330* stack) const
    {
        if (!stack->extra->HasQuestObjectAlias()) {
            TESForm140b0f330* form = object;
            TESObjectMISC140b0f330* misc = (form && form->formType == TESObjectMISC140b0f330::kFormType)
                ? form->As<TESObjectMISC140b0f330>() : 0;
            if (misc && misc->componentData && misc->componentData->size != 0) {
                found = true;
            }
        }
        return !found;  // continue while nothing was found
    }
};

// BGSInventoryItem
struct InventoryItem140b0f330
{
    TESBoundObject140b0f330* object;      // 00
    InventoryStack140b0f330* stackData;   // 08

    // ForEachStack: call the functor on each stack until it asks to stop.
    uint32_t BGSInventoryItem_ForEachStack(FindScrappableStack140b0f330& functor) const;
};

uint32_t InventoryItem140b0f330::BGSInventoryItem_ForEachStack(FindScrappableStack140b0f330& functor) const
{
    uint32_t result = 1;
    for (InventoryStack140b0f330* stack = stackData; result == 1 && stack; stack = stack->nextStack) {
        result = functor(stack);
    }
    return result;
}
}   // namespace f4m_140b0f330

// @f4 0x140b0f3a0
// BGSInventoryItem::ForEachStack<<lambda_24ffc3563a4f51455df628a8d59cdda0> >   bgsinventoryitem.h:265
namespace f4m_140b0f3b0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)
class ExtraDataList {
public:
  bool CompareListForUI(const ExtraDataList &) const;
};
class TESBoundObject;
struct Stack {
  ExtraDataList *GetExtra() const { return extra; }
  char stackState[0x10];
  Stack *pNextStack;
  ExtraDataList *extra;
};
struct InventoryItem {
  TESBoundObject *object;
};
struct StackFilter {
  virtual bool Accept(InventoryItem &, unsigned);
};
extern bool InventoryUserUIUtils_ShouldPerformPartialUpdate(const TESBoundObject *, void *, bool, bool);
struct UpdateFilter {
  void *items;
  bool *updateWeapons, *updateArmor;
  StackFilter *filter;
  bool accept(InventoryItem &item, unsigned index) const {
    const TESBoundObject *object = item.object;
    return InventoryUserUIUtils_ShouldPerformPartialUpdate(object, items, *updateWeapons, *updateArmor) &&
           filter->Accept(item, index);
  }
};
extern char DAT_142c4b9d0[], DAT_142c496c8[], DAT_142c49db8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *);
struct AllocFunctor {
  const void *vtable;
  void *allocator;
};
struct StackIndices {
  unsigned capacity : 31, local : 1;
  union {
    unsigned short buffer[4];
    unsigned short *heap;
  };
  BSTArrayBase base;
  StackIndices() : capacity(0), local(1) { BSTArrayBase_ctor(&base); }
  void push(const unsigned short &value) {
    AllocFunctor grow = {DAT_142c4b9d0, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity, 2);
    grow.vtable = DAT_142c496c8;
    if (index != ~0u)
      new ((local ? buffer : heap) + index) unsigned short(value);
  }
};
extern void BSTArray_ctor(StackIndices *, const StackIndices *);
struct EntryInfo {
  Stack *stack;
  StackIndices indices;
};
struct EntryList {
  void *scrapHeap;
  EntryInfo *data;
  unsigned capacity;
  unsigned allocatorState;
  BSTArrayBase base;
  void append(const EntryInfo &newEntryInfo) {
    AllocFunctor grow = {DAT_142c49db8, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity,
        sizeof(EntryInfo));
    grow.vtable = DAT_142c496c8;
    if (index != ~0u) {
      EntryInfo *dest = data + index;
      if (dest) {
        dest->stack = newEntryInfo.stack;
        BSTArray_ctor(&dest->indices, &newEntryInfo.indices);
      }
    }
  }
};
enum VisitControl { Continue = 1 };
struct lambda_24ffc3563a4f51455df628a8d59cdda0 {
  EntryList &entries;
  unsigned short &stackIndex;
  UpdateFilter &update;
  InventoryItem &item;
  VisitControl operator()(Stack &arStack) const;
};
inline VisitControl lambda_24ffc3563a4f51455df628a8d59cdda0::operator()(Stack &arStack) const {
  bool found = false;
  EntryInfo *entry = !entries.base.size ? 0 : entries.data;
  EntryInfo *end = !entries.base.size ? 0 : entries.data + entries.base.size;
  for (; entry != end; ++entry) {
    if (!arStack.GetExtra()->CompareListForUI(*entry->stack->GetExtra())) {
      entry->indices.push(stackIndex);
      found = true;
    }
  }
  if (!found && update.accept(item, stackIndex)) {
    EntryInfo newEntryInfo;

    newEntryInfo.stack = &arStack;
    newEntryInfo.indices.push(stackIndex);
    entries.append(newEntryInfo);
    if (newEntryInfo.indices.local || newEntryInfo.indices.heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(&newEntryInfo.indices);
      newEntryInfo.indices.base.size = 0;
    }
    BSTArrayBase_dtor(&newEntryInfo.indices.base);
  }
  ++stackIndex;
  return Continue;
}

class BGSInventoryItem {
public:
  template <class T> VisitControl ForEachStack(const T &arFunctor) const;
  TESBoundObject *pObject;
  Stack *pStackData;
};

// src: PC_PDB_2019 0x140b0f3b0
template <class T> VisitControl BGSInventoryItem::ForEachStack(const T &arFunctor) const {
  VisitControl eResult = Continue;
  for (Stack *pStack = pStackData; eResult == Continue && pStack; pStack = pStack->pNextStack)
    eResult = arFunctor(*pStack);
  return eResult;
}
template VisitControl BGSInventoryItem::ForEachStack<lambda_24ffc3563a4f51455df628a8d59cdda0>(const lambda_24ffc3563a4f51455df628a8d59cdda0 &) const;
}   // namespace f4m_140b0f3b0

// @f4 0x140b0f980
// InventoryUserUIInterface::RemoveEntries<<lambda_d2e32f9e07836fa4e9cc213fea9c4862> >   inventoryuseruiinterface.h:210
namespace f4m_140b0f990 {
struct TESObjectREFR;

// src: PDB 1.10.155
struct InvInterfaceStateChangeEvent {
    uint32_t type;
    uint32_t value;
};

// src: PDB 1.10.155
struct InventoryUserUIInterfaceEntry {
    uint8_t data[0x20];
};

// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        return size == 0 ? nullptr : (T*)data;
    }

    T* end() const
    {
        return size == 0 ? nullptr : (T*)data + size;
    }
};

extern "C" unsigned __int64 DAT_1458d4980;

extern "C" {
void* BGSInventoryInterface_GetObjectA(void* self, const void* handle);
void BSTEventSource_Notify(void* self, const InvInterfaceStateChangeEvent* event);
void BSTArray_Remove(void* self, uint32_t index, uint32_t count);
}

// src: PDB 1.10.155
struct RemovalFunctor {
    bool operator()(const void* handle) const
    {
        return BGSInventoryInterface_GetObjectA((void*)DAT_1458d4980, handle) == nullptr;
    }
};

// src: PDB 1.10.155
struct InventoryUserUIInterface {
    uint8_t pad58[0x58];
    void* hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;

    void InventoryUserUIInterface_RemoveEntries(const RemovalFunctor& arRemovalFunc);
};

// src: PC_PDB_2019 0x140af6d50
void InventoryUserUIInterface::InventoryUserUIInterface_RemoveEntries(const RemovalFunctor& arRemovalFunc)
{
    int flag = 0;
    uint32_t removedCount = 0;
    InvInterfaceStateChangeEvent event;
    event.type = 0;
    bool cond;
    const RemovalFunctor* funcPtr = &arRemovalFunc;

    InventoryUserUIInterfaceEntry* current = this->StackedEntriesA.begin();
    for (;;)
    {
        flag |= 1;
        InventoryUserUIInterfaceEntry* end = this->StackedEntriesA.end();
        cond = current != end;
        if ((flag & 1) != 0) {
            flag &= ~1;
        }
        if (!cond) {
            break;
        }

        bool* pCond = &cond;
        *pCond = (*funcPtr)(current);
        if (cond)
        {
            event.type = 1;
            event.value = removedCount;
            BSTEventSource_Notify(this, &event);

            uint32_t index = (uint32_t)(((char*)current - (char*)this->StackedEntriesA.data) >> 5);
            BSTArray_Remove(&this->StackedEntriesA, index, 1);
            if (this->StackedEntriesA.size == 0) {
                current = nullptr;
            } else {
                current = (InventoryUserUIInterfaceEntry*)this->StackedEntriesA.data + index;
            }
        }
        else
        {
            ++removedCount;
            ++current;
        }
    }
}
}   // namespace f4m_140b0f990

// @f4 0x140b0fa60
// InventoryUserUIInterface::UpdateInventory_Full<ContainerMenuBase::IValidFunc,ContainerMenuBase::ItemSorter>   inventoryuseruiinterface.h:179
namespace f4m_140b0fa70 {
void InventoryUserUIInterface_ClearEntries(char*);
void InventoryUserUIInterface_AddEntries(char*, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void InventoryUserUIInterface_UpdateInventory_Full(char* p0, void* p1, void* p2)
{
    InventoryUserUIInterface_ClearEntries(p0);
    InventoryUserUIInterface_AddEntries(p0, p1, p2);
    *reinterpret_cast<uint8_t*>((p0 + 0x78)) = 0x0;
}
}   // namespace f4m_140b0fa70

// @f4 0x140b0fbd0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [20]>   bsgfxobject.h:91
namespace f4m_140b0fbe0 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b0fbe0

// @f4 0x140b0fca0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [25]>   bsgfxobject.h:91
namespace f4m_140b0fcb0 {
struct HeapManager;
struct UiMovie;
struct UiValue;

struct UiValueOwner
{
    const void* dispatch;
    unsigned char valueStorage[1];

    const UiValue* GetValue() const
    {
        return reinterpret_cast<const UiValue*>(valueStorage);
    }
};

struct BSGFxShaderFXTarget
{
    virtual ~BSGFxShaderFXTarget();
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
BSGFxShaderFXTarget* MemoryManager_Allocate(HeapManager* heap, size_t bytes, uint32_t alignment, bool aligned);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor(BSGFxShaderFXTarget* storage, const UiValue* value, UiMovie* movie);

void BSGFxObject_make_unique_ptr_2(std::unique_ptr<BSGFxShaderFXTarget>& target, const UiValueOwner* owner, UiMovie* movie)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    BSGFxShaderFXTarget* storage = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target = std::unique_ptr<BSGFxShaderFXTarget>(
        storage ? BSGFxShaderFXTarget_ctor(storage, owner ? owner->GetValue() : 0, movie) : 0);
}
}   // namespace f4m_140b0fcb0

// @f4 0x140b0fd70
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [27]>   bsgfxobject.h:91
namespace f4m_140b0fd80 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_3(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b0fd80

// @f4 0x140b0fe40
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [30]>   bsgfxobject.h:91
namespace f4m_140b0fe50 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_4(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b0fe50

// @f4 0x140b0ff10
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [54]>   bsgfxobject.h:91
namespace f4m_140b0ff20 {
struct HeapManager;
struct UiMovie;
struct UiValue;

struct UiValueOwner
{
    const void* dispatch;
    unsigned char valueStorage[1];

    const UiValue* GetValue() const
    {
        return reinterpret_cast<const UiValue*>(valueStorage);
    }
};

struct BSGFxShaderFXTarget
{
    virtual ~BSGFxShaderFXTarget();
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
BSGFxShaderFXTarget* MemoryManager_Allocate(HeapManager* heap, size_t bytes, uint32_t alignment, bool aligned);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor(BSGFxShaderFXTarget* storage, const UiValue* value, UiMovie* movie);

void BSGFxObject_make_unique_ptr_5(std::unique_ptr<BSGFxShaderFXTarget>& target, const UiValueOwner* owner, UiMovie* movie)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    BSGFxShaderFXTarget* storage = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target = std::unique_ptr<BSGFxShaderFXTarget>(
        storage ? BSGFxShaderFXTarget_ctor(storage, owner ? owner->GetValue() : 0, movie) : 0);
}
}   // namespace f4m_140b0ff20

// @f4 0x140b0ffe0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [60]>   bsgfxobject.h:91
namespace f4m_140b0fff0 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_6(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b0fff0

// @f4 0x140b100b0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Movie,char const [22]>   bsgfxobject.h:91
namespace f4m_140b100c0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_2(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_7(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_2(memory, first, second) : 0));
}
}   // namespace f4m_140b100c0

// @f4 0x140b10170
// BSGFxObject::make_unique_ptr<ContainerMenuBase::FXQuantityMenu,BSGFxShaderFXTarget,char const [24]>   bsgfxobject.h:91
namespace f4m_140b10180 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct BSGFxShaderFXTarget;

// src: PDB 1.10.155 (ContainerMenuBase::FXQuantityMenu)
struct FXQuantityMenu
{
    virtual ~FXQuantityMenu() {}
};

extern "C"
{
    void MemoryManager_UpdateInitState(unsigned char* aBuffer, unsigned* aState);
    FXQuantityMenu* MemoryManager_Allocate(unsigned char* aBuffer, unsigned aSize, int aAlign, int aClear);
    FXQuantityMenu* ContainerMenuBase_FXQuantityMenu_ctor(FXQuantityMenu* aSelf, BSGFxShaderFXTarget* aTarget, const char (*aName)[24]);
}

// BSGFxObject::make_unique_ptr<ContainerMenuBase::FXQuantityMenu,BSGFxShaderFXTarget,char const [24]>  // src: PDB 1.10.155
void BSGFxObject_make_unique_ptr_8(std::unique_ptr<FXQuantityMenu>* arPointer, BSGFxShaderFXTarget* arParam1, const char (*arParam2)[24])
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    FXQuantityMenu* allocated = MemoryManager_Allocate(DAT_1438cc980, 0x2C0, 0, 0);
    FXQuantityMenu* created = allocated ? ContainerMenuBase_FXQuantityMenu_ctor(allocated, arParam1, arParam2) : nullptr;

    std::unique_ptr<FXQuantityMenu> local(created);
    *arPointer = std::move(local);
}
}   // namespace f4m_140b10180

// @f4 0x140b10230
// BSTArray<TESBoundObject const *,BSTArrayHeapAllocator>::BSTArray<TESBoundObject const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b10240 {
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
}   // namespace f4m_140b10240

// @f4 0x140b102a0
// BSTArray<TESBoundObject const *,BSTArrayHeapAllocator>::~BSTArray<TESBoundObject const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b102b0 {
struct TESBoundObject;  // TESBoundObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESBoundObjectPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b102b0

// @f4 0x140b10310
// ContainerMenuBase::FXQuantityMenu::~FXQuantityMenu
namespace f4m_140b10320 {
// ContainerMenuBase_FXQuantityMenu_dtor: releases the three trailing subobjects, then the object itself.
// src: reasoned from the call pattern — BSGFxShaderFXTarget_dtor is called on self+0x210,
// self+0x160 and self+0xb0 before the tail call on self.
void BSGFxShaderFXTarget_dtor(char* object);

void ContainerMenuBase_FXQuantityMenu_dtor(char* self) {
    BSGFxShaderFXTarget_dtor(self + 0x210);
    BSGFxShaderFXTarget_dtor(self + 0x160);
    BSGFxShaderFXTarget_dtor(self + 0xb0);
    BSGFxShaderFXTarget_dtor(self);
}
}   // namespace f4m_140b10320

// @f4 0x140b10350
// std::unique_ptr<ContainerMenuBase::FXQuantityMenu,std::default_delete<ContainerMenuBase::FXQuantityMenu> >::operator=   memory:1381
namespace f4m_140b10360 {
struct _140b10360_Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct _140b10360_Ptr {
    _140b10360_Base* p;

    // src: reasoned name
    _140b10360_Ptr* __fastcall MoveAssign(_140b10360_Ptr* rhs);
};

_140b10360_Ptr* __fastcall _140b10360_Ptr::MoveAssign(_140b10360_Ptr* rhs) {
    if (this != rhs) {
        _140b10360_Base* np = rhs->p;
        rhs->p = 0;
        _140b10360_Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace f4m_140b10360

// @f4 0x140b10410
// BSTEventSink<InvInterfaceStateChangeEvent>::`scalar deleting destructor'
namespace f4m_140b10420 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct InvInterfaceStateChangeEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UInvInterfaceStateChangeEvent@@@@)
template <>
class BSTEventSink<InvInterfaceStateChangeEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InvInterfaceStateChangeEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InvInterfaceStateChangeEvent>* object, unsigned int flags)
{
    object->BSTEventSink<InvInterfaceStateChangeEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b10420

// @f4 0x140b10460
// ContainerMenuBase::`scalar deleting destructor'
namespace f4m_140b10470 {
extern "C" void ContainerMenuBase_dtor(void *obj);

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
    void *ContainerMenuBase_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::ContainerMenuBase_scalar_deleting_destructor(unsigned int flag)
{
    ContainerMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b10470

// @f4 0x140b104a0
// ContainerMenuBase::FXQuantityMenu::`scalar deleting destructor'
namespace f4m_140b104b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0xb0];
};

struct Member210
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
	Member210 k210;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

Object* ContainerMenuBase_FXQuantityMenu_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->k210);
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
}   // namespace f4m_140b104b0

// @f4 0x140b10520
// BSTArray<TESBoundObject const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b10530 {
class TESBoundObject;

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>: the allocator block, a spare word, then the element count.
// src: modding community (array layout)
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
// src: BSTArray.h (the array clear shared by every element type)
void BSTArray_Clear_2(TESBoundObjectPtrArray* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140b10530

// @f4 0x140b10550
// Inventory3DManager::ClearInterface3DRenderer   inventory3dmanager.h:154
namespace f4m_140b10560 {
// The object whose field at +0xc0 is assigned.  src: reasoned name
struct Owner {
    char pad00[0xc0];
    char fieldC0;   // +0xc0
};

// The static fixed string storage and its guard.  src: reasoned name
extern "C" char DAT_1458d4170[];
extern "C" int DAT_1458d4178;

// The empty string literal and the destructor registration.  src: reasoned name
extern "C" char DAT_142c4bb83[];
extern "C" char QEmptyString_2_destroy_empty[];

void BSFixedString_ctor(void* string, const char* text);
void atexit_f(void* destructor);
void BSFixedString_op_assign(void* destination, void* source);

// Assigns the shared static name to the owner's field.  src: reasoned name
void Inventory3DManager_ClearInterface3DRenderer(Owner* self)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    BSFixedString_op_assign(&self->fieldC0, DAT_1458d4170);
}
}   // namespace f4m_140b10560

// @f4 0x140b10610
// UserEvents::QRightStick   usereventdefines.h:191
namespace f4m_140b10620 {
extern int DAT_145a67128;
extern unsigned char DAT_145a67120[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QRightStick_2_destroy_RightStickStr();

void* UserEvents_QRightStick()
{
    if ((DAT_145a67128 & 1) == 0)
    {
        DAT_145a67128 = DAT_145a67128 | 1;
        BSFixedString_ctor(DAT_145a67120, "RightStick");
        atexit_f(QRightStick_2_destroy_RightStickStr);
    }
    return DAT_145a67120;
}
}   // namespace f4m_140b10620

// @f4 0x140b10670
// BSTEventSource<InvInterfaceStateChangeEvent>::RegisterSink   bstevent.h:131
namespace f4m_140b10680 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140b10680

// @f4 0x140b10820
// Scaleform::GFx::Value::SetBoolean   gfx_player.h:946
namespace f4m_140b10830 {
extern "C" void Value_ObjectInterface_ObjectRelease(void* a, void* b, void* c);

struct Cls_140b10830 {
    void* ptr00;
    uint32_t flags08;
    uint32_t pad0c;
    uint8_t byte10;
};

extern "C" void GFx_Value_SetBoolean(Cls_140b10830* self, uint8_t arg)
{
    uint32_t eax = self->flags08;
    uint8_t bit = static_cast<uint8_t>(eax >> 6) & 1;
    if (bit) {
        Value_ObjectInterface_ObjectRelease(self->ptr00, self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10));
        self->ptr00 = nullptr;
        self->flags08 = 2;
        self->byte10 = arg;
        return;
    }
    self->flags08 = 2;
    self->byte10 = arg;
}
}   // namespace f4m_140b10830

// @f4 0x140b108b0
// Scaleform::GFx::Value::SetUInt   gfx_player.h:948
namespace f4m_140b108c0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    // Scaleform::GFx::Value::SetUInt  // src: modding community (Buffout 4 PDB)
    void GFx_Value_SetUInt(uint32_t v);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// src: modding community (Buffout 4 PDB)
void Scaleform::GFx::Value::GFx_Value_SetUInt(uint32_t v)
{
    if (IsManagedValue()) {
        ReleaseManagedValue();
    }
    Type = VT_UInt;
    mValue.UIValue = v;
}
}   // namespace f4m_140b108c0

// @f4 0x140b10910
// BSTEventSource<InvInterfaceStateChangeEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140b10920 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b10920

// @f4 0x140b10b10
// std::unique_ptr<ContainerMenuBase::FXQuantityMenu,std::default_delete<ContainerMenuBase::FXQuantityMenu> >::reset   memory:1432
namespace f4m_140b10b20 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_140b10b20

// @f4 0x142a82d20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a82d30 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a82d30

// @f4 0x142a82d40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a82d50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a82d50

// @f4 0x142a82d60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a82d70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a82d70

// @f4 0x142a82d70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a82d80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a82d80

// @f4 0x142a83030
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a83040 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a83040

// @f4 0x142a83050
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a83060 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a83060

// @f4 0x142a83070
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a83080 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a83080

// @f4 0x142a83090
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a830a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a830a0

// @f4 0x142a832c0
// nsContainerMenuBase::`dynamic initializer for 'strContainer3D''   containermenubase.cpp:512
namespace f4m_142a832d0 {
class BSFixedString;

extern BSFixedString strContainer3D_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void nsContainerMenuBase_destroy_strContainer3D();

// src: The initializer's string literal supplies the name.
void InitializeContainer3DFixedString()
{
    BSFixedString_ctor(&strContainer3D_f, "Container3D");
    atexit_f(nsContainerMenuBase_destroy_strContainer3D);
}
}   // namespace f4m_142a832d0

// @f4 0x142a832f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a83300 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a67114;
extern float DAT_145a67118;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a67114 = fBS2HkScaleSC_f;
    DAT_145a67118 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a83300

// @f4 0x142a83320
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a83330 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a67104;
extern float DAT_145a67108;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a67104 = fHk2BSScaleSC;
    DAT_145a67108 = fHk2BSScaleSC;
}
}   // namespace f4m_142a83330

// @f4 0x142bcbab0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcbac0 {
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
void DestroyNiPtrArray_142bcbac0() {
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
}   // namespace f4m_142bcbac0

// @f4 0x142bcbb70
// `UserEvents::QRightStick'::`2'::`dynamic atexit destructor for 'RightStickStr''
namespace f4m_142bcbb80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67120;
void BSFixedString_dtor(void *object);

void QRightStick_2_destroy_RightStickStr() { BSFixedString_dtor(&DAT_145a67120); }
}   // namespace f4m_142bcbb80

// @f4 0x142bcbe40
// nsContainerMenuBase::`dynamic atexit destructor for 'strContainer3D''
namespace f4m_142bcbe50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strContainer3D_f;
void BSFixedString_dtor(void *object);

void nsContainerMenuBase_destroy_strContainer3D() { BSFixedString_dtor(&strContainer3D_f); }
}   // namespace f4m_142bcbe50
