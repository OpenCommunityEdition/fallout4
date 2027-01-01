#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <new>
#include "TESObjectREFR.h"
#include <cstdint>
#include <BSTArray.h>
#include <cstddef>
#include "BSScrapArray.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b17610
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b17620 {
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
}   // namespace f4m_140b17620

// @f4 0x140b17660
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b17670 {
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
}   // namespace f4m_140b17670

// @f4 0x140b19350
// ExamineMenu::MapCodeObjectFunctions   examinemenu.cpp:1200
namespace f4m_140b19360 {
class SWFToCodeFunctionHandler {
public:
    void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(const char* name, unsigned id);
};

extern void WorkbenchMenuBase_MapCodeObjectFunctions(SWFToCodeFunctionHandler* handler);

void ExamineMenu_MapCodeObjectFunctions(SWFToCodeFunctionHandler* handler)
{
    WorkbenchMenuBase_MapCodeObjectFunctions(handler);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("RegisterRequirementList", 9);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UpdateItemSelectList", 10);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ShowItem", 12);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("FillModPartArray", 13);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("SwitchMod", 14);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ItemSelect", 15);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("RequestItemSelectListData", 16);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("StartItemSelection", 17);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("SetName", 18);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("RevertChanges", 19);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("CheckRequirements", 20);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("HasNullMod", 21);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UpdateRequirements", 22);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("SwitchBaseItem", 23);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ToggleFavoriteMod", 24);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ShouldShowTagForSearchButton", 25);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ToggleItemEquipped", 26);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("RepairSelectedItem", 27);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("CanRepairSelectedItem", 28);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("IsSelectedItemEquipped", 29);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ScrapItem", 30);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("SetItemSelectValuesForComponents", 31);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("OnBuildFailed", 32);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("StartRotate3DItem", 33);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("EndRotate3DItem", 34);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("RemoveHighlight", 35);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ZoomIn", 36);
    handler->SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ZoomOut", 37);
}
}   // namespace f4m_140b19360

// @f4 0x140b199b0
// ExamineMenu::SetItemName   examinemenu.cpp:803
namespace f4m_140b199c0 {
extern "C" void* memset_f(void* dest, int value, size_t count);
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t destSize, const char* src);

extern "C" void ExamineMenu_SetItemName(void* self, const char* src)
{
    char* dest = reinterpret_cast<char*>(self) + 0x5F1;
    memset_f(dest, 0, 0x104);
    if (src != nullptr) {
        strcpy_s(dest, 0x104, src);
    }
}
}   // namespace f4m_140b199c0

// @f4 0x140b19a00
// ExamineMenu::VirtualKeyboardDone   examinemenu.cpp:816
namespace f4m_140b19a10 {
void memset_f(char*, uint32_t, uint32_t);
extern void* imp_strcpy_s;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_VirtualKeyboardDone(char* arg0, char* arg1)
{
    if (arg0 != 0) {
        *reinterpret_cast<uint8_t*>((arg0 + 0x5EC)) = 1;
        memset_f((arg0 + 0x5F1), 0, 0x104);
        if (arg1 != 0) {
            reinterpret_cast<void (*)(char*, uint32_t, char*)>(imp_strcpy_s)((arg0 + 0x5F1), 0x104, arg1);
        }
    }
}
}   // namespace f4m_140b19a10

// @f4 0x140b19a60
// ExamineMenu::VirtualKeyboardUserCancelled   examinemenu.cpp:846
namespace f4m_140b19a70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void ExamineMenu_OnVirtualKeyboardCancel(void* apThis);

void ExamineMenu_VirtualKeyboardUserCancelled(void* apThis)
{
	if (apThis)
		ExamineMenu_OnVirtualKeyboardCancel(apThis);
}
}   // namespace f4m_140b19a70

// @f4 0x140b19bf0
// ExamineMenu::ModdedItemHasKeyword   examinemenu.cpp:2709
namespace f4m_140b19c00 {
char* BGSKeywordForm_GetFormAsKeywordForm(char*);
extern char* nsUIUtils_pModdedObject;
extern char* nsUIUtils_pModdedInstanceData;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_ModdedItemHasKeyword(char* arg0)
{
    char* value1 = nsUIUtils_pModdedObject;
    char* result2 = BGSKeywordForm_GetFormAsKeywordForm(value1);
    if (result2 != 0) {
        char* value3 = nsUIUtils_pModdedInstanceData;
        char* value4 = *reinterpret_cast<char**>((result2 + 0x8));
        (*reinterpret_cast<void (***)(char*, char*, char*)>((result2 + 0x8)))[1]((result2 + 0x8), arg0, value3);
    }
}
}   // namespace f4m_140b19c00

// @f4 0x140b19c30
// ExamineMenu::GetInventoryEntryEquipState   examinemenu.cpp:3986
namespace f4m_140b19c40 {
void TESObjectREFR_GetHandle(char*, uint64_t*);
void InventoryUserUIInterfaceEntry_GetEquipState(void*, uint64_t*, uint32_t);
extern char* pPlayer;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_GetInventoryEntryEquipState(void* p0, void* p1)
{
    uint64_t l40;
    char* v1 = pPlayer;
    TESObjectREFR_GetHandle(v1, &l40);
    InventoryUserUIInterfaceEntry_GetEquipState(p1, &l40, 0);
}
}   // namespace f4m_140b19c40

// @f4 0x140b1a960
// ExamineMenu::ShouldHandleEvent   examinemenu.cpp:4399
namespace f4m_140b1a970 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
extern uint64_t ExamineConfirmMenu_pConfirmCallback;
uint64_t WorkbenchMenuBase_ShouldHandleEvent();
uint64_t UserEvents_QLTrigger();
uint64_t UserEvents_QRTrigger();
uint64_t UserEvents_QLeftStick();

char ExamineMenu_ShouldHandleEvent(int64_t argument1,int64_t *argument2)

{
  int64_t *value1;
  int64_t *destination2;
  char value3;
  
  value3 = (char)(WorkbenchMenuBase_ShouldHandleEvent());
  if (((*(char *)(argument1 + 0x2e1) == '\0') && (*(char *)(argument1 + 0x2e2) == '\0')) &&
     (value3 == '\0')) {
    if (*(char *)(argument1 + 0x5dd) != '\0') {
      value1 = (int64_t *)UserEvents_QLTrigger();
      destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2));
      if (*destination2 != *value1) {
        value1 = (int64_t *)UserEvents_QRTrigger();
        destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback2*>((*argument2 + 0x10)))((uint64_t)(argument2));
        if (*destination2 != *value1) {
          value1 = (int64_t *)UserEvents_QLeftStick();
          destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback3*>((*argument2 + 0x10)))((uint64_t)(argument2));
          if (*destination2 != *value1) {
            return '\0';
          }
        }
      }
      return '\x01';
    }
    if (ExamineConfirmMenu_pConfirmCallback != 0) {
      value1 = (int64_t *)UserEvents_QLeftStick();
      destination2 = (int64_t *)(*reinterpret_cast<const StoredCallback4*>((*argument2 + 0x10)))((uint64_t)(argument2));
      value3 = *destination2 == *value1;
    }
  }
  return value3;
}
}   // namespace f4m_140b1a970

// @f4 0x140b1b230
// ExamineMenu::GetCurrentObj   examinemenu.cpp:2347
namespace f4m_140b1b240 {
struct LazyOwner;

struct LazyOwnerVtable {
    void* slot00;
    void* slot08;
    void* slot10;
    void* slot18;
    void* slot20;
    void* slot28;
    void* slot30;
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
    void* slot60;
    void* slot68;
    void* slot70;
    void* slot78;
    void* slot80;
    void* slot88;
    void* slot90;
    void* slot98;
    void* slotA0;
    void* slotA8;
    void* slotB0;
    void* slotB8;
    void* slotC0;
    void* slotC8;
    void* slotD0;
    void* slotD8;
    void* slotE0;
    void* slotE8;
    void* slotF0;
    void* slotF8;
    void* slot100;
    void* slot108;
    void* slot110;
    void* slot118;
    void* slot120;
    void* slot128;
    void* slot130;
    void* slot138;
    void* slot140;
    void* slot148;
    void (*unk150)(LazyOwner* self);
};

struct LazyOwner {
    LazyOwnerVtable* vtable;
    char pad08[0x540 - 0x08];
    void* unk540;
    void* unk548;
};

void* ExamineMenu_GetCurrentObj(LazyOwner* owner)
{
    LazyOwner* self = owner;
    if (self->unk548 == 0) {
        self->vtable->unk150(self);
    }
    void* value = self->unk548;
    if (value == 0 || &self->unk548 == 0) {
        return 0;
    }
    return value;
}
}   // namespace f4m_140b1b240

// @f4 0x140b1bcf0
// ExamineMenu::SortModChoiceArray   examinemenu.cpp:4638
namespace f4m_140b1bd00 {
struct SortArray_FUN_140b1bd00 {
	void* data;
	uint32_t capacity;
	uint32_t unk0c;
	uint32_t size;
};

struct Owner_FUN_140b1bd00 {
	uint8_t unk00[0x2d0];
	SortArray_FUN_140b1bd00 items;

	void ExamineMenu_SortModChoiceArray();
};

struct Tag_FUN_140b1bd00 { uint8_t v; };

uint32_t ArrayPartitionRecursive_f(SortArray_FUN_140b1bd00* arr, Tag_FUN_140b1bd00* scratch, uint32_t lo, uint32_t hi);
void ArrayQuickSortRecursive_f(SortArray_FUN_140b1bd00* arr, Tag_FUN_140b1bd00* scratch, uint32_t lo, uint32_t hi);

void Owner_FUN_140b1bd00::ExamineMenu_SortModChoiceArray()
{
	if (items.size > 1) {
		SortArray_FUN_140b1bd00* arr = &items;
		Tag_FUN_140b1bd00 scratch = Tag_FUN_140b1bd00();
		uint32_t last = arr->size;
		if (last > 1) {
			if (last - 1 != 0) {
				uint32_t mid = ArrayPartitionRecursive_f(arr, &scratch, 0, last - 1);
				if (mid != 0)
					ArrayQuickSortRecursive_f(arr, &scratch, 0, mid - 1);
				if (mid < arr->size - 1)
					ArrayQuickSortRecursive_f(arr, &scratch, mid + 1, last - 1);
			}
		}
	}
}
}   // namespace f4m_140b1bd00

// @f4 0x140b1c050
// ExamineMenu::SwitchMod   examinemenu.cpp:2148
namespace f4m_140b1c060 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool RemoveElements(void* pdata, uint32_t idx, int32_t count);
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    void* mValue;
    uint64_t DataAux;

    void ClearElements() {
        if ((Type & 0x8F) == 9) {
            pObjectInterface->RemoveElements(mValue, 0, -1);
        }
    }
};

} // namespace GFx
} // namespace Scaleform

struct ModChoiceEntry {
    void* mod;
    uint32_t flags;
    uint32_t pad0C;
};

struct ModChoiceArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    struct Range {
        ModChoiceEntry* first;
        ModChoiceEntry* second;
    };

    Range GetRange() {
        Range r;
        r.second = 0;
        r.first = 0;
        if (size) {
            r.first = static_cast<ModChoiceEntry*>(data);
            r.second = r.first + size;
        }
        return r;
    }
};

struct ModSlotEntry {
    uint64_t unk00;
    void* unk08;
    ModChoiceArray* pChoices;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class ExamineMenu;

struct SwitchModLambda {
    Scaleform::GFx::Value* aEntryList;
    ExamineMenu* self;
};

int32_t lambda_da73b2bc_op_call(SwitchModLambda* lambda, void* mod, uint32_t flags);

class ExamineMenu {
public:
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
protected:
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList);
public:
    virtual void v34();
    virtual void v35();
    virtual void UpdateModList(bool abFlag);

    uint64_t pad08[0x59]; // +0x08..+0x2CF
    BSTArrayHeapAllocator modSlotAlloc; // +0x2D0
    BSTArrayBase modSlotBase;           // +0x2E0
    uint32_t pad2E4;                    // +0x2E4
    uint32_t uiCurrentModIndex;         // +0x2E8
    uint32_t uiPreviousModIndex;        // +0x2EC
};

// src: PC_PDB_2019 0x140b1c060
void ExamineMenu::SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList) {
    aEntryList.ClearElements();
    uiPreviousModIndex = uiCurrentModIndex;
    if (aiIndex >= 0 || aiIndex < static_cast<int>(modSlotBase.size)) {
        uiCurrentModIndex = aiIndex;
    }
    UpdateModList(true);

    SwitchModLambda lambda;
    lambda.aEntryList = &aEntryList;
    lambda.self = this;

    if (uiCurrentModIndex < modSlotBase.size) {
        if (static_cast<ModSlotEntry*>(modSlotAlloc.data)[uiCurrentModIndex].unk08 &&
            static_cast<ModSlotEntry*>(modSlotAlloc.data)[uiCurrentModIndex].pChoices) {
            ModChoiceArray* pChoices = static_cast<ModSlotEntry*>(modSlotAlloc.data)[uiCurrentModIndex].pChoices;
            ModChoiceArray::Range r = pChoices->GetRange();
            for (ModChoiceEntry* it = r.first; it != r.second; ++it) {
                if (lambda_da73b2bc_op_call(&lambda, it->mod, it->flags) == 0) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140b1c060

// @f4 0x140b1c7b0
// ExamineMenu::GetInitialObjectInstanceExtra   examinemenu.cpp:3836
namespace f4m_140b1c7c0 {
struct BSReadWriteLock_140b1c7c0
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140b1c7c0
{
    explicit BSAutoWriteLock_140b1c7c0(BSReadWriteLock_140b1c7c0* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_140b1c7c0() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140b1c7c0* lock;
};

struct Key_140b1c7c0
{
    uint64_t unused;            // 0x00
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    char* heapName;             // 0x10

    const uint16_t* Name() const
    {
        return (flags & 0x80000000) ? (const uint16_t*)&heapName : (const uint16_t*)heapName;
    }
};

struct Node_140b1c7c0
{
    char pad00[8];
    char entries[0x18];                 // 0x08
    BSReadWriteLock_140b1c7c0 lock;     // 0x20
};

struct Entry_140b1c7c0
{
    Key_140b1c7c0 key;
    uint64_t pad18;
};

void* BGSInventoryInterface_RequestInventoryItem(void* owner, const Key_140b1c7c0* key) throw();
void* BaseExtraList_GetExtraData(void* entries, uint8_t kind) throw();
void* GetIndexedStackNodeValue(const void* stack, unsigned int index);

extern void* DAT_1458d4980;
extern Key_140b1c7c0 InventoryUserUIInterface_INVALID_ENTRY;

class CookingMenu_140b1c7c0
{
public:
    void* ExamineMenu_GetInitialObjectInstanceExtra();

    char pad00[0x3d0];
    Entry_140b1c7c0* entries;           // 0x3d0
    char pad3d8[8];
    uint32_t entryCount;                // 0x3e0
    char pad3e4[4];
    bool filterDisabled;                // 0x3e8
};

int ExamineMenu_GetSelectedIndex(CookingMenu_140b1c7c0* menu) throw();

void* CookingMenu_140b1c7c0::ExamineMenu_GetInitialObjectInstanceExtra()
{
    int index = ExamineMenu_GetSelectedIndex(this);
    const Key_140b1c7c0* key;
    if (!filterDisabled && index >= 0 && (uint32_t)index < entryCount)
        key = &entries[(uint32_t)index].key;
    else
        key = &InventoryUserUIInterface_INVALID_ENTRY;

    void* owner = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, key);
    if (owner)
    {
        Node_140b1c7c0* node = (Node_140b1c7c0*)GetIndexedStackNodeValue(owner, *key->Name());
        if (node)
        {
            void* found;
            {
                BSAutoWriteLock_140b1c7c0 guard(&node->lock);
                found = BaseExtraList_GetExtraData(node->entries, 0x35);
            }
            return found;
        }
    }
    return 0;
}
}   // namespace f4m_140b1c7c0

// @f4 0x140b1c870
// ExamineMenu::GetModdedInventoryItem   examinemenu.cpp:3849
namespace f4m_140b1c880 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ExamineMenu_GetModdedInventoryItem(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x548));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[42](arg0);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x548));
    char* value5 = value4 != 0 ? (arg0 + 0x548) : 0;
    return value5;
}
}   // namespace f4m_140b1c880

// @f4 0x140b1c940
// ExamineMenu::GetItemExtraDataList   examinemenu.cpp:4618
namespace f4m_140b1c950 {
struct Entry {
    uint8_t pad0[0x8];
    uint32_t flags;
    uint32_t pad1;
    uint8_t* name;
    uint64_t extra;
};

struct Object {
    uint8_t pad0[0x3d0];
    Entry* entries;
    uint8_t pad3d8[0x8];
    uint32_t count;
    uint32_t pad3;
    uint8_t flag;
};

struct Item {
    uint8_t pad0[0x18];
    void* value;
};

extern Entry InventoryUserUIInterface_INVALID_ENTRY;
extern void* DAT_1458d4980;
int ExamineMenu_GetSelectedIndex(void* obj);
void* BGSInventoryInterface_RequestInventoryItem(void* a, void* b);
Item* BGSInventoryItem_GetStackAt(void* a, uint32_t b);

void* ExamineMenu_GetItemExtraDataList(Object* obj)
{
    int index = ExamineMenu_GetSelectedIndex(obj);
    Entry* entry;
    if (obj->flag == 0 && index >= 0 && (uint32_t)index < obj->count) {
        entry = obj->entries + (uint32_t)index;
    } else {
        entry = &InventoryUserUIInterface_INVALID_ENTRY;
    }
    void* found = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, entry);
    if (found != nullptr) {
        uint16_t* str;
        if (entry->flags & 0x80000000) {
            str = (uint16_t*)((uint8_t*)entry + 0x10);
        } else {
            str = (uint16_t*)entry->name;
        }
        Item* item = BGSInventoryItem_GetStackAt(found, *str);
        if (item != nullptr) {
            return item->value;
        }
    }
    return nullptr;
}
}   // namespace f4m_140b1c950

// @f4 0x140b1cc70
// ExamineMenu::ResetHighlight   examinemenu.cpp:4595
namespace f4m_140b1cc80 {
void VatsEffectControl_ClearTargets();

void ExamineMenu_ResetHighlight(void)
{
    VatsEffectControl_ClearTargets();
    return;
}
}   // namespace f4m_140b1cc80

// @f4 0x140b1d0b0
// ExamineMenu::StartModifyMode   examinemenu.cpp:2255
namespace f4m_140b1d0c0 {
extern "C" void ExamineMenu_SetInspectModeState(void* self, int flag);
extern "C" void UIUtils_PlayMenuSound(const char* name);

extern "C" void ExamineMenu_StartModifyMode(void* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void* (*)(void*)>(vtable[0x1E])(self);
    if (result != nullptr) {
        uint8_t value = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1A);
        if (value == 0x2B || value == 0x1D) {
            ExamineMenu_SetInspectModeState(self, 1);
        }
    }
    UIUtils_PlayMenuSound("UIMenuOKSDC");
}
}   // namespace f4m_140b1d0c0

// @f4 0x140b1d100
// ExamineMenu::SetInspectModeState   examinemenu.cpp:2267
namespace f4m_140b1d110 {
struct MovieObjectInterface;
struct MovieValue;
struct FixedString;

bool Value_ObjectInterface_GotoAndPlay(MovieObjectInterface* interface, void* object, const char* name, bool enabled);
uint32_t Value_ObjectInterface_GetArraySize(MovieObjectInterface* interface, void* object);
bool Value_ObjectInterface_GetElement(MovieObjectInterface* interface, void* object, uint32_t index, MovieValue* result);
bool Value_ObjectInterface_GetMember(MovieObjectInterface* interface, void* object, const char* name,
                   MovieValue* result, bool displayObject);
bool Value_ObjectInterface_Invoke(MovieObjectInterface* interface, void* object, MovieValue* result,
                   const char* name, const MovieValue* arguments, size_t count, bool displayObject);
void Value_ObjectInterface_ObjectRelease(MovieObjectInterface* interface, MovieValue* value, void* object);
bool Value_ObjectInterface_SetMember(MovieObjectInterface* interface, void* object, const char* name,
                   const MovieValue* value, bool displayObject);

struct MovieValue {
    enum Type {
        Undefined = 0,
        Integer = 3,
        Array = 9,
        DisplayObject = 10,
        TypeMask = 0x8f
    };

    MovieObjectInterface* interface;
    uint32_t type;
    union {
        int32_t integer;
        bool boolean;
        void* object;
    } data;
    uintptr_t managedState;

    MovieValue() : interface(0), type(Undefined) {}
    explicit MovieValue(int32_t value) : interface(0), type(Integer) { data.integer = value; }

    bool IsDisplayObject() const { return (type & TypeMask) == DisplayObject; }
    bool IsArray() const { return (type & TypeMask) == Array; }
    bool IsManaged() const { return (static_cast<uint8_t>(type >> 6) & 1) != 0; }

    bool GetMember(const char* name, MovieValue& result) const
    {
        return Value_ObjectInterface_GetMember(interface, data.object, name, &result, IsDisplayObject());
    }

    void SetMember(const char* name, const MovieValue& value) const
    {
        Value_ObjectInterface_SetMember(interface, data.object, name, &value, IsDisplayObject());
    }

    void Invoke(const char* name) const
    {
        Value_ObjectInterface_Invoke(interface, data.object, 0, name, 0, 0, IsDisplayObject());
    }

    void SetMovieState(const char* name, bool enabled) const
    {
        Value_ObjectInterface_GotoAndPlay(interface, data.object, name, enabled);
    }

    uint32_t ArraySize() const
    {
        return Value_ObjectInterface_GetArraySize(interface, data.object);
    }

    void GetElement(uint32_t index, MovieValue& value) const
    {
        Value_ObjectInterface_GetElement(interface, data.object, index, &value);
    }

    void Release()
    {
        if (IsManaged())
            Value_ObjectInterface_ObjectRelease(interface, this, data.object);
    }

    void Clear()
    {
        if (IsManaged()) {
            Value_ObjectInterface_ObjectRelease(interface, this, data.object);
            interface = 0;
        }
        type = Undefined;
    }
};

enum MenuMode {
    Inspect,
    ModSelect,
    ItemSelect,
    FilterSelect
};

struct WorkshopModMenu {
    const void* methods;

    template <class Field>
    Field& FieldAt(size_t offset)
    {
        return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(this) + offset);
    }

    void RefreshPreview()
    {
        typedef void (*Method)(WorkshopModMenu*);
        static_cast<const Method*>(methods)[0x150 / sizeof(Method)](this);
    }

    void SetSelectionMode(bool selecting)
    {
        typedef void (*Method)(WorkshopModMenu*, bool);
        static_cast<const Method*>(methods)[0x170 / sizeof(Method)](this, selecting);
    }

    void ExamineMenu_SetInspectModeState(MenuMode mode);
};

void ExamineMenu_UpdateRequiredPartsList(WorkshopModMenu* menu);
void ExamineMenu_UpdateItemSelectList(WorkshopModMenu* menu);
const FixedString* InterfaceStrings_QSoundMenuCancel();
const char* BSFixedString_QString(const FixedString* name);
void UIUtils_PlayMenuSound(const char* soundName);

static inline void PlayCancelSound()
{
    UIUtils_PlayMenuSound(BSFixedString_QString(InterfaceStrings_QSoundMenuCancel()));
}

void WorkshopModMenu::ExamineMenu_SetInspectModeState(MenuMode mode)
{
    const size_t menuMovieOffset = 0x20;
    const size_t itemCountOffset = 0x2e0;
    const size_t modeOffset = 0x368;
    const size_t selectionMovieOffset = 0x468;
    const size_t itemListOffset = 0x5a0;
    const size_t filterListOffset = 0x5c0;
    const size_t transitionOffset = 0x5e8;
    const size_t inspectOffset = 0x5e9;

    if (mode == Inspect) {
        FieldAt<bool>(inspectOffset) = true;
        FieldAt<MovieValue>(selectionMovieOffset).SetMovieState("InspectMode", true);
        FieldAt<bool>(transitionOffset) = true;
        SetSelectionMode(false);
    } else if (mode == ModSelect) {
        if (FieldAt<uint32_t>(itemCountOffset) > 0) {
            const MenuMode previousMode = FieldAt<MenuMode>(modeOffset);
            FieldAt<bool>(inspectOffset) = false;
            if (previousMode != ItemSelect) {
                RefreshPreview();
                FieldAt<MovieValue>(menuMovieOffset).Invoke("StartModSelect");
            } else {
                ExamineMenu_UpdateRequiredPartsList(this);
                MovieValue unselected(-1);
                FieldAt<MovieValue>(itemListOffset).SetMember("selectedIndex", unselected);
                unselected.Release();
            }
            FieldAt<bool>(transitionOffset) = true;
        } else {
            mode = FieldAt<MenuMode>(modeOffset);
            PlayCancelSound();
        }
        SetSelectionMode(true);
    } else if (mode == ItemSelect) {
        MovieValue modLists;
        FieldAt<MovieValue>(selectionMovieOffset).GetMember("ModLists", modLists);
        if (modLists.IsDisplayObject())
            modLists.SetMovieState("StartItemSelect", false);

        FieldAt<MovieValue>(itemListOffset).Invoke("GrabFocus");
        MovieValue first(0);
        FieldAt<MovieValue>(itemListOffset).SetMember("selectedIndex", first);
        ExamineMenu_UpdateItemSelectList(this);

        MovieValue entries;
        if (FieldAt<MovieValue>(itemListOffset).GetMember("entryList", entries) && entries.IsArray()) {
            for (uint32_t index = 0; index < entries.ArraySize(); ++index) {
                MovieValue entry;
                MovieValue reset;
                MovieValue accounted;
                reset.type = MovieValue::Integer;
                reset.data.integer = 0;
                entries.GetElement(index, entry);
                if (entry.GetMember("accountedFor", accounted))
                    entry.SetMember("accountedFor", reset);
                accounted.Clear();
                reset.Clear();
                entry.Release();
            }
        }
        entries.Clear();
        first.Clear();
        modLists.Release();
    } else if (mode == FilterSelect) {
        MovieValue& filters = FieldAt<MovieValue>(filterListOffset);
        const bool isDisplay = filters.IsDisplayObject();
        MovieValue empty;
        if (isDisplay && FieldAt<MovieValue>(filterListOffset).GetMember("filterEmpty", empty) && !empty.data.boolean)
            filters.Invoke("GrabFocus");
        else
            PlayCancelSound();
        empty.Release();
    }

    FieldAt<MenuMode>(modeOffset) = mode;
}
}   // namespace f4m_140b1d110

// @f4 0x140b1d830
// ExamineMenu::RevertToInventoryItem   examinemenu.cpp:2367
namespace f4m_140b1d840 {
void Inventory3DManager_StoreModelPosition(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_RevertToInventoryItem(char* p0)
{
    Inventory3DManager_StoreModelPosition((p0 + 0x110));
    char* v2 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*)>(p0))[42](p0);
    char* v4 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*)>(p0))[29](p0);
    char* v6 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(p0))[46](p0, 0);
}
}   // namespace f4m_140b1d840

// @f4 0x140b1d880
// ExamineMenu::GetCurrentName   examinemenu.cpp:4601
namespace f4m_140b1d890 {
char* BGSInventoryItem_GetDisplayFullName(char*, uint32_t);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ExamineMenu_GetCurrentName(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x548));
    if (value1 == 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[42](arg0);
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x548));
        if (value4 != 0) {
            if ((arg0 + 0x548) != 0) {
                return BGSInventoryItem_GetDisplayFullName((arg0 + 0x548), 0);
            }
            return DAT_142c4bb83;
        }
        return DAT_142c4bb83;
    }
    if ((arg0 + 0x548) != 0) {
        return BGSInventoryItem_GetDisplayFullName((arg0 + 0x548), 0);
    }
    return DAT_142c4bb83;
}
}   // namespace f4m_140b1d890

// @f4 0x140b1d8d0
// ExamineMenu::RenameCurrent   examinemenu.cpp:4609
namespace f4m_140b1d8e0 {
class TESBoundObject;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name)
    class Stack;

    // A test that picks a stack.  src: PC_PDB_2019 (class name and virtual order)
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
        // src: PC_PDB_2019 (bound name)
        virtual bool UseDefaultStackIfNoMatch() const;
    };
    // The test that picks the stack with an ID.  src: PC_PDB_2019 (class name); layout src: modding community
    // (CommonLibF4)
    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        explicit CheckStackIDFunctor(unsigned int auiStackID) : stackID(auiStackID) {}
        // src: PC_PDB_2019 (bound name)
        virtual bool CompareData(const Stack& arStack);
        unsigned int stackID;
    };
    // A change written to a stack.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;
        bool shouldSplitStacks;
        bool transferEquippedToSplitStack;
    };
    // The change that sets a stack's name.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class WriteTextExtra : public StackDataWriteFunctor {
    public:
        explicit WriteTextExtra(const char* apText) : textExtra(apText) {}
        // src: PC_PDB_2019 (bound name)
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        const char* textExtra;
    };
};

// The items of a reference.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    // src: PC_PDB_2019 (bound name)
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apObject1, TESBoundObject* apObject2);
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare,
        BGSInventoryItem::StackDataWriteFunctor& arWrite, bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*),
        bool abAlwaysContinue);
};
// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public TESObjectREFR {
public:
    // The player.  src: modding community (CommonLibF4 PlayerCharacter::GetSingleton)
    static PlayerCharacter* GetSingleton() { return pPlayer; }

    // The player singleton.  src: reasoned
    static PlayerCharacter* pPlayer;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }
    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t stackCount;                     // +0C
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint8_t pad18[8];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !updating && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                            : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
    uint8_t pad79[7];
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    // src: PC_PDB_2019 (vtable entry name)
    virtual TESBoundObject* GetCurrentObj();
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    int GetSelectedIndex() const;
    virtual void RenameCurrent(const char* apNewName);

public:
    uint8_t pad08[0x368];
    InventoryUserUIInterface InvInterface;            // +370
};

// Gives the selected stack of the player's item a new name.  src: PC_PDB_2019 0x140b1d8e0
void ExamineMenu::RenameCurrent(const char* apNewName)
{
    BGSInventoryItem::CheckStackIDFunctor comparefunc(InvInterface.GetEntry(GetSelectedIndex()).GetFirstStack());
    BGSInventoryItem::WriteTextExtra writefunc(apNewName);
    PlayerCharacter::GetSingleton()->FindAndWriteStackDataForInventoryItem(GetCurrentObj(), comparefunc, writefunc,
        BGSInventoryList::StandardObjectCompareCallbackFn, false);
}
}   // namespace f4m_140b1d8e0

// @f4 0x140b1d9a0
// ExamineMenu::GetInitialInstanceData   examinemenu.cpp:3823
namespace f4m_140b1d9b0 {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template<class T> struct BSTSmartPointer {
    __forceinline BSTSmartPointer& operator=(T* rhs) {
        T* old = object;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct KeyEntry {
    __forceinline uint16_t* GetData() { return (capacityAndFlags & 0x80000000) ? reinterpret_cast<uint16_t*>(local) : heap; }

    uint64_t size;
    uint32_t capacityAndFlags;
    uint32_t unk0c;
    union {
        uint16_t* heap;
        uint8_t local[0x10];
    };
};

extern KeyEntry InventoryUserUIInterface_INVALID_ENTRY;
extern void* DAT_1458d4980;
void* BGSInventoryInterface_RequestInventoryItem(void* manager, KeyEntry* entry);
void* BGSInventoryItem_GetExtraDataAt(void* table, uint16_t key);
RefCounted* ExtraDataList_GetInstanceData(void* record);

struct KeyList {
    void ExamineMenu_GetInitialInstanceData(BSTSmartPointer<RefCounted>* result);
    int32_t ExamineMenu_GetSelectedIndex();

    uint8_t unk00[0x3d0];
    KeyEntry* entries;
    uint64_t unk3d8;
    uint32_t count;
    uint32_t unk3e4;
    bool disabled;
};

// Looks up the record for the current entry.
void KeyList::ExamineMenu_GetInitialInstanceData(BSTSmartPointer<RefCounted>* result) {
    int32_t index = ExamineMenu_GetSelectedIndex();
    KeyEntry* entry = !disabled && index >= 0 && static_cast<uint32_t>(index) < count ? &entries[static_cast<uint32_t>(index)] : &InventoryUserUIInterface_INVALID_ENTRY;
    RefCounted* found;
    void* table = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, entry);
    void* record;
    if (table && (record = BGSInventoryItem_GetExtraDataAt(table, *entry->GetData())) != 0) {
        found = ExtraDataList_GetInstanceData(record);
    } else {
        found = 0;
    }
    *result = found;
}
}   // namespace f4m_140b1d9b0

// @f4 0x140b1da70
// ExamineMenu::GetCurrentInstanceData   examinemenu.cpp:3809
namespace f4m_140b1da80 {
extern "C" void BGSObjectInstanceExtra_CreateBaseInstanceData(void* self, void* a, void* b);

struct Cls_140b1da80 {
    uint8_t unk00[0x548];
    void* unk548;
};

extern "C" void ExamineMenu_GetCurrentInstanceData(Cls_140b1da80* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = reinterpret_cast<void*(*)(Cls_140b1da80*)>(vtbl[0x130 / 8])(self);
    void** rdi = &self->unk548;
    if (*rdi == nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(Cls_140b1da80*)>(vtbl2[0x150 / 8])(self);
    }
    void* rdx = nullptr;
    if (*rdi != nullptr) {
        rdx = rdi;
    }
    if (rsi != nullptr && rdx != nullptr) {
        void* rdx2 = *reinterpret_cast<void**>(rdx);
        BGSObjectInstanceExtra_CreateBaseInstanceData(rsi, rdx2, arg);
    }
}
}   // namespace f4m_140b1da80

// @f4 0x140b1eb90
// ExamineMenu::CheckRequirements   examinemenu.cpp:3865
namespace f4m_140b1eba0 {
// Requires the event's object; calls this object's virtual 0x218 hook, checks the object's +0x58 member against the
// global key (when set), clears the global pair and forwards to BGSConstructibleObject_ListHasRequiredItems with this object's +0x250 member.

struct Member58
{
	bool TESCondition_IsTrue(uint64_t a_first, uint64_t a_second);

	uint64_t value;  // 00
};

struct Object08
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	Member58 unk58;  // 58
};

struct Target10
{
	bool BGSConstructibleObject_ListHasRequiredItems(void* a_member, uint64_t a_arg3, uint64_t a_arg4);
};

struct Event
{
	uint64_t unk00;    // 00
	Object08* object;  // 08
	Target10* target;  // 10
};

extern uint64_t pPlayer;
extern uint64_t nsUIUtils_pModdedObject;
extern uint64_t nsUIUtils_pModdedInstanceData;

class Handler140b1eba0
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk218();  // slot 0x43

	bool ExamineMenu_CheckRequirements(Event* a_event);
};

bool Handler140b1eba0::ExamineMenu_CheckRequirements(Event* a_event)
{
	if (a_event->object) {
		Unk218();
		Member58* member = &a_event->object->unk58;
		if (!member->value || member->TESCondition_IsTrue(pPlayer, pPlayer)) {
			nsUIUtils_pModdedObject = 0;
			nsUIUtils_pModdedInstanceData = 0;
			return a_event->target->BGSConstructibleObject_ListHasRequiredItems(reinterpret_cast<char*>(this) + 0x250, 0, 0);
		}
	}
	return false;
}
}   // namespace f4m_140b1eba0

// @f4 0x140b1f5a0
// ExamineMenu::GetBuildConfirmButtonLabel   examinemenu.cpp:3926
namespace f4m_140b1f5b0 {
extern void* DAT_14377d650;

void* ExamineMenu_GetBuildConfirmButtonLabel()
{
    return DAT_14377d650;
}
}   // namespace f4m_140b1f5b0

// @f4 0x140b1f5b0
// ExamineMenu::GetBuildConfirmQuestion   examinemenu.cpp:3934
namespace f4m_140b1f5c0 {
char* TESFullName_GetFullName(char*);
void BSsprintf_f(char*, uint32_t, const char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_GetBuildConfirmQuestion(char* arg0, char* arg1, uint32_t arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[25](arg0);
    char* value3 = *reinterpret_cast<char**>((result2 + 0x8));
    if (value3 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg0);
        char* result5 = (*reinterpret_cast<char* (***)(char*)>(arg0))[25](arg0);
        char* value6 = *reinterpret_cast<char**>((result5 + 0x8));
        char* value7 = *reinterpret_cast<char**>((value6 + 0x60));
        char* result8 = TESFullName_GetFullName(value7);
        BSsprintf_f(arg1, arg2, "$$Make %s?", result8);
    }
}
}   // namespace f4m_140b1f5c0

// @f4 0x140b1f620
// ExamineMenu::GetCanRepairSelectedItem   examinemenu.cpp:3944
namespace f4m_140b1f630 {
class CookingMenu;

bool ExamineMenu_GetCanRepairSelectedItem(const CookingMenu*)
{
    return false;
}
}   // namespace f4m_140b1f630

// @f4 0x140b1f860
// ExamineMenu::GetIsValidInventoryItem   examinemenu.cpp:3998
namespace f4m_140b1f870 {
class BGSKeyword;
class TBO_InstanceData;
class TESForm {
public:
    enum { kArmor = 0x1d };

    uint8_t GetFormType() const {
        return *reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(this) + 0x1a);
    }
};
class TESBoundObject : public TESForm {};

class IKeywordFormBase {
public:
    typedef bool (*HasKeywordFn)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
    const HasKeywordFn* GetKeywordVTable() const {
        return *reinterpret_cast<const HasKeywordFn* const*>(this);
    }
};
class TESObjectARMO : public TESBoundObject {
public:
    const IKeywordFormBase& GetKeywordForm() const {
        return *reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x210);
    }
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    TBO_InstanceData* GetInstanceData(unsigned int stackID) const;
};
namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem&, unsigned int);
}

// The special form exempted from the standard inventory test.
extern "C" TESBoundObject* DAT_1459dcc90;
// Returns the configured power-armor keyword if the default form is a keyword.
extern "C" BGSKeyword* PowerArmor_GetArmorKeyword();

class ExamineMenu {
    bool IsInspectMode() const {
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x5ed);
    }

protected:
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem&, unsigned int) const;
};

// src: PC_PDB_2019 0x140b1f870
bool ExamineMenu::GetIsValidInventoryItem(const BGSInventoryItem& item, unsigned int stackID) const
{
    bool valid = InventoryUserUIUtils::IsValidItem(item, stackID);
    if (!valid && DAT_1459dcc90 == item.object)
        valid = true;
    if (valid && !IsInspectMode()) {
        const TESBoundObject* object = item.object;
        if (object && object->GetFormType() == TESForm::kArmor) {
            const IKeywordFormBase& keywordForm = static_cast<const TESObjectARMO*>(object)->GetKeywordForm();
            const IKeywordFormBase::HasKeywordFn* vtable = keywordForm.GetKeywordVTable();
            const TBO_InstanceData* instance = item.GetInstanceData(stackID);
            if (vtable[1](&keywordForm, PowerArmor_GetArmorKeyword(), instance))
                return false;
        }
        return true;
    }
    return valid;
}
}   // namespace f4m_140b1f870

// @f4 0x140b1f910
// ExamineMenu::GetMenuName   examinemenu.cpp:4020
namespace f4m_140b1f920 {
struct Arg;
struct Result;
Result* InterfaceStrings_QExamineMenu(Arg* arg);
void BSFixedString_QString(Result* result);

// Passes what the first helper finds for the argument to the second.
void ExamineMenu_GetMenuName(Arg* arg)
{
    BSFixedString_QString(InterfaceStrings_QExamineMenu(arg));
}
}   // namespace f4m_140b1f920

// @f4 0x140b1f930
// ExamineMenu::OnHideMenu   examinemenu.cpp:4504
namespace f4m_140b1f940 {
struct CookingMenuView {
    char base[0x20];
    void* movie;
    uint32_t type;
    void* target;
    char reserved[0x5b5];
    bool hasCategory;
    char categoryData[2];
    bool selectionReady;
};

extern void WorkbenchMenuBase_OnHideMenu(CookingMenuView*);
extern void Value_ObjectInterface_Invoke(void*, void*, void*, const char*, void*, size_t, bool);

void ExamineMenu_OnHideMenu(CookingMenuView* menu)
{
    WorkbenchMenuBase_OnHideMenu(menu);
    if (menu->hasCategory && menu->selectionReady) {
        Value_ObjectInterface_Invoke(menu->movie, menu->target, NULL, "UnloadVaultboySWF", NULL, 0,
                      (menu->type & 0x8f) == 0xa);
    }
}
}   // namespace f4m_140b1f940

// @f4 0x140b1f990
// ExamineMenu::OnSwitchBaseItem   examinemenu.cpp:4029
namespace f4m_140b1f9a0 {
class CookingMenu;

// src: RTTI (slot 55 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ExamineMenu_OnSwitchBaseItem(CookingMenu* object)
{
}
}   // namespace f4m_140b1f9a0

// @f4 0x140b1f9a0
// ExamineMenu::PopulateInventoryItemObj   examinemenu.cpp:4117
namespace f4m_140b1f9b0 {
void InventoryUserUIUtils_PopulateMenuObj(uint32_t*, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_PopulateInventoryItemObj(void* p0, char* p1, void* p2, void* p3)
{
    uint32_t l38;
    uint32_t v1 = *reinterpret_cast<uint32_t*>(p1);
    l38 = v1;
    InventoryUserUIUtils_PopulateMenuObj(&l38, p2, p3);
}
}   // namespace f4m_140b1f9b0

// @f4 0x140b1fee0
// ExamineMenu::RepairSelectedItem   examinemenu.cpp:1402
namespace f4m_140b1fef0 {
class CookingMenu;

// src: RTTI (slot 58 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ExamineMenu_RepairSelectedItem(CookingMenu* object)
{
}
}   // namespace f4m_140b1fef0

// @f4 0x140b200d0
// ExamineMenu::SetMouseRotation   examinemenu.cpp:4630
namespace f4m_140b200e0 {
// The part at 0x110 with its two modes.
struct FUN_140b200e0_Part
{
    void Inventory3DManager_StartMouseRotation();
    void Inventory3DManager_StopMouseRotation();
    uint8_t data[8];
};

// Reasoned: switches the part at 0x110 on or off.
struct FUN_140b200e0_Owner
{
    void ExamineMenu_SetMouseRotation(bool on);

    uint8_t            unk000[0x110];
    FUN_140b200e0_Part part; // 0x110
};

void FUN_140b200e0_Owner::ExamineMenu_SetMouseRotation(bool on)
{
    if (on)
        part.Inventory3DManager_StartMouseRotation();
    else
        part.Inventory3DManager_StopMouseRotation();
}
}   // namespace f4m_140b200e0

// @f4 0x140b200f0
// ExamineMenu::ToggleItemEquipped   examinemenu.cpp:4155
namespace f4m_140b20100 {
class CookingMenu;

// src: RTTI (slot 61 of CookingMenu's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ExamineMenu_ToggleItemEquipped(CookingMenu* object)
{
}
}   // namespace f4m_140b20100

// @f4 0x140b20a50
// ExamineMenu::GetRankSuffix   examinemenu.cpp:4726
namespace f4m_140b20a60 {
extern void Attachment_Mod_GetRankSuffix(unsigned int value);
void ExamineMenu_GetRankSuffix(const void* context, unsigned int value)
{
    Attachment_Mod_GetRankSuffix(value);
}
}   // namespace f4m_140b20a60

// @f4 0x140b20a60
// ExamineMenu::SetDataForConditionCheck   examinemenu.cpp:4716
namespace f4m_140b20a70 {
struct Key_140b20a70
{
    uint64_t unused;            // 0x00
    uint32_t flags;             // 0x08
    uint32_t pad0c;
    char* heapName;             // 0x10

    const uint16_t* Name() const
    {
        return (flags & 0x80000000) ? (const uint16_t*)&heapName : (const uint16_t*)heapName;
    }
};

struct Entry_140b20a70
{
    Key_140b20a70 key;
    uint64_t pad18;
};

void* BGSInventoryInterface_RequestInventoryItem(void* owner, const Key_140b20a70* key) throw();
void* ExtraDataList_GetInstanceData(void* node) throw();
void* GetIndexedStackNodeValue(const void* stack, unsigned int index);

extern void* DAT_1458d4980;
extern Key_140b20a70 InventoryUserUIInterface_INVALID_ENTRY;
extern void* nsUIUtils_pModdedObject;
extern void* nsUIUtils_pModdedInstanceData;

class CookingMenu_140b20a70
{
public:
    void ExamineMenu_SetDataForConditionCheck();

    char pad00[0x3d0];
    Entry_140b20a70* entries;           // 0x3d0
    char pad3d8[8];
    uint32_t entryCount;                // 0x3e0
    char pad3e4[4];
    bool filterDisabled;                // 0x3e8
};

int ExamineMenu_GetSelectedIndex(CookingMenu_140b20a70* menu) throw();

void CookingMenu_140b20a70::ExamineMenu_SetDataForConditionCheck()
{
    int index = ExamineMenu_GetSelectedIndex(this);
    const Key_140b20a70* key;
    if (!filterDisabled && index >= 0 && (uint32_t)index < entryCount)
        key = &entries[(uint32_t)index].key;
    else
        key = &InventoryUserUIInterface_INVALID_ENTRY;

    void* owner = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, key);
    void* node = owner;
    void* first;
    if (owner)
    {
        node = GetIndexedStackNodeValue(owner, *key->Name());
        first = *(void**)owner;
    }
    else
        first = 0;
    nsUIUtils_pModdedObject = first;
    if (node)
        nsUIUtils_pModdedInstanceData = ExtraDataList_GetInstanceData(node);
    else
        nsUIUtils_pModdedInstanceData = 0;
}
}   // namespace f4m_140b20a70

// @f4 0x140b20b30
// ExamineMenu::AddLooseModToModChoiceArray   examinemenu.cpp:4707
namespace f4m_140b20b40 {
struct List_140b20b40
{
    void BSTArray_Add(uint32_t unk, void* item, uint32_t flag);
};

// src: RTTI
class CookingMenu
{
public:
    bool ExamineMenu_AddLooseModToModChoiceArray(void* item, bool flag);

    uint8_t        unk000[0x2D0];
    List_140b20b40 list; // 0x2D0
};

// Passes the item on to the menu's list; always reports success.
bool CookingMenu::ExamineMenu_AddLooseModToModChoiceArray(void* item, bool flag)
{
    list.BSTArray_Add(0, item, flag);
    return true;
}
}   // namespace f4m_140b20b40

// @f4 0x140b20b60
// ExamineMenu::GetCurrentSlotKeyword   examinemenu.cpp:3911
namespace f4m_140b20b70 {
// src: PC_PDB_2019 0x140b20b70

class NiAVObject;
class BGSKeyword;

// One entry of ExamineMenu::SlotObjects: the object showing the keyword, and the keyword itself.
struct SlotObject
{
    NiAVObject*       pObject;
    BGSKeyword const* pKeyword;
};

// The engine's dynamic array: the allocator's block first, then the element count of BSTArrayBase.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    T const& operator[](unsigned int index) const
    {
        return static_cast<T const*>(data)[index];
    }
};

namespace Scaleform {
namespace GFx {

class Value;

// Value::ObjectInterface::ObjectRelease (0x1420b9c80): lets go of the object a value holds.
void Value_ObjectInterface_ObjectRelease(void* pInterface, Value* pval, void* pdata);

class Value
{
public:
    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_Null          = 0x01,
        VT_Boolean       = 0x02,
        VT_Number        = 0x03,
        VT_String        = 0x04,
        VT_StringW       = 0x05,
        VT_Object        = 0x06,
        VT_Array         = 0x07,
        VT_Movie         = 0x08,
        VT_Sprite        = 0x09,
        VT_DisplayObject = 0x0a
    };

    // Type bits: a value can be marked for conversion and for managed release.
    enum
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0f
    };

    union ValueUnion
    {
        double      NValue;
        int         i;
        void*       pData;
    };

    // The interface a Value that holds an object reaches the object's members through.
    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isStrict) const;
    };

    Value()
    {
        pObjectInterface = 0;
        Type = VT_Undefined;
    }

    // Lets go of the managed object the value refers to.
    void ReleaseManagedValue()
    {
        if (IsManaged())
            Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    }

    bool IsManaged() const
    {
        return ((Type >> 6) & 1) != 0;
    }

    bool IsDisplayObject() const
    {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    bool IsNumber() const
    {
        return (Type & VTC_TypeMask) == VT_Number;
    }

    // Reads a member of the object; display objects take the strict member path.
    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    // The value as an unsigned integer; a negative number counts as zero.
    unsigned int GetUInt() const
    {
        const int value = mValue.i;
        return (value >= 0) ? static_cast<unsigned int>(value) : 0;
    }

private:
    ObjectInterface* pObjectInterface;   // 0x00
    unsigned int     Type;               // 0x08
    unsigned int     Pad;                // 0x0c
    ValueUnion       mValue;             // 0x10
};

} // namespace GFx
} // namespace Scaleform

class ExamineMenu
{
public:
    BGSKeyword const* GetCurrentSlotKeyword();

private:
    unsigned char                     MenuBase[0x440];   // the menu bases
    BSTArray<SlotObject, BSTArrayHeapAllocator> SlotObjects;   // 0x440
    unsigned char                     spExtraDataList[8];     // 0x458
    unsigned int                      uiSlotObjectIndex;      // 0x460
    unsigned char                     Pad0[0x508 - 0x464];
    Scaleform::GFx::Value             ModSlotList;             // 0x508
};

// src: PC_PDB_2019 0x140b20b70
BGSKeyword const* ExamineMenu::GetCurrentSlotKeyword()
{
    Scaleform::GFx::Value selectedIndex;
    if (ModSlotList.GetMember("selectedIndex", &selectedIndex) && selectedIndex.IsNumber())
        uiSlotObjectIndex = selectedIndex.GetUInt();

    const unsigned int currentSlotObjectIndex = uiSlotObjectIndex;
    BGSKeyword const* pKeyword = nullptr;
    if (currentSlotObjectIndex < SlotObjects.size)
        pKeyword = SlotObjects[currentSlotObjectIndex].pKeyword;

    selectedIndex.ReleaseManagedValue();
    return pKeyword;
}
}   // namespace f4m_140b20b70

// @f4 0x140b21590
// ExamineMenu::ShowConfirmMenu   examinemenu.cpp:4549
namespace f4m_140b215a0 {
struct MovieValue_140b24d80;

struct MovieValue_140b215a0 {
    void* objectInterface; 
    uint32_t type;         
    union {
        bool boolean;
        const char* string;
    } data;                
};

struct Menu_140b215a0 {
    uint8_t unk00[0x20];
    void* movie;           
    uint32_t flags;        
    uint32_t unk2c;
    void* root;            
    uint8_t unk38[0x5eb - 0x38];
    uint8_t enteringText;  
};

extern void* DAT_1459da210;
void Value_ObjectInterface_SetMember(void*,void*,const char*,MovieValue_140b24d80*,bool);
void Value_ObjectInterface_ObjectRelease(void*,MovieValue_140b24d80*,const char*);
void ControlMap_SetTextEntryMode(void* manager, int mode);
void* InterfaceStrings_QExamineConfirmMenu();
void BSUIMessageData_SendUIPtrMessage(void* target, int mode, void* arg);
void ExamineConfirmMenu_SetConfirmCallback(void* arg);

void ExamineMenu_ShowConfirmMenu(Menu_140b215a0* menu, void* arg1, void* arg2)
{
    if (menu->enteringText)
    {
        MovieValue_140b215a0 value;
        value.objectInterface = 0;
        value.type = 2;
        value.data.boolean = false;
        Value_ObjectInterface_SetMember(menu->movie, menu->root, "enteringText", (MovieValue_140b24d80*)&value, (menu->flags & 0x8F) == 0xA);
        if ((uint8_t)(value.type >> 6) & 1)
            Value_ObjectInterface_ObjectRelease(value.objectInterface, (MovieValue_140b24d80*)&value, value.data.string);
        ControlMap_SetTextEntryMode(DAT_1459da210, 0);
    }

    void* target = InterfaceStrings_QExamineConfirmMenu();
    BSUIMessageData_SendUIPtrMessage(target, 1, arg1);
    ExamineConfirmMenu_SetConfirmCallback(arg2);
}
}   // namespace f4m_140b215a0

// @f4 0x140b21a00
// ExamineMenu::SetUpExamineMenu   examinemenu.cpp:538
namespace f4m_140b21a10 {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QExamineMenu();
}

// A rectangle.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class T>
class NiRect {
public:
    T left;
    T right;
    T top;
    T bottom;
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// The counting policy of a counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // Who asks for a change of the input.  src: PC_PDB_2019 (enum name)
    enum SENDER_ID {
    };
}

// One layer of switched-off input.  src: PC_PDB_2019 (class name); layout src: reasoned (its index +0)
class BSInputEnableLayer {
public:
    unsigned int layerIndex;
};

// The layers of switched-off input.  src: PC_PDB_2019 (class name)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer>& layer, const char* debugName);
    // Switches one kind of input on or off in a layer.  src: reasoned
    void EnableUserEvent(const BSTSmartPointer<BSInputEnableLayer>& layer, unsigned int userEvent, bool enable,
        UserEvents::SENDER_ID sender)
    {
        if (layer) {
            EnableUserEvent(layer->layerIndex, userEvent, enable, sender);
        }
    }

private:
    // src: PC_PDB_2019 (bound name)
    void EnableUserEvent(unsigned int layerIndex, unsigned int userEvent, bool enable, UserEvents::SENDER_ID sender);
};
// The input layer manager singleton.  src: PC_PDB_2019 (BSInputEnableManager* pinstanceS)
extern BSInputEnableManager* DAT_1458d0780;

class IMenu;

// The movie's root path and the input layer's name.  src: reasoned
extern const char DAT_142d1c5f8[];
extern const char DAT_142d1c610[];

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// The mouse cursor of the menus.  src: PC_PDB_2019 (class name)
class MenuCursor {
public:
    // src: PC_PDB_2019 (bound names)
    void GetCursorConstraints(float& left, float& right, float& top, float& bottom);
    void ClearConstraints();
};
// The menu cursor singleton.  src: PC_PDB_2019 (MenuCursor* pinstanceS)
extern MenuCursor* DAT_145a67210;

// The player's controls.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +251)
class PlayerControls {
public:
    uint8_t pad000[0x251];
    bool examineMenuOpen;     // +251  src: reasoned
};
// The player controls singleton.  src: PC_PDB_2019 (PlayerControls* pinstanceS)
extern PlayerControls* DAT_1459da218;

class BGSKeyword;
class BGSConstructibleObject;

// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipes at +DD0)
class TESDataHandler {
public:
    uint8_t pad000[0xdd0];
    BGSConstructibleObject** recipes;   // +DD0
    uint32_t recipeCapacity;
    uint32_t padDDC;
    uint32_t recipeCount;               // +DE0
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;
// The keyword of scrappable items.  src: reasoned (the local it is copied to is pscrappableKeyword)
extern BGSKeyword* DAT_1459dc868;

// The do-nothing visitor of a hash map's entries.  src: PC_PDB_2019 (bound name
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,...>>::NoOpFunctor)
void BSTScatterTableKernel_NoOpFunctor(const unsigned int& key, const unsigned int& value);

// A hash map of numbers.  src: PC_PDB_2019 (class name BSTHashMap); layout src: modding community (CommonLibF4)
struct ScrappableItemsHashMap {
    struct Entry {
        unsigned int key;
        unsigned int value;
        Entry* next;
    };
    __forceinline void Clear()
    {
        if (entries) {
            Entry* entry = entries;
            int i = capacity;
            while (i--) {
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        good = capacity;
    }

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    void* sentinel;        // +18
    uint64_t pad20;
    Entry* entries;        // +28
};

class NiAVObject;

// BSTArrayHeapAllocator::Allocate  // src: PC_PDB_2019 0x141b10ff0 (called by placeholder: BSTArray.h does not
// declare it)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: PC_PDB_2019 0x141b11070 (called by placeholder: BSTArray.h does not
// declare it)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
    uint32_t backCount, uint32_t itemSize);

// The slots of the item's 3D and their keywords.  src: PC_PDB_2019 (field type BSTArray<BSTTuple<NiAVObject *,
// BGSKeyword const *>>)
struct SlotObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Item {
        NiAVObject* object;
        const BGSKeyword* keyword;
    };
    // Sets the number of items, growing the block when it is too small.  src: reasoned
    void SetSize(uint32_t newSize)
    {
        if (size == newSize || capacity >= newSize ||
            (capacity == 0 ? BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(Item))
                           : BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(Item)))) {
            size = newSize;
        }
    }
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void SetViewportRect(NiRect<float>& rect);

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                      // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;      // +40
    uint8_t pad48[0x10];
    uint32_t menuFlags;                                 // +58  src: modding community (CommonLibF4)
    uint8_t pad5C[8];
    uint8_t depthPriority;                              // +64  src: modding community (CommonLibF4)
    uint8_t pad65[3];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    uint8_t pad68[0xb8];
    uint8_t menuState;                                  // +120  src: reasoned
    uint8_t pad121[7];
};

class ExamineMenu;

// The lambda that looks at one recipe, written as a class named after its type (lambda types cannot be named); it
// calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_f03d3a35773418a39be04e16a3973302_ {
    BGSKeyword*& pscrappableKeyword;
    ExamineMenu* menu;
    BSContainer::ForEachResult operator()(BGSConstructibleObject* recipe) { return lambda_f03d3a35_op_call(recipe); }
    // _lambda_f03d3a35773418a39be04e16a3973302_::operator()  // src: PC_PDB_2019 0x140b226c0
    BSContainer::ForEachResult lambda_f03d3a35_op_call(BGSConstructibleObject* recipe);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
private:
    // src: PC_PDB_2019 (bound name)
    void SetUpExamineMenu();

public:
    uint8_t pad128[0x2d0];
    ScrappableItemsHashMap ScrappableItemsMap;          // +3F8  src: PC_PDB_2019 (field name)
    uint8_t pad428[0x18];
    SlotObjectArray SlotObjects;                        // +440  src: PC_PDB_2019 (field name)
    uint8_t pad458[0x10c];
    float MenuCursorLeftPct;                            // +564  src: PC_PDB_2019 (field names)
    float MenuCursorRightPct;
    float MenuCursorTopPct;
    float MenuCursorBottomPct;
    uint8_t pad574[0x28c];
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;   // +800  src: PC_PDB_2019 (field name)
};

// Sets the menu up: its flags and depth, its movie, an input layer that keeps one kind of input off, a full viewport,
// room for 32 slots, the cursor's limits (kept, then cleared), and the list of scrappable items (emptied); then goes
// through the game's recipes.
// src: PC_PDB_2019 0x140b21a10
void ExamineMenu::SetUpExamineMenu()
{
    menuFlags |= 0xa500;
    depthPriority = 9;
    const char* name = InterfaceStrings::QExamineMenu().QString();
    DAT_1458de410->LoadMovie(*this, uiMovie, name, DAT_142d1c5f8, Scaleform::GFx::Movie::kExactFit, 0.0f);
    DAT_1458d0780->AllocateNewLayer(spInputLayer, DAT_142d1c610);
    DAT_1458d0780->EnableUserEvent(spInputLayer, 0x100, false, UserEvents::SENDER_ID(2));
    NiRect<float> renderArea = { 0.0f, 1.0f, 0.0f, 1.0f };
    SetViewportRect(renderArea);
    SlotObjects.SetSize(32);
    menuState |= 0x20;
    DAT_145a67210->GetCursorConstraints(MenuCursorLeftPct, MenuCursorRightPct, MenuCursorTopPct, MenuCursorBottomPct);
    DAT_145a67210->ClearConstraints();
    DAT_1459da218->examineMenuOpen = true;
    ScrappableItemsMap.Clear();
    BGSKeyword* pscrappableKeyword = DAT_1459dc868;
    _lambda_f03d3a35773418a39be04e16a3973302_ lambda = { pscrappableKeyword, this };
    BGSConstructibleObject** it = DAT_1458cf080->recipeCount == 0 ? 0 : DAT_1458cf080->recipes;
    BGSConstructibleObject** end = DAT_1458cf080->recipeCount == 0 ? 0 : DAT_1458cf080->recipes + DAT_1458cf080->recipeCount;
    for (; it != end; ++it) {
        if (*it && lambda(*it) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_140b21a10

// @f4 0x140b226b0
// <lambda_f03d3a35773418a39be04e16a3973302>::operator()   examinemenu.cpp:565
namespace f4m_140b226c0 {
// addr: 0x140b226c0
// src: PC_PDB_2019 0x140b226c0
// src: reasoned from the lambda body in ExamineMenu

extern "C" void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" bool BGSTypedKeywordValueArray_HasKeyword(void* self, void* keyword);
extern "C" bool BSTScatterTableKernel_SetAt(void* self, void* entries, uint32_t hash,
                              const uint32_t& key, const uint32_t& value,
                              void* functor);
extern "C" void BSTScatterTableBase_Rehash(void* self);

struct KeywordArray_140b226c0
{
    uint8_t data[0x20];
};

struct TESForm_140b226c0
{
    uint8_t   pad00[0x10];
    uint32_t  flags;        // 0x10
    uint32_t  formID;       // 0x14
    uint8_t   pad18[0x02];
    uint8_t   formType;     // 0x1a
    uint8_t   pad1b[0x45];
    TESForm_140b226c0*  keywordForm;  // 0x60
    uint8_t   pad68[0x10];
    KeywordArray_140b226c0 keywords;  // 0x78
};

struct ScatterKernel_140b226c0
{
    uint8_t pad00[0x20];
    void*   entries;        // 0x20
};

struct Manager_140b226c0
{
    uint8_t       pad00[0x400];
    ScatterKernel_140b226c0 table;    // 0x400
};

struct NoOpFunctor_140b226c0
{
};

struct Capture_140b226c0
{
    TESForm_140b226c0** keyword;      // 0x00
    Manager_140b226c0*  manager;      // 0x08
};

int lambda_f03d3a35_op_call(Capture_140b226c0* self, TESForm_140b226c0* apForm)
{
    if (apForm)
    {
        bool deleted = (apForm->flags >> 5) & 1;
        if (!deleted)
        {
            TESForm_140b226c0* keywordForm = apForm->keywordForm;
            if (keywordForm)
            {
                TESForm_140b226c0* wanted = *self->keyword;
                bool hasKeyword = wanted ? BGSTypedKeywordValueArray_HasKeyword(&apForm->keywords, wanted) : false;
                if (keywordForm->formType == 0x5e && hasKeyword)
                {
                    uint32_t formID = apForm->formID;
                    uint32_t keywordID = keywordForm->formID;
                    ScatterKernel_140b226c0* table = &self->manager->table;

                    uint32_t crcRaw;
                    BSCRC32_GenerateCRC(crcRaw, keywordID, 0);
                    uint32_t crc = crcRaw;

                    NoOpFunctor_140b226c0 functor;
                    while (!BSTScatterTableKernel_SetAt(table, table->entries, crc, keywordID, formID, &functor))
                        BSTScatterTableBase_Rehash(table);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b226c0

// @f4 0x140b22ad0
// <lambda_15cd1ea3982c6f2dde66246c7709c1db>::operator()   examinemenu.cpp:1361
namespace f4m_140b22ae0 {
uint32_t InventoryUserUIInterfaceEntry_GetFilterFlag(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_15cd1ea3_op_call(char* arg0, char* arg1)
{
    uint32_t result1 = InventoryUserUIInterfaceEntry_GetFilterFlag(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    uint32_t value3 = *reinterpret_cast<uint32_t*>(value2);
    if (result1 == value3) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>(value4);
        *reinterpret_cast<uint32_t*>(value5) = value6;
    }
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint32_t*>(value9) += 1;
    char* value10 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint32_t value11 = *reinterpret_cast<uint32_t*>(value10);
    bool value12 = value11 == 0xFFFFFFFF;
    return value12;
}
}   // namespace f4m_140b22ae0

// @f4 0x140b22c70
// <lambda_415acfef71ccdfcaa84178c3b9b9267e>::operator()   examinemenu.cpp:1581
namespace f4m_140b22c80 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    char cTESForm[0x1a];
    unsigned char cFormType;
};

enum
{
    FORM_TYPE_KEYWORD = 4,   // 'KYWD'
};

class BGSKeyword : public TESForm
{
};

// The keyword as a form of that type, or null.
inline BGSKeyword* AsKeyword(TESForm* apForm)
{
    return apForm && apForm->cFormType == FORM_TYPE_KEYWORD ? static_cast<BGSKeyword*>(apForm) : 0;
}

// The list of keywords that gives the display order (its forms at 0x20).  src: offsets this function reads
struct KeywordOrderList
{
    char cData[0x20];
    BSTArray<TESForm*> kForms;
};

extern KeywordOrderList* DAT_1459dde80;   // the keyword order list

// An entry the examine menu sorts (its keyword at 0x8).
struct SortEntry
{
    void* pData;
    BGSKeyword* pKeyword;
};

// Finds the positions of two keywords in the order list.
struct FindKeywordIndicesFunctor
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        BGSKeyword* pKeyword = AsKeyword(apForm);
        if (pKeyword == rEntryA.pKeyword)
            ruiIndexA = ruiIndex;
        if (pKeyword == rEntryB.pKeyword)
            ruiIndexB = ruiIndex;
        ++ruiIndex;
        return ruiIndexA != 0xffffffff && ruiIndexB != 0xffffffff ? BSContainer::Stop : BSContainer::Continue;
    }

    const SortEntry& rEntryA;
    const SortEntry& rEntryB;
    unsigned int& ruiIndexA;
    unsigned int& ruiIndexB;
    unsigned int& ruiIndex;
};

// The sort lambda in ExamineMenu.cpp: orders two entries by where their keywords are in the keyword order list.
struct SortByKeywordOrder
{
    int lambda_415acfef_op_call(const SortEntry& arA, const SortEntry& arB) const;
};

int SortByKeywordOrder::lambda_415acfef_op_call(const SortEntry& arA, const SortEntry& arB) const
{
    unsigned int uiIndexA = 0xffffffff;
    unsigned int uiIndex = 0;
    unsigned int uiIndexB = 0xffffffff;
    KeywordOrderList* pList = DAT_1459dde80;
    if (pList)
    {
        const FindKeywordIndicesFunctor func = { arA, arB, uiIndexA, uiIndexB, uiIndex };
        pList->kForms.ForEach(func);
    }
    if (uiIndexB > uiIndexA)
        return -1;
    if (uiIndexB < uiIndexA)
        return 1;
    return 0;
}
}   // namespace f4m_140b22c80

// @f4 0x140b230c0
// <lambda_101bb33b8202c60f6b46bf0c0ae97aaf>::operator()   examinemenu.cpp:1642
namespace f4m_140b230d0 {
extern "C" void* TESForm_GetFormComponent(void* self, uint32_t id);
extern "C" void BGSTypedKeywordValueArray_ForEachKeyword(void* self, void* arg);

extern "C" int lambda_101bb33b_op_call(void** self, void* arg)
{
    void* result = TESForm_GetFormComponent(arg, 0x41505041);
    void** slot = reinterpret_cast<void**>(self[0]);
    *slot = result;
    void* obj = self[0];
    void* ptr = *reinterpret_cast<void**>(obj);
    if (ptr != nullptr) {
        BGSTypedKeywordValueArray_ForEachKeyword(reinterpret_cast<uint8_t*>(ptr) + 8, self[1]);
    }
    return 1;
}
}   // namespace f4m_140b230d0

// @f4 0x140b23500
// <lambda_26b7e685bc4f0e64598357e284cdff9f>::operator()   examinemenu.cpp:1699
namespace f4m_140b23510 {
int BSsprintf(char* aBuffer, size_t aSize, const char* aFmt, ...) throw(); // Q14:

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BGSKeyword;

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const wchar_t* pStringW;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* pval, void* pdata) throw(); // Q14:
        bool PushBack(void* pdata, const Value& val) throw(); // Q14:
        bool SetMember(void* pdata, const char* name, const Value& val, bool isdobj) throw(); // Q14:
    };

    Value() : pObjectInterface(NULL), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(NULL), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(NULL), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(NULL), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* ps) : pObjectInterface(NULL), Type(VT_String) { mValue.pString = ps; }

    ~Value() throw() { // Q14:
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const {
        return (((uint32_t)Type >> 6) & 1) != 0;
    }

    bool IsDisplayObject() const {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    void ReleaseManagedValue() throw() { // Q14:
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = NULL;
    }

    void SetUndefined() throw() { // Q14:
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool SetMember(const char* name, const Value& val) throw() { // Q14:
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    bool PushBack(const Value& val) throw() { // Q14:
        return pObjectInterface->PushBack(mValue.pData, val);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString) throw(); // Q14:
}

class BGSKeyword {
public:
    enum KeywordType {
        kNone = 0,
        kComponentTechLevel = 1,
        kAttachPoint = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausIndex) throw(); // Q14:
};

template <int T>
class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* apKeyword) const throw(); // Q14:

    uint16_t* array;
    uint32_t size;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apCur) : cur(apCur) {}
    T& operator*() const { return *cur; }
    BSTArrayIterator& operator++() { ++cur; return *this; }
    bool operator!=(const BSTArrayIterator& arRhs) const { return cur != arRhs.cur; }

    T* cur;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() {
        if (size == 0) {
            return BSTArrayIterator<T>(NULL);
        }
        return BSTArrayIterator<T>(static_cast<T*>(this->data));
    }
    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(size == 0 ? NULL : static_cast<T*>(this->data) + size);
    }
};

class TESFullName : public BaseFormComponent {
public:
    virtual uint32_t GetFullNameLength() const;
    virtual const char* GetFullName() const throw(); // Q14:

    const char* nameData;
};

class BGSConstructibleObject : public TESForm {
public:
    void* pickupSound;
    void* putdownSound;
    void* descriptionVtbl;
    void* descriptionData;
    void* conditions;
    void* unusedField;
    void* requiredItems;
    BGSKeyword* workbenchKeyword;
    TESForm* createdObject;
};

namespace BGSMod {
namespace Attachment {

class Mod : public TESForm, public TESFullName {
public:
    bool IsHidden() const { return ((iFormFlags >> 7) & 1) != 0; }

    void* descriptionVtbl;
    void* descriptionData;
    void* modelSwapFields[14];
    BGSTypedKeywordValueArray<4> filterKeywords;
    uint16_t attachPointIndex;
};

} // namespace Attachment
} // namespace BGSMod

static inline bool IsFormDeleted(const TESForm* apForm) {
    return ((apForm->iFormFlags >> 5) & 1) != 0;
}

class TESDataHandler {
public:
    template <class Func>
    void ForEachFormOfType(uint8_t aeType, Func& arFunc) {
        BSTArray<TESForm*>& forms = formArrays[aeType];
        for (BSTArrayIterator<TESForm*> it = forms.begin(), endIt = forms.end(); it != endIt; ++it) {
            TESForm* form = *it;
            if (form && form->cFormType == aeType && !IsFormDeleted(form)) {
                if (arFunc(form) == BSContainer::kStop) {
                    break;
                }
            }
        }
    }

    void* headerFields[13];
    BSTArray<TESForm*> formArrays[150];
};

extern TESDataHandler* DAT_1458cf080;

class ExamineMenu {
public:
    virtual ~ExamineMenu();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual const char* GetModRankName(uint8_t acRank) throw(); // Q14:
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual bool ShouldShowModSlot(const BGSKeyword* apKeyword) throw(); // Q14:

    void* menuFields[7];
    Scaleform::GFx::Movie* uiMovie;
    uint8_t extraState[0x5ed - 0x48];
    bool bShowingAllMods;
};

struct AttachSlotEntry {
    void* slotData;
    const BGSKeyword* keyword;
};

struct CheckConstructible {
    BGSMod::Attachment::Mod* mod;
    bool* showRank;
    inline BSContainer::ForEachResult operator()(TESForm* form) const {
        BGSConstructibleObject* cobj = static_cast<BGSConstructibleObject*>(form);
        if (cobj->createdObject == mod) {
            *showRank = (cobj->requiredItems != NULL);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140b23510
struct lambda_26b7e685bc4f0e64598357e284cdff9f {
    const AttachSlotEntry* slot;
    BGSKeyword* const* filterKeyword;
    ExamineMenu* const* menu;
    Scaleform::GFx::Value* entryObj;
    Scaleform::GFx::Value* entryList;
    bool* found;

    BSContainer::ForEachResult operator()(BGSMod::Attachment::Mod& arMod, uint8_t __formal, uint8_t acRank) const throw(); // Q14:
};

BSContainer::ForEachResult lambda_26b7e685bc4f0e64598357e284cdff9f::operator()(BGSMod::Attachment::Mod& arMod, uint8_t __formal, uint8_t acRank) const throw() {
    const char* name = NULL;
    if (BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, arMod.attachPointIndex) == slot->keyword &&
        !arMod.IsHidden() &&
        (name = arMod.GetFullName()) != NULL && *name != '\0' &&
        (!*filterKeyword || !arMod.filterKeywords.HasKeyword(*filterKeyword)))
    {
        bool showRank = true;
        CheckConstructible checker = { &arMod, &showRank };
        DAT_1458cf080->ForEachFormOfType(0x8f, checker);

        char str[260];
        memset(str, 0, sizeof(str));
        if (showRank && acRank > 1) {
            BSsprintf(str, sizeof(str), "%s %s", arMod.GetFullName(), (*menu)->GetModRankName(acRank));
        } else {
            strcpy_s(str, sizeof(str), arMod.GetFullName());
        }

        Scaleform::GFx::Value ptemp;
        UIUtils::CreateManagedString(*(*menu)->uiMovie, &ptemp, str);
        entryObj->SetMember("text", ptemp);
        entryObj->SetMember("noScroll", !(*menu)->bShowingAllMods);
        entryObj->SetMember("rank", static_cast<uint32_t>(acRank));
        ptemp.SetUndefined();
        entryObj->SetMember("filterFlag", (*menu)->ShouldShowModSlot(slot->keyword) ? 1 : 2);
        entryList->PushBack(*entryObj);
        *found = true;

        return BSContainer::kStop;
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_140b23510

// @f4 0x140b23950
// <lambda_86f9aa5908d2a62e94245346735749d7>::operator()   examinemenu.cpp:1815
namespace f4m_140b23960 {
class TESBoundObject;
class ExtraDataList;
class TBO_InstanceData;

class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned int iFormFlags;
  unsigned int iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;

  bool GetDelete() const { return ((iFormFlags >> 5) & 1) != 0; }
};

class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {};

class BGSKeyword : public TESForm {
public:
  enum KeywordType { KT_ATTACH_POINT = 2 };
  static BGSKeyword *GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

template <int N> class BGSTypedKeywordValue {
public:
  unsigned short usKeywordIndex;
};

template <int N> class BGSTypedKeywordValueArray {
public:
  BGSTypedKeywordValue<N> *pArray;
  unsigned int uiSize;
  bool HasKeyword(BGSKeyword *apKeyword) const;
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
  char baseData[0xb0 - 0x20];
  BGSTypedKeywordValueArray<4> FilterKeywords;
  BGSTypedKeywordValue<2> pAttachPoint;

  bool CanBeUsedOnForm(TESForm *apForm, const ExtraDataList &arExtra) const;
  static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject &arObject, const Mod &arMod);
};
} // namespace Attachment
} // namespace BGSMod

struct ConditionCheckParams {
  ConditionCheckParams(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, const TESForm *apForm);
  unsigned char data[0x68];
};

class TESConditionItem;
class TESCondition {
public:
  TESConditionItem *pHead;
  bool IsTrueForAllButFunction(ConditionCheckParams &aParamData, unsigned int aiFunction) const;
};

class BGSConstructibleObject : public TESForm {
public:
  char baseData[0x50 - 0x20];
  void *pRequiredItemA;
  TESCondition Conditions;
  TESForm *pCreatedItem;

  TESForm *GetCreatedItem() const { return pCreatedItem; }
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
  TESForm *pObjectArray[394];
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack();
    unsigned int uiRefCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
    const ExtraDataList &GetExtra() const { return *spExtra; }
  };
  TBO_InstanceData *GetInstanceData(unsigned int auiStackID) const;
};

struct StackIndexArray {
  unsigned int uiCapacity;
  union {
    unsigned short *pData;
    unsigned short usLocal[4];
  };
  unsigned int uiSize;

  const unsigned short *data() const { return (uiCapacity & 0x80000000) ? usLocal : pData; }
  unsigned short operator[](unsigned int i) const { return data()[i]; }
};

struct InventoryUserUIInterfaceEntry {
  unsigned int hInvHandle;
  StackIndexArray usStackIndexA;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  template <class A1, class A2, class A3> unsigned int Add(A1 aArg1, A2 aArg2, A3 aArg3);
};

struct WorkbenchMenuBase {
  struct ModChoiceData;
};

class ExamineMenu {
public:
  char baseData[0x2d0];
  BSTArray<WorkbenchMenuBase::ModChoiceData> ModChoiceArray;
  char data2e8[0x598 - 0x2e8];
  const BGSMod::Attachment::Mod *pNullMod;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern TESForm *nsUIUtils_pModdedObject;
extern TBO_InstanceData *nsUIUtils_pModdedInstanceData;
extern TESObjectREFR *pPlayer;

// The captures of the lambda, in capture order.
struct ModChoiceCaptures {
  BGSKeyword *&rpAttachKeyword;
  TESBoundObject *&rpObject;
  BGSInventoryItem *&rpInvItem;
  InventoryUserUIInterfaceEntry &rEntry;
  BGSInventoryItem::Stack *&rpStack;
  ExamineMenu *pThis;
};

// src: PC_PDB_2019 0x140b23960
BSContainer::ForEachResult lambda_86f9aa59_op_call(ModChoiceCaptures *apCaptures, TESForm *apForm) {
  BGSConstructibleObject *precipe = !apForm->GetDelete() ? static_cast<BGSConstructibleObject *>(apForm) : nullptr;
  TESForm *pcreated = precipe ? precipe->GetCreatedItem() : nullptr;
  if (pcreated && pcreated->cFormType == 0x90) {
    BGSMod::Attachment::Mod *pmod = static_cast<BGSMod::Attachment::Mod *>(precipe->GetCreatedItem());
    if (pmod && BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pmod->pAttachPoint.usKeywordIndex) ==
                    apCaptures->rpAttachKeyword) {
      bool bpass = true;
      if (precipe->Conditions.pHead) {
        nsUIUtils_pModdedObject = apCaptures->rpObject;
        nsUIUtils_pModdedInstanceData = apCaptures->rpInvItem->GetInstanceData(apCaptures->rEntry.usStackIndexA[0]);
        ConditionCheckParams params(pPlayer, pPlayer, nullptr);
        bpass = precipe->Conditions.IsTrueForAllButFunction(params, 0x11c0);
        nsUIUtils_pModdedObject = nullptr;
        nsUIUtils_pModdedInstanceData = nullptr;
      }
      if (bpass && pmod->CanBeUsedOnForm(apCaptures->rpObject, apCaptures->rpStack->GetExtra())) {
        if (pmod->FilterKeywords.HasKeyword(
                static_cast<BGSKeyword *>(BGSDefaultObjectManager::QInstance().pObjectArray[351]))) {
          apCaptures->pThis->pNullMod = pmod;
        } else if (precipe->pRequiredItemA) {
          unsigned char crank = BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*apCaptures->rpObject, *pmod);
          do {
            apCaptures->pThis->ModChoiceArray.Add(precipe, pmod, crank);
          } while (--crank);
        } else {
          apCaptures->pThis->ModChoiceArray.Add(precipe, pmod, static_cast<unsigned char>(1));
        }
      }
    }
  }
  return BSContainer::kContinue;
}
}   // namespace f4m_140b23960

// @f4 0x140b23d40
// <lambda_da73b2bccb68fba2c2745486f68491b0>::operator()   examinemenu.cpp:2157
namespace f4m_140b23d50 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {

class Value {
public:
    struct ObjectInterface {
        bool SetMember(void* obj, const char* name, const Value& value, bool flag);
        bool PushBack(void* obj, const Value& value);
        void ObjectRelease(Value* value, void* p);
    };

    ObjectInterface* pInterface;  // +0x00
    unsigned int Flags;           // +0x08
    void* pObject;                // +0x10
    void* tail;                   // +0x18

    Value() : pInterface(0), Flags(0) {}
    Value(const char* text) : pInterface(0), Flags(6), pObject((void*)text) {}
};

} // namespace GFx
} // namespace Scaleform

class BGSKeyword {
    unsigned char pad[0x1a];
public:
    unsigned char formType;  // +0x1a
    const char* GetDisplayName() const;
};

struct GFxState {
    unsigned char pad[0x40];
    void* pfn;
};

extern "C" void GFx_Movie_CreateObject(void* self, void* value, void* a3, void* a4, int a5);

// The menu's keyword callback: captures the array to fill and the movie state.
struct ExamineKeywordFunctor140b23d50 {
    Scaleform::GFx::Value* pArray;   // +0x00
    void* pState;                    // +0x08

    int operator()(BGSKeyword* apObj);
};

// src: PC_PDB_2019 0x140b23d50
int ExamineKeywordFunctor140b23d50::operator()(BGSKeyword* apObj)
{
    if (apObj->formType == 4 && (pArray->Flags & 0x8f) == 9)
    {
    Scaleform::GFx::Value tmpObj;
    GFx_Movie_CreateObject(((GFxState*)pState)->pfn, &tmpObj, 0, 0, 0);

    Scaleform::GFx::Value arg(apObj->GetDisplayName());
    tmpObj.pInterface->SetMember(tmpObj.pObject, "text", arg, (tmpObj.Flags & 0x8f) == 0xa);
    if (((uint8_t)(arg.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)arg.pInterface)->ObjectRelease(&arg, arg.pObject);

    pArray->pInterface->PushBack(pArray->pObject, tmpObj);
    if (((uint8_t)(tmpObj.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)tmpObj.pInterface)->ObjectRelease(&tmpObj, tmpObj.pObject);

    }
    return 1;
}
}   // namespace f4m_140b23d50

// @f4 0x140b24c90
// <lambda_581455a579f5316706fca45039993804>::operator()   examinemenu.cpp:2648
namespace f4m_140b24ca0 {
class BGSKeyword {
public:
    enum KeywordType { KT_NONE = 0, KT_TYPE1 = 1, KT_TYPE2 = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};
class TESFullName {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual const char* GetFullName() const;   // 40
};
struct KeywordEntry {
    uint64_t unk00;
    BGSKeyword* pKeyword;   // 08
};
struct ItemOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    KeywordEntry* pEntries;   // 440
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    unsigned int uiCurrent;   // 460
};
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiFlags;        // 10
    bool GetFlag7() const { return (uiFlags >> 7) & 1; }
    uint32_t unk14;
    uint64_t unk18;
    TESFullName kName;       // 20
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    unsigned short usKeywordIndex;   // c0
};
struct FindItemFunctor {
    int lambda_581455a5_op_call(Item* apItem, void* apUnused, bool abValue);
    ItemOwner* pOwner;    // 00
    Item** ppItemOut;     // 08
    bool* pbValueOut;     // 10
};

int FindItemFunctor::lambda_581455a5_op_call(Item* apItem, void* apUnused, bool abValue) {
    BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_TYPE2, apItem->usKeywordIndex);
    if (pKeyword == pOwner->pEntries[pOwner->uiCurrent].pKeyword && !apItem->GetFlag7() && strlen(apItem->kName.GetFullName()) != 0) {
        *ppItemOut = apItem;
        *pbValueOut = abValue;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140b24ca0

// @f4 0x140b24d70
// <lambda_d9ec4a830039636cf62c8ece31651215>::operator()   examinemenu.cpp:2665
namespace f4m_140b24d80 {
// A value handed to the movie.
struct MovieValue_140b24d80 {
    void* objectInterface; // 00
    uint32_t type;         // 08
    union {
        bool boolean;
        const char* string;
    } data;                // 10
};

struct MenuState_140b24d80 {
    void* movie;           // 00
    uint32_t flags;        // 08
    uint32_t unk0c;
    void* root;            // 10
};

struct Candidate_140b24d80 {
    uint64_t key;          // 00
    uint64_t unk08;
    void* item;            // 10
    uint8_t unk18[0x18];
    uint8_t kind;          // 30
};

struct Owner_140b24d80 {
    uint8_t unk00[0x250];
    uint8_t requirements;  // 250
};

struct Closure_140b24d80 {
    uint64_t* key;                 // 00
    uint8_t* kind;                 // 08
    MenuState_140b24d80* menu;     // 10
    Owner_140b24d80* owner;        // 18
    uint8_t* found;                // 20
};

bool BGSConstructibleObject_ListHasRequiredItems(void* item, uint8_t* requirements, bool a, bool b);
void Value_ObjectInterface_SetMember(void* movie, void* root, const char* name, MovieValue_140b24d80* value, bool isDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue_140b24d80* value, const char* data);

int lambda_d9ec4a83_op_call(Closure_140b24d80* closure, Candidate_140b24d80* candidate)
{
    if (candidate->key != *closure->key || candidate->kind != *closure->kind)
        return 1;

    bool hasRequired = BGSConstructibleObject_ListHasRequiredItems(candidate->item, &closure->owner->requirements, false, false);
    MenuState_140b24d80* menu = closure->menu;
    MovieValue_140b24d80 value;
    value.objectInterface = 0;
    value.data.boolean = hasRequired;
    value.type = 2;
    Value_ObjectInterface_SetMember(menu->movie, menu->root, "hasRequired", &value, (menu->flags & 0x8F) == 0xA);
    if ((uint8_t)(value.type >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.data.string);
    *closure->found = 1;
    return 0;
}
}   // namespace f4m_140b24d80

// @f4 0x140b24e60
// <lambda_9bab4bf8b9420d100f09f54bb1970a28>::operator()   examinemenu.cpp:2490
namespace f4m_140b24e70 {
// Scaleform GFx value.  src: PC_PDB_2019 0x140b24e70
namespace GFx {
namespace Scaleform {
struct Value {
    void* obj;             // 0x00
    uint32_t type;         // 0x08
    uint32_t pad0c;        // 0x0c
    union {
        uint64_t q;
        uint32_t d;
        uint8_t b;
    } data;                // 0x10
};
}
}

extern "C" uint32_t ExtraDataList_GetModRank(void* source);
extern "C" void* TESObjectMISC_GetDefaultMod(void* form);
extern "C" bool Value_ObjectInterface_SetMember(void* iface, void* object, const char* name,
                              const GFx::Scaleform::Value& value, bool flag);
extern "C" void Value_ObjectInterface_ObjectRelease(void* iface, GFx::Scaleform::Value* value, void* object);

extern const char DAT_142d1ccc8[];
extern const char DAT_142d1ccd8[];

// A mod record.  src: PC_PDB_2019 0x140b24e70
struct Mod {};

// The form being inspected.  src: PC_PDB_2019 0x140b24e70
struct TESForm {
    uint8_t pad00[0x10];     // 0x00
    uint32_t flags;          // 0x10
    uint8_t pad14[6];        // 0x14
    uint8_t formType;        // 0x1a
};

// A link in the extra data chain.  src: PC_PDB_2019 0x140b24e70
struct ChainNode {
    uint64_t unk00[2];
    ChainNode* next;         // 0x10
    void* modSource;         // 0x18
};

// The item handed to the lambda.  src: PC_PDB_2019 0x140b24e70
struct Item {
    TESForm* form;           // 0x00
    ChainNode* extra;        // 0x08
};

// A host object with the queried virtual slot.  src: PC_PDB_2019 0x140b24e70
struct ModHost {
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0a() = 0;
    virtual void Unk0b() = 0;
    virtual void Unk0c() = 0;
    virtual void Unk0d() = 0;
    virtual void Unk0e() = 0;
    virtual void Unk0f() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1a() = 0;
    virtual void Unk1b() = 0;
    virtual void Unk1c() = 0;
    virtual void Unk1d() = 0;
    virtual void Unk1e() = 0;
    virtual void Unk1f() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2a() = 0;
    virtual void Unk2b() = 0;
    virtual void Unk2c() = 0;
    virtual void Unk2d() = 0;
    virtual void Unk2e() = 0;
    virtual void Unk2f() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3a() = 0;
    virtual void Unk3b() = 0;
    virtual void Unk3c() = 0;
    virtual void Unk3d() = 0;
    virtual void Unk3e() = 0;
    virtual void Unk3f() = 0;
    virtual void Unk40() = 0;
    virtual bool IsFiltered() = 0;   // slot at +0x208
};

struct HostHolder { ModHost* host; };

struct ItemState {
    Mod* mod;                // 0x00
    uint8_t pad08[0x28];     // 0x08
    uint8_t rank;            // 0x30
};

struct Capture {
    ItemState* state;                    // 0x00
    HostHolder* holder;                  // 0x08
    GFx::Scaleform::Value* container;    // 0x10
    uint8_t* flag;                       // 0x18
};

static inline bool TestBit(uint32_t value, uint32_t bit)
{
    return ((value >> bit) & 1) != 0;
}

// <lambda_9bab4bf8b9420d100f09f54bb1970a28>::operator()  // src: PC_PDB_2019 0x140b24e70
uint32_t lambda_9bab4bf8_op_call(Capture* capture, Item* arItem)
{
    uint32_t result = 0;
    TESForm* form = arItem->form;
    if (!form)
        goto done;
    if (form->formType != 0x23)
        goto done;

    uint32_t rank = 0;
    ChainNode* node = arItem->extra;
    for (;;) {
        if (!node)
            break;
        rank = ExtraDataList_GetModRank(node->modSource);
        node = node->next;
        if (!rank)
            continue;
        break;
    }

    if (form->formType != 0x23)
        goto done;
    if (!TestBit(form->flags, 7))
        goto done;
    Mod* defaultMod = static_cast<Mod*>(TESObjectMISC_GetDefaultMod(form));
    if (capture->state->mod != defaultMod)
        goto done;
    if (!capture->holder->host->IsFiltered() && capture->state->rank != rank)
        goto done;

    __declspec(align(16)) GFx::Scaleform::Value value;
    value.obj = nullptr;
    value.type = 2;
    value.data.b = 1;
    bool flag = (capture->container->type & 0x8f) == 0x0a;
    Value_ObjectInterface_SetMember(capture->container->obj,
                  reinterpret_cast<void*>(capture->container->data.q),
                  DAT_142d1ccc8, value, flag);
    if (TestBit(value.type, 6))
        Value_ObjectInterface_ObjectRelease(value.obj, &value, reinterpret_cast<void*>(value.data.q));

    value.obj = nullptr;
    value.type = 4;
    value.data.d = rank;
    flag = (capture->container->type & 0x8f) == 0x0a;
    Value_ObjectInterface_SetMember(capture->container->obj,
                  reinterpret_cast<void*>(capture->container->data.q),
                  DAT_142d1ccd8, value, flag);
    if (TestBit(value.type, 6))
        Value_ObjectInterface_ObjectRelease(value.obj, &value, reinterpret_cast<void*>(value.data.q));

    *capture->flag = 1;

done:
    result = *capture->flag == 0;
    return result;
}
}   // namespace f4m_140b24e70

// @f4 0x140b25090
// <lambda_18a51ba4d60e1b4678f8a22f326531a1>::operator()   examinemenu.cpp:2573
namespace f4m_140b250a0 {
class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x140089600
    uint32_t GetModRank() const;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TESObjectMISC : public TESForm
{
public:
    // src: PC_PDB_2019 0x140344dd0
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

struct BGSInventoryItem
{
    struct Stack
    {
        uint64_t unk00;
        uint64_t unk08;
        Stack* nextStack;
        ExtraDataList* extra;
    };

    TESForm* object;
    Stack* stackData;
};

struct ModSlot
{
    BGSMod::Attachment::Mod* mod;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t rank;
};

class UnkOwner
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual bool Unk41();
};

struct UnkOwnerRef
{
    UnkOwner** owner;
};


bool lambda_18a51ba4_op_call(UnkOwnerRef* ref, ModSlot* slot, BGSInventoryItem* item)
{
    uint32_t rank = 0;
    BGSInventoryItem::Stack* stack = item->stackData;
    do
    {
        if (!stack)
            break;
        rank = stack->extra->GetModRank();
        stack = stack->nextStack;
    } while (rank == 0);
    TESForm* object = item->object;
    return object->cFormType == 0x23 && (static_cast<uint8_t>(object->iFormFlags >> 7) & 1)
        && slot->mod == static_cast<TESObjectMISC*>(object)->GetDefaultMod()
        && ((*ref->owner)->Unk41() || slot->rank == rank);
}
}   // namespace f4m_140b250a0

// @f4 0x140b25150
// <lambda_c3d4bfb47a5cd4085158dc246be12a1e>::operator()   examinemenu.cpp:2595
namespace f4m_140b25160 {
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_c3d4bfb4_op_call(char* arg0, char* arg1)
{
    uint32_t result1 = ExtraDataList_GetModRank(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140b25160

// @f4 0x140b251f0
// <lambda_f301e35d9a44ab1d722fdc9148b2dafa>::operator()   examinemenu.cpp:2499
namespace f4m_140b25200 {
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_f301e35d_op_call(char* arg0, char* arg1)
{
    uint32_t result1 = ExtraDataList_GetModRank(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140b25200

// @f4 0x140b25230
// <lambda_57a9602939543c93efc25997372ddeb3>::operator()   examinemenu.cpp:2576
namespace f4m_140b25240 {
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_57a96029_op_call(char* arg0, char* arg1)
{
    uint32_t result1 = ExtraDataList_GetModRank(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140b25240

// @f4 0x140b256d0
// <lambda_f844683a1127a03a96abebac2011ec45>::operator()   examinemenu.cpp:3102
namespace f4m_140b256e0 {
// src: PC_PDB_2019 0x140b256e0 (<lambda_f844683a1127a03a96abebac2011ec45>::operator(), ExamineMenu.cpp; params arMod,
// __formal, acRank; local bfound). Lambdas get compiler-made names, so the closure is spelled out as a struct and the
// call operator keeps its address name. For each mod on the examined item that has a loose-mod item (and is not
// tagged with the default object keyword at 0xb18), gives the player that loose mod unless the item already
// carries the same mod at the same rank.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class TESForm;
class BSExtraData;
class TESBoundObject;
class TESObjectMISC;
class BGSKeyword;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (BGSTypedKeywordValueArray<4>::HasKeyword)
template <int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Mod::GetLooseMod)
        class Mod
        {
        public:
            TESObjectMISC* GetLooseMod() const;

            char unk00[0xb0];
            BGSTypedKeywordValueArray<4> kKeywords;   // b0
        };
    }
}

// src: PC_PDB_2019 (BGSDefaultObjectManager, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance)
class BGSDefaultObjectManager
{
public:
    char unk000[0xb18];
    BGSKeyword* pModNoLooseModKeyword;   // b18 (reasoned name)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    ExtraDataList();
    ~ExtraDataList();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    void SetModRank(unsigned int auiRank);

    volatile long iRefCount;        // 00
    BSExtraData* pHead;             // 08
    BSExtraData** ppTail;           // 10
    unsigned char* pPresence;       // 18
    unsigned int uiLockOwner;       // 20
    volatile long iLockCount;       // 24
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
            delete pObject;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->iRefCount);
            T* pOld = pObject;
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESObjectREFR::AddInventoryItem)
class TESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);
};

extern TESObjectREFR* pPlayer;   // the player

// Callback state of the mod walk: finds whether the item already has this mod at this rank.
struct HasModAtRankFunctor
{
    const BGSMod::Attachment::Mod& rMod;
    const unsigned char& rRank;
    bool& rbFound;
};

// Wrapper the mod walk builds around a callback (skip flag, callback).
struct ModIndexDataVisitor
{
    const bool& rbSkipDisabled;
    HasModAtRankFunctor& rFunctor;
};



struct ModIndexDataVisitorRef
{
    ModIndexDataVisitor& rVisitor;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra::ForEachModIndexData<lambda>)
class BGSObjectInstanceExtra
{
public:
    void BGSObjectInstanceExtra_ForEachModIndexData(ModIndexDataVisitorRef& arVisitor) const;

    void ForEachModIndexData(ModIndexDataVisitor& arVisitor) const
    {
        ModIndexDataVisitorRef kRef = { arVisitor };
        BGSObjectInstanceExtra_ForEachModIndexData(kRef);
    }

    void ForEachMod(HasModAtRankFunctor& aFunctor, bool abSkipDisabled = false) const
    {
        ModIndexDataVisitor kVisitor = { abSkipDisabled, aFunctor };
        ForEachModIndexData(kVisitor);
    }
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct ExamineMenuAddLooseModFunctor
{
    BGSObjectInstanceExtra*& rpInstanceExtra;

    BSContainer::ForEachResult lambda_f844683a_op_call(const BGSMod::Attachment::Mod& arMod, bool, unsigned char acRank) const throw();
};

BSContainer::ForEachResult ExamineMenuAddLooseModFunctor::lambda_f844683a_op_call(const BGSMod::Attachment::Mod& arMod, bool, unsigned char acRank) const throw()
{
    bool bfound = false;
    TESObjectMISC* pLooseMod = arMod.GetLooseMod();
    if (pLooseMod && !arMod.kKeywords.HasKeyword(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pModNoLooseModKeyword))
    {
        HasModAtRankFunctor kFunctor = { arMod, acRank, bfound };
        rpInstanceExtra->ForEachMod(kFunctor);
        if (!bfound)
        {
            BSTSmartPointer<ExtraDataList> spExtra;
            spExtra = new ExtraDataList;
            spExtra->SetModRank(acRank);
            pPlayer->AddInventoryItem((TESBoundObject*)pLooseMod, spExtra, 1, 0, 0, 0);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b256e0

// @f4 0x140b25890
// <lambda_bbb8598a179371a9789aca7fa2c6737e>::operator()   examinemenu.cpp:3174
namespace f4m_140b258a0 {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace BGSMod { namespace Attachment { class Mod; } }

class ExtraDataList {
public:
    unsigned int GetModRank() const;
};

class TESForm {
public:
    unsigned long long uiUnknown0;   // meaning unknown
    unsigned long long uiUnknown8;   // meaning unknown
    unsigned int uiFlags;
    unsigned short usUnknown14;      // meaning unknown
    unsigned short usUnknown16;      // meaning unknown
    unsigned short usUnknown18;      // meaning unknown
    unsigned char cFormType;

    bool IsFlagSet7() const { return (uiFlags >> 7) & 1; }  // flag name unknown
};

class TESBoundObject : public TESForm {};

class TESObjectMISC : public TESBoundObject {
public:
    BGSMod::Attachment::Mod* GetDefaultMod() const;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        unsigned long long uiUnknown0;   // meaning unknown
        unsigned long long uiUnknown8;   // meaning unknown
        Stack* spNextStack;
        ExtraDataList* spExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Layout guessed from the one use site; names are guesses.
struct WorkshopEntry {
    BGSMod::Attachment::Mod* pMod;
    unsigned long long uiUnknown8;   // meaning unknown
    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    unsigned long long uiUnknown28;   // meaning unknown
    unsigned char ucRank;
    unsigned char ucUnknown31;   // meaning unknown
    unsigned short usUnknown32;  // meaning unknown
    unsigned int uiUnknown34;    // meaning unknown
};

struct lambda_bbb8598a179371a9789aca7fa2c6737e;

class WorkbenchMenuBase {
    friend struct lambda_bbb8598a179371a9789aca7fa2c6737e;
public:
    unsigned long long uiUnknown0;   // meaning unknown
    unsigned long long uiUnknown8;   // meaning unknown
    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    unsigned long long uiUnknown28;   // meaning unknown
    unsigned long long uiUnknown30;   // meaning unknown
    unsigned long long uiUnknown38;   // meaning unknown
    unsigned long long uiUnknown40;   // meaning unknown
    unsigned long long uiUnknown48;   // meaning unknown
    unsigned long long uiUnknown50;   // meaning unknown
    unsigned long long uiUnknown58;   // meaning unknown
    unsigned long long uiUnknown60;   // meaning unknown
    unsigned long long uiUnknown68;   // meaning unknown
    unsigned long long uiUnknown70;   // meaning unknown
    unsigned long long uiUnknown78;   // meaning unknown
    unsigned long long uiUnknown80;   // meaning unknown
    unsigned long long uiUnknown88;   // meaning unknown
    unsigned long long uiUnknown90;   // meaning unknown
    unsigned long long uiUnknown98;   // meaning unknown
    unsigned long long uiUnknownA0;   // meaning unknown
    unsigned long long uiUnknownA8;   // meaning unknown
    unsigned long long uiUnknownB0;   // meaning unknown
    unsigned long long uiUnknownB8;   // meaning unknown
    unsigned long long uiUnknownC0;   // meaning unknown
    unsigned long long uiUnknownC8;   // meaning unknown
    unsigned long long uiUnknownD0;   // meaning unknown
    unsigned long long uiUnknownD8;   // meaning unknown
    unsigned long long uiUnknownE0;   // meaning unknown
    unsigned long long uiUnknownE8;   // meaning unknown
    unsigned long long uiUnknownF0;   // meaning unknown
    unsigned long long uiUnknownF8;   // meaning unknown
    unsigned long long uiUnknown100;   // meaning unknown
    unsigned long long uiUnknown108;   // meaning unknown
    unsigned long long uiUnknown110;   // meaning unknown
    unsigned long long uiUnknown118;   // meaning unknown
    unsigned long long uiUnknown120;   // meaning unknown
    unsigned long long uiUnknown128;   // meaning unknown
    unsigned long long uiUnknown130;   // meaning unknown
    unsigned long long uiUnknown138;   // meaning unknown
    unsigned long long uiUnknown140;   // meaning unknown
    unsigned long long uiUnknown148;   // meaning unknown
    unsigned long long uiUnknown150;   // meaning unknown
    unsigned long long uiUnknown158;   // meaning unknown
    unsigned long long uiUnknown160;   // meaning unknown
    unsigned long long uiUnknown168;   // meaning unknown
    unsigned long long uiUnknown170;   // meaning unknown
    unsigned long long uiUnknown178;   // meaning unknown
    unsigned long long uiUnknown180;   // meaning unknown
    unsigned long long uiUnknown188;   // meaning unknown
    unsigned long long uiUnknown190;   // meaning unknown
    unsigned long long uiUnknown198;   // meaning unknown
    unsigned long long uiUnknown1A0;   // meaning unknown
    unsigned long long uiUnknown1A8;   // meaning unknown
    unsigned long long uiUnknown1B0;   // meaning unknown
    unsigned long long uiUnknown1B8;   // meaning unknown
    unsigned long long uiUnknown1C0;   // meaning unknown
    unsigned long long uiUnknown1C8;   // meaning unknown
    unsigned long long uiUnknown1D0;   // meaning unknown
    unsigned long long uiUnknown1D8;   // meaning unknown
    unsigned long long uiUnknown1E0;   // meaning unknown
    unsigned long long uiUnknown1E8;   // meaning unknown
    unsigned long long uiUnknown1F0;   // meaning unknown
    unsigned long long uiUnknown1F8;   // meaning unknown
    unsigned long long uiUnknown200;   // meaning unknown
    unsigned long long uiUnknown208;   // meaning unknown
    unsigned long long uiUnknown210;   // meaning unknown
    unsigned long long uiUnknown218;   // meaning unknown
    unsigned long long uiUnknown220;   // meaning unknown
    unsigned long long uiUnknown228;   // meaning unknown
    unsigned long long uiUnknown230;   // meaning unknown
    unsigned long long uiUnknown238;   // meaning unknown
    unsigned long long uiUnknown240;   // meaning unknown
    unsigned long long uiUnknown248;   // meaning unknown
    unsigned long long uiUnknown250;   // meaning unknown
    unsigned long long uiUnknown258;   // meaning unknown
    unsigned long long uiUnknown260;   // meaning unknown
    unsigned long long uiUnknown268;   // meaning unknown
    unsigned long long uiUnknown270;   // meaning unknown
    unsigned long long uiUnknown278;   // meaning unknown
    unsigned long long uiUnknown280;   // meaning unknown
    unsigned long long uiUnknown288;   // meaning unknown
    unsigned long long uiUnknown290;   // meaning unknown
    unsigned long long uiUnknown298;   // meaning unknown
    unsigned long long uiUnknown2A0;   // meaning unknown
    unsigned long long uiUnknown2A8;   // meaning unknown
    unsigned long long uiUnknown2B0;   // meaning unknown
    unsigned long long uiUnknown2B8;   // meaning unknown
    unsigned long long uiUnknown2C0;   // meaning unknown
    unsigned long long uiUnknown2C8;   // meaning unknown
    WorkshopEntry* pEntriesA;
    unsigned long long uiUnknown2D8;   // meaning unknown
    unsigned long long uiUnknown2E0;   // meaning unknown
    unsigned int uiSelectedIndex;
protected:
    void RemoveItemFromWorkshopContainers(TESBoundObject* apItem, unsigned int auiRank);
};

struct lambda_bbb8598a179371a9789aca7fa2c6737e {
    WorkbenchMenuBase* pThis;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x140b258a0
BSContainer::ForEachResult lambda_bbb8598a179371a9789aca7fa2c6737e::operator()(const BGSInventoryItem& arItem) const
{
    TESBoundObject* pObject = arItem.pObject;
    BGSInventoryItem::Stack* pStack = arItem.pStackData;
    bool bRemoved = false;
    unsigned int uiRank = 0;

    while (uiRank == 0 && pStack) {
        uiRank = pStack->spExtra->GetModRank();
        pStack = pStack->spNextStack;
    }

    if (pObject->cFormType == 0x23 && pObject->IsFlagSet7()) {
        const WorkshopEntry& rEntry = pThis->pEntriesA[pThis->uiSelectedIndex];
        if (rEntry.pMod == static_cast<TESObjectMISC*>(pObject)->GetDefaultMod()
            && pThis->pEntriesA[pThis->uiSelectedIndex].ucRank == uiRank) {
            pThis->RemoveItemFromWorkshopContainers(pObject, 1);
            bRemoved = true;
        }
    }
    return bRemoved ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140b258a0

// @f4 0x140b25ab0
// <lambda_a13df6d21d1af544cad44cd553a6b17e>::operator()   examinemenu.cpp:3182
namespace f4m_140b25ac0 {
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_a13df6d2_op_call(char* arg0, char* arg1)
{
    uint32_t result1 = ExtraDataList_GetModRank(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace f4m_140b25ac0

// @f4 0x140b26060
// <lambda_b0fc7712fb52f8e7abb5a621b09401fb>::operator()   examinemenu.cpp:3304
namespace f4m_140b26070 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
namespace Workshop { unsigned int AdjustComponentCount(bool abFlag, unsigned int auiCount); }

class TESBoundObject;

struct ComponentEntry
{
    ComponentEntry(const ComponentEntry& arRhs) : pComponent(arRhs.pComponent), uiCount(arRhs.uiCount) {}
    TESBoundObject* pComponent;
    uint32_t uiCount;
};

class ScrapHeap;
struct ComponentArray
{
    ComponentEntry* begin() { return uiSize == 0 ? 0 : pData; }
    ComponentEntry* end() { return uiSize == 0 ? 0 : pData + uiSize; }
    ScrapHeap* pHeap;
    ComponentEntry* pData;      // +0x08
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;            // +0x18
};

struct InnerLambda
{
    TESBoundObject* const& rpObject;
    uint32_t& ruiRequired;
    uint32_t& ruiFound;
    void* const& rpOwner;
    BSContainer::ForEachResult lambda_b1e4a6d1_op_call(ComponentEntry aEntry) const;
};

struct OuterLambda
{
    const bool& rbFlag;
    ComponentArray& rArray;
    void* const& rpOwner;
    BSContainer::ForEachResult lambda_b0fc7712_op_call(TESBoundObject* apObject, uint32_t auiCount) const;
};

// Converts the requested count with the workshop rules, then lets the inner lambda consume components from the list
// until it reports that it is done.
// src: PC_PDB_2019 0x140b26070
BSContainer::ForEachResult OuterLambda::lambda_b0fc7712_op_call(TESBoundObject* apObject, uint32_t auiCount) const
{
    auiCount = Workshop::AdjustComponentCount(rbFlag, auiCount);
    uint32_t uiFound = 0;
    InnerLambda kInner = { apObject, auiCount, uiFound, rpOwner };
    for (ComponentEntry& rEntry : rArray)
        if (kInner.lambda_b1e4a6d1_op_call(rEntry) != BSContainer::kContinue)
            break;
    return BSContainer::kContinue;
}
}   // namespace f4m_140b26070

// @f4 0x140b26150
// <lambda_549ee00021e4e8414faa88f53bd98401>::operator()   examinemenu.cpp:3365
namespace f4m_140b26160 {
struct Obj_140b26160 { char pad[0x1a]; uint8_t type; char pad2[0x13d]; void* list; };
struct Item_140b26160 { void* key; uint32_t value; uint32_t pad; };
struct List_140b26160 {
    Item_140b26160* data; uint32_t cap; uint32_t pad; uint32_t size;
    Item_140b26160* begin() { return size == 0 ? 0 : data; }
    Item_140b26160* end() { return size == 0 ? 0 : data + size; }
};
struct Ctx_140b26160 { void* a; void* b; void** ref; };

int lambda_702ac5f0_op_call(Ctx_140b26160* ctx, void* key, uint32_t value);

struct Owner_140b26160 {
    void* a; void* b;
    int lambda_549ee000_op_call(Obj_140b26160** ref);
};

int Owner_140b26160::lambda_549ee000_op_call(Obj_140b26160** ref)
{
    Obj_140b26160* obj = *ref;
    if (obj->type == 0x23) {
        List_140b26160* list = (List_140b26160*)obj->list;
        Ctx_140b26160 ctx;
        ctx.a = a;
        ctx.b = b;
        ctx.ref = (void**)ref;
        if (list) {
            Item_140b26160* it = list->begin();
            Item_140b26160* last = list->end();
            for (; it != last; ++it) {
                if (!lambda_702ac5f0_op_call(&ctx, it->key, it->value))
                    break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b26160

// @f4 0x140b26210
// <lambda_5b5cf8320b18db8ddbfccd767d3fd719>::operator()   examinemenu.cpp:3388
namespace f4m_140b26220 {
struct Object_140b26220;
struct Object2_140b26220;
struct Object3_140b26220;

struct Object_140b26220
{
    Object2_140b26220* m0; // +0x0
    int m8; // +0x8
};

struct Object2_140b26220
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x7d];
    void* m98; // +0x98
};

struct Object3_140b26220
{
    void* m0; // +0x0
};

void TESObjectREFR_AddInventoryItem(void*, void*, void*, int, __int64, __int64, __int64);

int lambda_5b5cf832_op_call(Object3_140b26220* apArg1, Object_140b26220* apArg2)
{
    void* tmp;
    void* value;
    if (apArg2->m0 != 0 && apArg2->m0->m1a == 8)
    {
        value = apArg2->m0->m98;
    }
    else
    {
        value = 0;
    }
    void* value4 = value;
    if (value == 0)
    {
        if (apArg2->m0 == 0)
        {
            return 1;
        }
        value4 = apArg2->m0;
    }
    void* value3 = apArg1->m0;
    tmp = 0;
    TESObjectREFR_AddInventoryItem(value3, value4, &tmp, apArg2->m8, 0, 0, 0);
    return 1;
}
}   // namespace f4m_140b26220

// @f4 0x140b262f0
// <lambda_b1e4a6d1034bd4eb0ac0de06d3c5c3ac>::operator()   examinemenu.cpp:3309
namespace f4m_140b26300 {
template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;

  BSTTuple(const BSTTuple &other) : first(other.first), second(other.second) {}
  BSTTuple(const T1 &a, const T2 &b) : first(a), second(b) {}
};
namespace BGSTypedFormValuePair {
union SharedVal {
  unsigned int i;
  float f;
};
}
typedef BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> FormValueArray;
namespace BGSTypedFormValuePair {
unsigned int GetFormValue(FormValueArray *apPairs, const TESForm *apForm);
}

class TESObjectMISC : public TESForm {
public:
  unsigned char objectData[0x158 - sizeof(TESForm)];
  FormValueArray *pComponents;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

typedef BSTTuple<TESForm *, unsigned int> ComponentCount;
typedef BSTArray<ComponentCount, BSTArrayHeapAllocator> ComponentCounts;

static inline void PushComponentCount(ComponentCounts &counts, TESForm *key, unsigned int count) {
  BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&counts);
  const unsigned int index = counts.AddUninitialized(functor, counts.capacity, sizeof(ComponentCount));
  new (static_cast<ComponentCount *>(counts.data) + index) ComponentCount(key, count);
}

static __forceinline void AddComponentCount(ComponentCounts &counts, TESForm *const &key, unsigned int count) {
  const unsigned int notFound = static_cast<unsigned int>(-1);
  unsigned int index = notFound;
  for (unsigned int i = 0; i < counts.size && index == notFound; ++i) {
    const auto &entry = ComponentCount(static_cast<ComponentCount *>(counts.data)[i]);
    const size_t &pos = i;
    if (entry.first == key)
      index = static_cast<unsigned int>(pos);
  }
  if (index != notFound)
    static_cast<ComponentCount *>(counts.data)[index].second += count;
  else if (count)
    PushComponentCount(counts, key, count);
}

// The callback reads the component, limit, running count and excess array through four captures.
struct lambda_b1e4a6d1034bd4eb0ac0de06d3c5c3ac {
  TESForm *&component;
  const unsigned int &limit;
  unsigned int &used;
  ComponentCounts &excess;
  BSContainer::ForEachResult operator()(const BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> &Object) const;
};

// src: PC_PDB_2019 0x140b26300
BSContainer::ForEachResult lambda_b1e4a6d1034bd4eb0ac0de06d3c5c3ac::operator()(
    const BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal> &Object) const {
  unsigned int extra = 0;
  TESForm *form = Object.first;
  if (form->cFormType == 0x23) {
    const unsigned int value = BGSTypedFormValuePair::GetFormValue(static_cast<TESObjectMISC *>(form)->pComponents, component);
    if (value) {
      const unsigned int need = Object.second.i * value;
      if (limit - used >= need) {
        used += need;
      } else {
        extra = used - limit + need;
        used = limit;
      }
    }
    AddComponentCount(excess, component, extra);
  } else if (form->cFormType == 8) {
    if (limit - used >= Object.second.i) {
      used += Object.second.i;
    } else {
      extra = used - limit + Object.second.i;
      used = limit;
    }
    AddComponentCount(excess, component, extra);
  }
  return BSContainer::kContinue;
}
}   // namespace f4m_140b26300

// @f4 0x140b264b0
// <lambda_702ac5f0552365edf1df6e2139f0a311>::operator()   examinemenu.cpp:3369
namespace f4m_140b264c0 {
extern "C" const unsigned char DAT_142c4a948[];

struct TESForm;

struct ExaminePart {
    TESForm* pForm;
    uint32_t uiCount;
    uint32_t pad;
};

struct ExaminePartList {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct AllocatorFunctor {
    const void* vftable;
    void* pAllocator;
    AllocatorFunctor(void* pAlloc) : vftable(DAT_142c4a948), pAllocator(pAlloc) {}
};

struct ExaminePartContext {
    ExaminePartList** apCollected;
    ExaminePartList* pPartList;
    ExaminePart* pCurrentPart;

    int operator()(TESForm* apSourceComp, int aCount);
};

uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* pArray, const AllocatorFunctor& functor, uint32_t count, uint32_t elemSize);

// src: PC_PDB_2019 0x140b264c0
int ExaminePartContext::operator()(TESForm* apSourceComp, int aCount)
{
    ExaminePartList* pCollected = *apCollected;
    if (pCollected != NULL) {
        uint32_t uiSize = pCollected->base.size;
        ExaminePart* pEnd = NULL;
        ExaminePart* pEntry = NULL;
        if (uiSize != 0) {
            pEntry = (ExaminePart*)pCollected->alloc.data;
            pEnd = pEntry + uiSize;
        }
        bool bSameForm = false;
        for (ExaminePart* pIter = pEntry; pIter != pEnd; ++pIter) {
            bSameForm = pIter->pForm == apSourceComp;
            if (bSameForm) {
                break;
            }
        }
        if (bSameForm) {
            return 1;
        }
    }

    int iCount = aCount * pCurrentPart->uiCount;
    ExaminePartList* pList = pPartList;
    uint32_t uiIndex = BSTArrayBase_AddUninitialized(&pList->base, AllocatorFunctor(pList), pList->alloc.capacity, sizeof(ExaminePart));
    int iResult = 1;
    ExaminePart* pNewPart = (ExaminePart*)pList->alloc.data + uiIndex;
    if (pNewPart == NULL) {
        return iResult;
    }
    pNewPart->pForm = apSourceComp;
    pNewPart->uiCount = iCount;
    return iResult;
}
}   // namespace f4m_140b264c0

// @f4 0x140b26630
// <lambda_4606700b4abf1636e736db7e9a15fb97>::operator()   examinemenu.cpp:3412
namespace f4m_140b26640 {
void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_4606700b_op_call(char* p0, char* p1)
{
    uint32_t v1 = *reinterpret_cast<uint32_t*>((p1 + 0x8));
    char* v2 = *reinterpret_cast<char**>(p0);
    char* v3 = *reinterpret_cast<char**>(p1);
    WorkbenchMenuBase_RemoveItemFromWorkshopContainers(v2, v3, v1);
    return 1;
}
}   // namespace f4m_140b26640

// @f4 0x140b26670
// <lambda_3b70e8c37966be0bf91ce622995c17bf>::operator()   examinemenu.cpp:3419
namespace f4m_140b26680 {
struct Target;
void WorkbenchMenuBase_QueueCraftingComponent(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_3b70e8c3_op_call(Target** slot)
{
    WorkbenchMenuBase_QueueCraftingComponent(*slot);
    return 1;
}
}   // namespace f4m_140b26680

// @f4 0x140b26b90
// <lambda_8ca1d11d69d059b01f588cf58a4a6446>::operator()   examinemenu.cpp:3588
namespace f4m_140b26ba0 {
uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint32_t);

uint32_t lambda_8ca1d11d_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2 + 0xc0);
    const uint64_t callResult1 = BGSKeyword_GetTypedKeywordByIndex(2, static_cast<uint32_t>(value1));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x460);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x440);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + ((static_cast<uint64_t>(value4) + static_cast<uint64_t>(value4)) * 8) + 0x8);
    if (!(callResult1 != value6)) {
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
        if (!((static_cast<uint8_t>((value7 >> 7)) & 1) != 0)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            *reinterpret_cast<uint64_t*>(value8) = arg2;
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140b26ba0

// @f4 0x140b26c20
// <lambda_f287a051e5ec2ef393699c3ac1f4e230>::operator()   examinemenu.cpp:3599
namespace f4m_140b26c30 {
// src: PC_PDB_2019 0x140b26c30

extern int DAT_1438cce00;
extern char DAT_142c57b00;
extern char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* pointer, bool flag);
int BSsprintf_f(void* buffer, uint64_t size, const char* format, ...);

struct Provider_140b26c30 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual const char* GetName(uint32_t flags) = 0;
    virtual void unk20() = 0;
    virtual float GetValue(uint32_t flags) = 0;
};

struct SelectionHolder_140b26c30 {
    void* selected;
};

struct Menu_140b26c30 {
    SelectionHolder_140b26c30* selectionHolder;
    Provider_140b26c30** providerHolder;
    void* propertyArray;
};

struct ComparedObject_140b26c30 {
    uint8_t unk00[0x10];
    uint32_t flags;
};

union PropertyValue_140b26c30 {
    uint32_t asUInt;
    int32_t asInt;
    float asFloat;
};

struct PropertyModInfo_140b26c30 {
    PropertyValue_140b26c30 value;
    uint32_t unk04;
    uint32_t flags;
};

struct BSStringT_140b26c30 {
    char* data;
    uint16_t length;
};

void BSTTuple_ctor(void* tuple);
bool BSStringT_Set(void* str, const void* text, uint64_t length);
const char* BSFixedString_QString(const void* fixedString);
uint32_t BSTArray_Add_2(void* array, const void* tuple);
void ExamineMenu_PropertyModInfo_dtor(void* info);

struct LocalPropertyInfo_140b26c30 {
    uint8_t unk00[0x10];
    BSStringT_140b26c30 formatted;
    uint8_t unk20[0x4];
    float value;
};

struct Tuple_140b26c30 {
    BSStringT_140b26c30 name;
    LocalPropertyInfo_140b26c30 info;
};

struct FormatBuffer_140b26c30 {
    uint16_t prefix;
    char text[0x102];
};

int lambda_f287a051_op_call(Menu_140b26c30* menu, ComparedObject_140b26c30* compared, PropertyModInfo_140b26c30* info)
{
    if (menu->selectionHolder->selected != 0 && compared != menu->selectionHolder->selected)
        return 1;
    if (compared == 0)
        return 1;
    uint8_t deletedFlag = compared->flags >> 7;
    if (deletedFlag & 1)
        return 1;
    if ((info->flags & 0xe000) == 0) {
        if (info->value.asUInt >= 0xffffffffu) {
            if (info->unk04 >= 0xffffffffu)
                return 1;
        }
    }

    Tuple_140b26c30 tuple;
    BSTTuple_ctor(&tuple);

    const char* name = (*menu->providerHolder)->GetName(info->flags & 0x7ff);
    BSStringT_Set(&tuple, name, 0);

    float base = (*menu->providerHolder)->GetValue(info->flags & 0x7ff);
    uint32_t type = (info->flags >> 13) & 7;
    if (type == 1) {
        tuple.info.value = base * info->value.asFloat;
    } else if (type == 0) {
        tuple.info.value = (float)info->value.asInt * base;
    } else if (type == 3) {
        FormatBuffer_140b26c30 buffer;
        buffer.prefix = 0;
        memset(buffer.text, 0, sizeof(buffer.text));
        const char* text = BSFixedString_QString(info);
        BSsprintf_f(&buffer, 0x104, &DAT_142c57b00, text);
        BSStringT_Set(&tuple.info.formatted, &buffer, 0);
    } else {
        goto finish;
    }

    uint16_t nameLength = tuple.name.length;
    uint32_t length = (nameLength == 0xffff) ? (uint32_t)strlen(tuple.name.data) : (uint32_t)nameLength;
    if (length != 0)
        BSTArray_Add_2(menu->propertyArray, &tuple);

finish:
    ExamineMenu_PropertyModInfo_dtor(&tuple.info);

    char* allocated = tuple.name.data;
    if (allocated != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, allocated, false);
    }
    return 1;
}
}   // namespace f4m_140b26c30

// @f4 0x140b272d0
// <lambda_62d768cb0309238f46f6bdce3de1f95e>::operator()   examinemenu.cpp:4083
namespace f4m_140b272e0 {
template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T>
class BSScrapArray {
public:
    T* data;
    unsigned int size;
    unsigned int capacity;
};

class BGSKeyword {};

class BGSInventoryItem {
public:
    class Stack;
    Stack const* GetStackAt(unsigned int index) const;
};

namespace UIUtils {
bool ShouldShowModSlot(BGSKeyword const* keyword, BGSInventoryItem const* item,
                       BGSInventoryItem::Stack const* stack,
                       BSScrapArray<NiPointer<TESObjectREFR>> const& refs);
}

class FormRef {
public:
    unsigned int unk0;
    unsigned int unk4;
    unsigned int flags;
    unsigned int unkC;
    void* value;
};

class LambdaState {
public:
    bool* result;
    BGSInventoryItem** item;
    FormRef* form;
    BSScrapArray<NiPointer<TESObjectREFR>>* refs;
};

bool lambda_62d768cb_op_call(LambdaState* self, BGSKeyword const* keyword) {
    FormRef* form = self->form;
    void* idPtr;
    if ((form->flags & 0x80000000u) != 0)
        idPtr = reinterpret_cast<char*>(form) + 0x10;
    else
        idPtr = form->value;
    unsigned short index = *static_cast<unsigned short*>(idPtr);

    BGSInventoryItem::Stack const* stack = (*self->item)->GetStackAt(index);

    bool show = UIUtils::ShouldShowModSlot(keyword, *self->item, stack, *self->refs);
    *self->result = show;
    return *self->result == 0;
}
}   // namespace f4m_140b272e0

// @f4 0x140b27360
// <lambda_ff017d0328a708522381027773876886>::operator()   examinemenu.cpp:4133
namespace f4m_140b27370 {
// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return bLocal ? static_cast<const void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class BGSInventoryItem;

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

// One row of an inventory list: the item's handle and the stacks it shows.
// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry)
class InventoryUserUIInterfaceEntry
{
public:
    int GetFilterFlag() const;

    unsigned int uiHandleID;                                                                  // 0x00
    BSTArray<unsigned short, BSTSmallArrayHeapAllocator<sizeof(void*)> > StackIndices;      // 0x08
};

// The menu fields the callback reads.
class InventoryMenuData
{
public:
    char cMenuData[0x2f8];
    void* pPendingItem;               // 0x2f8
    char cMenuData2[0xf0];
    unsigned int uiItemHandleID;      // 0x3f0
    unsigned int uiStackIndex;        // 0x3f4
};

// The entry callback: takes the filter flag of the entry that shows the menu's item and stack.
// src: PC_PDB_2019 (<lambda_ff017d0328a708522381027773876886>, ExamineMenu.cpp)
class lambda_ff017d0328a708522381027773876886
{
public:
    BSContainer::ForEachResult lambda_ff017d03_op_call(const InventoryUserUIInterfaceEntry& arEntry) const;

    InventoryMenuData* pMenu;
    int* piFilterFlag;
};

// src: PC_PDB_2019 0x140b27370
BSContainer::ForEachResult lambda_ff017d0328a708522381027773876886::lambda_ff017d03_op_call(const InventoryUserUIInterfaceEntry& arEntry) const
{
    if (DAT_1458d4980->RequestInventoryItem(arEntry.uiHandleID) && arEntry.uiHandleID == pMenu->uiItemHandleID
        && arEntry.StackIndices.Find(pMenu->uiStackIndex) != (uint32_t)-1 && !pMenu->pPendingItem)
    {
        *piFilterFlag = arEntry.GetFilterFlag();
    }
    return *piFilterFlag ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_140b27370

// @f4 0x140b27420
// <lambda_e1ec67daf2ded936e9501335ebea45b6>::operator()   examinemenu.cpp:4166
namespace f4m_140b27430 {
void TESObjectREFR_AddInventoryItem(char*, char*, uint64_t*, uint32_t, uint64_t, uint64_t, uint64_t);
extern char* pPlayer;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e1ec67da_op_call(void* p0, char* p1)
{
    uint64_t l58;
    uint32_t v1 = *reinterpret_cast<uint32_t*>((p1 + 0x8));
    char* v2 = pPlayer;
    char* v3 = *reinterpret_cast<char**>(p1);
    l58 = 0;
    TESObjectREFR_AddInventoryItem(v2, v3, &l58, v1, 0, 0, 0);
    return 1;
}
}   // namespace f4m_140b27430

// @f4 0x140b27470
// <lambda_e1ec67daf2ded936e9501335ebea45b6>::<helper_func_cdecl>   examinemenu.cpp:4171
namespace f4m_140b27480 {
void TESObjectREFR_AddInventoryItem(char*, char*, uint64_t*, uint32_t, uint64_t, uint64_t, uint64_t);
extern char* pPlayer;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e1ec67da(char* p0)
{
    uint64_t l50;
    uint32_t v1 = *reinterpret_cast<uint32_t*>((p0 + 0x8));
    char* v2 = *reinterpret_cast<char**>(p0);
    char* v3 = pPlayer;
    l50 = 0;
    TESObjectREFR_AddInventoryItem(v3, v2, &l50, v1, 0, 0, 0);
    return 1;
}
}   // namespace f4m_140b27480

// @f4 0x140b27580
// <lambda_f5a114cab615dcb30514f325493b0665>::operator()   examinemenu.cpp:4270
namespace f4m_140b27590 {
struct Self
{
    uint64_t m_uField0;
};

struct Pair { uint64_t a; uint64_t b; Pair() {} };

extern "C" void* BGSConstructibleObject_FindRecipe(void* a2);
extern "C" void BGSTypedFormValuePair_ForEachPair(void* p, void* x);

int lambda_f5a114ca_op_call(Self* a1, void* a2)
{
    void* r = BGSConstructibleObject_FindRecipe(a2);
    if (r)
    {
        Pair tmp;
        tmp.a = a1->m_uField0;
        BGSTypedFormValuePair_ForEachPair(&tmp, *(void**)((char*)r + 0x50));
    }
    return 1;
}
}   // namespace f4m_140b27590

// @f4 0x140b275e0
// <lambda_97e1174ecee85f203e836bde3cd9e043>::operator()   examinemenu.cpp:4294
namespace f4m_140b275f0 {
class TESFile;
class TESForm {
public:
    virtual ~TESForm();
    TESFile** pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;

    static TESForm* GetFormByNumericID(uint32_t);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BGSListForm : public TESForm {
public:
    BSTArray<TESForm*> arrayOfForms;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

// The capture names and the item type are inferred from the form ID comparison.
class TESBoundObject : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
};

struct lambda_97e1174ecee85f203e836bde3cd9e043 {
    BGSInventoryItem* const& item;
    bool& found;
    uint32_t& recipeID;

    BSContainer::ForEachResult operator()(uint32_t aCreatedItemID, uint32_t aRecipeID) const;
};

// src: PC_PDB_2019 0x140b275f0
BSContainer::ForEachResult lambda_97e1174ecee85f203e836bde3cd9e043::operator()(uint32_t aCreatedItemID, uint32_t aRecipeID) const
{
    const BGSListForm* list = static_cast<BGSListForm*>(TESForm::GetFormByNumericID(aCreatedItemID));
    BGSInventoryItem* const& selected = item;
    bool& matched = found;
    uint32_t& result = recipeID;
    const BSTArray<TESForm*>& forms = list->arrayOfForms;
    TESForm* const* first;
    if (forms.size == 0)
        first = 0;
    else
        first = static_cast<TESForm* const*>(forms.data);

    TESForm* const* last;
    if (forms.size == 0)
        last = 0;
    else
        last = static_cast<TESForm* const*>(forms.data) + forms.size;

    for (; first != last; ++first) {
        TESForm* form = *first;
        if (form->iFormID == selected->pObject->iFormID) {
            matched = true;
            result = aRecipeID;
        }
        if (matched)
            break;
    }
    return found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140b275f0

// @f4 0x140b276a0
// <lambda_c6aa93963368dd9dc0f3a4cf2be096bd>::operator()   examinemenu.cpp:4318
namespace f4m_140b276b0 {
struct TESForm;

struct CountEntry {
    TESForm* form;
    int32_t count;
    uint32_t unk0c;
};

struct CountList {
    CountEntry* begin() const { return size == 0 ? 0 : data; }
    CountEntry* end() const { return size == 0 ? 0 : data + size; }

    uint64_t unk00;
    CountEntry* data;
    uint64_t capacity;
    uint32_t size;
};

void BSTArray_Add_3(CountList* list, TESForm* form, int32_t count);

struct CountHolder {
    CountList* list;
};

struct CountVisitor {
    uint32_t lambda_c6aa9396_op_call(TESForm* form, int32_t count);

    CountHolder* holder;
};

// Adds count to every entry for form, appending a new entry when there is none.
uint32_t CountVisitor::lambda_c6aa9396_op_call(TESForm* form, int32_t count) {
    CountHolder* target = holder;
    if (form && count) {
        CountList* list = target->list;
        bool missing = true;
        for (CountEntry* it = list->begin(), *last = list->end(); it != last; ++it) {
            if (it->form == form) {
                it->count += count;
                missing = false;
            }
        }
        if (missing) {
            BSTArray_Add_3(target->list, form, count);
        }
    }
    return 1;
}
}   // namespace f4m_140b276b0

// @f4 0x140b27730
// <lambda_e475e2b74d475665d07d3ddc33e0a023>::operator()   examinemenu.cpp:4275
namespace f4m_140b27740 {
// addr: 0x140b27740
// src: reasoned from PC_PDB_2019 0x140b27740
// <lambda_e475e2b74d475665d07d3ddc33e0a023>::operator()(apForm, aCount)

class TESForm;

struct Tuple_140b27740
{
    TESForm* first;
    uint32_t second;
};

struct Array_140b27740
{
    void* allocator;
    Tuple_140b27740* data;
    uint32_t capacity;
    uint32_t pad_14;
    uint32_t size;
};

extern "C" uint32_t BSTArray_Add_3(Array_140b27740* items, TESForm* apForm, uint32_t aCount);

struct Closure_140b27740
{
    Array_140b27740** items;
};

uint32_t lambda_e475e2b7_op_call(Closure_140b27740* self, TESForm* apForm, uint32_t aCount)
{
    Array_140b27740*& items = *self->items;

    if (apForm && aCount)
    {
        Array_140b27740* arr = items;
        bool notFound = true;
        Tuple_140b27740* it = 0;
        if (arr->size) it = arr->data;
        Tuple_140b27740* last = 0;
        if (arr->size) last = arr->data + arr->size;
        for (; it != last; ++it)
        {
            if (it->first == apForm)
            {
                it->second += aCount;
                notFound = false;
            }
        }
        if (notFound)
            BSTArray_Add_3(items, apForm, aCount);
    }
    return 1;
}
}   // namespace f4m_140b27740

// @f4 0x140b27a90
// <lambda_72e8bcd3f2faee638d84e855b2ad6856>::operator()   examinemenu.cpp:4642
namespace f4m_140b27aa0 {
// src: PDB layouts for WorkbenchMenuBase::ModChoiceData, BGSMod::Attachment::Mod,
// BGSConstructibleObject (pRequiredItemA at +0x50) and TESFullName (GetFullName at +0x20/+0x40 in Mod).
extern "C" int strcmp(const char* left, const char* right);

class TESForm
{
public:
    virtual ~TESForm();
    char pad_0008[0x18];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(void* apForm);
    virtual void CopyComponent(void* apCopy);
    virtual void CopyComponent(void* apCopy, TESForm* apForm);
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    void* strFullName;
};

class TESBoundObject
{
};

class TESObjectMISC : public TESBoundObject
{
};

class BGSConstructibleObject
{
public:
    char pad_0000[0x50];
    void* pRequiredItemA;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm, public TESFullName
        {
        public:
            TESObjectMISC* GetLooseMod() const;
        };
    }
}

class ExtraDataList
{
public:
    ExtraDataList();
    char pad_0000[0x28];
};

struct Record_140080790
{
    char bytes[0x28];
};

void ClearEmbeddedList(Record_140080790* apRecord);

namespace BGSInventoryItemUtils
{
    int GetInventoryValue(TESBoundObject* apObject, const ExtraDataList& aExtraDataList);
}

class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        union
        {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;    // 0x8
        char pad_0010[0x20];
        unsigned char cRank;                      // 0x30
        unsigned char Index;                      // 0x31
        char pad_0032[6];
    };
};

// Compares two mod choices for sorting: choices without a recipe sort first, and
// a missing/loose recipe requirement, inventory value, full name and rank break ties.
// Single-exit form (library L0808): every path assigns result and shares one return.
int lambda_72e8bcd3_op_call(void* sortFunctor, const WorkbenchMenuBase::ModChoiceData* left, const WorkbenchMenuBase::ModChoiceData* right)
{
    (void)sortFunctor;
    int result = 0;
    if (!left->pRecipe)
        result = -1;
    else if (!right->pRecipe)
        result = 1;
    else
    {
        BGSMod::Attachment::Mod* leftMod = left->pMod;
        BGSMod::Attachment::Mod* rightMod = right->pMod;
        if (leftMod && rightMod)
        {
            bool leftNoRequiredItems = left->pRecipe->pRequiredItemA == nullptr;
            bool rightNoRequiredItems = right->pRecipe->pRequiredItemA == nullptr;
            if (leftNoRequiredItems != rightNoRequiredItems)
                result = leftNoRequiredItems ? -1 : 1;
            else
            {
                TESObjectMISC* leftLooseMod = leftMod->GetLooseMod();
                TESObjectMISC* rightLooseMod = rightMod->GetLooseMod();

                ExtraDataList extraDataList;
                int leftInventoryValue = BGSInventoryItemUtils::GetInventoryValue(leftLooseMod, extraDataList);
                int rightInventoryValue = BGSInventoryItemUtils::GetInventoryValue(rightLooseMod, extraDataList);

                if (leftLooseMod && rightLooseMod && leftInventoryValue != rightInventoryValue)
                    result = leftInventoryValue > rightInventoryValue;
                else
                {
                    const char* rightName = rightMod->GetFullName();
                    const char* leftName = leftMod->GetFullName();
                    result = strcmp(leftName, rightName);
                    if (!result && left->cRank != right->cRank)
                        result = left->cRank > right->cRank ? 1 : -1;
                }
                ClearEmbeddedList(reinterpret_cast<Record_140080790*>(&extraDataList));
            }
        }
    }
    return result;
}
}   // namespace f4m_140b27aa0

// @f4 0x140b27c50
// <lambda_c852bc8b518aba6212e63a251f000ab9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b27c60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c852bc8b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27c60

// @f4 0x140b27cd0
// <lambda_62da51822ea405a7ca1199384f897bf1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b27ce0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_62da5182_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27ce0

// @f4 0x140b27d50
// <lambda_a8a1aecf5d873e91afa6b62b239b7cc7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b27d60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a8a1aecf_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27d60

// @f4 0x140b27dd0
// <lambda_1820dcb144597cd190c709a586bba0c2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b27de0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1820dcb1_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27de0

// @f4 0x140b27e50
// <lambda_72f604ab213d86ca08853a3e850fcfec>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b27e60 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_72f604ab_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b27e60

// @f4 0x140b27ee0
// <lambda_c53d70e7e5fb9b72e0822d1be6be7db2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b27ef0 {
// The global table that owns object registrations.  src: modding community
extern "C" void* DAT_1438ccfd0;

// Adds an object to one of the table's sub-tables.  src: reasoned name from the call site
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_2(void* table, void* object);

struct TrackedObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct TrackedObjectHandle {
    TrackedObject* object;
};

// Registers the object when its category bits name one of the two tracked groups.
// src: no RTTI descriptor or string binds to this address; placeholder name.
bool lambda_c53d70e7_op_call(void* unused, TrackedObjectHandle* handle)
{
    TrackedObject* object = handle->object;
    void* table = DAT_1438ccfd0;
    uint32_t flags = object->flags;
    uint32_t category = flags & 0x70000000u;
    if (category == 0x10000000u || category == 0x20000000u) {
        BSResource_EntryDBBase_ForceLoadEntry_2((char*)table + 0x100, object);
        return object->flags || true;
    }
    return true;
}
}   // namespace f4m_140b27ef0

// @f4 0x140b27f30
// <lambda_c53d70e7e5fb9b72e0822d1be6be7db2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b27f40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c53d70e7(ManagedObject* const& object)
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
}   // namespace f4m_140b27f40

// @f4 0x140b27f90
// <lambda_ad6b0286bbfe9ac433797083f355ab05>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b27fa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b27fa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b27fa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b27fa0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b27fa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ad6b0286_op_call(void* context, Entry140b27fa0** item)
{
    EntryManager140b27fa0* manager = DAT_1458cd0a0;
    Entry140b27fa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b27fa0

// @f4 0x140b27fe0
// <lambda_ad6b0286bbfe9ac433797083f355ab05>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b27ff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ad6b0286(ManagedObject* const& object)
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
}   // namespace f4m_140b27ff0

// @f4 0x140b28040
// <lambda_12cfeae7d068c45e4c4628a81d3a72a6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b28050 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_12cfeae7_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b28050

// @f4 0x140b28060
// <lambda_12cfeae7d068c45e4c4628a81d3a72a6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b28070 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_12cfeae7(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b28070

// @f4 0x140b28090
// <lambda_484e29d598b289e581303f25bad23fcc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b280a0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_484e29d5_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b280a0

// @f4 0x140b280b0
// <lambda_484e29d598b289e581303f25bad23fcc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b280c0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_484e29d5(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b280c0

// @f4 0x140b28100
// <lambda_54a342da1069e7e53b41ce52dc0af38b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b28110 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_54a342da_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b28110

// @f4 0x140b28120
// <lambda_54a342da1069e7e53b41ce52dc0af38b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b28130 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_54a342da(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b28130

// @f4 0x140b28200
// <lambda_6d6d9cbf46f7d86caf9d7066ab247924>::operator()   bgsobjectinstanceextra.h:177
namespace f4m_140b28210 {
// addr: 0x140b28210
// src: PC_PDB_2019 0x140b28210
// src: public symbol name, PC_PDB_2019 0x140b28210

// object returned by the typed form lookup
struct ExamineObject_140b28210;

// captured result slot and target
struct ExamineModRef_140b28210
{
    ExamineObject_140b28210** ppObject;
    void* pTarget;
};

// lambda capture block
struct ExamineModLambda_140b28210
{
    bool* pbSkipFlagged;
    ExamineModRef_140b28210* pRef;
};

// BGSMod::Attachment::Mod
struct ExamineModForm_140b28210
{
    char pad00[0x10];
    unsigned int uiFlags;
};

struct ExamineModData_140b28210
{
    char pad00[6];
    bool bDisabled;
};

ExamineObject_140b28210* TESForm_GetFormComponent(ExamineModForm_140b28210* apForm, unsigned int auiType);
void BGSTypedKeywordValueArray_ForEachKeyword(void* apList, void* apTarget);

// <lambda_6d6d9cbf46f7d86caf9d7066ab247924>::operator()
int lambda_6d6d9cbf_op_call(ExamineModLambda_140b28210* apThis, ExamineModForm_140b28210* arMod, ExamineModData_140b28210* arData)
{
    if (!arData->bDisabled && (!*apThis->pbSkipFlagged || !((unsigned char)(arMod->uiFlags >> 7) & 1)))
    {
        ExamineModRef_140b28210* pRef = apThis->pRef;
        *pRef->ppObject = TESForm_GetFormComponent(arMod, 0x41505041);
        ExamineObject_140b28210* pObject = *pRef->ppObject;
        if (pObject)
        {
            BGSTypedKeywordValueArray_ForEachKeyword((char*)pObject + 8, pRef->pTarget);
        }
    }
    return 1;
}
}   // namespace f4m_140b28210

// @f4 0x140b28770
// <lambda_3ee71ab628bf615614a7518528425cda>::operator()   bgsobjectinstanceextra.h:177
namespace f4m_140b28780 {
uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint16_t index);

struct Form {
    // Whether bit 7 of the flags is set.
    bool HasFlag7() const { return (flags >> 7) & 1; }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint16_t index;
};

struct Extra {
    uint32_t unk00;
    uint16_t unk04;
    bool skip;
};

struct TableEntry {
    uint64_t first;
    uint64_t second;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    TableEntry* table;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint32_t current;
};

// Stops at the first form whose handle is the owner's current table entry and whose flag 7 is clear.
struct MatchCurrent {
    uint32_t operator()(Form* form) const
    {
        uint64_t handle = BGSKeyword_GetTypedKeywordByIndex(2, form->index);
        if (handle == owner->table[owner->current].second && !form->HasFlag7()) {
            *result = form;
            return 0;
        }
        return 1;
    }

    Owner* owner;
    Form** result;
};

// Passes the forms that are not skipped on to the inner visitor.
struct FilterSkipped {
    uint32_t lambda_3ee71ab6_op_call(Form* form, Extra* extra) const;

    bool* skipFlagged;
    MatchCurrent* inner;
};

// Visits one form: skipped entries, and flagged forms when those are excluded, continue the walk (1); otherwise the
// inner visitor decides, returning 0 to stop once it has found its form.
uint32_t FilterSkipped::lambda_3ee71ab6_op_call(Form* form, Extra* extra) const
{
    uint32_t result = 1;
    if (!extra->skip && (!*skipFlagged || !form->HasFlag7())) {
        result = (*inner)(form);
    }
    return result;
}
}   // namespace f4m_140b28780

// @f4 0x140b28990
// <lambda_4b558d9137e7e8f4af4b39e4169a7acb>::operator()   bgsobjectinstanceextra.h:289
namespace f4m_140b289a0 {
extern "C" void BGSMod_Container_ForEachPropertyMod(void* self, void* param);

struct FUN_140333ab0_Struct
{
    uint8_t* unk00;
    uint8_t* unk08;
    void** unk10;
    uint8_t* unk18;
    void* unk20;
};

extern "C" int32_t lambda_4b558d91_op_call(FUN_140333ab0_Struct* self, uint8_t* param_rdx, void* param_r8, uint8_t param_r9b)
{
    if (*self->unk00 != 0)
    {
        uint8_t val = *self->unk08;
        if (param_rdx[0xc5] != val)
        {
            return 1;
        }
    }

    *self->unk10 = param_rdx;
    *self->unk18 = param_r9b;
    BGSMod_Container_ForEachPropertyMod(param_rdx + 0x88, self->unk20);
    *self->unk10 = nullptr;
    *self->unk18 = 1;
    return 1;
}
}   // namespace f4m_140b289a0

// @f4 0x140b28b60
// <lambda_069e705cae2f2f4cef59880efc5b1c8e>::operator()   bgsobjectinstanceextra.h:190
namespace f4m_140b28b70 {
struct Form_140b28b70
{
    char pad00[0x10];
    uint32_t flags;             // 0x10

    bool IsFlag7Set() const { return (flags >> 7) & 1; }
};

struct Info_140b28b70
{
    char pad00[0x6];
    bool skip;                  // 0x06
};

struct Found_140b28b70
{
    char pad00[0x50];
    void* value;                // 0x50
};

struct Visitor_140b28b70
{
    bool* filterFlagged;        // 0x00
    void** target;              // 0x08
};

Found_140b28b70* BGSConstructibleObject_FindRecipe(Form_140b28b70* form);
void BGSTypedFormValuePair_ForEachPair(void** target, void* value);

// Visitor: for entries not marked skip (and, when filtering, forms without flag bit 7), passes the found
// value to BGSTypedFormValuePair_ForEachPair with a copy of the target. Always continues.
int lambda_069e705c_op_call(Visitor_140b28b70* visitor, Form_140b28b70* form, Info_140b28b70* info)
{
    if (!info->skip)
    {
        if (!*visitor->filterFlagged || !form->IsFlag7Set())
        {
            void** target = visitor->target;
            Found_140b28b70* found = BGSConstructibleObject_FindRecipe(form);
            if (found)
            {
                void* copy = *target;
                BGSTypedFormValuePair_ForEachPair(&copy, found->value);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b28b70

// @f4 0x140b28bd0
// <lambda_7d93f1b6668a3fd33d9a846e128a5826>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b28be0 {
uint64_t BGSObjectInstanceExtra_GetModFromID(uint32_t);
uint64_t TESForm_GetFormComponent(uint64_t, uint32_t, uint64_t);
uint64_t BGSTypedKeywordValueArray_ForEachKeyword(uint64_t, uint64_t);

uint32_t lambda_7d93f1b6_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = BGSObjectInstanceExtra_GetModFromID(value1);
    if (!(callResult1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x6);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value3 != 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value5);
            if (!(value6 == 0)) {
                const uint32_t value7 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
                if (!((static_cast<uint8_t>((value7 >> 7)) & 1) != 0)) {
                    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
                    const uint64_t callResult2 = TESForm_GetFormComponent(callResult1, 0x41505041, value4);
                    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value8);
                    *reinterpret_cast<uint64_t*>(value10) = callResult2;
                    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value8);
                    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value12);
                    if (!(value13 == 0)) {
                        const uint64_t value14 = *reinterpret_cast<const uint64_t*>(value8 + 0x8);
                        const uint64_t callResult3 = BGSTypedKeywordValueArray_ForEachKeyword((value13 + 8), value14);
                        return 1;
                    }
                    return 1;
                }
                return 1;
            }
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
            const uint64_t callResult2 = TESForm_GetFormComponent(callResult1, 0x41505041, value4);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value7);
            *reinterpret_cast<uint64_t*>(value9) = callResult2;
            const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value7);
            const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value11);
            if (!(value12 == 0)) {
                const uint64_t value13 = *reinterpret_cast<const uint64_t*>(value7 + 0x8);
                const uint64_t callResult3 = BGSTypedKeywordValueArray_ForEachKeyword((value12 + 8), value13);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140b28be0

// @f4 0x140b28c60
// <lambda_a687f2d4cab31158512ee36627f26c91>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b28c70 {
// addr: 0x140333c40
// src: reasoned

struct TESForm_140333c40
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm_140333c40* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_140333c40
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_140333c40
{
    int lambda_26b7e685_op_call(TESForm_140333c40* form, uint8_t value, uint8_t);
};

struct VisitContext_140333c40
{
    bool* skipFlagged;
    Target_140333c40* target;

    int Visit(TESForm_140333c40* form, const Entry_140333c40* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->lambda_26b7e685_op_call(form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_140333c40
{
    VisitContext_140333c40* context;

    int lambda_a687f2d4_op_call(const Entry_140333c40* entry);
};

int EntryVisitor_140333c40::lambda_a687f2d4_op_call(const Entry_140333c40* entry)
{
    int result = 1;
    TESForm_140333c40* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140b28c70

// @f4 0x140b28cf0
// <lambda_ad144527df063e4f96ef1f7437adc3e5>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b28d00 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_581455a5_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option, uint8_t);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_581455a5_op_call(target, form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_ad144527_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_ad144527_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140b28d00

// @f4 0x140b28d80
// <lambda_ba38413a9c03c741dc0d2effb6e64281>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b28d90 {
uint64_t BGSObjectInstanceExtra_GetModFromID(uint32_t);

struct ObservedLayout2 {
    uint32_t field0;
    uint8_t field4;
    uint8_t field5;
    uint8_t field6;
};

uint32_t lambda_ba38413a_op_call(uint64_t arg1, const ObservedLayout2* typed2)
{
    const uint32_t value131 = typed2->field0;
    const uint64_t callResult181 = BGSObjectInstanceExtra_GetModFromID(value131);
    if (!(callResult181 == 0)) {
        const uint8_t value311 = typed2->field6;
        const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value311 != 0)) {
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value351);
            const uint8_t value431 = *reinterpret_cast<const uint8_t*>(value401);
            if (!(value431 == 0)) {
                const uint32_t value481 = *reinterpret_cast<const uint32_t*>(callResult181 + 0x10);
                if (!((static_cast<uint8_t>((value481 >> 7)) & 1) != 0)) {
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value351 + 0x8);
                    const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value591);
                    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value631);
                    if (!(callResult181 != value661)) {
                        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value591 + 0x8);
                        const uint8_t value751 = *reinterpret_cast<const uint8_t*>(value711);
                        const uint8_t value781 = typed2->field5;
                        if (!(value781 != static_cast<uint8_t>(static_cast<uint32_t>(value751)))) {
                            const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value591 + 0x10);
                            const uint8_t value871 = *reinterpret_cast<const uint8_t*>(value831 + 0x31);
                            const uint8_t value911 = typed2->field4;
                            if (!(value911 == static_cast<uint8_t>(static_cast<uint32_t>(value871)))) {
                                if (!(static_cast<uint8_t>(static_cast<uint32_t>(value871)) != 0xff)) {
                                    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                                    const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                                    const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                                    *reinterpret_cast<uint32_t*>(value1051) = value1091;
                                    const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                                    *reinterpret_cast<uint8_t*>(value1131) = 1;
                                }
                            } else {
                                const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                                const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                                const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                                *reinterpret_cast<uint32_t*>(value1051) = value1091;
                                const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                                *reinterpret_cast<uint8_t*>(value1131) = 1;
                            }
                        }
                    }
                }
            } else {
                const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value351 + 0x8);
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value591);
                const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value631);
                if (!(callResult181 != value661)) {
                    const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value591 + 0x8);
                    const uint8_t value751 = *reinterpret_cast<const uint8_t*>(value711);
                    const uint8_t value781 = typed2->field5;
                    if (!(value781 != static_cast<uint8_t>(static_cast<uint32_t>(value751)))) {
                        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value591 + 0x10);
                        const uint8_t value871 = *reinterpret_cast<const uint8_t*>(value831 + 0x31);
                        const uint8_t value911 = typed2->field4;
                        if (!(value911 == static_cast<uint8_t>(static_cast<uint32_t>(value871)))) {
                            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value871)) != 0xff)) {
                                const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                                const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                                const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                                *reinterpret_cast<uint32_t*>(value1051) = value1091;
                                const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                                *reinterpret_cast<uint8_t*>(value1131) = 1;
                            }
                        } else {
                            const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(value591 + 0x20);
                            const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(value591 + 0x18);
                            const uint32_t value1091 = *reinterpret_cast<const uint32_t*>(value1011);
                            *reinterpret_cast<uint32_t*>(value1051) = value1091;
                            const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(value591 + 0x28);
                            *reinterpret_cast<uint8_t*>(value1131) = 1;
                        }
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b28d90

// @f4 0x140b28e20
// <lambda_1107c60e1fbd72e451cc009bbc534fd9>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b28e30 {
// Looks up the object for an id.  src: traced callee
extern "C" void* BGSObjectInstanceExtra_GetModFromID(uint32_t id);

// The parameter block: an id and two single-byte flags.  src: reasoned name
struct LookupParam {
    uint32_t id;       // 0x00
    uint8_t pad04;     // 0x04
    uint8_t field5;    // 0x05
    uint8_t field6;    // 0x06
};

// A byte flag reached through a chain of pointers.  src: reasoned name
struct FlagByte {
    uint8_t value;  // 0x00
};

// The first link of the chain.  src: reasoned name
struct ChainHead {
    FlagByte* flag;    // 0x00
    void* tail;        // 0x08
};

// The object whose fields are updated once the checks pass.  src: reasoned name
struct ChainTail {
    void** object;       // 0x00
    uint8_t* tag;        // 0x08
    uint32_t* out;       // 0x10
    uint32_t* value;     // 0x18
    uint8_t* result;     // 0x20
};

// The owner holding the chain head.  src: reasoned name
struct ChainOwner {
    ChainHead* head;  // 0x00
};

// The looked-up object: the state word at 0x10 carries the checked bit.
// src: reasoned name
struct LookupObject {
    uint8_t pad00[0x10];
    uint32_t state;  // 0x10
};

// Performs the lookup and copies the result out when the checks pass.
// src: reasoned name
int32_t lambda_1107c60e_op_call(ChainOwner* self, LookupParam* param)
{
    LookupObject* object = (LookupObject*)BGSObjectInstanceExtra_GetModFromID(param->id);
    if (object != NULL) {
        ChainHead* head = self->head;
        if (param->field6 == 0) {
            bool bit = ((object->state >> 7) & 1) != 0;
            if (head->flag->value != 0) {
                if (bit)
                    return 1;
            }

            ChainTail* tail = (ChainTail*)head->tail;
            if (object != (LookupObject*)*tail->object)
                return 1;
            if (param->field5 != *tail->tag)
                return 1;

            *tail->out = *tail->value;
            *tail->result = 1;
        }
    }
    return 1;
}
}   // namespace f4m_140b28e30

// @f4 0x140b28eb0
// <lambda_e785bbf9323072bdfd71afa82df7e83f>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b28ec0 {
// addr: 0x140333c40
// src: reasoned

struct TESForm_140333c40
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm_140333c40* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_140333c40
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_140333c40
{
    int lambda_f844683a_op_call(TESForm_140333c40* form, uint8_t value, uint8_t);
};

struct VisitContext_140333c40
{
    bool* skipFlagged;
    Target_140333c40* target;

    int Visit(TESForm_140333c40* form, const Entry_140333c40* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->lambda_f844683a_op_call(form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor_140333c40
{
    VisitContext_140333c40* context;

    int lambda_e785bbf9_op_call(const Entry_140333c40* entry);
};

int EntryVisitor_140333c40::lambda_e785bbf9_op_call(const Entry_140333c40* entry)
{
    int result = 1;
    TESForm_140333c40* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140b28ec0

// @f4 0x140b28f40
// <lambda_b79c7cefc0d6398ec672b5950343b988>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b28f50 {
__int64 BGSObjectInstanceExtra_GetModFromID(int);

// src: PC_PDB_2019 0x140b28f50 (a lambda's operator(); its type has no name to write here)
int lambda_b79c7cef_op_call(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1012;
    __int64 v1022;
    __int64 v1021;
    
    unsigned int v1023;
    
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    
    __int64 v1029;
    unsigned int v1030;
    unsigned int v1032;
    {
      unsigned int v1024;
    unsigned char t5;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (unsigned int)((int)1);
    v1012 = (__int64)BGSObjectInstanceExtra_GetModFromID((int)((int)(v1005)));
    
        if (v1012 != (__int64)0) {
          __int64 v1028;
            v1021 = (__int64)(*(__int64*)((char*)(v1004)));
            if ((unsigned char)*(unsigned char*)((char*)(v1006) + 6) == (unsigned char)0) {
                v1022 = (__int64)(*(__int64*)((char*)(v1021)));
                if ((unsigned char)*(unsigned char*)((char*)(v1022)) != (unsigned char)0) {
                    v1023 = (unsigned int)(*(int*)((char*)(v1012) + 16));
                    v1024 = (unsigned int)(v1023 >> (unsigned char)7);
                    t5 = (unsigned char)((unsigned char)(v1007) & (unsigned char)(v1024));
                    if (t5 != (unsigned char)0) {
                        ;
        v1032 = (unsigned int)(v1007);
        { ret_p2 = (int)((int)(v1032)); goto exit_p2;
                    }
                }
                }
              {
                auto t1 = *(__int64*)((char*)(v1021) + 8);
                v1025 = (__int64)(t1);
              }
                if (v1012 == (__int64)*(__int64*)((char*)(v1025))) {
                    v1026 = (__int64)(*(__int64*)((char*)(v1025) + 8));
                    v1027 = (unsigned int)(*(unsigned char*)((char*)(v1006) + 5));
                    if ((unsigned char)*(unsigned char*)((char*)(v1026)) == (unsigned char)(v1027)) {
                        v1028 = (__int64)(((*(__int64*)((char*)(v1025) + 16))));
                        *(unsigned char*)((char*)(v1028)) = (unsigned char)((unsigned char)(v1007));
                    }
                }
                v1029 = (__int64)(*(__int64*)((char*)(v1025) + 16));
                v1030 = (unsigned int)((unsigned int)0);
                v1007 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1029)) == (unsigned char)(v1030));
            }
        }
    } while (0);
    v1032 = (unsigned int)(v1007);
    ret_p2 = (int)((int)(v1032));
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140b28f50

// @f4 0x140b28fd0
// <lambda_20f599ac46665d3ca4b5f2c248eaf2ae>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b28fe0 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int lambda_3ee71ab6_op_call(void* object, void* found, uint32_t* source);

int lambda_20f599ac_op_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return lambda_3ee71ab6_op_call(*object, found, source);
    return 1;
}
}   // namespace f4m_140b28fe0

// @f4 0x140b290a0
// <lambda_7d3cd080508a3a74cc41356f6e0e0333>::operator()   bgsobjectinstanceextra.h:190
namespace f4m_140b290b0 {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod(WorkSection* section, void* context);

int lambda_7d3cd080_op_call(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_140b290b0

// @f4 0x140b294a0
// <lambda_bd8d838d74398d9efb50479f79e3c1da>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b294b0 {
// src: reasoned name. Per-entry callback: looks up the entry's form by id; unless the entry is flagged (+6) or (when asked) the form
// has flag bit 7 set, converts it with BGSConstructibleObject_FindRecipe and adds the result's +0x50 data through the captured list
// reference. Always continues.

struct TESForm
{
    bool HasFlag7() const { return (flags >> 7) & 1; }

    char unk00[0x10];
    uint32_t flags;   // 10
};

struct Converted
{
    char unk00[0x50];
    void* data;       // 50
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);
Converted* BGSConstructibleObject_FindRecipe(TESForm* form);

struct ListRef
{
    void BGSTypedFormValuePair_ForEachPair(void* data);

    void* list;
};

struct FormIdEntry
{
    uint32_t formID;  // 00
    uint16_t unk04;   // 04
    bool skip;        // 06
};

struct Captures
{
    const bool* skipFlagged;
    ListRef* target;
};

struct AddFormDataFunctor
{
    Captures* captures;

    int operator()(const FormIdEntry& entry);
};

int AddFormDataFunctor::operator()(const FormIdEntry& entry)
{
    TESForm* form = BGSObjectInstanceExtra_GetModFromID(entry.formID);
    if (form) {
        Captures* c = captures;
        if (!entry.skip && (!*c->skipFlagged || !form->HasFlag7())) {
            ListRef* target = c->target;
            Converted* converted = BGSConstructibleObject_FindRecipe(form);
            if (converted) {
                ListRef ref = *target;
                ref.BGSTypedFormValuePair_ForEachPair(converted->data);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b294b0

// @f4 0x140b29790
// <lambda_2100c1320e6076547e40b7ee8bfd1cdf>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b297a0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_17ba5ff2_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_17ba5ff2_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_2100c132_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_2100c132_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140b297a0

// @f4 0x140b29810
// <lambda_dd739411b085a9537e7d03e4ee94589f>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140b29820 {
struct Form_140b29820;
struct Event_140b29820;

Form_140b29820* BGSObjectInstanceExtra_GetModFromID(uint32_t id) throw();

struct Target_140b29820
{
    int lambda_7d3cd080_op_call(Form_140b29820* form, Event_140b29820* event) throw();
};

struct Handler_140b29820
{
    int lambda_dd739411_op_call(Event_140b29820* event);

    Target_140b29820* target;       // 0x00
};

struct Event_140b29820
{
    uint32_t formId;                // 0x00
};

int Handler_140b29820::lambda_dd739411_op_call(Event_140b29820* event)
{
    Form_140b29820* form = BGSObjectInstanceExtra_GetModFromID(event->formId);
    if (form)
        return target->lambda_7d3cd080_op_call(form, event);
    return 1;
}
}   // namespace f4m_140b29820

// @f4 0x140b298d0
// std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >::operator=<ExamineMenu::FXExamineMenu,std::default_delete<ExamineMenu::FXExamineMenu> >   memory:1369
namespace f4m_140b298e0 {
struct FUN_140b298e0_Struct {
    void* unk00;
};

extern "C" FUN_140b298e0_Struct* std_unique_ptr_op_assign(FUN_140b298e0_Struct* self, void** other)
{
    void* incoming = *other;
    *other = nullptr;
    void* current = self->unk00;
    if (incoming != current) {
        if (current != nullptr) {
            void** vtable = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(void*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
            release(current, 1);
        }
        self->unk00 = incoming;
    }
    return self;
}
}   // namespace f4m_140b298e0

// @f4 0x140b29910
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Add<std::nullptr_t,BGSMod::Attachment::Mod *,unsigned char>   bstarray.inl:653
namespace f4m_140b29920 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern unsigned int BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor(void* pElem, unsigned int arg2, void* arg3, unsigned char arg4);

struct Struct_140b29920 {
    char* m_o00;
    unsigned int m_o08;
    unsigned int m_o0c;
    char m_o10[1];
};

struct Functor_140b29920 {
    void* vftable;
    void* m_o08;
};

unsigned int BSTArray_Add(Struct_140b29920* pThis, void* arg2, void* arg3, unsigned char arg4) {
    Functor_140b29920 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_o08 = pThis;
    unsigned int idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x38);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* elem = pThis->m_o00 + (unsigned long long)idx * 0x38;
        if (elem) {
            WorkbenchMenuBase_ModChoiceData_ctor(elem, 0, arg3, arg4);
        }
    }
    return idx;
}
}   // namespace f4m_140b29920

// @f4 0x140b299a0
// BSTArray<BSTTuple<BGSComponent *,unsigned char>,BSTArrayHeapAllocator>::Add<BGSComponent *,unsigned char>   bstarray.inl:641
namespace f4m_140b299b0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
};



unsigned int BSTArray_Add_4(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = (unsigned char)((unsigned char)auiArg2);
	}
	}
	return r0;
}
}   // namespace f4m_140b299b0

// @f4 0x140b29a10
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Add<BGSConstructibleObject *,BGSMod::Attachment::Mod *,unsigned char>   bstarray.inl:653
namespace f4m_140b29a20 {
struct Functor_140b29a20 {
    void* vftable;
    void* alloc;
};

struct Obj_140b29a20 {
    char* m_o0;
    uint32_t m_o8;
    uint32_t m_oC;
    uint32_t m_o10;
};

extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t BSTArrayBase_AddUninitialized(void* arr, void* functor, uint32_t cap, uint32_t elemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor(void* slot, void* a2, void* a3, uint8_t a4);

uint32_t BSTArray_Add_5(Obj_140b29a20* self, void* a2, void* a3, uint8_t a4) {
    Functor_140b29a20 functor;
    functor.vftable = &DAT_142c4a948;
    functor.alloc = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(&self->m_o10, &functor, self->m_o8, 0x38);
    functor.vftable = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        char* slot = self->m_o0 + (uint64_t)idx * 0x38;
        if (slot) {
            WorkbenchMenuBase_ModChoiceData_ctor(slot, a2, a3, a4);
        }
    }
    return idx;
}
}   // namespace f4m_140b29a20

// @f4 0x140b29ab0
// BSTArray<BSTTuple<BGSInventoryItem const *,unsigned int>,BSScrapArrayAllocator>::Add<BGSInventoryItem *,int>   bstarray.inl:641
namespace f4m_140b29ac0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_140b29ac0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_6(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_140b29ac0::BSTArray_Add_6(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_140b29ac0

// @f4 0x140b29b20
// BSTArray<BSGFxShaderFXTarget *,BSTArrayHeapAllocator>::Add<ExamineMenu::FXExamineMenu::FXExamineSubMenu *>   bstarray.inl:629
namespace f4m_140b29b30 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_7(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b29b30

// @f4 0x140b29b80
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::Add<TESBoundObject *,unsigned int>   bstarray.inl:641
namespace f4m_140b29b90 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_8(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_140b29b90

// @f4 0x140b29ce0
// ArrayPartitionRecursive<WorkbenchMenuBase::ModChoiceData,<lambda_72e8bcd3f2faee638d84e855b2ad6856>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140b29cf0 {
namespace BSTArrayInternal { void SwapElements(void* a, void* b, void* temp, uint32_t size); }

struct ModChoiceData { char data[0x38]; };

template <class T, class A>
class BSTArray : public A
{
public:
    BSTArrayBase base;
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    void Swap(uint32_t i, uint32_t j)
    {
        T temp;
        BSTArrayInternal::SwapElements(&(*this)[i], &(*this)[j], &temp, sizeof(T));
    }
};

class ModChoiceLess
{
public:
    int lambda_72e8bcd3_op_call(const ModChoiceData& a, const ModChoiceData& b) const;
};

// src: PC_PDB_2019 0x140b29cf0
unsigned int ArrayPartitionRecursive_f(BSTArray<ModChoiceData, BSTArrayHeapAllocator>& arArray, const ModChoiceLess& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    ModChoiceData& pivot = arArray[aiLowIndex];
    unsigned int i = aiLowIndex;
    unsigned int j = aiHighIndex;
    while (i < j)
    {
        while (i < j && arFunctor.lambda_72e8bcd3_op_call(arArray[j], pivot) > 0)
            --j;
        while (i < j && arFunctor.lambda_72e8bcd3_op_call(arArray[i], pivot) <= 0)
            ++i;
        if (i < j)
            arArray.Swap(i, j);
    }
    arArray.Swap(aiLowIndex, j);
    return j;
}
}   // namespace f4m_140b29cf0

// @f4 0x140b29dd0
// ArrayQuickSortRecursive<WorkbenchMenuBase::ModChoiceData,<lambda_72e8bcd3f2faee638d84e855b2ad6856>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140b29de0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140b29de0

// @f4 0x140b29fe0
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::ConstructItems<std::nullptr_t,BGSMod::Attachment::Mod *,unsigned char>   bstarray.inl:1380
namespace f4m_140b29ff0 {
class TESForm;
class TESBoundObject;
class BGSPerk;
class BGSConstructibleObject;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class First, class Second> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;
    };
};

typedef WorkbenchMenuBase::ModChoiceData ModChoice;
extern ModChoice* WorkbenchMenuBase_ModChoiceData_ctor(ModChoice*, const BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char);

template<> template<>
// src: PC_PDB_2019 0x140b29ff0
void BSTArray<ModChoice>::ConstructItems<std::nullptr_t, BGSMod::Attachment::Mod*, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, std::nullptr_t aP0, BGSMod::Attachment::Mod* aP1, unsigned char aP2)
{
    ModChoice* next = static_cast<ModChoice*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            WorkbenchMenuBase_ModChoiceData_ctor(next, aP0, aP1, aP2);
    }
}
}   // namespace f4m_140b29ff0

// @f4 0x140b2a080
// BSTArray<BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>,BSScrapArrayAllocator>::ConstructItems<BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu:   bstarray.inl:1352
namespace f4m_140b2a090 {
class DynamicMemoryManagementPol;
template<class Char, int MaxLength, class Policy> class BSStringT {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void BSStringT_Set(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        BSStringT_Set(other.pString ? other.pString : "", 0);
    }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ExamineMenu {
public:
    struct PropertyModInfo {
        unsigned char properties[48];
        void ExamineMenu_PropertyModInfo_ctor(const PropertyModInfo&) throw();
        PropertyModInfo(const PropertyModInfo& other) { ExamineMenu_PropertyModInfo_ctor(other); }
    };
};

template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<String, ExamineMenu::PropertyModInfo> Item;

class ScrapHeap;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140b2a090
void BSTArray<Item, BSScrapArrayAllocator>::ConstructItems<const Item&>(
    unsigned aiStartIndex, unsigned aiCount, const Item& aP0)
{
    Item* next = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Item(aP0);
}
}   // namespace f4m_140b2a090

// @f4 0x140b2a140
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::ConstructItems<BGSConstructibleObject *,BGSMod::Attachment::Mod *,unsigned char>   bstarray.inl:1380
namespace f4m_140b2a150 {
class BGSConstructibleObject;
class TESBoundObject;
class TESForm;
class BGSPerk;
namespace BGSMod { namespace Attachment { class Mod; } }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class A, class B> struct BSTTuple;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        union {
            BGSMod::Attachment::Mod* mod;
            TESBoundObject* object;
        };
        const BGSConstructibleObject* recipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* requiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned> > requiredPerks;
        unsigned char rank;
        unsigned char index;

        void WorkbenchMenuBase_ModChoiceData_ctor(BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char) throw();
        ModChoiceData(BGSConstructibleObject* recipe, BGSMod::Attachment::Mod* mod, unsigned char rank) {
            WorkbenchMenuBase_ModChoiceData_ctor(recipe, mod, rank);
        }
    };
};

template<> template<>
// src: PC_PDB_2019 0x140b2a150
void BSTArray<WorkbenchMenuBase::ModChoiceData>::ConstructItems<BGSConstructibleObject*, BGSMod::Attachment::Mod*, unsigned char>(
    unsigned aiStartIndex, unsigned aiCount, BGSConstructibleObject* aP0, BGSMod::Attachment::Mod* aP1, unsigned char aP2)
{
    typedef WorkbenchMenuBase::ModChoiceData ModChoiceData;
    ModChoiceData* next = static_cast<ModChoiceData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ModChoiceData(aP0, aP1, aP2);
}
}   // namespace f4m_140b2a150

// @f4 0x140b2a250
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::CopyTo<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_140b2a260 {
// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140b2a260ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b2a260Functor {
    const void* const* vtable;
    Unknown140b2a260ScrapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140b2a260Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// One 16-byte entry of the array.
struct Unknown140b2a260Entry {
    Unknown140b2a260Entry(const Unknown140b2a260Entry& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown140b2a260Entry& operator=(const Unknown140b2a260Entry& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    uint64_t unk00;
    uint32_t unk08;
};

// A position in the array.
class Unknown140b2a260Iterator {
public:
    explicit Unknown140b2a260Iterator(Unknown140b2a260Entry* item) : item(item) {}
    Unknown140b2a260Entry& operator*() const { return *item; }
    Unknown140b2a260Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140b2a260Iterator& other) const { return item != other.item; }

    Unknown140b2a260Entry* item;
};

struct Unknown140b2a260Array;

void BSTArray_SetSize(Unknown140b2a260Array* array, uint32_t size);

// A BSScrapArray of entries.
struct Unknown140b2a260Array {
    Unknown140b2a260Iterator begin()
    {
        Unknown140b2a260Entry* first = nullptr;
        if (base.size) {
            first = static_cast<Unknown140b2a260Entry*>(allocator.data);
        }
        return Unknown140b2a260Iterator(first);
    }
    Unknown140b2a260Iterator end()
    {
        Unknown140b2a260Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140b2a260Entry*>(allocator.data) + base.size;
        }
        return Unknown140b2a260Iterator(last);
    }

    Unknown140b2a260Entry& operator[](uint32_t index) { return static_cast<Unknown140b2a260Entry*>(allocator.data)[index]; }

    // Copies every entry of this array into other; false when other cannot grow.
    bool BSTArray_CopyTo(Unknown140b2a260Array& other);

    Unknown140b2a260ScrapAllocator allocator;
    BSTArrayBase base;
};

bool Unknown140b2a260Array::BSTArray_CopyTo(Unknown140b2a260Array& other)
{
    if (other.base.size >= base.size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++] = item;
        }
        BSTArray_SetSize(&other, base.size);
        return true;
    } else {
        if (other.allocator.capacity < base.size) {
            Unknown140b2a260Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &other.allocator;
            if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, sizeof(Unknown140b2a260Entry))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.base.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                other[index++] = item;
            } else {
                Unknown140b2a260Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &other.allocator;
                uint32_t added = other.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), other.allocator.capacity, sizeof(Unknown140b2a260Entry));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown140b2a260Entry(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140b2a260

// @f4 0x140b2a480
// Find<BSTTuple<TESForm *,unsigned int>,<lambda_b4b60dbe6a9fb03220b0748bea6105dd>,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:197
namespace f4m_140b2a490 {
class TESForm;

// src: PC_PDB_2019 0x140b2a490 (BSTTuple<TESForm*, unsigned int>, the element type)
struct FormCountTuple
{
    TESForm* first;
    uint32_t second;
};

// src: PC_PDB_2019 0x140b2a490 (BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>)
struct FormCountArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 0x140b2a490
// Find<BSTTuple<TESForm*, unsigned int>, lambda, BSTArrayHeapAllocator, TESForm*>: the index of the first
// element at or after aiStartIndex whose form is *apValue, or -1.
uint32_t Find_f(const FormCountArray& arArray, TESForm* const* __restrict apValue, uint32_t aiStartIndex)
{
    TESForm* form;
    TESForm** formSlot = &form;
    uint32_t index = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == UINT32_MAX; ++i) {
        form = static_cast<FormCountTuple*>(arArray.data)[i].first;
        if (form == *apValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b2a490

// @f4 0x140b2a4d0
// Find<BSTTuple<TESForm *,unsigned int>,<lambda_e3bc5ae5d79445140717e66c86b50fdf>,BSTArrayHeapAllocator,TESForm *>   bstarrayalg.h:197
namespace f4m_140b2a4e0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

void Find_2(uint64_t * argument1,uint64_t * __restrict argument2,unsigned int argument3)
{
  int64_t value2;
  uint64_t entry;
  uint64_t *entry64 = (uint64_t *)&entry;
  uint32_t value1;

  value2 = (uint64_t)argument3;
  value1 = 4294967295;
  if ((uint32_t)value2 < *(uint32_t *)(argument1 + 0x2)) {
    value2 = (int64_t)value2 << 4u;
    do {
      if (value1 != 0xffffffffull) {
        break;
      }
      entry = *(uint64_t *)(argument1[0] + value2);
      if (entry == *argument2) {
        value1 = argument3;
      }
      value2 = 0x10 + value2;
      argument3 = 1 + argument3;
    } while (argument3 < *(unsigned int *)(0x2 + argument1));
  }
  return;
}
}   // namespace f4m_140b2a4e0

// @f4 0x140b2a520
// Find<WorkbenchMenuBase::ModChoiceData,<lambda_18a51ba4d60e1b4678f8a22f326531a1>,BSTArrayHeapAllocator,BGSInventoryItem>   bstarrayalg.h:197
namespace f4m_140b2a530 {
// The modifications of objects.  src: PC_PDB_2019 (namespace name)
namespace BGSMod {
namespace Attachment {
    // A modification.  src: PC_PDB_2019 (class name)
    class Mod;
}
}

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kMISC = 0x23,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[8];
    uint32_t formFlags;       // +10
    uint32_t formID;          // +14
    uint8_t pad18[2];
    uint8_t formType;         // +1A
};
class TESBoundObject : public TESForm {
};
// A miscellaneous item.  src: PC_PDB_2019 (class name)
class TESObjectMISC : public TESBoundObject {
public:
    // The flag of the items that are loose mods.  src: reasoned
    enum {
        kLooseMod = 1 << 7,
    };
    // src: PC_PDB_2019 (bound name)
    BGSMod::Attachment::Mod* GetDefaultMod() const;
    // Whether the item is a loose mod.  src: reasoned
    bool IsLooseMod() const { return (formFlags >> 7) & 1; }
};

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetModRank() const;
};

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        uint8_t pad00[0x10];
        Stack* nextStack;             // +10
        ExtraDataList* extra;         // +18
    };
    // Visits each stack while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    __forceinline BSContainer::ForEachResult ForEachStack(F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (Stack* stack = stackData; result == BSContainer::kContinue && stack; stack = stack->nextStack) {
            result = functor(*stack);
        }
        return result;
    }

    TESBoundObject* object;           // +00
    Stack* stackData;                 // +08
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};
// The base of the crafting menus.  src: PC_PDB_2019 (class name)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (the mod +0, the rank +30)
    struct ModChoiceData {
        const BGSMod::Attachment::Mod* mod;      // +00
        uint8_t pad08[0x28];
        unsigned char rank;                      // +30
        uint8_t pad31[7];
    };
};
// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual bool VirtualSlot65();
};

// The lambda that reads the mod rank of the first stack that has one (inlined; its type name is not in the
// symbols).  src: reasoned
struct GetRankFunctor {
    unsigned int& rank;
    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        rank = stack.extra->GetModRank();
        return rank ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// The lambda that tells whether a mod choice is the loose mod an item stands for, at the item's rank, written as a
// class named after its type (lambda types cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_18a51ba4d60e1b4678f8a22f326531a1_ {
    ExamineMenu*& menu;
    __forceinline bool operator()(const WorkbenchMenuBase::ModChoiceData& choice, const BGSInventoryItem& item) const
    {
        unsigned int rank = 0;
        GetRankFunctor getRank = { rank };
        item.ForEachStack(getRank);
        return item.object->formType == kMISC && static_cast<TESObjectMISC*>(item.object)->IsLooseMod() &&
               choice.mod == static_cast<TESObjectMISC*>(item.object)->GetDefaultMod() &&
               (menu->VirtualSlot65() || choice.rank == rank);
    }
};

// Find<WorkbenchMenuBase::ModChoiceData, lambda, BSTArrayHeapAllocator, BGSInventoryItem>: the index of the first
// element from a start index that the lambda accepts for the value, or -1.  src: PC_PDB_2019 0x140b2a530
unsigned int Find_3(const BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& arArray,
    const BGSInventoryItem& arValue, unsigned int aiStartIndex, const _lambda_18a51ba4d60e1b4678f8a22f326531a1_& arFunctor)
{
    unsigned int index = unsigned int(-1);
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && index == unsigned int(-1); ++i) {
        if (arFunctor(arArray[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b2a530

// @f4 0x140b2a610
// FindFirstGreaterEqualSorted<BSTTuple<NiAVObject *,BGSKeyword const *>,<lambda_415acfef71ccdfcaa84178c3b9b9267e>,BSTArrayHeapAllocator,BSTTuple<NiAVObject *,BGSKeyword const *> >   bstarrayalg.inl:262
namespace f4m_140b2a620 {
void FindFirstGreaterEqualSorted_f(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_2(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_f(apA, apB, apC, acBuffer);
}
}   // namespace f4m_140b2a620

// @f4 0x140b2a630
// FindFirstGreaterEqualSorted<BSTTuple<NiAVObject *,BGSKeyword const *>,<lambda_415acfef71ccdfcaa84178c3b9b9267e>,BSTArrayHeapAllocator,BSTTuple<NiAVObject *,BGSKeyword const *> >   bstarrayalg.inl:210
namespace f4m_140b2a640 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class BGSKeyword : public TESForm
{
};

// The keyword as a form of that type, or null.  src: reasoned
inline const BGSKeyword* AsKeyword(TESForm* apForm)
{
    return apForm && apForm->cFormType == 4 ? static_cast<const BGSKeyword*>(apForm) : 0;
}

// The list of keywords that gives the display order (its forms at 0x20).  src: offsets this function reads
struct KeywordOrderList
{
    char cData[0x20];
    BSTArray<TESForm*> kForms;
};

extern KeywordOrderList* DAT_1459dde80;

class NiAVObject;

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<NiAVObject*, const BGSKeyword*> SortEntry;
typedef BSTArray<SortEntry, BSTArrayHeapAllocator> SortArray;

// src: reasoned
struct FindKeywordIndicesFunctor
{
    FindKeywordIndicesFunctor(const SortEntry& arEntryA, const SortEntry& arEntryB, unsigned int& aruiIndexA, unsigned int& aruiIndexB, unsigned int& aruiIndex)
        : rEntryA(arEntryA), rEntryB(arEntryB), ruiIndexA(aruiIndexA), ruiIndexB(aruiIndexB), ruiIndex(aruiIndex)
    {
    }

    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        const BGSKeyword* pKeyword = AsKeyword(apForm);
        if (pKeyword == rEntryA.second)
            ruiIndexA = ruiIndex;
        if (pKeyword == rEntryB.second)
            ruiIndexB = ruiIndex;
        ++ruiIndex;
        return ruiIndexA == 0xFFFFFFFFu || ruiIndexB == 0xFFFFFFFFu ? BSContainer::Continue : BSContainer::Stop;
    }

    const SortEntry& rEntryA;
    const SortEntry& rEntryB;
    unsigned int& ruiIndexA;
    unsigned int& ruiIndexB;
    unsigned int& ruiIndex;
};

// src: reasoned
struct KeywordCompareFunctor
{
    explicit KeywordCompareFunctor(KeywordOrderList*& arpOrderList) : rpOrderList(arpOrderList) {}

    int operator()(const SortEntry& arEntryA, const SortEntry& arEntryB) const
    {
        unsigned int uiIndexA = 0xFFFFFFFFu;
        unsigned int uiIndexB = 0xFFFFFFFFu;
        unsigned int uiIndex = 0;
        if (rpOrderList)
            rpOrderList->kForms.ForEach(FindKeywordIndicesFunctor(arEntryA, arEntryB, uiIndexA, uiIndexB, uiIndex));
        if (uiIndexB > uiIndexA)
            return 1;
        if (uiIndexB < uiIndexA)
            return -1;
        return 0;
    }

    KeywordOrderList*& rpOrderList;
};

unsigned int FindFirstGreaterEqualSorted_f(const SortArray& arArray, const SortEntry& arValue, const KeywordCompareFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiResult = arArray.size;
    unsigned int uiExactIndex = 0xFFFFFFFFu;
    if (uiResult == 0)
        return uiResult;
    int aiBegin = 0;
    int aiEnd = static_cast<int>(uiResult) - 1;
    KeywordCompareFunctor kFunctor(DAT_1459dde80);
    while (aiBegin <= aiEnd)
    {
        if (uiExactIndex != 0xFFFFFFFFu)
            return uiExactIndex;
        unsigned int uiMid = aiBegin + ((aiEnd - aiBegin) >> 1);
        int aiCompare = kFunctor(arValue, arArray[uiMid]);
        if (aiCompare > 0)
        {
            aiEnd = static_cast<int>(uiMid) - 1;
        }
        else if (aiCompare == 0)
        {
            arbFoundExact = true;
            uiExactIndex = uiMid;
        }
        else
        {
            aiBegin = static_cast<int>(uiMid) + 1;
        }
    }
    if (uiExactIndex == 0xFFFFFFFFu)
        return static_cast<unsigned int>(aiBegin);
    return uiExactIndex;
}
}   // namespace f4m_140b2a640

// @f4 0x140b2a790
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_0f881832d1ec985b3fd5319fc03fb414> >   bstarray.h:712
namespace f4m_140b2a7a0 {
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

uint32_t lambda_0f881832_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_0f881832_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2a7a0

// @f4 0x140b2a800
// BGSInventoryList::ForEach<<lambda_0f881832d1ec985b3fd5319fc03fb414> >   bgsinventorylist.h:151
namespace f4m_140b2a810 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2a810 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b2a810* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b2a810* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2a810 {
    explicit ReadLockGuard140b2a810(ReadWriteLock140b2a810* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b2a810() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b2a810* lock;
};

struct Collection140b2a810 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2a810 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection140b2a810::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140b2a810 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_140b2a810

// @f4 0x140b2a850
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::ForEach<<lambda_4606700b4abf1636e736db7e9a15fb97> >   bstarray.h:700
namespace f4m_140b2a860 {
struct Entry
{
    uint64_t first;
    uint32_t second;
};

struct EntryArray
{
    uint8_t unknown000[0x8];
    Entry* begin;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(uint64_t owner, uint64_t value, uint32_t code);

uint32_t BSTArray_ForEach_2(const EntryArray* array, const uint64_t* owner)
{
    uint32_t count = array->count;
    Entry* last = 0;
    Entry* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Entry* entry = first; entry != last; ++entry)
        WorkbenchMenuBase_RemoveItemFromWorkshopContainers(*owner, entry->first, entry->second);
    return 1;
}
}   // namespace f4m_140b2a860

// @f4 0x140b2a8b0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::ForEach<<lambda_549ee00021e4e8414faa88f53bd98401> >   bstarray.h:700
namespace f4m_140b2a8c0 {
struct Item {
    uint64_t a;
    uint32_t b;
};

struct ItemArray {
    uint64_t pad0;
    Item* items;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t count;
};

extern "C" int lambda_549ee000_op_call(void* self, Item* item);

int BSTArray_ForEach_3(ItemArray* arr, void* self)
{
    Item* end = nullptr;
    Item* it = nullptr;
    if (arr->count != 0) {
        it = arr->items;
        end = it + arr->count;
    }
    int result = 1;
    while (it != end) {
        Item tmp;
        tmp.a = it->a;
        tmp.b = it->b;
        result = lambda_549ee000_op_call(self, &tmp);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140b2a8c0

// @f4 0x140b2a930
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_5b5cf8320b18db8ddbfccd767d3fd719> >   bstarray.h:700
namespace f4m_140b2a940 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESBoundObject;

class TESForm
{
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1b[0x98 - 0x1b];
    TESBoundObject* base;

    TESBoundObject* GetBase() const { return formType == 8 ? base : 0; }
};

class TESBoundObject;
class ExtraDataList;
struct INSTANCE_FILTER;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : _ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs);
    ~BSTSmartPointer();
    T* _ptr;
};

class TESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra,
        uint32_t count, TESObjectREFR* oldContainer, const INSTANCE_FILTER* filter,
        const TESObjectREFR* newContainer);
};

struct FormCount
{
    TESForm* first;
    uint32_t second;
};

struct FormCountArray
{
    FormCount* data;
    uint64_t capacity;
    uint32_t size;

    FormCount* begin() const { return !size ? 0 : data; }
    FormCount* end() const { return !size ? 0 : data + size; }
};

struct ExamineLambda
{
    TESObjectREFR* ref;

    BSContainer::ForEachResult operator()(const FormCount& e) const
    {
        TESForm* form = e.first;
        TESBoundObject* obj = form ? form->GetBase() : 0;
        TESBoundObject* item = obj;
        if (!item && form) item = reinterpret_cast<TESBoundObject*>(form);
        if (item)
            ref->AddInventoryItem(item, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(), e.second, 0, 0, 0);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140b2a940
BSContainer::ForEachResult BSTArray_ForEach_4(FormCountArray* arr, const ExamineLambda& functor)
{
    for (FormCount* it = arr->begin(), *e = arr->end(); it != e; ++it) {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b2a940

// @f4 0x140b2a9e0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_5fbeff62ef068090e7eb59983bd11f4a> >   bstarray.h:712
namespace f4m_140b2a9f0 {
struct Count_140b2a9f0
{
    char pad00[0x10];
    Count_140b2a9f0* next;      // 0x10
    char pad18[8];
    int32_t count;              // 0x20
};

struct Form_140b2a9f0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x158 - 0x1b];
    void* data;                 // 0x158
};

struct Entry_140b2a9f0
{
    Form_140b2a9f0* form;       // 0x00
    Count_140b2a9f0* counts;    // 0x08
};

struct Query_140b2a9f0
{
    Form_140b2a9f0** target;    // 0x00
    int32_t* total;             // 0x08
};

int BGSTypedFormValuePair_GetFormValue(void* data, Form_140b2a9f0* target);

template <class F>
inline int VisitCounts_140b2a9f0(Count_140b2a9f0* node, F& visitor)
{
    int result = 1;
    do {
        if (!node)
            break;
        result = visitor(node);
        node = node->next;
    } while (result == 1);
    return result;
}

struct SumCounts_140b2a9f0
{
    int32_t* total;
    int operator()(Count_140b2a9f0* node) { *total += node->count; return 1; }
};

struct EntryList_140b2a9f0
{
    Entry_140b2a9f0* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140b2a9f0* begin() { return size == 0 ? 0 : data; }
    Entry_140b2a9f0* end() { return size == 0 ? 0 : data + size; }

    uint32_t BSTArray_ForEach_5(Query_140b2a9f0* query);
};

uint32_t EntryList_140b2a9f0::BSTArray_ForEach_5(Query_140b2a9f0* query)
{
    Entry_140b2a9f0* it = begin();
    Entry_140b2a9f0* last = end();
    for (; it != last; ++it)
    {
        Form_140b2a9f0* form = it->form;
        if (!form)
            continue;
        if (form->type == 0x23 && (*query->target)->type == 8)
        {
            int multiplier = BGSTypedFormValuePair_GetFormValue(form->data, *query->target);
            if (multiplier)
            {
                int sum = 0;
                SumCounts_140b2a9f0 f = { &sum };
                VisitCounts_140b2a9f0(it->counts, f);
                *query->total += sum * multiplier;
            }
        }
        else if (form == *query->target)
        {
            SumCounts_140b2a9f0 f = { query->total };
            VisitCounts_140b2a9f0(it->counts, f);
        }
    }
    return 1;
}
}   // namespace f4m_140b2a9f0

// @f4 0x140b2aab0
// BGSInventoryList::ForEach<<lambda_5fbeff62ef068090e7eb59983bd11f4a> >   bgsinventorylist.h:151
namespace f4m_140b2aac0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2aac0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b2aac0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b2aac0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2aac0 {
    explicit ReadLockGuard140b2aac0(ReadWriteLock140b2aac0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b2aac0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b2aac0* lock;
};

struct Collection140b2aac0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2aac0 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_5(void* items, void* argument) throw();

// Run BSTArray_ForEach_5 on the items under the read lock.
void Collection140b2aac0::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140b2aac0 guard(&lock);
    BSTArray_ForEach_5(items, argument);
}
}   // namespace f4m_140b2aac0

// @f4 0x140b2ab00
// BSTArray<BSTTuple<BGSComponent *,unsigned char>,BSTArrayHeapAllocator>::ForEach<<lambda_889f7d8b20ef4d2199d8513aac8e41c8> >   bstarray.h:700
namespace f4m_140b2ab10 {
struct Entry_140b2ab10
{
	void* object;       // 0x00
	uint8_t flag;       // 0x08
};


int lambda_889f7d8b_op_call(void* visitor, Entry_140b2ab10* entry);

struct EntryList_140b2ab10
{
	Entry_140b2ab10* data;   // 0x00
	uint32_t capacity;              // 0x08
	uint32_t pad0c;
	uint32_t size;                  // 0x10

	Entry_140b2ab10* begin() { return size == 0 ? 0 : data; }
	Entry_140b2ab10* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_6(EntryList_140b2ab10* list, void* visitor)
{
	Entry_140b2ab10* it = list->begin();
	Entry_140b2ab10* last = list->end();
	int result = 1;
	for (; it != last; ++it) {
		Entry_140b2ab10 copy;
		copy.object = it->object;
		copy.flag = it->flag;
		result = lambda_889f7d8b_op_call(visitor, &copy);
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140b2ab10

// @f4 0x140b2ab90
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_9bab4bf8b9420d100f09f54bb1970a28> >   bstarray.h:712
namespace f4m_140b2aba0 {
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

uint32_t lambda_9bab4bf8_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_7(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_9bab4bf8_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2aba0

// @f4 0x140b2ac00
// BGSInventoryList::ForEach<<lambda_9bab4bf8b9420d100f09f54bb1970a28> >   bgsinventorylist.h:151
namespace f4m_140b2ac10 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2ac10 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b2ac10* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b2ac10* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2ac10 {
    explicit ReadLockGuard140b2ac10(ReadWriteLock140b2ac10* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b2ac10() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b2ac10* lock;
};

struct Collection140b2ac10 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2ac10 lock;  // 78

    void BGSInventoryList_ForEach_3(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_7(void* items, void* argument) throw();

// Run BSTArray_ForEach_7 on the items under the read lock.
void Collection140b2ac10::BGSInventoryList_ForEach_3(void* argument)
{
    ReadLockGuard140b2ac10 guard(&lock);
    BSTArray_ForEach_7(items, argument);
}
}   // namespace f4m_140b2ac10

// @f4 0x140b2ac50
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::ForEach<<lambda_a26b14a33f77c792f6853fc038c6b042> >   bstarray.h:700
namespace f4m_140b2ac60 {
struct Entry_140b2ac60
{
    Entry_140b2ac60() {}
    Entry_140b2ac60(const Entry_140b2ac60& o) : first(o.first), second(o.second) {}
    void* first;
    void* second;
};

struct Array_140b2ac60
{
    Entry_140b2ac60* data;      // 0x00
    uint32_t capacity;          // 0x08
    char pad0c[4];
    uint32_t size;              // 0x10

    Entry_140b2ac60* begin() { return size == 0 ? 0 : data; }
    Entry_140b2ac60* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_8(void* visitor);
};

int lambda_a26b14a3_op_call(void* visitor, Entry_140b2ac60 entry);

int Array_140b2ac60::BSTArray_ForEach_8(void* visitor)
{
    int result = 1;
    Entry_140b2ac60* it = begin();
    Entry_140b2ac60* last = end();
    for (; it != last; ++it)
    {
        result = lambda_a26b14a3_op_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2ac60

// @f4 0x140b2ad40
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::ForEach<<lambda_b1e4a6d1034bd4eb0ac0de06d3c5c3ac> >   bstarray.h:700
namespace f4m_140b2ad50 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

// BSTTuple<TESBoundObject*, unsigned int>: an object pointer and a count, padded to 16 bytes.
struct SpareChangeEntry
{
    void* object;     // +0x00
    uint32_t count;   // +0x08
};

struct SpareChangeFunctor;

// BSScrapArrayAllocator.  src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    void* scrapHeap;      // +0x00
    void* data;           // +0x08
    uint32_t allocSize;   // +0x10
};

// BSTArray<T, Allocator>: allocator first, then BSTArrayBase.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0)
            p = static_cast<T*>(data);
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0)
            p = static_cast<T*>(data) + size;
        return p;
    }

    BSContainer::ForEachResult ForEach(const SpareChangeFunctor& functor);
};

BSContainer::ForEachResult lambda_b1e4a6d1_op_call(const SpareChangeFunctor* functor, const SpareChangeEntry& entry);

// BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSScrapArrayAllocator>::ForEach<spare-change visitor>  // src: PC_PDB_2019 0x140b2ad50
BSContainer::ForEachResult BSTArray<SpareChangeEntry, BSScrapArrayAllocator>::ForEach(const SpareChangeFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SpareChangeEntry* current = begin(), *last = end(); current != last; ++current)
    {
        SpareChangeEntry entry;
        entry.object = current->object;
        entry.count = current->count;
        result = lambda_b1e4a6d1_op_call(&functor, entry);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140b2ad50

// @f4 0x140b2adc0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_b76091550900f34d18b022666da2d0f5> >   bstarray.h:712
namespace f4m_140b2add0 {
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

uint32_t lambda_b7609155_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_9(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_b7609155_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2add0

// @f4 0x140b2ae30
// BGSInventoryList::ForEach<<lambda_b76091550900f34d18b022666da2d0f5> >   bgsinventorylist.h:151
namespace f4m_140b2ae40 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2ae40 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b2ae40* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b2ae40* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2ae40 {
    explicit ReadLockGuard140b2ae40(ReadWriteLock140b2ae40* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b2ae40() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b2ae40* lock;
};

struct Collection140b2ae40 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2ae40 lock;  // 78

    void BGSInventoryList_ForEach_4(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_9(void* items, void* argument) throw();

// Run BSTArray_ForEach_9 on the items under the read lock.
void Collection140b2ae40::BGSInventoryList_ForEach_4(void* argument)
{
    ReadLockGuard140b2ae40 guard(&lock);
    BSTArray_ForEach_9(items, argument);
}
}   // namespace f4m_140b2ae40

// @f4 0x140b2ae80
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_bbb8598a179371a9789aca7fa2c6737e> >   bstarray.h:712
namespace f4m_140b2ae90 {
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

uint32_t lambda_bbb8598a_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_10(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_bbb8598a_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2ae90

// @f4 0x140b2aef0
// BGSInventoryList::ForEach<<lambda_bbb8598a179371a9789aca7fa2c6737e> >   bgsinventorylist.h:151
namespace f4m_140b2af00 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2af00 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b2af00* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b2af00* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2af00 {
    explicit ReadLockGuard140b2af00(ReadWriteLock140b2af00* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b2af00() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b2af00* lock;
};

struct Collection140b2af00 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2af00 lock;  // 78

    void BGSInventoryList_ForEach_5(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_10(void* items, void* argument) throw();

// Run BSTArray_ForEach_10 on the items under the read lock.
void Collection140b2af00::BGSInventoryList_ForEach_5(void* argument)
{
    ReadLockGuard140b2af00 guard(&lock);
    BSTArray_ForEach_10(items, argument);
}
}   // namespace f4m_140b2af00

// @f4 0x140b2af40
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::ForEach<<lambda_d9ec4a830039636cf62c8ece31651215> >   bstarray.h:700
namespace f4m_140b2af50 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t lambda_d9ec4a83_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_11(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_11(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_d9ec4a83_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2af50

// @f4 0x140b2afb0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_ddde488787a63f4c4b81dc6805bdccbe> >   bstarray.h:688
namespace f4m_140b2afc0 {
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

uint32_t lambda_ddde4887_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_12(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_ddde4887_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2afc0

// @f4 0x140b2b020
// BGSInventoryList::ForEach<<lambda_ddde488787a63f4c4b81dc6805bdccbe> >   bgsinventorylist.h:147
namespace f4m_140b2b030 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2b030 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b2b030* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b2b030* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2b030 {
    explicit ReadLockGuard140b2b030(ReadWriteLock140b2b030* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b2b030() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b2b030* lock;
};

struct Collection140b2b030 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2b030 lock;  // 78

    void BGSInventoryList_ForEach_6(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_12(void* items, void* argument) throw();

// Run BSTArray_ForEach_12 on the items under the read lock.
void Collection140b2b030::BGSInventoryList_ForEach_6(void* argument)
{
    ReadLockGuard140b2b030 guard(&lock);
    BSTArray_ForEach_12(items, argument);
}
}   // namespace f4m_140b2b030

// @f4 0x140b2b070
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_e1ec67daf2ded936e9501335ebea45b6> >   bstarray.h:700
#pragma push_macro("Arr_140b2b080")
#pragma push_macro("BSTSmartPointer_140b2b080")
#pragma push_macro("Entry_140b2b080")
#pragma push_macro("TESObjectREFR_140b2b080")
namespace f4m_140b2b080 {
// addr: 0x140b2b080
// src: Fallout BSTArray ForEach inventory item add (PC_PDB_2019 0x140b2b080)

#define BSTSmartPointer_140b2b080 BSTSmartPointer
#define Entry_140b2b080 Entry140b2b080
#define Arr_140b2b080 Arr140b2b080
#define TESObjectREFR_140b2b080 TESObjectREFR

class TESBoundObject;
class ExtraDataList;
struct INSTANCE_FILTER;
struct BSTSmartPointerIntrusiveRefCount;
class TESObjectREFR_140b2b080;

template <class T, class P>
class BSTSmartPointer_140b2b080
{
public:
    T* pPtr;
BSTSmartPointer_140b2b080(const BSTSmartPointer_140b2b080& o) : pPtr(o.pPtr) {}
BSTSmartPointer_140b2b080() : pPtr(0) {}
    ~BSTSmartPointer_140b2b080() {}
};

struct Entry_140b2b080
{
    TESBoundObject* obj;
    unsigned int count;
};

struct Arr_140b2b080
{
    Entry_140b2b080* data;
    unsigned int cap;
    unsigned int pad;
    unsigned int n;
};

class TESObjectREFR_140b2b080
{
public:
    void AddInventoryItem(TESBoundObject* o, BSTSmartPointer_140b2b080<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, unsigned int count, TESObjectREFR_140b2b080* a, const INSTANCE_FILTER* b, const TESObjectREFR_140b2b080* c);
};

extern TESObjectREFR_140b2b080* pPlayer;

int BSTArray_ForEach_13(Arr_140b2b080* self)
{
    Entry_140b2b080* p = 0;
    if (self->n) {
        p = self->data;
    }
    Entry_140b2b080* e = !self->n ? 0 : p + self->n;
    for (; p != e; ++p) {
        BSTSmartPointer_140b2b080<ExtraDataList, BSTSmartPointerIntrusiveRefCount> sp;
        pPlayer->AddInventoryItem(p->obj, sp, p->count, 0, 0, 0);
    }
    return 1;
}
}   // namespace f4m_140b2b080
#pragma pop_macro("Arr_140b2b080")
#pragma pop_macro("BSTSmartPointer_140b2b080")
#pragma pop_macro("Entry_140b2b080")
#pragma pop_macro("TESObjectREFR_140b2b080")

// @f4 0x140b2b0f0
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::ForEach<<lambda_fe293f0f48b47417672fbbe9d35d3383> >   bstarray.h:700
namespace f4m_140b2b100 {
struct Element
{
    uint8_t unknown000[0x38];
};

class Visitor
{
public:
    uint32_t lambda_fe293f0f_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_14(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_14(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_fe293f0f_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2b100

// @f4 0x140b2b160
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::MiscItemFinder>   bstarray.h:688
namespace f4m_140b2b170 {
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

uint32_t MiscItemFinder_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_15(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = MiscItemFinder_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b2b170

// @f4 0x140b2b1d0
// BGSInventoryList::ForEach<`anonymous namespace'::MiscItemFinder>   bgsinventorylist.h:147
namespace f4m_140b2b1e0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b2b1e0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b2b1e0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b2b1e0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b2b1e0 {
    explicit ReadLockGuard140b2b1e0(ReadWriteLock140b2b1e0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b2b1e0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b2b1e0* lock;
};

struct Collection140b2b1e0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b2b1e0 lock;  // 78

    void BGSInventoryList_ForEach_7(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_15(void* items, void* argument) throw();

// Run BSTArray_ForEach_15 on the items under the read lock.
void Collection140b2b1e0::BGSInventoryList_ForEach_7(void* argument)
{
    ReadLockGuard140b2b1e0 guard(&lock);
    BSTArray_ForEach_15(items, argument);
}
}   // namespace f4m_140b2b1e0

// @f4 0x140b2b220
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_101bb33b8202c60f6b46bf0c0ae97aaf> >   bgsobjectinstanceextra.h:175
namespace f4m_140b2b230 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_2(object, &holderPtr);
}
}   // namespace f4m_140b2b230

// @f4 0x140b2b250
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_17ba5ff2ec7c5dc823a1fb513137d1d6> >   bgsobjectinstanceextra.h:175
namespace f4m_140b2b260 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_3(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_2(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_3(object, &holderPtr);
}
}   // namespace f4m_140b2b260

// @f4 0x140b2b280
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_8ca1d11d69d059b01f588cf58a4a6446> >   bgsobjectinstanceextra.h:175
namespace f4m_140b2b290 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_4(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_3(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_4(object, &holderPtr);
}
}   // namespace f4m_140b2b290

// @f4 0x140b2b2b0
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_08df21cf97e6523b15401542d63110d3> >   bgsobjectinstanceextra.h:188
namespace f4m_140b2b2c0 {
struct Object;
struct Arg;

// Captures by reference.  src: reasoned name
struct Pack {
    bool* flag;
    Arg* arg;
};

void BGSObjectInstanceExtra_ForEachMod(Object* object, Pack* pack);

// Runs the worker with the argument and flag.
void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank(Object* object, Arg* arg, bool flag)
{
    Pack pack = { &flag, arg };
    BGSObjectInstanceExtra_ForEachMod(object, &pack);
}
}   // namespace f4m_140b2b2c0

// @f4 0x140b2b2e0
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_26b7e685bc4f0e64598357e284cdff9f> >   bgsobjectinstanceextra.h:188
namespace f4m_140b2b2f0 {
struct Actor;
struct RecordList;
struct RecordVisitor {
    const bool& skipFlagged;
    Actor* actor;
};
struct VisitorReference {
    RecordVisitor* visitor;
};

void BGSObjectInstanceExtra_ForEachModIndexData_5(RecordList*, const VisitorReference&);

struct RecordList {
    void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_2(Actor* actor, bool skipFlagged);
};

void RecordList::BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_2(Actor* actor, bool skipFlagged)
{
    RecordVisitor visitor = { skipFlagged, actor };
    const VisitorReference callback = { &visitor };
    BGSObjectInstanceExtra_ForEachModIndexData_5(this, callback);
}
}   // namespace f4m_140b2b2f0

// @f4 0x140b2b310
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_4b558d9137e7e8f4af4b39e4169a7acb> >   bgsobjectinstanceextra.h:188
namespace f4m_140b2b320 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_6(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_3(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_6(object, &holderPtr);
}
}   // namespace f4m_140b2b320

// @f4 0x140b2b340
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_4bc83b4abe3d6539b3b3a2f5a2add284> >   bgsobjectinstanceextra.h:188
namespace f4m_140b2b350 {
// A small temporary record assembled on the stack before the worker is called.
struct Temp {
    char* bytePtr;
    void* arg;
};

void BGSObjectInstanceExtra_ForEachModIndexData_7(void* owner, Temp*& record);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_4(void* owner, void* arg, char byteValue)
{
    Temp t;
    t.arg = arg;
    t.bytePtr = &byteValue;
    Temp* p = &t;
    BGSObjectInstanceExtra_ForEachModIndexData_7(owner, p);
}
}   // namespace f4m_140b2b350

// @f4 0x140b2b370
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_4deff7196ec12613eb5ed4d5b36a6590> >   bgsobjectinstanceextra.h:188
namespace f4m_140b2b380 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_5(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_140b2b380

// @f4 0x140b2b3a0
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_581455a579f5316706fca45039993804> >   bgsobjectinstanceextra.h:188
namespace f4m_140b2b3b0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_8(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_6(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_8(object, &holderPtr);
}
}   // namespace f4m_140b2b3b0

// @f4 0x140b2b3d0
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_f5a114cab615dcb30514f325493b0665> >   bgsobjectinstanceextra.h:188
namespace f4m_140b2b3e0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_9(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_7(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_9(object, &holderPtr);
}
}   // namespace f4m_140b2b3e0

// @f4 0x140b2b400
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_f844683a1127a03a96abebac2011ec45> >   bgsobjectinstanceextra.h:188
namespace f4m_140b2b410 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_10(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_8(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_10(object, &holderPtr);
}
}   // namespace f4m_140b2b410

// @f4 0x140b2b430
// TESContainer::ForEachContainerObject<<lambda_17bbcc4daaec978a39122865a02717db> >   tescontainer.h:183
namespace f4m_140b2b440 {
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

uint32_t lambda_9bab4bf8_op_call(void* owner, Target* target);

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
        result = lambda_9bab4bf8_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b440

// @f4 0x140b2b4c0
// TESContainer::ForEachContainerObject<<lambda_56d307b56a26efa9d4337ce6e5826627> >   tescontainer.h:183
namespace f4m_140b2b4d0 {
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

uint32_t MiscItemFinder_op_call(void* owner, Target* target);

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
        result = MiscItemFinder_op_call(holder->owner, holder->target);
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
}   // namespace f4m_140b2b4d0

// @f4 0x140b2b550
// TESContainer::ForEachContainerObject<<lambda_57f086bdcf05917c04b0bdfa1de7bc75> >   tescontainer.h:183
namespace f4m_140b2b560 {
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

uint32_t lambda_b7609155_op_call(void* owner, Target* target);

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
        result = lambda_b7609155_op_call(holder->owner, holder->target);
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
}   // namespace f4m_140b2b560

// @f4 0x140b2b5e0
// TESContainer::ForEachContainerObject<<lambda_673420cd4d26a833b6cb6a74a033257b> >   tescontainer.h:183
namespace f4m_140b2b5f0 {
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

uint32_t lambda_ddde4887_op_call(void* owner, Target* target);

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
        result = lambda_ddde4887_op_call(holder->owner, holder->target);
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
}   // namespace f4m_140b2b5f0

// @f4 0x140b2b670
// TESContainer::ForEachContainerObject<<lambda_826a0cd186cc23a791d1a6a28cea6637> >   tescontainer.h:183
namespace f4m_140b2b680 {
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

uint32_t lambda_0f881832_op_call(void* owner, Target* target);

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
        result = lambda_0f881832_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_5(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b680

// @f4 0x140b2b700
// TESContainer::ForEachContainerObject<<lambda_e5f0aa511819fa0e923e4039dab594df> >   tescontainer.h:183
namespace f4m_140b2b710 {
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

uint32_t lambda_bbb8598a_op_call(void* owner, Target* target);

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
        result = lambda_bbb8598a_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_6(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b710

// @f4 0x140b2b790
// TESContainer::ForEachContainerObject<<lambda_fad52c7ddfe3f9c13dcc8b87476c071c> >   tescontainer.h:183
namespace f4m_140b2b7a0 {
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

uint32_t lambda_5fbeff62_op_call(void* owner, Target* target);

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
        result = lambda_5fbeff62_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_7(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b2b7a0

// @f4 0x140b2b820
// InventoryUserUIInterface::ForEachEntry<<lambda_15cd1ea3982c6f2dde66246c7709c1db> >   inventoryuseruiinterface.h:199
namespace f4m_140b2b830 {
struct SearchState_140b2b830
{
    uint8_t unk00[0x60];    
    uint8_t* elements;      
    uint8_t unk68[8];       
    uint32_t count;         
    uint8_t unk74[4];       
    uint8_t stopFlag;       
};

struct MatchContext_140b2b830
{
    int32_t* expected;      
    int32_t* matchIndex;    
    int32_t* counter;       
};

int InventoryUserUIInterfaceEntry_GetFilterFlag(uint8_t* element);

void InventoryUserUIInterface_ForEachEntry(SearchState_140b2b830* state, MatchContext_140b2b830* context)
{
    uint32_t n = state->count;

    uint8_t* end = 0;
    uint8_t* begin = end;
    if (n != 0)
    {
        begin = state->elements;
        end = begin + ((uint64_t)n << 5);
    }

    for (uint8_t* element = begin; element != end; element += 0x20)
    {
        if (state->stopFlag)
            break;

        int result = InventoryUserUIInterfaceEntry_GetFilterFlag(element);
        if (result == *context->expected)
            *context->matchIndex = *context->counter;

        ++*context->counter;
        if (*context->matchIndex != -1)
            break;
    }
}
}   // namespace f4m_140b2b830

// @f4 0x140b2b8b0
// InventoryUserUIInterface::ForEachEntry<<lambda_543015b2275531a10f82cce0640f97d9> >   inventoryuseruiinterface.h:199
namespace f4m_140b2b8c0 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int lambda_543015b2_op_call(void* context, Entry32* entry);

void InventoryUserUIInterface_ForEachEntry_2(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (lambda_543015b2_op_call(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b2b8c0

// @f4 0x140b2b920
// InventoryUserUIInterface::ForEachEntry<<lambda_ff017d0328a708522381027773876886> >   inventoryuseruiinterface.h:199
namespace f4m_140b2b930 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int lambda_ff017d03_op_call(void* context, Entry32* entry);

void InventoryUserUIInterface_ForEachEntry_3(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (lambda_ff017d03_op_call(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b2b930

// @f4 0x140b2b990
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_2b82c6cd2b376296f24f961b4c377aaf> >   inventoryuseruiinterface.h:95
namespace f4m_140b2b9a0 {
struct Node_140b2b9a0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    Node_140b2b9a0* next;              
    uint64_t unk18;                    
    uint32_t value;                    
};

struct Record_140b2b9a0 {
    uint64_t unk00;                    
    Node_140b2b9a0* nodes;             
};

union IndexStorage_140b2b9a0 {
    uint16_t* external;                
    uint16_t inPlace[4];               
};

struct Source_140b2b9a0 {
    uint64_t unk00;                    
    uint32_t flags;                    
    uint32_t unk0c;                    
    IndexStorage_140b2b9a0 indices;    
    uint32_t count;                    
};

struct Counter_140b2b9a0 {
    uint32_t* value;                   
};

struct LookupContext_140b2b9a0;

extern "C" {
extern LookupContext_140b2b9a0* DAT_1458d4980;
Record_140b2b9a0* BGSInventoryInterface_RequestInventoryItem(LookupContext_140b2b9a0* context, const Source_140b2b9a0* source);
}

void InventoryUserUIInterfaceEntry_ForEachEntryStack(const Source_140b2b9a0* source, Counter_140b2b9a0* counter)
{
    Record_140b2b9a0* record = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, source);
    if (record == 0)
        return;

    Node_140b2b9a0* node = record->nodes;
    uint32_t itemIndex = 0;
    uint32_t nodeIndex = 0;
    for (;;)
    {
        if (node == 0)
            break;

        uint32_t continueFlag = 1;
        const uint16_t* indices;
        if ((source->flags & 0x80000000u) != 0)
            indices = source->indices.inPlace;
        else
            indices = source->indices.external;

        if (indices[itemIndex] == nodeIndex)
        {
            *counter->value += node->value;
            continueFlag = *counter->value <= 1;
            ++itemIndex;
            if (continueFlag == 1 && itemIndex == source->count)
                continueFlag = 0;
        }

        node = node->next;
        ++nodeIndex;
        if (continueFlag == 1)
            continue;
        break;
    }
}
}   // namespace f4m_140b2b9a0

// @f4 0x140b2ba30
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_cac360336f8c48a59f9190af3d05e485> >   inventoryuseruiinterface.h:95
namespace f4m_140b2ba40 {
// src: PC_PDB_2019 0x140b2ba40

class BGSInventoryItem {
public:
	struct Stack {
		uint64_t unk00;
		uint64_t unk08;
		Stack* pNext;
		uint64_t unk18;
		uint32_t unk20;
		uint8_t uiFlags;
	};

	void* pObject;
	Stack* spStackData;
};

class BGSInventoryInterface {
public:
	const BGSInventoryItem* RequestInventoryItem(const uint32_t& aiHandle) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

struct StackIndexArray_140b2ba40 {
	uint32_t uiCapacity;
	union {
		uint16_t aInline[4];
		uint16_t* pData;
	};
	uint32_t uiSize;
	const uint16_t* data() const { return (uiCapacity & 0x80000000) ? aInline : pData; }
};

struct LoopState_140b2ba40 { uint32_t uiContinue; };

struct EntryStackLambda_140b2ba40 {
	uint32_t& riOut;
	void operator()(uint32_t aiIndex) const { riOut = aiIndex; }
};

class InventoryUserUIInterfaceEntry {
public:
	uint32_t hInvHandle;
	StackIndexArray_140b2ba40 usStackIndexA;

	void InventoryUserUIInterfaceEntry_ForEachEntryStack_2(const EntryStackLambda_140b2ba40& arFunctor) const;
};

void InventoryUserUIInterfaceEntry::InventoryUserUIInterfaceEntry_ForEachEntryStack_2(const EntryStackLambda_140b2ba40& arFunctor) const
{
	const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(hInvHandle);
	if (!pItem)
		return;
	const BGSInventoryItem::Stack* pStack = pItem->spStackData;
	uint32_t uiStackIndex = 0;
	uint32_t uiItemIndex = 0;
	LoopState_140b2ba40 kState = { 0 };
	do {
		if (!pStack)
			break;
		kState.uiContinue = 1;
		const uint16_t* pIndices = usStackIndexA.data();
		if (pIndices[uiStackIndex] == uiItemIndex) {
			if (!(pStack->uiFlags & 7)) {
				arFunctor(uiItemIndex);
				kState.uiContinue = 0;
			}
			++uiStackIndex;
			if (kState.uiContinue == 1 && uiStackIndex == usStackIndexA.uiSize)
				kState.uiContinue = 0;
		}
		pStack = pStack->pNext;
		++uiItemIndex;
	} while (kState.uiContinue == 1);
}
}   // namespace f4m_140b2ba40

// @f4 0x140b2bac0
// BGSInventoryItem::ForEachExtraList<<lambda_57a9602939543c93efc25997372ddeb3> >   bgsinventoryitem.h:283
namespace f4m_140b2bad0 {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Node2bad0
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Node2bad0* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct List2bad0
{
	void*      unk00;   // 00
	Node2bad0* m_head;  // 08

	int BGSInventoryItem_ForEachExtraList(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int List2bad0::BGSInventoryItem_ForEachExtraList(unsigned int** a_out)
{
	int result = 1;
	Node2bad0* node = m_head;
	while (result == 1 && node) {
		**a_out = ExtraDataList_GetModRank(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140b2bad0

// @f4 0x140b2bb10
// BGSInventoryItem::ForEachExtraList<<lambda_a13df6d21d1af544cad44cd553a6b17e> >   bgsinventoryitem.h:283
namespace f4m_140b2bb20 {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Node2bb20
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Node2bb20* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct List2bb20
{
	void*      unk00;   // 00
	Node2bb20* m_head;  // 08

	int BGSInventoryItem_ForEachExtraList_2(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int List2bb20::BGSInventoryItem_ForEachExtraList_2(unsigned int** a_out)
{
	int result = 1;
	Node2bb20* node = m_head;
	while (result == 1 && node) {
		**a_out = ExtraDataList_GetModRank(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140b2bb20

// @f4 0x140b2bb60
// BGSInventoryItem::ForEachExtraList<<lambda_c3d4bfb47a5cd4085158dc246be12a1e> >   bgsinventoryitem.h:283
namespace f4m_140b2bb70 {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Node2bb70
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Node2bb70* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct List2bb70
{
	void*      unk00;   // 00
	Node2bb70* m_head;  // 08

	int BGSInventoryItem_ForEachExtraList_3(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int List2bb70::BGSInventoryItem_ForEachExtraList_3(unsigned int** a_out)
{
	int result = 1;
	Node2bb70* node = m_head;
	while (result == 1 && node) {
		**a_out = ExtraDataList_GetModRank(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140b2bb70

// @f4 0x140b2bbb0
// BGSInventoryItem::ForEachExtraList<<lambda_f301e35d9a44ab1d722fdc9148b2dafa> >   bgsinventoryitem.h:283
namespace f4m_140b2bbc0 {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Node2bbc0
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Node2bbc0* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct List2bbc0
{
	void*      unk00;   // 00
	Node2bbc0* m_head;  // 08

	int BGSInventoryItem_ForEachExtraList_4(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int List2bbc0::BGSInventoryItem_ForEachExtraList_4(unsigned int** a_out)
{
	int result = 1;
	Node2bbc0* node = m_head;
	while (result == 1 && node) {
		**a_out = ExtraDataList_GetModRank(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140b2bbc0

// @f4 0x140b2bc70
// TESDataHandler::ForEachFormOfType<<lambda_86f9aa5908d2a62e94245346735749d7> >   tesdatahandler.h:384
namespace f4m_140b2bc80 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_86f9aa59_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_86f9aa59_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b2bc80

// @f4 0x140b2bce0
// TESDataHandler::ForEachFormOfType<<lambda_b6ecc8c14dd810a7027d9a7acd22016e> >   tesdatahandler.h:413
namespace f4m_140b2bcf0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_b6ecc8c1_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_2(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_b6ecc8c1_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b2bcf0

// @f4 0x140b2bd50
// TESDataHandler::ForEachFormOfType<<lambda_f03d3a35773418a39be04e16a3973302> >   tesdatahandler.h:413
namespace f4m_140b2bd60 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_f03d3a35_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_3(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_f03d3a35_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b2bd60

// @f4 0x140b2bdc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1505
namespace f4m_140b2bdd0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class IdTable {
public:
    struct Entry {
        uint32_t key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_97e1174ecee85f203e836bde3cd9e043_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_97e1174ecee85f203e836bde3cd9e043_: the work done on each entry (its type has no name in C++).
struct Work97e1174e {
    // _lambda_97e1174ecee85f203e836bde3cd9e043_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_97e1174e_op_call(uint32_t key, uint32_t value);

    BSContainer::ForEachResult operator()(uint32_t& key, uint32_t& value) { return lambda_97e1174e_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void IdTable::BSTScatterTableBase_ForEachImpl<Work97e1174e>(Work97e1174e& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b2bdd0

// @f4 0x140b2c340
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_62d768cb0309238f46f6bdce3de1f95e> >   bgskeyword.h:474
namespace f4m_140b2c350 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint32_t b);
extern "C" void* BGSInventoryItem_GetStackAt(void* a, uint32_t b);
extern "C" bool UIUtils_ShouldShowModSlot(void* a, void* b, void* c, void* d);

struct Cls_140b2c350 {
    uint16_t* data;
    uint32_t count;
};

struct Sub_140b2c350 {
    uint8_t* unk00;
    void** unk08;
    uint8_t* unk10;
    uint8_t* unk18;
};

struct Inner_140b2c350 {
    uint8_t unk00[8];
    uint32_t flags;
    uint8_t* unk10;
};

extern "C" void BGSTypedKeywordValueArray_ForEachKeyword_2(Cls_140b2c350* self, Sub_140b2c350* arg)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* rbp = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
            Inner_140b2c350* inner = reinterpret_cast<Inner_140b2c350*>(arg->unk10);
            uint8_t* p;
            if (inner->flags & 0x80000000U) {
                p = reinterpret_cast<uint8_t*>(inner) + 0x10;
            } else {
                p = inner->unk10;
            }
            void* r = BGSInventoryItem_GetStackAt(*arg->unk08, *reinterpret_cast<uint16_t*>(p));
            bool res = UIUtils_ShouldShowModSlot(rbp, *arg->unk08, r, arg->unk18);
            *arg->unk00 = res;
            if (*arg->unk00 != 0) {
                break;
            }
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_140b2c350

// @f4 0x140b2c760
// BGSObjectInstanceExtra::ForEachMod<<lambda_03e9e84b630f66426d14b30954472c0d> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c770 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_7(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_2(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_7(owner, &saved);
}
}   // namespace f4m_140b2c770

// @f4 0x140b2c780
// BGSObjectInstanceExtra::ForEachMod<<lambda_069e705cae2f2f4cef59880efc5b1c8e> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c790 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_9(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_3(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_9(owner, &saved);
}
}   // namespace f4m_140b2c790

// @f4 0x140b2c7a0
// BGSObjectInstanceExtra::ForEachMod<<lambda_2b2a6e42c05cae9706e3b6221e2c5fc7> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c7b0 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_4(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_140b2c7b0

// @f4 0x140b2c7c0
// BGSObjectInstanceExtra::ForEachMod<<lambda_3ee71ab628bf615614a7518528425cda> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c7d0 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_4(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_5(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_4(owner, &saved);
}
}   // namespace f4m_140b2c7d0

// @f4 0x140b2c7e0
// BGSObjectInstanceExtra::ForEachMod<<lambda_457300cb4dbc21e709cc15bf71b4d1a2> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c7f0 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_8(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_6(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_8(owner, &saved);
}
}   // namespace f4m_140b2c7f0

// @f4 0x140b2c800
// BGSObjectInstanceExtra::ForEachMod<<lambda_6d6d9cbf46f7d86caf9d7066ab247924> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c810 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_2(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_7(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_2(owner, &saved);
}
}   // namespace f4m_140b2c810

// @f4 0x140b2c820
// BGSObjectInstanceExtra::ForEachMod<<lambda_7d3cd080508a3a74cc41356f6e0e0333> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c830 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_6(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_8(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_6(owner, &saved);
}
}   // namespace f4m_140b2c830

// @f4 0x140b2c840
// BGSObjectInstanceExtra::ForEachMod<<lambda_855cf288af4f173ef324883f56e5e5c6> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c850 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_3(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_9(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_3(owner, &saved);
}
}   // namespace f4m_140b2c850

// @f4 0x140b2c860
// BGSObjectInstanceExtra::ForEachMod<<lambda_9ae9449e040530c657ee826d0da8cf06> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c870 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_5(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_10(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_5(owner, &saved);
}
}   // namespace f4m_140b2c870

// @f4 0x140b2c880
// BGSObjectInstanceExtra::ForEachMod<<lambda_c310b87bc7916c36064d71eb008a6a62> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c890 {
// stand-in: only the form flags are used here
class TESForm {
public:
    bool IsFlag7Set() const { return (formFlags >> 7) & 1; }

    void* vtable;
    uint64_t unk08;
    uint32_t formFlags;
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

// stand-in: one 8-byte entry of the packed list
struct PackedFormEntry {
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
};

// stand-in: the header of one chunk of the packed block
struct PackedChunkHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// stand-in: a packed block of chunks; the chunk headers start at headerOffset
struct PackedFormData {
    uint8_t* data;
    uint32_t headerOffset;

    PackedChunkHeader* GetHeaders() const { return data ? (PackedChunkHeader*)(data + headerOffset) : 0; }

    // the entries of the chunk of the given type (chunks are sorted by type and end with type 0xFF)
    uint32_t GetChunk(uint8_t chunkType, PackedFormEntry*& entries) const
    {
        entries = 0;
        if (PackedChunkHeader* header = GetHeaders()) {
            uint32_t offset = 0;
            for (uint32_t i = 0; i < chunkType + 1u; i++, header++) {
                if (header->type == chunkType) {
                    entries = (PackedFormEntry*)(data + offset);
                    return header->size / sizeof(PackedFormEntry);
                }
                if (header->type == 0xFF)
                    break;
                offset += header->size;
            }
        }
        return 0;
    }
};

// stand-in: the object whose byte at 0x31 selects the entries (0xFF matches every entry)
struct PackedFormFilter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t selector;
};

// the caller's matching functor (captures by reference)
struct FindPackedFormValue {
    TESForm*& form;
    uint8_t& unk05;
    PackedFormFilter& filter;
    uint32_t& result;
    uint32_t& value;
    bool& found;

    void operator()(PackedFormEntry& entry, TESForm* entryForm)
    {
        if (entryForm == form && entry.unk05 == unk05 && (entry.unk04 == filter.selector || filter.selector == 0xFF)) {
            result = value;
            found = true;
        }
    }
};

// wraps a functor and optionally skips forms with flag 7 set
struct SkipFlaggedForms {
    bool& skipFlagged;
    FindPackedFormValue& functor;

    void operator()(PackedFormEntry& entry, TESForm* entryForm)
    {
        if (skipFlagged && entryForm->IsFlag7Set())
            return;
        functor(entry, entryForm);
    }
};

class PackedFormOwner {
public:
    void BGSObjectInstanceExtra_ForEachMod(SkipFlaggedForms& functor);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PackedFormData* packed;
};

// calls the functor for every entry of chunk 0 whose form exists and whose byte 6 is clear
void PackedFormOwner::BGSObjectInstanceExtra_ForEachMod(SkipFlaggedForms& functor)
{
    if (!packed)
        return;
    PackedFormEntry* entries;
    uint32_t count = packed->GetChunk(0, entries);
    for (uint32_t i = 0; i < count; i++) {
        TESForm* form = BGSObjectInstanceExtra_GetModFromID(entries[i].formID);
        if (form && !entries[i].unk06)
            functor(entries[i], form);
    }
}
}   // namespace f4m_140b2c890

// @f4 0x140b2c990
// BGSObjectInstanceExtra::ForEachMod<<lambda_debf6b798f6299caaa0ea35d4fa2df1f> >   bgsobjectinstanceextra.h:162
namespace f4m_140b2c9a0 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_10(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_11(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_10(owner, &saved);
}
}   // namespace f4m_140b2c9a0

// @f4 0x140b2c9b0
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_1107c60e1fbd72e451cc009bbc534fd9> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2c9c0 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable_140b2c9c0 {
    uint8_t* payload;              
    uint32_t length;               
    uint32_t unk0c;                
};

struct TableEntry_140b2c9c0 {
    uint32_t formId;               
    uint8_t unk04;                 
    uint8_t unk05;                 
    uint8_t unk06;                 
    uint8_t unk07;                 
};

struct FormRecord_140b2c9c0 {
    void* unk00;                   
    void* unk08;                   
    uint32_t flags;                
};

struct MatchContext_140b2c9c0 {
    FormRecord_140b2c9c0** record; 
    uint8_t* matchBytePtr;         
    uint32_t* destValue;           
    uint32_t* srcValue;            
    uint8_t* flagByte;             
};

struct OuterContext_140b2c9c0 {
    uint8_t* flag;                 
    MatchContext_140b2c9c0* match; 
};

struct TableOwner_140b2c9c0 {
    void* unk00;                   
    void* unk08;                   
    void* unk10;                   
    RecordTable_140b2c9c0* table;  
};

void BGSObjectInstanceExtra_ForEachModIndexData_7(TableOwner_140b2c9c0* owner, OuterContext_140b2c9c0** contextPtr)
{
    RecordTable_140b2c9c0* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2c9c0* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2c9c0*)(payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_140b2c9c0* entry = &entries[index];
        FormRecord_140b2c9c0* record = (FormRecord_140b2c9c0*)BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record == 0)
            continue;

        OuterContext_140b2c9c0* outer = *contextPtr;
        if (entry->unk06 != 0)
            continue;

        if (*outer->flag != 0 && ((uint8_t)(record->flags >> 7) & 1) != 0)
            continue;

        MatchContext_140b2c9c0* match = outer->match;
        if (record != *match->record)
            continue;
        if (entry->unk05 != *match->matchBytePtr)
            continue;
        *match->destValue = *match->srcValue;
        *match->flagByte = 1;
    }
}
}   // namespace f4m_140b2c9c0

// @f4 0x140b2caa0
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_20f599ac46665d3ca4b5f2c248eaf2ae> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2cab0 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable_140b2cab0 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140b2cab0 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140b2cab0 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140b2cab0* table;   
};

int lambda_3ee71ab6_op_call(void* context, void* record, TableEntry_140b2cab0* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_4(void* object, void* contextPtr)
{
    TableOwner_140b2cab0* owner = (TableOwner_140b2cab0*)object;
    void** context = (void**)contextPtr;
    RecordTable_140b2cab0* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2cab0* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2cab0*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140b2cab0* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (lambda_3ee71ab6_op_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140b2cab0

// @f4 0x140b2cb70
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_2100c1320e6076547e40b7ee8bfd1cdf> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2cb80 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_17ba5ff2_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_3(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_17ba5ff2_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_140b2cb80

// @f4 0x140b2cc60
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_7d93f1b6668a3fd33d9a846e128a5826> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2cc70 {
struct RecordTable_140b2cc70 {
    uint8_t* payload;                 
    uint32_t length;                  
    uint32_t unk0c;                   
};

struct TableOwner_140b2cc70 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    RecordTable_140b2cc70* table;     
};

struct TableEntry_140b2cc70 {
    uint32_t formId;                  
    uint16_t unk04;                   
    uint8_t flag;                     
    uint8_t unk07;                    
};

struct FormRecord_140b2cc70 {
    void* unk00;                      
    void* unk08;                      
    uint32_t flags;                   
    uint32_t unk14;                   
};

struct Result_140b2cc70 {
    void* unk00;                      
    void* unk08;                      
};

struct Inner_140b2cc70 {
    Result_140b2cc70** slot;          
    void* unk08;                      
};

struct Context_140b2cc70 {
    uint8_t* flag;                    
    Inner_140b2cc70* inner;           
};
void* BGSObjectInstanceExtra_GetModFromID(uint32_t);
Result_140b2cc70* TESForm_GetFormComponent(FormRecord_140b2cc70* record, uint32_t type);
void BGSTypedKeywordValueArray_ForEachKeyword(void* target, void* source);

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, void* contextPtr)
{
    TableOwner_140b2cc70* owner = (TableOwner_140b2cc70*)object;
    Context_140b2cc70** context = (Context_140b2cc70**)contextPtr;
    RecordTable_140b2cc70* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2cc70* entries = 0;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2cc70*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scanEntries;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scanEntries:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_140b2cc70* entry = &entries[index];
        FormRecord_140b2cc70* record = reinterpret_cast<FormRecord_140b2cc70*>(BGSObjectInstanceExtra_GetModFromID(entry->formId));
        if (record == 0)
            continue;

        Context_140b2cc70* ctx = *context;
        if (entry->flag != 0)
            continue;
        if (*ctx->flag != 0 && ((uint8_t)(record->flags >> 7) & 1) != 0)
            continue;

        Inner_140b2cc70* inner = ctx->inner;
        Result_140b2cc70* result = TESForm_GetFormComponent(record, 0x41505041);
        *inner->slot = result;
        Result_140b2cc70* stored = *inner->slot;
        if (stored != 0)
            BGSTypedKeywordValueArray_ForEachKeyword(&stored->unk08, inner->unk08);
    }
}
}   // namespace f4m_140b2cc70

// @f4 0x140b2cd60
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_a687f2d4cab31158512ee36627f26c91> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2cd70 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct Holder
{
    uint8_t unk_00[0x18];
    Stream* stream;
};

extern Item* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_26b7e685_op_call(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void BGSObjectInstanceExtra_ForEachModIndexData_5(Holder* holder, Environment* environment)
{
    Stream* stream = holder->stream;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = BGSObjectInstanceExtra_GetModFromID(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = environment->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!lambda_26b7e685_op_call(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace f4m_140b2cd70

// @f4 0x140b2ce50
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_ad144527df063e4f96ef1f7437adc3e5> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2ce60 {
class BGSKeyword
{
public:
    enum KeywordType
    {
        kType_None = 0,
        kType_ComponentTechLevel = 1,
        kType_AttachPoint = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

class TESFullName
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual const char* GetFullName() const;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm, public TESFullName
        {
        public:
            uint64_t f28, f30, f38, f40, f48, f50, f58, f60;
            uint64_t f68, f70, f78, f80, f88, f90, f98, fa0;
            uint64_t fa8, fb0, fb8;
            unsigned short usAttachPointIndex;
        };
    }
}

struct ModIndexData
{
    unsigned int uiModFormID;
    unsigned char ucIndex;
    unsigned char ucRank;
    unsigned char ucOptional;
    unsigned char ucUnused;
};

struct BSDataBufferHeapAllocator
{
    unsigned char* pBuffer;
    unsigned int uiSize;
    unsigned int uiUnused;
};

template <unsigned int TCount, class Allocator>
class BSTDataBuffer : public Allocator
{
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int auiFormID);

    template <class Functor>
    void ForEachModIndexData(const Functor& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

struct ExamineMenuSlot
{
    void* pUnk00;
    BGSKeyword* pAttachPoint;
};

class ExamineMenuBase
{
public:
    uint64_t f000, f008, f010, f018, f020, f028, f030, f038;
    uint64_t f040, f048, f050, f058, f060, f068, f070, f078;
    uint64_t f080, f088, f090, f098, f0a0, f0a8, f0b0, f0b8;
    uint64_t f0c0, f0c8, f0d0, f0d8, f0e0, f0e8, f0f0, f0f8;
    uint64_t f100, f108, f110, f118, f120, f128, f130, f138;
    uint64_t f140, f148, f150, f158, f160, f168, f170, f178;
    uint64_t f180, f188, f190, f198, f1a0, f1a8, f1b0, f1b8;
    uint64_t f1c0, f1c8, f1d0, f1d8, f1e0, f1e8, f1f0, f1f8;
    uint64_t f200, f208, f210, f218, f220, f228, f230, f238;
    uint64_t f240, f248, f250, f258, f260, f268, f270, f278;
    uint64_t f280, f288, f290, f298, f2a0, f2a8, f2b0, f2b8;
    uint64_t f2c0, f2c8, f2d0, f2d8, f2e0, f2e8, f2f0, f2f8;
    uint64_t f300, f308, f310, f318, f320, f328, f330, f338;
    uint64_t f340, f348, f350, f358, f360, f368, f370, f378;
    uint64_t f380, f388, f390, f398, f3a0, f3a8, f3b0, f3b8;
    uint64_t f3c0, f3c8, f3d0, f3d8, f3e0, f3e8, f3f0, f3f8;
    uint64_t f400, f408, f410, f418, f420, f428, f430, f438;
};

class ExamineMenu : public ExamineMenuBase
{
public:
    ExamineMenuSlot* pSlots;
    uint64_t f448, f450, f458;
    unsigned int uiSelectedSlot;
};

struct ExamineModResult
{
    ExamineMenu* pMenu;
    BGSMod::Attachment::Mod** ppOutMod;
    unsigned char* pOutRank;
};

struct ExamineModInnerFunctor
{
    bool* pbSkipFlag;
    ExamineModResult* pResult;
};

struct lambda_ad144527df063e4f96ef1f7437adc3e5
{
    ExamineModInnerFunctor* pInner;
};

// src: PC_PDB_2019 0x140b2ce60
template <>
void BGSObjectInstanceExtra::ForEachModIndexData<lambda_ad144527df063e4f96ef1f7437adc3e5>(const lambda_ad144527df063e4f96ef1f7437adc3e5& arFunctor) const
{
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pBuf = pValues;
    if (!pBuf)
        return;

    unsigned int uiCount = 0;
    const ModIndexData* pEntries = 0;

    if (pBuf->pBuffer)
    {
        const unsigned char* pMeta = pBuf->pBuffer + pBuf->uiSize;
        if (pMeta)
        {
            unsigned int uiOffset = 0;
            for (unsigned int i = 0; i < 1; ++i)
            {
                unsigned char ucTag = pMeta[3];
                if (ucTag == 0)
                {
                    uiCount = *reinterpret_cast<const unsigned int*>(pMeta) >> 3;
                    pEntries = reinterpret_cast<const ModIndexData*>(pBuf->pBuffer + uiOffset);
                    uiCount &= 0x1fffff;
                    goto found;
                }
                if (ucTag == 0xff)
                    break;
                uiOffset += *reinterpret_cast<const unsigned int*>(pMeta) & 0xffffff;
                pMeta += 4;
            }
        }
    }
    pEntries = 0;
    uiCount = 0;

found:
    for (unsigned int uiIdx = 0; uiIdx < uiCount; ++uiIdx)
    {
        const ModIndexData& rEntry = pEntries[uiIdx];
        BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra::GetModFromID(rEntry.uiModFormID);
        if (pMod)
        {
            ExamineModInnerFunctor* pInner = arFunctor.pInner;
            if (rEntry.ucOptional == 0)
            {
                if (!*pInner->pbSkipFlag || (static_cast<unsigned char>(pMod->iFormFlags >> 7) & 1) == 0)
                {
                    unsigned char ucRank = rEntry.ucRank;
                    ExamineModResult* pRes = pInner->pResult;
                    BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kType_AttachPoint, pMod->usAttachPointIndex);

                    ExamineMenu* pMenu = pRes->pMenu;
                    if (pKeyword == pMenu->pSlots[pMenu->uiSelectedSlot].pAttachPoint &&
                        (static_cast<unsigned char>(pMod->iFormFlags >> 7) & 1) == 0)
                    {
                        const char* pName = pMod->GetFullName();
                        if (strlen(pName) != 0)
                        {
                            *pRes->ppOutMod = pMod;
                            *pRes->pOutRank = ucRank;
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140b2ce60

// @f4 0x140b2cfc0
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_b79c7cefc0d6398ec672b5950343b988> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2cfd0 {
namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

namespace BGSMod {
    namespace Attachment {
        class Mod {
        public:
            uint8_t pad00[0x10];
            uint32_t flags;
        };
    }
}

struct BSDataBufferHeapAllocator {
    const uint8_t* buffer;
    uint32_t size;
};

union DataBufferEntryHeader {
    uint32_t raw;
    struct {
        uint8_t bytes[3];
        uint8_t type;
    };
};

template <uint32_t N, class Allocator>
struct BSTDataBuffer : public Allocator {
    template <class T>
    void GetBlock(uint32_t blockType, const T*& outPtr, uint32_t& outCount) const {
        if (buffer) {
            const DataBufferEntryHeader* header = reinterpret_cast<const DataBufferEntryHeader*>(buffer + size);
            if (header) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < N; ++i, ++header) {
                    uint8_t tag = header->type;
                    if (tag == blockType) {
                        outPtr = reinterpret_cast<const T*>(buffer + offset);
                        outCount = (header->raw & 0xffffff) / sizeof(T);
                        return;
                    }
                    if (tag == 0xff) {
                        break;
                    }
                    offset += header->raw & 0xffffff;
                }
            }
        }
        outPtr = 0;
        outCount = 0;
    }
};

struct ModIndexData {
    uint32_t modID;
    uint8_t index;
    uint8_t rank;
    uint8_t optional;
    uint8_t pad;
};

struct ExamineMenuModMatchInner {
    BGSMod::Attachment::Mod* mod;
    uint8_t* rankPtr;
    bool* foundPtr;
};

struct ExamineMenuModMatchOuter {
    bool* skipLoosePtr;
    ExamineMenuModMatchInner* inner;
};

struct ExamineMenuModMatchLambda {
    ExamineMenuModMatchOuter* outer;

    BSContainer::ForEachResult operator()(BGSMod::Attachment::Mod* mod, const ModIndexData& data) const {
        ExamineMenuModMatchOuter* o = outer;
        if (data.optional == 0) {
            if (*o->skipLoosePtr && ((uint8_t)(mod->flags >> 7) & 1)) {
                return BSContainer::Continue;
            }
            ExamineMenuModMatchInner* inner = o->inner;
            if (mod == inner->mod && *inner->rankPtr == data.rank) {
                *inner->foundPtr = true;
            }
            return (*inner->foundPtr == 0) ? BSContainer::Continue : BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int id);

    void ForEachModIndexData(const ExamineMenuModMatchLambda& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// src: PC_PDB_2019 0x140b2cfd0
void BGSObjectInstanceExtra::ForEachModIndexData(const ExamineMenuModMatchLambda& arFunctor) const {
    if (!pValues) {
        return;
    }

    const ModIndexData* entries = 0;
    uint32_t count = 0;
    pValues->GetBlock<ModIndexData>(0, entries, count);
    for (uint32_t i = 0; i < count; ++i) {
        BGSMod::Attachment::Mod* mod = GetModFromID(entries[i].modID);
        if (mod) {
            if (arFunctor(mod, entries[i]) == BSContainer::Stop) {
                break;
            }
        }
    }
}
}   // namespace f4m_140b2cfd0

// @f4 0x140b2d0c0
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_ba38413a9c03c741dc0d2effb6e64281> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2d0d0 {
// src: PC_PDB_2019 0x140b2d0d0 (BGSObjectInstanceExtra::ForEachModIndexData<lambda>, Game/Interface/Menus/ExamineMenu.cpp)
// Finds the mod-index chunk of the instance data buffer and hands each entry to the functor until it says stop.

// src: PC_PDB_2019 (BSDataBufferHeapAllocator)
struct BSDataBufferHeapAllocator
{
    char* pBuffer;          // 00
    uint32_t uiHeaderOffset;  // 08: the chunk headers start here
};

// One chunk header of a data buffer: bits 0-23 the chunk size, byte 3 the chunk type (0xff ends the list).
union BSDataBufferChunkHeader
{
    uint32_t uiValue;
    struct
    {
        unsigned char ucSize[3];
        unsigned char ucType;
    };
};

// src: PC_PDB_2019 (BSTDataBuffer<N, Allocator>): a block of up to N typed chunks, described by 4-byte headers
// (bits 0-23 size, bits 24-31 type; type 0xff ends the list).
template <unsigned int N, class Allocator>
class BSTDataBuffer : public Allocator
{
public:
    // The entries of the chunk of the given type (none when the buffer has no such chunk).
    template <class T>
    struct ChunkView
    {
        ChunkView(const T* apData, uint32_t auiCount) : pData(apData), uiCount(auiCount) {}

        const T* pData;
        uint32_t uiCount;
    };

    template <class T>
    ChunkView<T> GetChunk(unsigned char aucType) const
    {
        const BSDataBufferChunkHeader* pHeader;
        if (this->pBuffer && (pHeader = (const BSDataBufferChunkHeader*)(this->pBuffer + this->uiHeaderOffset)) != 0)
        {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < N; ++i, ++pHeader)
            {
                unsigned char ucType = pHeader->ucType;
                if (ucType == aucType)
                    return ChunkView<T>((const T*)(this->pBuffer + uiOffset), (pHeader->uiValue & 0xffffff) / sizeof(T));
                if (ucType == 0xff)
                    break;
                uiOffset += pHeader->uiValue & 0xffffff;
            }
        }
        return ChunkView<T>(0, 0);
    }
};

// src: PC_PDB_2019 (BGSMod::Attachment::Mod index data, 8 bytes)
struct ModIndexData
{
    uint32_t uiModFormID;   // 00
    uint32_t uiFlags;       // 04
};

// The ExamineMenu lambda: its operator() is lambda_ba38413a_op_call.
struct ExamineModFunctor140b2d0d0;
int lambda_ba38413a_op_call(const ExamineModFunctor140b2d0d0* functor, const ModIndexData* data);

struct ExamineModFunctor140b2d0d0
{
    int operator()(const ModIndexData* data) const { return lambda_ba38413a_op_call(this, data); }
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    template <class F>
    void ForEachModIndexData(const F& arFunctor) const;

    char unk00[0x18];
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;   // 18
    unsigned short usItemIndex;                                    // 20
};

template <class F>
void BGSObjectInstanceExtra::ForEachModIndexData(const F& arFunctor) const
{
    if (pValues)
    {
        BSTDataBuffer<1, BSDataBufferHeapAllocator>::ChunkView<ModIndexData> mods = pValues->GetChunk<ModIndexData>(0);
        for (uint32_t i = 0; i < mods.uiCount; ++i)
        {
            if (!arFunctor(&mods.pData[i]))
                break;
        }
    }
}

template void BGSObjectInstanceExtra::ForEachModIndexData<ExamineModFunctor140b2d0d0>(const ExamineModFunctor140b2d0d0&) const;
}   // namespace f4m_140b2d0d0

// @f4 0x140b2d170
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_bd8d838d74398d9efb50479f79e3c1da> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2d180 {
struct RecordTable_140b2d180 {
    uint8_t* payload;    
    uint32_t length;     
    uint32_t unk0c;      
};

struct TableEntry_140b2d180 {
    uint32_t formId;     
    uint16_t unk04;      
    uint8_t flag;        
    uint8_t unk07;       
};

struct Record_140b2d180 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint32_t flags;      
    uint32_t unk14;      
};

struct Result_140b2d180 {
    void* unk00;         
    void* unk08;         
    void* unk10;         
    void* unk18;         
    void* unk20;         
    void* unk28;         
    void* unk30;         
    void* unk38;         
    void* unk40;         
    void* unk48;         
    void* boundObject;   
};

struct FlagOwner_140b2d180 {
    uint8_t flag;        
};

struct Context_140b2d180 {
    FlagOwner_140b2d180* unk00;  
    void** unk08;                
};

struct TableOwner_140b2d180 {
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    RecordTable_140b2d180* table;    
};

void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);
Result_140b2d180* BGSConstructibleObject_FindRecipe(Record_140b2d180* record);
void BGSTypedFormValuePair_ForEachPair(void** local, void* bound);

void BGSObjectInstanceExtra_ForEachModIndexData_9(TableOwner_140b2d180* owner, Context_140b2d180** contextPtr)
{
    RecordTable_140b2d180* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2d180* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2d180*)(payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_140b2d180* entry = &entries[index];
        Record_140b2d180* record = (Record_140b2d180*)BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record == 0)
            continue;
        Context_140b2d180* context = *contextPtr;
        if (entry->flag != 0)
            continue;
        if (context->unk00->flag != 0 && ((uint8_t)(record->flags >> 7) & 1) != 0)
            continue;
        void** slot = context->unk08;
        Result_140b2d180* __restrict result = BGSConstructibleObject_FindRecipe(record);
        if (result == 0)
            continue;
        void* local = *slot;
        void* bound = result->boundObject;
        BGSTypedFormValuePair_ForEachPair(&local, bound);
    }
}
}   // namespace f4m_140b2d180

// @f4 0x140b2d270
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_dd739411b085a9537e7d03e4ee94589f> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2d280 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable_140b2d280 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140b2d280 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140b2d280 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140b2d280* table;   
};

int lambda_7d3cd080_op_call(void* context, void* record, TableEntry_140b2d280* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_6(void* object, void* contextPtr)
{
    TableOwner_140b2d280* owner = (TableOwner_140b2d280*)object;
    void** context = (void**)contextPtr;
    RecordTable_140b2d280* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2d280* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2d280*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140b2d280* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (lambda_7d3cd080_op_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140b2d280

// @f4 0x140b2d340
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_e785bbf9323072bdfd71afa82df7e83f> >   bgsobjectinstanceextra.h:144
namespace f4m_140b2d350 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct Holder
{
    uint8_t unk_00[0x18];
    Stream* stream;
};

extern Item* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_f844683a_op_call(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void BGSObjectInstanceExtra_ForEachModIndexData_10(Holder* holder, Environment* environment)
{
    Stream* stream = holder->stream;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = BGSObjectInstanceExtra_GetModFromID(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = environment->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!lambda_f844683a_op_call(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace f4m_140b2d350

// @f4 0x140b2d430
// BGSObjectInstanceExtra::ForEachObjectModPropertyModAndRank<<lambda_f287a051e5ec2ef393699c3ac1f4e230> >   bgsobjectinstanceextra.h:200
namespace f4m_140b2d440 {
class TESBoundObject;
struct ExaminePropertyVisitor;

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* scrapHeap;
    uint8_t* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                  uint32_t capacity, uint32_t itemSize);

// src: reasoned names for the byte array and the callbacks that collect and visit mod priorities.
struct PriorityArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    PriorityArray() {
        allocator.scrapHeap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayBase_InitialReserve(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), 32, 1);
    }

    void Clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Add(uint8_t priority) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, 1);
        new (allocator.data + index) uint8_t(priority);
    }
};

struct CollectPriority {
    PriorityArray& priorities;
};

struct CollectModPriority {
    const bool& includeDisabled;
    const CollectPriority& collect;
};

struct CollectModIndex {
    const CollectModPriority& collect;
};

// src: PC_PDB_2019 0x140050bd0
namespace BGSMod {
class Container {
public:
    const void* properties;
    uint32_t propertyCount;
};

namespace Template {
class Item {
public:
    Item* GetParentItem() const;

    const TESBoundObject* object;
    const Item* parent;
    Container properties;
};
}

namespace Attachment {
class Mod;
}
}

// src: reasoned names for the form components and attachment data used during visitation.
struct TESFormLayout {
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const {
        return (formFlags & (1u << 7)) != 0;
    }
};

struct FullNameComponent {
    void* vtable;
    const char* name;
};

struct DescriptionComponent {
    void* vtable;
    const void* descriptionFile;
    uint32_t descriptionOffset;
};

struct ModelMaterialSwapComponent {
    void* vtable;
    const char* modelName;
    const void* modelTextures;
    const void* materialSwap;
    const void* textureRemaps;
    const void* modelData;
    const void* modelResources;
    const void* modelTags;
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
    TESFormLayout form;
    FullNameComponent fullName;
    DescriptionComponent description;
    ModelMaterialSwapComponent model;
    Container properties;
    const void* attachPoint;
    const void* attachParentSlots;
    uint32_t attachParentSlotCount;
    const void* targetKeywords;
    uint32_t targetKeywordCount;
    uint32_t includedModCount;
    uint32_t attachFlags;
    uint8_t maxRank;
    uint8_t priority;
};
}
}

// src: reasoned names for the packed mod index and its data-buffer directory.
struct ModIndex {
    uint32_t formID;
    uint8_t attachIndex;
    uint8_t rank;
    bool disabled;
    uint8_t flags;
};

struct DataBlock {
    uint32_t byteSize : 24;
    uint32_t type : 8;
};

struct ModDataBuffer {
    const uint8_t* data;
    uint32_t size;

};

struct BSExtraDataLayout {
    void* vtable;
    BSExtraDataLayout* next;
    uint16_t flags;
};

// src: PC_PDB_2019 0x140b2d440
class BGSObjectInstanceExtra : public BSExtraDataLayout {
public:
    const BGSMod::Template::Item* GetItem(const TESBoundObject& object) const;
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t formID);

    void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(const ExaminePropertyVisitor& arFunctor, const TESBoundObject* apObject,
                      bool abInOpOrder) const;

    template <class Visitor>
    void ForEachModIndexData(const Visitor& visit) const;

    template <class Visitor>
    void ForEachMod(const Visitor& visit, bool activeOnly) const;

    const ModDataBuffer* pValues;
    uint16_t usItemIndex;
};

struct ExaminePropertyVisitor;

// src: reasoned names for the operation filter and the property visitation state.
enum PropertyFilter {
    kSet,
    kAdd,
    kMultiply,
    kAll
};

struct PropertyVisitor {
    const PropertyFilter& filter;
    bool& foundAdd;
    bool& foundMultiply;
    const ExaminePropertyVisitor& visitor;
    const BGSMod::Attachment::Mod*& currentMod;
    uint8_t& currentRank;
};

void BGSObjectInstanceExtra_ForEachModIndexData_3(const BGSObjectInstanceExtra* instance, const CollectModIndex& collect);
void BGSMod_Container_ForEachPropertyMod(const BGSMod::Container* properties, const PropertyVisitor& visit);

// src: PC_PDB_2019 0x140b2d440
void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(const ExaminePropertyVisitor& arFunctor,
                                            const TESBoundObject* apObject, bool abInOpOrder) const {
    if (!this->pValues && this->usItemIndex == 0xffff) {
        return;
    }

    const BGSMod::Attachment::Mod* pcurrentmod = nullptr;
    bool bfoundadd = false;
    bool bfoundmul = false;
    PropertyFilter efilter = abInOpOrder ? kSet : kAll;
    uint8_t ccurrentrank = 1;
    PropertyVisitor propvisitor = {efilter, bfoundadd, bfoundmul, arFunctor, pcurrentmod, ccurrentrank};

    PriorityArray priorityA;
    priorityA.Add(0);
    if (abInOpOrder) {
        bool includeDisabled = true;
        const CollectPriority collect = {priorityA};
        const CollectModPriority collectMods = {includeDisabled, collect};
        const CollectModIndex visitMods = {collectMods};
        BGSObjectInstanceExtra_ForEachModIndexData_3(this, visitMods);
    }

    for (uint32_t priorityIndex = 0; priorityIndex < priorityA.base.size;) {
        uint8_t cpri = priorityA.allocator.data[priorityIndex++];
        efilter = abInOpOrder ? kSet : kAll;
        uint32_t pass = 0;
        do {
            if (apObject && cpri == 0) {
                for (const BGSMod::Template::Item* item = this->GetItem(*apObject); item;
                     item = item->GetParentItem()) {
                    BGSMod_Container_ForEachPropertyMod(&item->properties, propvisitor);
                }
            }

            ForEachMod([&abInOpOrder, &cpri, &pcurrentmod, &ccurrentrank, &propvisitor](
                                   const BGSMod::Attachment::Mod* mod, uint8_t rank) {
                if (!abInOpOrder || mod->priority == cpri) {
                    pcurrentmod = mod;
                    ccurrentrank = rank;
                    BGSMod_Container_ForEachPropertyMod(&mod->properties, propvisitor);
                    pcurrentmod = nullptr;
                    ccurrentrank = 1;
                }
            }, false);

            if (!abInOpOrder) {
                break;
            }
            ++pass;
            if (pass == 1) {
                if (!bfoundadd) {
                    pass = 2;
                } else {
                    efilter = kAdd;
                    continue;
                }
            }
            if (pass == 2) {
                if (!bfoundmul) {
                    break;
                }
                efilter = kMultiply;
            }
        } while (pass < 3);
    }
    priorityA.Clear();
    BSTArrayBase_dtor(&priorityA.base);
}

// src: reasoned names for the mod index traversal and its enabled-mod filter.
template <class Visitor>
void BGSObjectInstanceExtra::ForEachModIndexData(const Visitor& visit) const {
    if (!pValues) {
        return;
    }
    const uint8_t* data = pValues->data;
    if (!data) {
        return;
    }
    const DataBlock* block = reinterpret_cast<const DataBlock*>(data + pValues->size);
    if (!block) {
        return;
    }

    uint32_t offset = 0;
    uint32_t blockIndex = 0;
    do {
        const uint8_t type = static_cast<uint8_t>(block->type);
        if (type == 0) {
            const ModIndex* entries = reinterpret_cast<const ModIndex*>(data + offset);
            uint32_t count = block->byteSize / sizeof(ModIndex);
            for (uint32_t index = 0; index < count; ++index) {
                visit(entries[index]);
            }
            return;
        }
        if (type == 0xff) {
            return;
        }
        ++blockIndex;
        offset += (block++)->byteSize;
    } while (blockIndex < 1);
}

template <class Visitor>
void BGSObjectInstanceExtra::ForEachMod(const Visitor& visit, bool activeOnly) const {
    const auto visitIndex = [&activeOnly, &visit](const ModIndex& entry) {
        BGSMod::Attachment::Mod* mod = BGSObjectInstanceExtra::GetModFromID(entry.formID);
        if (mod && !entry.disabled && (!activeOnly || !mod->form.IsDeleted())) {
            visit(mod, entry.rank);
        }
    };
    ForEachModIndexData([&visitIndex](const ModIndex& entry) { visitIndex(entry); });
}
}   // namespace f4m_140b2d440

// @f4 0x140b2d7c0
// BGSTypedFormValuePair::ForEachPair<ExamineMenu::ComponentBuilderFunctor>   tesform.h:1571
namespace f4m_140b2d7d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b2d7d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BGSComponent;

// src: PC_PDB_2019 0x140344ce0
class TESObjectMISC {
public:
    uint8_t GetDisplayIndex(BGSComponent* component);
};

// A form and the value paired with it.
struct Unknown140b2d7d0Pair {
    TESForm* form;
    uint32_t value;
};

// A position in a BSTArray.
template <class T>
class Unknown140b2d7d0Iterator {
public:
    explicit Unknown140b2d7d0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b2d7d0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b2d7d0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.
template <class T>
class Unknown140b2d7d0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140b2d7d0Iterator<T> begin() const
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return Unknown140b2d7d0Iterator<T>(first);
    }
    Unknown140b2d7d0Iterator<T> end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return Unknown140b2d7d0Iterator<T>(last);
    }
};

// A component and its display index.
struct Unknown140b2d7d0Entry {
    BGSComponent* component;
    uint8_t displayIndex;
};


// Collects the components of a pair list with their display indices.
struct Unknown140b2d7d0Builder {
    mutable Unknown140b2d7d0Array<Unknown140b2d7d0Entry> components;
    TESObjectMISC* item;
    mutable uint32_t changed;
};

// BGSTypedFormValuePair::ForEachPair<ExamineMenu::ComponentBuilderFunctor>  src: PC_PDB_2019 0x140b2d7d0
// Calls the functor on every pair of the list: adds each component with its display index.
void BGSTypedFormValuePair_ForEachPair_2(const Unknown140b2d7d0Builder& func, const Unknown140b2d7d0Array<Unknown140b2d7d0Pair>* pairs)
{
    if (pairs) {
        for (auto& pair : *pairs) {
            TESForm* form = pair.form;
            if (form->cFormType == 8) {
                BGSComponent* component = reinterpret_cast<BGSComponent*>(form);
                uint8_t displayIndex = func.item->GetDisplayIndex(component);
                Unknown140b2d7d0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &func.components;
                uint32_t index = func.components.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), func.components.capacity, sizeof(Unknown140b2d7d0Entry));
                functor.vtable = DAT_142c496c8;
                if (index != (uint32_t)-1) {
                    Unknown140b2d7d0Entry* slot = static_cast<Unknown140b2d7d0Entry*>(func.components.data) + index;
                    if (slot) {
                        slot->component = component;
                        slot->displayIndex = displayIndex;
                    }
                }
                if (!func.changed) {
                    func.changed = 1;
                }
            }
        }
    }
}
}   // namespace f4m_140b2d7d0

// @f4 0x140b2d8c0
// BGSTypedFormValuePair::ForEachPair<<lambda_3b70e8c37966be0bf91ce622995c17bf> >   tesform.h:1571
namespace f4m_140b2d8d0 {
struct Entry
{
    void* value;
    uint8_t unknown008[8];
};

struct EntryArray
{
    Entry* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Container
{
    void* object;
};

extern "C" void WorkbenchMenuBase_QueueCraftingComponent(void* object, void* value);

void BGSTypedFormValuePair_ForEachPair_3(Container* container, const EntryArray* entries)
{
    if (entries)
    {
        Entry* begin = entries->count == 0 ? 0 : entries->data;
        Entry* end = entries->count == 0 ? 0 : entries->data + entries->count;
        for (Entry* entry = begin; entry != end; ++entry)
            WorkbenchMenuBase_QueueCraftingComponent(container->object, entry->value);
    }
}
}   // namespace f4m_140b2d8d0

// @f4 0x140b2d920
// BGSTypedFormValuePair::ForEachPair<<lambda_3e5ceb78fa7dc9d54de231a5f332dd27> >   tesform.h:1571
namespace f4m_140b2d930 {
extern "C" int lambda_3e5ceb78_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_4(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_3e5ceb78_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2d930

// @f4 0x140b2d990
// BGSTypedFormValuePair::ForEachPair<<lambda_5ebabcdff3c73801d9e6f0f7cf481b40> >   tesform.h:1571
namespace f4m_140b2d9a0 {
extern "C" int lambda_5ebabcdf_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_5(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_5ebabcdf_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2d9a0

// @f4 0x140b2da00
// BGSTypedFormValuePair::ForEachPair<<lambda_702ac5f0552365edf1df6e2139f0a311> >   tesform.h:1571
namespace f4m_140b2da10 {
extern "C" int lambda_702ac5f0_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_6(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_702ac5f0_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2da10

// @f4 0x140b2da70
// BGSTypedFormValuePair::ForEachPair<<lambda_9c81b566c98445cdbd83065ce5bf7cd5> >   tesform.h:1571
namespace f4m_140b2da80 {
extern "C" int lambda_9c81b566_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_7(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_9c81b566_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2da80

// @f4 0x140b2dae0
// BGSTypedFormValuePair::ForEachPair<<lambda_a53904bf36f58ee2e3a05f6d6e838a85> >   tesform.h:1571
namespace f4m_140b2daf0 {
extern "C" int lambda_a53904bf_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_8(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_a53904bf_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2daf0

// @f4 0x140b2db50
// BGSTypedFormValuePair::ForEachPair<<lambda_b0fc7712fb52f8e7abb5a621b09401fb> >   tesform.h:1571
namespace f4m_140b2db60 {
extern "C" int lambda_b0fc7712_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_9(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_b0fc7712_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2db60

// @f4 0x140b2dbc0
// BGSTypedFormValuePair::ForEachPair<<lambda_c6aa93963368dd9dc0f3a4cf2be096bd> >   tesform.h:1571
namespace f4m_140b2dbd0 {
class Unknown140b2dbd0Key;

// A key and how many of it.
struct Unknown140b2dbd0Entry {
    Unknown140b2dbd0Entry(Unknown140b2dbd0Key* key, uint32_t count) : key(key), count(count) {}

    Unknown140b2dbd0Key* key;
    uint32_t count;
};

// A position in an array of entries.
struct Unknown140b2dbd0Iterator {
    explicit Unknown140b2dbd0Iterator(Unknown140b2dbd0Entry* item) : item(item) {}
    Unknown140b2dbd0Entry*& Get() { return item; }
    Unknown140b2dbd0Entry& operator*() const { return *item; }
    Unknown140b2dbd0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b2dbd0Iterator& other) const { return item != other.item; }

    Unknown140b2dbd0Entry* item;
};

// A BSTArray<Unknown140b2dbd0Entry> on the heap allocator.
struct Unknown140b2dbd0Array {
    Unknown140b2dbd0Iterator begin() const
    {
        Unknown140b2dbd0Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown140b2dbd0Entry*>(allocator.data);
        }
        return Unknown140b2dbd0Iterator(first);
    }
    Unknown140b2dbd0Iterator end() const
    {
        Unknown140b2dbd0Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140b2dbd0Entry*>(allocator.data) + base.size;
        }
        return Unknown140b2dbd0Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b2dbd0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<Unknown140b2dbd0Entry>.
struct Unknown140b2dbd0ScrapArray {
    Unknown140b2dbd0Entry* Data() const { return static_cast<Unknown140b2dbd0Entry*>(allocator.data); }
    Unknown140b2dbd0Iterator begin() const
    {
        Unknown140b2dbd0Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown140b2dbd0Iterator(first);
    }
    Unknown140b2dbd0Iterator end() const
    {
        Unknown140b2dbd0Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140b2dbd0Iterator(last);
    }

    void Push(Unknown140b2dbd0Key* key, uint32_t count)
    {
        Unknown140b2dbd0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b2dbd0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140b2dbd0Entry(key, count);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Holds the totals.
struct Unknown140b2dbd0Totals {
    Unknown140b2dbd0ScrapArray* entries;
};

struct Unknown140b2dbd0 {
    void BGSTypedFormValuePair_ForEachPair_10(const Unknown140b2dbd0Array* source);

    Unknown140b2dbd0Totals* totals;
};

// Adds every entry of source with a key and a non-zero count to the totals: to the key's total, or as a new entry
// when the key has none yet.
void Unknown140b2dbd0::BGSTypedFormValuePair_ForEachPair_10(const Unknown140b2dbd0Array* source)
{
    if (source) {
        for (auto& entry : *source) {
            Unknown140b2dbd0Key* key = entry.key;
            uint32_t count = entry.count;
            Unknown140b2dbd0Totals* totals = this->totals;
            if (key && count) {
                bool add = true;
                for (auto& total : *totals->entries) {
                    if (total.key == key) {
                        total.count += count;
                        add = false;
                    }
                }
                if (add) {
                    totals->entries->Push(key, count);
                }
            }
        }
    }
}
}   // namespace f4m_140b2dbd0

// @f4 0x140b2dd70
// BGSTypedFormValuePair::ForEachPair<<lambda_da73b2bccb68fba2c2745486f68491b0> >   tesform.h:1571
namespace f4m_140b2dd80 {
extern "C" int lambda_da73b2bc_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_11(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_da73b2bc_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2dd80

// @f4 0x140b2dde0
// BGSTypedFormValuePair::ForEachPair<<lambda_e475e2b74d475665d07d3ddc33e0a023> >   tesform.h:1571
namespace f4m_140b2ddf0 {
class Unknown140b2ddf0Key;

// A key and how many of it.
struct Unknown140b2ddf0Entry {
    Unknown140b2ddf0Entry(Unknown140b2ddf0Key* key, uint32_t count) : key(key), count(count) {}

    Unknown140b2ddf0Key* key;
    uint32_t count;
};

// A position in an array of entries.
struct Unknown140b2ddf0Iterator {
    explicit Unknown140b2ddf0Iterator(Unknown140b2ddf0Entry* item) : item(item) {}
    Unknown140b2ddf0Entry*& Get() { return item; }
    Unknown140b2ddf0Entry& operator*() const { return *item; }
    Unknown140b2ddf0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b2ddf0Iterator& other) const { return item != other.item; }

    Unknown140b2ddf0Entry* item;
};

// A BSTArray<Unknown140b2ddf0Entry> on the heap allocator.
struct Unknown140b2ddf0Array {
    Unknown140b2ddf0Iterator begin() const
    {
        Unknown140b2ddf0Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown140b2ddf0Entry*>(allocator.data);
        }
        return Unknown140b2ddf0Iterator(first);
    }
    Unknown140b2ddf0Iterator end() const
    {
        Unknown140b2ddf0Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140b2ddf0Entry*>(allocator.data) + base.size;
        }
        return Unknown140b2ddf0Iterator(last);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b2ddf0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<Unknown140b2ddf0Entry>.
struct Unknown140b2ddf0ScrapArray {
    Unknown140b2ddf0Entry* Data() const { return static_cast<Unknown140b2ddf0Entry*>(allocator.data); }
    Unknown140b2ddf0Iterator begin() const
    {
        Unknown140b2ddf0Entry* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown140b2ddf0Iterator(first);
    }
    Unknown140b2ddf0Iterator end() const
    {
        Unknown140b2ddf0Entry* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140b2ddf0Iterator(last);
    }

    void Push(Unknown140b2ddf0Key* key, uint32_t count)
    {
        Unknown140b2ddf0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140b2ddf0Entry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140b2ddf0Entry(key, count);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Holds the totals.
struct Unknown140b2ddf0Totals {
    Unknown140b2ddf0ScrapArray* entries;
};

struct Unknown140b2ddf0 {
    void BGSTypedFormValuePair_ForEachPair(const Unknown140b2ddf0Array* source);

    Unknown140b2ddf0Totals* totals;
};

// Adds every entry of source with a key and a non-zero count to the totals: to the key's total, or as a new entry
// when the key has none yet.
void Unknown140b2ddf0::BGSTypedFormValuePair_ForEachPair(const Unknown140b2ddf0Array* source)
{
    if (source) {
        for (auto& entry : *source) {
            Unknown140b2ddf0Key* key = entry.key;
            uint32_t count = entry.count;
            Unknown140b2ddf0Totals* totals = this->totals;
            if (key && count) {
                bool add = true;
                for (auto& total : *totals->entries) {
                    if (total.key == key) {
                        total.count += count;
                        add = false;
                    }
                }
                if (add) {
                    totals->entries->Push(key, count);
                }
            }
        }
    }
}
}   // namespace f4m_140b2ddf0

// @f4 0x140b2df30
// BGSTypedFormValuePair::ForEachPair<<lambda_ee5c3f3a072bf1ad020746a6838daccb> >   tesform.h:1571
namespace f4m_140b2df40 {
extern "C" int lambda_ee5c3f3a_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_12(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_ee5c3f3a_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b2df40

// @f4 0x140b2dfa0
// BGSMod::Container::ForEachPropertyMod<<lambda_220f705aa1db4bb0469674c43f829514> >   bgsmod_container.h:312
namespace f4m_140b2dfb0 {
// addr: 0x140b2dfb0
// src: reasoned, PC_PDB_2019 0x140b2dfb0
// BGSMod::Container::ForEachPropertyMod, instantiated for an examine-menu lambda


namespace BSContainer
{
    enum ForEachResult_140b2dfb0
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSDataBufferHeapAllocator;

template <int N, class Allocator>
class BSTDataBuffer_140b2dfb0
{
public:
    void* data;             // 0x00
    uint32_t uiCapacity;    // 0x08
    uint32_t uiUnknown;     // 0x0c
};

namespace BGSMod
{
    namespace Property
    {
        class Mod_140b2dfb0
        {
        public:
            uint64_t uiData0;       // 0x00
            uint32_t uiTarget : 11; // 0x08
            uint32_t uiType : 2;
            uint32_t uiRest : 19;
            uint32_t uiData1;       // 0x0c
        };
    }

    struct ChunkHeader_140b2dfb0
    {
        uint32_t uiSize : 24;
        uint32_t ucType : 8;
    };
}

BSContainer::ForEachResult_140b2dfb0 lambda_f287a051_op_call(void* apOwner, void* apItem, const BGSMod::Property::Mod_140b2dfb0& arMod, bool abFlag);

namespace BGSMod
{
    class ExamineModFunctor_140b2dfb0
    {
    public:
        const uint32_t* pFilter;    // 0x00
        bool* pbFoundFirst;         // 0x08
        bool* pbFoundSecond;        // 0x10
        void* pOwner;               // 0x18
        void** ppItem;              // 0x20
        const bool* pbFlag;         // 0x28

        BSContainer::ForEachResult_140b2dfb0 operator()(const Property::Mod_140b2dfb0& arMod) const
        {
            BSContainer::ForEachResult_140b2dfb0 eResult = BSContainer::kContinue;
            if (*pFilter != 3)
            {
                if (arMod.uiType == 1)
                    *pbFoundFirst = true;
                else if (arMod.uiType == 2)
                    *pbFoundSecond = true;
            }
            if (*pFilter == 3 || arMod.uiType == *pFilter)
                eResult = lambda_f287a051_op_call(pOwner, *ppItem, arMod, *pbFlag);
            return eResult;
        }
    };

    class Container : public BSTDataBuffer_140b2dfb0<2, BSDataBufferHeapAllocator>
    {
    public:
        BSContainer::ForEachResult_140b2dfb0 BGSMod_Container_ForEachPropertyMod(const ExamineModFunctor_140b2dfb0& arFunctor) const;

        void GetChunk(uint32_t auiType, const void*& arpData, uint32_t& auiCount) const
        {
            if (data)
            {
                const char* pData = static_cast<const char*>(data);
                const ChunkHeader_140b2dfb0* pHeader = reinterpret_cast<const ChunkHeader_140b2dfb0*>(pData + uiCapacity);
                if (pHeader)
                {
                    uint32_t uiOffset = 0;
                    for (uint32_t i = 0; i < 2; ++i)
                    {
                        if (pHeader->ucType == auiType)
                        {
                            arpData = pData + uiOffset;
                            auiCount = (*reinterpret_cast<const uint32_t*>(pHeader) >> 4) & 0xFFFFF;
                            return;
                        }
                        if (pHeader->ucType == 0xFF)
                            break;
                        uiOffset += pHeader->uiSize;
                        ++pHeader;
                    }
                }
            }
            arpData = 0;
            auiCount = 0;
        }
    };
}

BSContainer::ForEachResult_140b2dfb0 BGSMod::Container::BGSMod_Container_ForEachPropertyMod(const ExamineModFunctor_140b2dfb0& arFunctor) const
{
    const void* pData;
    uint32_t uiModCount;
    GetChunk(1, pData, uiModCount);
    const Property::Mod_140b2dfb0* pMods = static_cast<const Property::Mod_140b2dfb0*>(pData);
    BSContainer::ForEachResult_140b2dfb0 eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < uiModCount; ++i)
        eResult = arFunctor(pMods[i]);
    return eResult;
}
}   // namespace f4m_140b2dfb0

// @f4 0x140b2e0f0
// BGSInventoryItem::ForEachStack<<lambda_10867f621094f8af94e58294f4e9cf6b> >   bgsinventoryitem.h:265
namespace f4m_140b2e100 {
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    uint32_t uiWriter;
    volatile uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();
    void* pHead;
    void* pTail;
    void* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return BaseList.GetExtraData(aucType);
    }
    uint64_t uiRefCount;
    BaseExtraList BaseList;            // +0x08
    mutable BSReadWriteLock ExtraRWLock;   // +0x20
};

namespace InventoryInterface
{
    class Handle
    {
    public:
        Handle& operator=(const unsigned int& auiID) throw();
        unsigned int uiID;
    };
}

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint64_t uiRefCount;
        uint64_t uiCount;
        Stack* pNextStack;              // +0x10
        ExtraDataList* pExtra;          // +0x18
    };

    template <class F> BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
    void* pObject;
    Stack* pStackData;                  // +0x08
};

struct ItemOwner
{
    char pad000[0x3f0];
    InventoryInterface::Handle kHandle;   // +0x3f0
    uint32_t uiStackIndex;                // +0x3f4
};

// The lambda: finds the stack whose extra data of type 0x35 differs from the captured one.
struct FindStackLambda
{
    BSExtraData* const& rpExtra;
    ItemOwner* pOwner;
    const unsigned int& ruiHandleID;
    uint32_t& ruiIndex;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        ExtraDataList* pExtra = arStack.pExtra;
        if (pExtra)
        {
            BSExtraData* pData = pExtra->GetByType(0x35);
            if (pData && rpExtra && !rpExtra->Compare(pData))
            {
                pOwner->kHandle = ruiHandleID;
                pOwner->uiStackIndex = ruiIndex;
                eResult = BSContainer::kStop;
            }
        }
        ++ruiIndex;
        return eResult;
    }
};

template <class F> BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const F& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    Stack* pStack = pStackData;
    do
    {
        if (!pStack)
            break;
        eResult = arFunctor(*pStack);
        pStack = pStack->pNextStack;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}

// src: PC_PDB_2019 0x140b2e100
template BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindStackLambda>(const FindStackLambda&) const;
}   // namespace f4m_140b2e100

// @f4 0x140b2e1d0
// BGSInventoryItem::ForEachStack<<lambda_111f1ee1aa34107b81da8c497c7e1176> >   bgsinventoryitem.h:265
namespace f4m_140b2e1e0 {
struct Node_140b2e1e0
{
    uint8_t pad00[0x10];
    Node_140b2e1e0* next;   // 0x10
    uint8_t pad18[0xc];
    uint32_t flags;         // 0x24
};

struct List_140b2e1e0
{
    uint8_t pad00[8];
    Node_140b2e1e0* head;   // 0x08
};

struct Table_140b2e1e0
{
    uint8_t pad00[8];
    uint32_t flags;         // 0x08
    uint8_t pad0c[4];
    uint16_t inlineData[4]; // 0x10
    uint32_t count;         // 0x18
    uint16_t* data() { return (flags & 0x80000000) ? inlineData : *(uint16_t**)&inlineData; }
};

struct Ctx_140b2e1e0
{
    Table_140b2e1e0* table; // 0x00
    uint32_t* index;        // 0x08
    uint32_t* current;      // 0x10
    uint32_t** out;         // 0x18
};

int BGSInventoryItem_ForEachStack(List_140b2e1e0* self, Ctx_140b2e1e0* ctx)
{
    Node_140b2e1e0* node = self->head;
    int result = 1;
    do
    {
        if (!node)
            break;
        result = 1;
        uint16_t* data = ctx->table->data();
        uint32_t cur = *ctx->current;
        if (data[*ctx->index] == cur)
        {
            if ((node->flags & 7) == 0)
            {
                **ctx->out = cur;
                result = 0;
            }
            ++*ctx->index;
            if (result == 1 && *ctx->index == ctx->table->count)
                result = 0;
        }
        ++*ctx->current;
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140b2e1e0

// @f4 0x140b2e5d0
// BSTGlobalEvent::Notify<ShowingFeaturedItemVaultBoyEvent>   bstglobalevent.h:86
namespace f4m_140b2e5e0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61ba0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61ed0;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a61ba0)
        DAT_145a61ba0 = BSTGlobalEvent_EventSource_ctor(&DAT_145a61ed0, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a61ba0->part, item);
}
}   // namespace f4m_140b2e5e0

// @f4 0x140b2e630
// QuickSort<WorkbenchMenuBase::ModChoiceData,<lambda_72e8bcd3f2faee638d84e855b2ad6856>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140b2e640 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140b2e640

// @f4 0x140b2e700
// SortedInsert<BSTTuple<NiAVObject *,BGSKeyword const *>,<lambda_415acfef71ccdfcaa84178c3b9b9267e>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140b2e710 {
extern "C" int32_t FindFirstGreaterEqualSorted_f(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void BSTArray_Insert(void* self, uint32_t index, void* value);

extern "C" int32_t SortedInsert_f(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FindFirstGreaterEqualSorted_f(self, param_rdx, param_r8, &local);
    if (index != -1) {
        BSTArray_Insert(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace f4m_140b2e710

// @f4 0x140b2e770
// InventoryUserUIInterface::UpdateInventory_Full<<lambda_bf11cf91709535ee2ea95b273924fc17>,InventoryUserUIUtils::ItemSorter>   inventoryuseruiinterface.h:179
namespace f4m_140b2e780 {
struct EntryOwner;
struct EntryData;
struct EntryState
{
    uint64_t baseState[15];
    bool initialized;

    void InventoryUserUIInterface_UpdateInventory_Full(EntryOwner* owner, const EntryData* data);
};

void InventoryUserUIInterface_ClearEntries(EntryState* entry, EntryOwner* owner, const EntryData* data);
void InventoryUserUIInterface_AddEntries(EntryState* entry, EntryOwner* owner, const EntryData* data);

void EntryState::InventoryUserUIInterface_UpdateInventory_Full(EntryOwner* owner, const EntryData* data)
{
    InventoryUserUIInterface_ClearEntries(this, owner, data);
    InventoryUserUIInterface_AddEntries(this, owner, data);
    initialized = false;
}
}   // namespace f4m_140b2e780

// @f4 0x140b2e7d0
// BSTArray<BGSComponent *,BSTArrayHeapAllocator>::BSTArray<BGSComponent *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b2e7e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b2e7e0

// @f4 0x140b2e7f0
// BSTArray<BSTTuple<BGSComponent *,unsigned char>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BGSComponent *,unsigned char>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b2e800 {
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
}   // namespace f4m_140b2e800

// @f4 0x140b2e810
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b2e820 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b2e820

// @f4 0x140b2e830
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<TESForm *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b2e840 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b2e840

// @f4 0x140b2e930
// BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>::BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>   bsttuple.h:31
namespace f4m_140b2e940 {
void BSStringT_Set(char*, char*, uint32_t);
void ExamineMenu_PropertyModInfo_ctor(char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTTuple_ctor_2(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg0) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    BSStringT_Set(arg0, value2, 0);
    ExamineMenu_PropertyModInfo_ctor((arg0 + 0x10), (arg1 + 0x10));
    return arg0;
}
}   // namespace f4m_140b2e940

// @f4 0x140b2e980
// BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>::BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>   bsttuple.h:29
namespace f4m_140b2e990 {
extern "C" char DAT_142c4bb83;

class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT
{
public:
    BSStringT() : m_data(0), m_size(0) {}
    BSStringT(const char* apText) : m_data(0), m_size(0) { Set(apText, 0); }

    bool Set(const char* apText, unsigned long long auiLength);

    unsigned long long m_data;              // +0x00
    unsigned int m_size;                    // +0x08
};

namespace ExamineMenu
{
struct PropertyModInfo
{
    BSStringT<char, -1, DynamicMemoryManagementPol> m_name;     // +0x00
    BSStringT<char, -1, DynamicMemoryManagementPol> m_value;    // +0x10
    int m_first;                            // +0x20
    float m_second;                         // +0x24
    float m_third;                          // +0x28
    bool m_flag;                            // +0x2c

    PropertyModInfo()
        : m_name(&DAT_142c4bb83)
        , m_value(&DAT_142c4bb83)
        , m_first(0x7fffffff)
        , m_second(FLT_MAX)
        , m_third(FLT_MAX)
        , m_flag(false)
    {
    }
};
}

template <class A, class B>
struct BSTTuple
{
    A First;                                // +0x00
    B Second;                               // +0x10

    BSTTuple() : First(), Second() {}
};

template struct BSTTuple<BSStringT<char, -1, DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo>;
}   // namespace f4m_140b2e990

// @f4 0x140b2ea00
// BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>   bstvalueevent.h:323
namespace f4m_140b2ea10 {
extern "C" void* DAT_142d1c140[];
extern "C" uint8_t* DAT_145a61ba8;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a61f40[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_2(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_140b2ea10 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140b2ea10() : owningThread(0), lockCount(0) {}
};

struct PadBase_140b2ea10 {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase_140b2ea10() { flag = 0; }
};

struct EventSink_140b2ea10 {
    void* vtbl;
    EventSink_140b2ea10() { vtbl = DAT_142d1c140; }
};

struct EventSource_140b2ea10 : EventSink_140b2ea10, PadBase_140b2ea10 {
    uint8_t pad_mid[0x2];
    LockFields_140b2ea10 lock;
    EventSource_140b2ea10();
};

// Constructs the 7_BSTValueEventSource_VShowingFeaturedItemVaultB value event source and registers it with its manager.
// src: reasoned name
EventSource_140b2ea10::EventSource_140b2ea10()
{
    if (!DAT_145a61ba8) {
        DAT_145a61ba8 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a61f40, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink(DAT_145a61ba8 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140b2ea10

// @f4 0x140b2ea70
// TMenuFactory<ExamineMenu,&g_pExamineMenuNameA>::TMenuFactory<ExamineMenu,&g_pExamineMenuNameA>   tmenufactory.h:39
namespace f4m_140b2ea80 {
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

// Registers the ExamineMenu creator with the UI, creating the UI on first use.  src: STRING "ExamineMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "ExamineMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b2ea80

// @f4 0x140b2eb70
// ExamineMenu::ComponentBuilderFunctor::ComponentBuilderFunctor   examinemenu.h:139
namespace f4m_140b2eb80 {
void BSTArrayBase_ctor(char*);
void BSTArrayHeapAllocator_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ExamineMenu_ComponentBuilderFunctor_ctor(char* p0)
{
    BSTArrayHeapAllocator_ctor(p0);
    BSTArrayBase_ctor((p0 + 0x10));
    *reinterpret_cast<uint32_t*>((p0 + 0x20)) = 0x0;
    return p0;
}
}   // namespace f4m_140b2eb80

// @f4 0x140b2ee40
// `anonymous namespace'::MiscItemFinder::MiscItemFinder   examinemenu.cpp:655
namespace f4m_140b2ee50 {
void* BSTArrayBase_ctor(BSTArrayBase* base);
void Scaleform_RefCountImpl_AddRef(void* object);
void WorkbenchMenuBase_GenerateBestRecipe(void* a, void* b, void* c, void* d);

struct Holder_140b2ee50
{
    void* data;          
    void* items;         
    uint32_t count;      
    uint32_t unk14;      
    BSTArrayBase base;   
    void* unk20;         
    void* unk28;         
    void* unk30;         
    uint32_t unk38;      
    uint32_t unk3c;      
};

Holder_140b2ee50* MiscItemFinder_ctor(Holder_140b2ee50* self, void* a, void* b, void* c,
                                void* d, uint32_t e, void* f, void* g)
{
    self->data = 0;
    self->items = 0;
    self->count = 0;
    BSTArrayBase_ctor(&self->base);
    self->unk20 = b;
    self->unk28 = c;
    if (d != 0)
        Scaleform_RefCountImpl_AddRef(d);
    (&self->unk30)[0] = d;
    self->unk38 = e;
    self->unk3c = 0;
    WorkbenchMenuBase_GenerateBestRecipe(a, f, g, self);
    return self;
}
}   // namespace f4m_140b2ee50

// @f4 0x140b2ef00
// ExamineMenu::PropertyModInfo::PropertyModInfo
namespace f4m_140b2ef10 {
extern "C" void BSStringT_Set(void* self, const char* str, uint32_t a);
extern "C" char DAT_142c4bb83;

struct Cls_140b2ef10 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" Cls_140b2ef10* ExamineMenu_PropertyModInfo_ctor(Cls_140b2ef10* self, Cls_140b2ef10* src)
{
    Cls_140b2ef10* rsi = self;
    char* rbx = &DAT_142c4bb83;
    *reinterpret_cast<uint64_t*>(self->unk00) = 0;
    *reinterpret_cast<uint32_t*>(self->unk00 + 8) = 0;
    char* rax = *reinterpret_cast<char**>(src->unk00);
    char* rdx = rbx;
    if (rax != nullptr) {
        rdx = rax;
    }
    BSStringT_Set(rsi, rdx, 0);
    uint8_t* p = rsi->unk10;
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint32_t*>(p + 8) = 0;
    char* rax2 = *reinterpret_cast<char**>(src->unk10);
    if (rax2 != nullptr) {
        rbx = rax2;
    }
    BSStringT_Set(p, rbx, 0);
    rsi->unk20 = src->unk20;
    rsi->unk24 = src->unk24;
    rsi->unk28 = src->unk28;
    rsi->unk2c = src->unk2c;
    return rsi;
}
}   // namespace f4m_140b2ef10

// @f4 0x140b2ef90
// ExamineMenu::PropertyModInfo::PropertyModInfo   examinemenu.h:183
namespace f4m_140b2efa0 {
// String storage policy for BSStringT: the string owns the buffer it points at,
// so it is allocated and released by the string itself.
class DynamicMemoryManagementPol
{
};

// BSStringT: a counted string. The buffer pointer sits at +0x00 and the length at
// +0x08, so an empty string is a null pointer paired with a zero length.
template <typename CharT, int StrLen = -1, typename MemPolicy = DynamicMemoryManagementPol>
class BSStringT
{
public:
	bool Set(const CharT* a_str, std::uint64_t a_length);

	CharT* m_data;
	std::uint32_t m_dataSize;
};

// src: PC_PDB_2019 0x140b2efa0
class ExamineMenu
{
public:
	// One label/value row of the Examine menu's list of modifier properties.
	class PropertyModInfo
	{
	public:
		PropertyModInfo();

		BSStringT<char, -1, DynamicMemoryManagementPol> Label;
		BSStringT<char, -1, DynamicMemoryManagementPol> Value;
		int iValue;
		float fValue;
		float fMultBy;
		bool bMult;
	};
};

// A blank row: neither column has any text, and the numeric fields start at their
// widest range with no multiplier applied.
ExamineMenu::PropertyModInfo::PropertyModInfo()
{
	BSStringT<char, -1, DynamicMemoryManagementPol>* label = &Label;
	label->m_data = nullptr;
	label->m_dataSize = 0;
	label->Set("", 0);

	BSStringT<char, -1, DynamicMemoryManagementPol>* value = &Value;
	value->m_data = nullptr;
	value->m_dataSize = 0;
	value->Set("", 0);

	iValue = 0x7FFFFFFF;
	fValue = 3.402823466e+38f;
	fMultBy = 3.402823466e+38f;
	bMult = false;
}
}   // namespace f4m_140b2efa0

// @f4 0x140b2f150
// BSTArray<BGSComponent *,BSTArrayHeapAllocator>::~BSTArray<BGSComponent *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b2f160 {
struct BGSComponent;  // BGSComponent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSComponent*, BSTArrayHeapAllocator>
struct BGSComponentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSComponentPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b2f160

// @f4 0x140b2f190
// BSTArray<BSTTuple<BGSComponent *,unsigned char>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BGSComponent *,unsigned char>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b2f1a0 {
struct BSTTupleBGSComponentUchar;  // BSTTuple<BGSComponent*,uchar>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSComponent*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSComponentUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSComponentUcharArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b2f1a0

// @f4 0x140b2f1d0
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b2f1e0 {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleNiAVObjectBGSKeywordArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b2f1e0

// @f4 0x140b2f210
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<TESForm *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b2f220 {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESFormUintArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b2f220

// @f4 0x140b2f2a0
// BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>::~BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>
namespace f4m_140b2f2b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void ExamineMenu_PropertyModInfo_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTTuple_dtor(char* arg0)
{
    ExamineMenu_PropertyModInfo_dtor((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value2 != 0) {
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value2, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_140b2f2b0

// @f4 0x140b2f300
// BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>   bstvalueevent.h:343
namespace f4m_140b2f310 {
extern "C" void* DAT_142d1c140[];
extern "C" void* DAT_142d1c128[];
extern "C" uint8_t* DAT_145a61ba8;
extern "C" void BSTEventSource_UnregisterSink(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct AutoSpinLock_140b2f310 {
    BSSpinLock* lock;
    AutoSpinLock_140b2f310(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock_140b2f310() {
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

struct FlagWrap_140b2f310 {
    uint8_t val;
    ~FlagWrap_140b2f310() {
        if (val) val = 0;
    }
};

struct EventSink_140b2f310 {
    void* vtbl;
    ~EventSink_140b2f310() {
        vtbl = DAT_142d1c128;
    }
};

struct EventSource_140b2f310 : EventSink_140b2f310 {
    uint8_t pad08[0x1];
    FlagWrap_140b2f310 flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource_140b2f310();
};

// Unregisters and clears the VShowingFeaturedItemVaultBoyEvent value event source under spin-lock.
// src: reasoned name
EventSource_140b2f310::~EventSource_140b2f310()
{
    vtbl = DAT_142d1c140;
    if (DAT_145a61ba8) {
        BSTEventSource_UnregisterSink(DAT_145a61ba8 + 0x10, this);
    }
    {
        AutoSpinLock_140b2f310 guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_BroadcastEvent(this);
    }
}
}   // namespace f4m_140b2f310

// @f4 0x140b2f3d0
// ExamineMenu::ComponentBuilderFunctor::~ComponentBuilderFunctor
namespace f4m_140b2f3e0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void ExamineMenu_ComponentBuilderFunctor_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b2f3e0

// @f4 0x140b2f410
// `anonymous namespace'::ComponentCountVerifyFunc::~ComponentCountVerifyFunc
namespace f4m_140b2f420 {
// src: PC_PDB_2019 0x140b2f420 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d1c0c0[];
void Value_ObjectInterface_ObjectRelease(uint8_t*, uint8_t*, uint8_t*);

void ComponentCountVerifyFunc_dtor(uint8_t* a0)
{
    if (((uint8_t)((uint8_t)(*(uint32_t*)(a0 + 0x38) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)(a0 + 0x30), (a0 + 0x30), (uint8_t*)*(uint64_t*)(a0 + 0x40));
        *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    }
    *(uint32_t*)(a0 + 0x38) = 0;
    if (((uint8_t)((uint8_t)(((uint32_t*)(a0 + 0x18))[0] >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)(a0 + 0x10), (a0 + 0x10), (uint8_t*)*(uint64_t*)(a0 + 0x20));
        *(uint64_t*)(a0 + 0x10) = (uint64_t)0;
    }
    ((uint32_t*)(a0 + 0x18))[0] = 0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d1c0c0;
}
}   // namespace f4m_140b2f420

// @f4 0x140b2f560
// ExamineMenu::FXExamineMenu::FXExamineSubMenu::~FXExamineSubMenu
namespace f4m_140b2f570 {
// FXExamineMenu_FXExamineSubMenu_dtor: runs BSGFxShaderFXTarget_dtor on its part at +0xB0, then BSGFxShaderFXTarget_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140b2f570 {
    uint64_t unk00;  // 00

    void BSGFxShaderFXTarget_dtor();
};

struct Object_140b2f570 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    Inner_140b2f570 part;  // B0

    void BSGFxShaderFXTarget_dtor();
    void FXExamineMenu_FXExamineSubMenu_dtor();
};

void Object_140b2f570::FXExamineMenu_FXExamineSubMenu_dtor()
{
    part.BSGFxShaderFXTarget_dtor();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace f4m_140b2f570

// @f4 0x140b2f590
// `anonymous namespace'::FindFormFunc::~FindFormFunc
namespace f4m_140b2f5a0 {
namespace Scaleform {
namespace GFx {

// A Scaleform script value: the object interface, the type bits, then the payload.  src: RTTI (class key), Scaleform SDK layout
class Value {
public:
    class ObjectInterface {
    public:
        // Visits the elements of an array value.  src: RTTI
        class ArrVisitor {
        public:
            virtual ~ArrVisitor() {}
            virtual void Visit(uint32_t index, const Value& value) = 0;
        };
    };

    ~Value();

    bool IsManaged() const
    {
        return (type >> 6) & 1;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
};

}  // namespace GFx
}  // namespace Scaleform

// Releases a managed value's object.  src: reasoned name (Scaleform ObjectInterface::ObjectRelease)
void Value_ObjectInterface_ObjectRelease(Scaleform::GFx::Value::ObjectInterface* objectInterface, Scaleform::GFx::Value* value, void* data);

// Drops the managed reference (type bit 0x40), then clears the type.
inline Scaleform::GFx::Value::~Value()
{
    if (IsManaged()) {
        Value_ObjectInterface_ObjectRelease(objectInterface, this, data);
        objectInterface = 0;
    }
    type = 0;
}

// An array visitor that holds one value.  src: reasoned name
class ValueArrVisitor : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    void Visit(uint32_t index, const Scaleform::GFx::Value& value);
    void FindFormFunc_dtor();

    Scaleform::GFx::Value value;
};

// The visitor's teardown: destroys the held value, then the ArrVisitor base.
void ValueArrVisitor::FindFormFunc_dtor()
{
    value.~Value();
    this->ArrVisitor::~ArrVisitor();
}
}   // namespace f4m_140b2f5a0

// @f4 0x140b2f5f0
// `anonymous namespace'::MiscItemFinder::~MiscItemFinder
namespace f4m_140b2f600 {
void GFx_Movie_Release(char*);
void BSScrapArrayAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MiscItemFinder_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        GFx_Movie_Release(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value3 != 0) {
        BSScrapArrayAllocator_Deallocate(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = 0;
    }
    BSTArrayBase_dtor((arg0 + 0x18));
}
}   // namespace f4m_140b2f600

// @f4 0x140b2f640
// ExamineMenu::PropertyModInfo::~PropertyModInfo
namespace f4m_140b2f650 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ExamineMenu_PropertyModInfo_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>(arg0);
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>(arg0) = 0;
    }
}
}   // namespace f4m_140b2f650

// @f4 0x140b2f6e0
// `anonymous namespace'::RemoveUsedCountFunc::~RemoveUsedCountFunc
namespace f4m_140b2f6f0 {
namespace Scaleform {
namespace GFx {

// A value handed between the game and a movie.  src: RTTI (nested class names), GFx SDK naming
class Value {
public:
    class ObjectInterface {
    public:
        // Visits the elements of an array value.
        class ArrVisitor {
        public:
            virtual ~ArrVisitor() throw() {}
            virtual void Visit(uint32_t index, const Value& value) = 0;
        };

        void Value_ObjectInterface_ObjectRelease(Value* value, void* data) throw();
    };

    enum { ManagedBit = 6 };

    Value() : objectInterface(0), type(0) {}
    ~Value() throw()
    {
        if (IsManaged()) {
            objectInterface->Value_ObjectInterface_ObjectRelease(this, data);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const { return (type >> ManagedBit) & 1; }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uint64_t unk18;
};

}  // namespace GFx
}  // namespace Scaleform

// An array visitor that keeps two values.  Its destructor is the one the compiler writes: it releases the second
// value, then the first, then ends the visitor base.  The class is a template here only so that this implicit
// destructor is emitted as a function of its own; the tag parameter stands for nothing.
template <class Tag>
class TwoValueVisitor : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor {
public:
    TwoValueVisitor() {}

    Scaleform::GFx::Value first;
    Scaleform::GFx::Value second;
};

template class TwoValueVisitor<int>;
}   // namespace f4m_140b2f6f0

// @f4 0x140b2f880
// ExamineMenu::ComponentBuilderFunctor::operator()   examinemenu.h:142
namespace f4m_140b2f890 {
// The event the handler receives.  src: reasoned name
struct Event {
    unsigned char pad00[0x1a];  // 0x00
    uint8_t type;               // 0x1a
};

// The handler's owning object.  src: reasoned name
struct Handler {
    unsigned char pad00[0x18];  // 0x00
    void* field18;              // 0x18
    uint32_t field20;           // 0x20
};

extern "C" bool TESObjectMISC_GetDisplayIndex(void* object);
extern "C" void BSTArray_Add_4(Handler* self, Event* event, bool result);

// Handles an event and marks the handler as fired.  src: reasoned name
int ExamineMenu_ComponentBuilderFunctor_op_call(Handler* self, Event* event)
{
    if (event->type == 8) {
        BSTArray_Add_4(self, event, TESObjectMISC_GetDisplayIndex(self->field18));
        if (!self->field20)
            self->field20 = 1;
    }
    return 1;
}
}   // namespace f4m_140b2f890

// @f4 0x140b2fef0
// BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::`scalar deleting destructor'
namespace f4m_140b2ff00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShowingFeaturedItemVaultBoyEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VShowingFeaturedItemVaultBoyEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b2ff00

// @f4 0x140b2ff40
// BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::`scalar deleting destructor'
namespace f4m_140b2ff50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ShowingFeaturedItemVaultBoyEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_dtor(BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>* object);  // BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>'s vtable, .?AV?$BSTValueEventSource@VShowingFeaturedItemVaultBoyEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>* object, unsigned int flags)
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
}   // namespace f4m_140b2ff50

// @f4 0x140b2ffa0
// Scaleform::GFx::Value::ObjectInterface::ArrVisitor::`scalar deleting destructor'
namespace f4m_140b2ffb0 {
struct OwnedObject;

// The event sink's virtual table.
extern const void* const DAT_142d1c0c0[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

void* ObjectInterface_ArrVisitor_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d1c0c0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)sink, 0);
    }
    return sink;
}
}   // namespace f4m_140b2ffb0

// @f4 0x140b2fff0
// `anonymous namespace'::CheckItemSelectListFunc::`scalar deleting destructor'
namespace f4m_140b30000 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d1c0c0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CheckItemSelectListFunc_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d1c0c0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b30000

// @f4 0x140b30040
// `anonymous namespace'::ComponentCountVerifyFunc::`scalar deleting destructor'
namespace f4m_140b30050 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ComponentCountVerifyFunc;

void ComponentCountVerifyFunc_dtor(ComponentCountVerifyFunc* object);  // ComponentCountVerifyFunc's destructor

// src: RTTI (slot 0 of ComponentCountVerifyFunc's vtable, .?AVComponentCountVerifyFunc@?A0xe745e2a6@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ComponentCountVerifyFunc* object, unsigned int flags)
{
    ComponentCountVerifyFunc_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b30050

// @f4 0x140b300a0
// ExamineMenu::`scalar deleting destructor'
namespace f4m_140b300b0 {
extern "C" void ExamineMenu_dtor(void *obj);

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
    void *ExamineMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::ExamineMenu_scalar_deleting_destructor(unsigned int flag)
{
    ExamineMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b300b0

// @f4 0x140b300e0
// `anonymous namespace'::ExitCallback::`scalar deleting destructor'
namespace f4m_140b300f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVExitCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ExitCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ExitCallback() {}
};

// src: RTTI (slot 0 of ExitCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ExitCallback* object, unsigned int flags)
{
    object->ExitCallback::~ExitCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b300f0

// @f4 0x140b30130
// ExamineMenu::FXExamineMenu::`scalar deleting destructor'
namespace f4m_140b30140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ExamineMenu_FXExamineMenu_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExamineMenu_FXExamineMenu_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ExamineMenu_FXExamineMenu_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b30140

// @f4 0x140b30190
// ExamineMenu::FXExamineMenu::FXExamineSubMenu::`scalar deleting destructor'
namespace f4m_140b301a0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Subobject{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void BSGFxShaderFXTarget_dtor();};struct Owner:Subobject{Subobject member;Owner* FXExamineMenu_FXExamineSubMenu_scalar_deleting_destructor(unsigned);};
Owner* Owner::FXExamineMenu_FXExamineSubMenu_scalar_deleting_destructor(unsigned flags){member.BSGFxShaderFXTarget_dtor();Subobject::BSGFxShaderFXTarget_dtor();if(flags&1){if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_140b301a0

// @f4 0x140b30200
// `anonymous namespace'::FindFormFunc::`scalar deleting destructor'
namespace f4m_140b30210 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142d1c0c0[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct FindFormFunc
{
    const void* const* visitorVtable;
    Scaleform::GFx::Value result;

    void* Destroy(unsigned int flags);
};

// src: PC_PDB_2019 0x140b30210 (FindFormFunc scalar deleting destructor)
void* FindFormFunc::Destroy(unsigned int flags)
{
    result.Reset();
    visitorVtable = DAT_142d1c0c0;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_140b30210

// @f4 0x140b30290
// `anonymous namespace'::InspectModeRepeatHandler::`scalar deleting destructor'
namespace f4m_140b302a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AUInspectModeRepeatHandler@?A0xe745e2a6@@; in an anonymous namespace in the original)
struct InspectModeRepeatHandler : public BSInputEventUser {
public:
    virtual ~InspectModeRepeatHandler() {}
};

// src: RTTI (slot 0 of InspectModeRepeatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InspectModeRepeatHandler* object, unsigned int flags)
{
    object->InspectModeRepeatHandler::~InspectModeRepeatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b302a0

// @f4 0x140b302e0
// `anonymous namespace'::ModConfirmCallback::`scalar deleting destructor'
namespace f4m_140b302f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVModConfirmCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ModConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ModConfirmCallback() {}
};

// src: RTTI (slot 0 of ModConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModConfirmCallback* object, unsigned int flags)
{
    object->ModConfirmCallback::~ModConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b302f0

// @f4 0x140b30330
// `anonymous namespace'::RemoveUsedCountFunc::`scalar deleting destructor'
namespace f4m_140b30340 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class RemoveUsedCountFunc;

void RemoveUsedCountFunc_dtor(RemoveUsedCountFunc* object);  // RemoveUsedCountFunc's destructor

// src: RTTI (slot 0 of RemoveUsedCountFunc's vtable, .?AVRemoveUsedCountFunc@?A0xe745e2a6@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RemoveUsedCountFunc* object, unsigned int flags)
{
    RemoveUsedCountFunc_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b30340

// @f4 0x140b30390
// `anonymous namespace'::ScrapItemCallback::`scalar deleting destructor'
namespace f4m_140b303a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVScrapItemCallback@?A0xe745e2a6@@; in an anonymous namespace in the original)
class ScrapItemCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~ScrapItemCallback() {}
};

// src: RTTI (slot 0 of ScrapItemCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ScrapItemCallback* object, unsigned int flags)
{
    object->ScrapItemCallback::~ScrapItemCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b303a0

// @f4 0x140b303e0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140b303f0 {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,uint>,BSScrapArrayAllocator>::Add(BSTTuple<BGSKeyword*,uint>&) (0x14015f120); the declarations below are named after that copy's types.

// BSTTuple<BGSKeyword*,uint>
struct BSTTupleBGSKeywordUint {
    BSTTupleBGSKeywordUint(const BSTTupleBGSKeywordUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_9(const BSTTupleBGSKeywordUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordUintArrayScrap::BSTArray_Add_9(const BSTTupleBGSKeywordUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordUint*>(data)[index]) BSTTupleBGSKeywordUint(item);
    }
    return index;
}
}   // namespace f4m_140b303f0

// @f4 0x140b30450
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140b30460 {
// BSTTuple<TESForm*,uint>
struct BSTTupleTESFormUint {
    BSTTupleTESFormUint(const BSTTupleTESFormUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleTESFormUint&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleTESFormUintArray::Add(BSTTupleTESFormUint&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESFormUint));
    new (&static_cast<BSTTupleTESFormUint*>(data)[index]) BSTTupleTESFormUint(static_cast<BSTTupleTESFormUint&&>(item));
    return index;
}
}   // namespace f4m_140b30460

// @f4 0x140b30570
// VatsEffectControl::AddEffectOccluder   vatseffectcontrol.h:125
namespace f4m_140b30580 {
struct RefCounted_140b30580
{
    uint64_t pad;
    volatile long refCount;         // 0x08
};

struct SmartPointer_140b30580
{
    SmartPointer_140b30580(const SmartPointer_140b30580& other)
    {
        pointer = other.pointer;
        RefCounted_140b30580* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
        pointer = p;
    }

    RefCounted_140b30580* pointer;
};

struct PointerArray_140b30580 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

extern PointerArray_140b30580 VatsEffectControl_EffectOccluders;

void VatsEffectControl_AddEffectOccluder(const SmartPointer_140b30580* item)
{
    uint32_t capacity = VatsEffectControl_EffectOccluders.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&VatsEffectControl_EffectOccluders);
    uint32_t index = VatsEffectControl_EffectOccluders.base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        SmartPointer_140b30580* slot = (SmartPointer_140b30580*)VatsEffectControl_EffectOccluders.data + index;
        if (slot)
            new (slot) SmartPointer_140b30580(*item);
    }
}
}   // namespace f4m_140b30580

// @f4 0x140b305f0
// BSTArray<BSTTuple<BGSComponent *,unsigned char>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b30600 {
struct BSTTupleBGSComponentUchar;  // BSTTuple<BGSComponent*,uchar>

// BSTArray<BSTTuple<BGSComponent*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSComponentUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSComponentUcharArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSComponent*,uchar>) */);
}
}   // namespace f4m_140b30600

// @f4 0x140b30630
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b30640 {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESFormUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESForm*,uint>) */);
}
}   // namespace f4m_140b30640

// @f4 0x140b30670
// BSTArray<BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b30680 {
struct BSTTupleBSStringTChar1DynamicMemoryManagementPolExamineMenu_PropertyModInfo;  // BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>
class ScrapHeap;

// BSTArray<BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>, BSScrapArrayAllocator>
struct BSTTupleBSStringTChar1DynamicMemoryManagementPolExamineMenu_PropertyModInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSStringTChar1DynamicMemoryManagementPolExamineMenu_PropertyModInfoArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTTuple<BSStringT<char,-1,DynamicMemoryManagementPol>,ExamineMenu::PropertyModInfo>) */);
}
}   // namespace f4m_140b30680

// @f4 0x140b306b0
// BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140b306c0 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a61ba0;
extern char DAT_145a61ed0;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor(void* table, char* name);
void BSTEventSource_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a61ba0)
            DAT_145a61ba0 = BSTGlobalEvent_EventSource_ctor(&DAT_145a61ed0, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify(&DAT_145a61ba0->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a61ba0)
            DAT_145a61ba0 = BSTGlobalEvent_EventSource_ctor(&DAT_145a61ed0, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify(&DAT_145a61ba0->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140b306c0

// @f4 0x140b30780
// BSTArray<BGSComponent *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b30790 {
struct BGSComponent;  // BGSComponent

// BSTArray<BGSComponent*, BSTArrayHeapAllocator>
struct BGSComponentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSComponentPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b30790

// @f4 0x140b307b0
// BSTArray<BSTTuple<BGSComponent *,unsigned char>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b307c0 {
struct BSTTupleBGSComponentUchar;  // BSTTuple<BGSComponent*,uchar>

// BSTArray<BSTTuple<BGSComponent*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSComponentUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSComponentUcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b307c0

// @f4 0x140b307e0
// BSTArray<BSTTuple<TESForm *,unsigned int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b307f0 {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>

// BSTArray<BSTTuple<TESForm*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFormUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESFormUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b307f0

// @f4 0x140b30ab0
// WorkbenchMenuBase::HandleEvent   workbenchmenubase.h:104
namespace f4m_140b30ac0 {
void IMenu_HandleEvent();

void WorkbenchMenuBase_HandleEvent(void)
{
    IMenu_HandleEvent();
    return;
}
}   // namespace f4m_140b30ac0

// @f4 0x140b30ac0
// WorkbenchMenuBase::HandleEvent   workbenchmenubase.h:103
namespace f4m_140b30ad0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x100];
    Base m_base;
};

void WorkbenchMenuBase_HandleEvent_2(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140b30ad0

// @f4 0x140b30ad0
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140b30ae0 {
class NiAVObject;
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    Allocator allocator;
    BSTArrayBase base;

    bool Insert(unsigned int aiIndex, T const& aValue);
};

// src: PC_PDB_2019 0x140b30ae0
template <>
bool BSTArray<BSTTuple<NiAVObject*, BGSKeyword const*>, BSTArrayHeapAllocator>::Insert(
    unsigned int aiIndex,
    BSTTuple<NiAVObject*, BGSKeyword const*> const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&base, functor, allocator.data, allocator.capacity, aiIndex, sizeof(BSTTuple<NiAVObject*, BGSKeyword const*>));
    if (inserted)
    {
        new (static_cast<BSTTuple<NiAVObject*, BGSKeyword const*>*>(allocator.data) + aiIndex)
            BSTTuple<NiAVObject*, BGSKeyword const*>(aValue);
    }
    return inserted;
}
}   // namespace f4m_140b30ae0

// @f4 0x140b30b50
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140b30b60 {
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
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_140b30b60

// @f4 0x140b30ba0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b30bb0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_140b30bb0

// @f4 0x140b30bd0
// BSTEventSource<ShowingFeaturedItemVaultBoyEvent>::Notify   bstevent.h:207
namespace f4m_140b30be0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b30be0Functor {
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
        Unknown140b30be0Functor functor;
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

class UnknownEvent140b30be0;
class Unknown140b30be0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b30be0 {
public:
    virtual ~UnknownSink140b30be0();
    virtual int ProcessEvent(const UnknownEvent140b30be0* event, Unknown140b30be0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b30be0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b30be0*> sinks;
    BSTArray<UnknownSink140b30be0*> pendingRegisters;
    BSTArray<UnknownSink140b30be0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140b30be0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b30be0::BSTEventSource_Notify(const UnknownEvent140b30be0* event)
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
}   // namespace f4m_140b30be0

// @f4 0x140b30ed0
// `anonymous namespace'::ExitCallback::OnAccept   examinemenu.cpp:389
namespace f4m_140b30ee0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExitCallback_OnAccept(char* p0)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    *reinterpret_cast<uint8_t*>((v1 + 0x2F1)) = 0x1;
}
}   // namespace f4m_140b30ee0

// @f4 0x140b30ee0
// `anonymous namespace'::ModConfirmCallback::OnAccept   examinemenu.cpp:403
namespace f4m_140b30ef0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ModConfirmCallback_OnAccept(char* p0)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    char* v2 = *reinterpret_cast<char**>(v1);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(v1))[23](v1, 0);
}
}   // namespace f4m_140b30ef0

// @f4 0x140b30ef0
// `anonymous namespace'::ScrapItemCallback::OnAccept   examinemenu.cpp:373
namespace f4m_140b30f00 {
void ExamineMenu_ScrapCurrentItem(void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls ExamineMenu_ScrapCurrentItem).
void ScrapItemCallback_OnAccept(void* p0)
{
    ExamineMenu_ScrapCurrentItem(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x8), *reinterpret_cast<uint32_t*>(static_cast<char*>(p0) + 0x10));
}
}   // namespace f4m_140b30f00

// @f4 0x140b31080
// BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140b31090 {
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
}   // namespace f4m_140b31090

// @f4 0x140b31230
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_140b31240 {
void BSTArray_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}
}   // namespace f4m_140b31240

// @f4 0x140b312a0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140b312b0 {
class TESBoundObject;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140b312b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTTuple<TESBoundObject*, uint32_t> > BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BSTTuple<TESBoundObject*, uint32_t> >);
}   // namespace f4m_140b312b0

// @f4 0x140b31340
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140b31350 {
class ScrapHeap;
class TESBoundObject;
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<TESBoundObject*, unsigned> ObjectCount;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ObjectCount, BSScrapArrayAllocator> ObjectCountArray;
typedef BSTArrayIterator<ObjectCount> ObjectCountIterator;

template<>
// src: PC_PDB_2019 0x140b31350
ObjectCountIterator ObjectCountArray::RemoveFast(ObjectCountIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ObjectCount));
    --size;
    return ObjectCountIterator(*this, index);
}
}   // namespace f4m_140b31350

// @f4 0x140b313d0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b313e0 {
void BSTArray_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace f4m_140b313e0

// @f4 0x140b31430
// PipboyManager::RequestItemInspection   pipboymanager.h:101
namespace f4m_140b31440 {
struct RefHandle
{
    uint32_t handle;

    RefHandle& InventoryInterface_Handle_op_assign(const RefHandle& other);
};

void InventoryInterface_Handle_dtor(RefHandle* handle);

struct HandleHolder
{
    uint8_t unk000[0x1bc];
    RefHandle target;
    uint32_t value;

    void PipboyManager_RequestItemInspection(RefHandle& newTarget, uint32_t newValue);
};

// Takes over the passed handle as the target together with its value, then releases the passed handle.
void HandleHolder::PipboyManager_RequestItemInspection(RefHandle& newTarget, uint32_t newValue)
{
    target.InventoryInterface_Handle_op_assign(newTarget);
    value = newValue;
    InventoryInterface_Handle_dtor(&newTarget);
}
}   // namespace f4m_140b31440

// @f4 0x140b31480
// ExamineMenu::ComponentBuilderFunctor::ResetItems   examinemenu.h:154
namespace f4m_140b31490 {
// The object being reset.  src: reasoned name
struct Self
{
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
    void* m_p18;                  // 0x18
    unsigned int m_u20;           // 0x20
};

// Resets the array and stores the new value.
// src: reasoned name
void ExamineMenu_ComponentBuilderFunctor_ResetItems(Self* self, void* a2)
{
    self->m_p18 = a2;
    self->m_u20 = 0;
    BSTArrayHeapAllocator* alloc = &self->alloc;
    if (alloc->data != NULL)
    {
        alloc->Deallocate();
        self->base.size = 0;
    }
}
}   // namespace f4m_140b31490

// @f4 0x140b314b0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140b314c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140b314c0

// @f4 0x140b31510
// BSTArray<BSTTuple<NiAVObject *,BGSKeyword const *>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140b31520 {
struct BSTTupleNiAVObjectBGSKeyword;  // BSTTuple<NiAVObject*,BGSKeyword*>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<NiAVObject*,BGSKeyword*>, BSTArrayHeapAllocator>
struct BSTTupleNiAVObjectBGSKeywordArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleNiAVObjectBGSKeywordArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<NiAVObject*,BGSKeyword*>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<NiAVObject*,BGSKeyword*>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140b31520

// @f4 0x140b315a0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_140b315b0 {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESBoundObjectUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESBoundObjectUintArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140b315b0

// @f4 0x140b316e0
// `anonymous namespace'::InspectModeRepeatHandler::ShouldHandleEvent   examinemenu.cpp:301
namespace f4m_140b316f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x10];
    int m24; // +0x24
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_145a5fa28;
extern void* DAT_145a5fa20;
Object3* UserEvents_QRTrigger();
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QLTrigger_2_destroy_LTriggerStr();

bool InspectModeRepeatHandler_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    if (apArg2->m24 != 2 && apArg2->m10 == 0)
    {
        Object2* result = (Object2*)apArg2->vf2();
        if ((DAT_145a5fa28 & 1) == 0)
        {
            DAT_145a5fa28 = DAT_145a5fa28 | 1;
            BSFixedString_ctor(&DAT_145a5fa20, "LTrigger");
            atexit_f(QLTrigger_2_destroy_LTriggerStr);
        }
        if ((void*)result->m0 != (void*)DAT_145a5fa20)
        {
            Object3* result4 = (Object3*)UserEvents_QRTrigger();
            if ((void*)result->m0 != (void*)result4->m0)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140b316f0

// @f4 0x140b31770
// BSTEventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140b31780 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b31780

// @f4 0x140b31910
// `anonymous namespace'::CheckItemSelectListFunc::Visit   examinemenu.cpp:2971
namespace f4m_140b31920 {
struct MovieObjectInterface;
struct MovieValue;
void Value_ObjectInterface_GetMember(MovieObjectInterface* objectInterface, void* object,
    const char* name, MovieValue* result, bool displayObject);
void Value_ObjectInterface_ObjectRelease(MovieObjectInterface* objectInterface, MovieValue* value, void* object);

struct MovieValue
{
    MovieObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        uint32_t count;
        void* object;
    } payload;
    uintptr_t auxiliaryData;

    MovieValue() : objectInterface(0), type(0) {}

    void GetMember(const char* name, MovieValue& result) const
    {
        Value_ObjectInterface_GetMember(objectInterface, payload.object, name, &result, (type & 0x8f) == 10);
    }

    void Clear()
    {
        if (static_cast<uint8_t>(type >> 6) & 1)
        {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, payload.object);
            objectInterface = 0;
        }
        type = 0;
    }
};

struct MovieEvent;

struct CountCheckCallback
{
    void* dispatch;
    bool satisfied;

    void CheckItemSelectListFunc_Visit(const MovieEvent* event, const MovieValue* value);
};

void CountCheckCallback::CheckItemSelectListFunc_Visit(const MovieEvent*, const MovieValue* value)
{
    MovieValue required;
    MovieValue accounted;
    value->GetMember("requiredCount", required);
    value->GetMember("accountedFor", accounted);
    satisfied = accounted.payload.count >= required.payload.count && satisfied;
    accounted.Clear();
    required.Clear();
}
}   // namespace f4m_140b31920

// @f4 0x140b31a00
// `anonymous namespace'::ComponentCountVerifyFunc::Visit   examinemenu.cpp:2803
namespace f4m_140b31a10 {
struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, MovieValue*, bool);
bool Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(ObjectInterface*, MovieValue*, void*);
uint32_t Value_ObjectInterface_GetArraySize(ObjectInterface*, void*);
bool Value_ObjectInterface_GetElement(ObjectInterface*, void*, uint32_t, MovieValue*);
bool Value_ObjectInterface_SetElement(ObjectInterface*, void*, uint32_t, const MovieValue*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Boolean = 2, UInt = 4, Number = 5, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    bool Get(const char* member, MovieValue& result) const {
        return Value_ObjectInterface_GetMember(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Set(const char* member, MovieValue& value) {
        Value_ObjectInterface_SetMember(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    uint32_t Size() const { return Value_ObjectInterface_GetArraySize(objectInterface, data.object); }
    bool At(uint32_t index, MovieValue& value) const { return Value_ObjectInterface_GetElement(objectInterface, data.object, index, &value); }
};

struct RecipeComponents {
    void* menu;
    uint32_t satisfied;
    MovieValue components;
    MovieValue displayEntries;
};
void ComponentCountVerifyFunc_Visit(RecipeComponents* recipe, void* context, MovieValue* source) {
    MovieValue filter, usedCount, text;
    source->Get("filterFlag", filter);
    source->Get("text", text);
    source->Get("usedCount", usedCount);
    for (uint32_t i = 0; i < recipe->components.Size(); ++i) {
        if ((filter.data.integer & (1u << i)) && usedCount.data.integer > 0) {
            MovieValue accounted, component, required;
            recipe->components.At(i, component);
            component.Get("accountedFor", accounted);
            uint32_t previous = accounted.data.integer;
            uint32_t used = usedCount.data.integer;
            MovieValue counts, multiplier;
            if (source->Get("componentCountA", counts) && counts.At(i, multiplier))
                used *= multiplier.data.integer;
            uint32_t accountedBeforeUpdate = accounted.data.integer;
            accounted.Clear();
            accounted.type = MovieValue::UInt;
            accounted.data.integer = accountedBeforeUpdate + used;
            component.Get("requiredCount", required);
            if (previous < required.data.integer && accounted.data.integer >= required.data.integer)
                ++recipe->satisfied;
            component.Set("accountedFor", accounted);
            Value_ObjectInterface_SetElement(recipe->components.objectInterface, recipe->components.data.object, i, &component);
            MovieValue entry;
            recipe->displayEntries.At(i, entry);
            entry.Set("accountedFor", accounted);
            entry.Clear();
            multiplier.Clear();
            counts.Clear();
            required.Clear();
            component.Clear();
            accounted.Clear();
        }
    }
    text.Clear();
    usedCount.Clear();
    filter.Clear();
}
}   // namespace f4m_140b31a10

// @f4 0x140b31e60
// `anonymous namespace'::FindFormFunc::Visit   examinemenu.cpp:631
namespace f4m_140b31e70 {
// Scaleform::GFx::Value layout (0x20 bytes) // src: CommonLibF4
struct Scaleform_GFx_Value
{
    void*        pObjectInterface;   // 00
    unsigned int Type;               // 08
    union
    {
        void*    pStringManaged;     // 10
        int32_t  IValue;
        void*    data;
    } mValue;
    size_t       _dataAux;           // 18
};

// Scaleform::GFx::Value::ObjectInterface // src: CommonLibF4
struct Scaleform_GFx_Value_ObjectInterface
{
    // vtable at 00
    void* movieRoot; // 08
};

// TESForm (minimal, for iFormID at offset 0x14) // src: PDB 1.10.155
struct TESForm
{
    char        _pad[0x14];   // 00
    int32_t     iFormID;      // 14
};

// FindFormFunc functor // src: PDB 1.10.155
struct FindFormFunc
{
    char*                    _vtable;        // 00
    Scaleform_GFx_Value      Item;           // 08
    TESForm*                 pForm;          // 28
    bool                     bfound;         // 30
};

// Globals
extern "C" const char DAT_142d1c640[];  // "formID"

// Callees
void Value_ObjectInterface_GetMember(Scaleform_GFx_Value_ObjectInterface* pObjectInterface,
                   void* pStringManaged,
                   const char* name,
                   Scaleform_GFx_Value* result,
                   bool isDObj);

void Value_ObjectInterface_ObjectRelease(Scaleform_GFx_Value_ObjectInterface* pObjectInterface,
                   Scaleform_GFx_Value* val,
                   void* pStringManaged);

void GFx_Value_op_assign(Scaleform_GFx_Value* dst,
                   const Scaleform_GFx_Value* src);

// FindFormFunc_Visit: `anonymous namespace'::FindFormFunc::Visit // src: PDB 1.10.155
void FindFormFunc_Visit(FindFormFunc* thisPtr,
                   uint32_t idx,
                   const Scaleform_GFx_Value* val)
{
    void* pStringManaged = val->mValue.pStringManaged;
    Scaleform_GFx_Value_ObjectInterface* pObjectInterface =
        (Scaleform_GFx_Value_ObjectInterface*)val->pObjectInterface;

    Scaleform_GFx_Value formID;
    formID.pObjectInterface = nullptr;
    formID.Type = 0;

    const char* nameStr = DAT_142d1c640;
    bool isDObj = (val->Type & 0x8F) == 10;

    Value_ObjectInterface_GetMember(pObjectInterface,
                  pStringManaged,
                  nameStr,
                  &formID,
                  isDObj);

    if (formID.mValue.IValue == thisPtr->pForm->iFormID)
    {
        thisPtr->bfound = true;
        GFx_Value_op_assign(&thisPtr->Item, val);
    }

    if ((unsigned char)(formID.Type >> 6) & 1)
    {
        Value_ObjectInterface_ObjectRelease((Scaleform_GFx_Value_ObjectInterface*)formID.pObjectInterface,
                      &formID,
                      formID.mValue.pStringManaged);
    }
}
}   // namespace f4m_140b31e70

// @f4 0x140b321d0
// Scaleform::GFx::Value::VisitElements   gfx_player.h:1082
namespace f4m_140b321e0 {
void Value_ObjectInterface_VisitElements(char*, char*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GFx_Value_VisitElements(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>(p0);
    Value_ObjectInterface_VisitElements(v2, v1, p1, 0, 0xFFFFFFFF);
}
}   // namespace f4m_140b321e0

// @f4 0x140b32200
// Scaleform::GFx::Value::VisitElements   gfx_player.h:1078
namespace f4m_140b32210 {
void Value_ObjectInterface_VisitElements(char*, char*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GFx_Value_VisitElements_2(char* p0, void* p1, uint32_t p2, uint32_t p3)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>(p0);
    Value_ObjectInterface_VisitElements(v2, v1, p1, p2, p3);
}
}   // namespace f4m_140b32210

// @f4 0x142a83790
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a837a0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a837a0

// @f4 0x142a837b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a837c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a837c0

// @f4 0x142a837d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a837e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a837e0

// @f4 0x142a837e0
// `anonymous namespace'::`dynamic initializer for 'InputRepeatHandler''   examinemenu.cpp:358
namespace f4m_142a837f0 {
extern float DAT_14377d76c;
extern char destroy_InputRepeatHandler[];
void atexit_f(void*);

void init_InputRepeatHandler()
{
	DAT_14377d76c = 0.016666f;
	atexit_f(destroy_InputRepeatHandler);
}
}   // namespace f4m_142a837f0

// @f4 0x142a83860
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a83870 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a83870

// @f4 0x142a83ce0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a83cf0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a83cf0

// @f4 0x142a83d00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a83d10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a83d10

// @f4 0x142a83d20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a83d30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a83d30

// @f4 0x142a83d40
// `dynamic initializer for 'g_ExamineMenuFactory''   examinemenu.cpp:94
namespace f4m_142a83d50 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_ExamineMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "ExamineMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a83d50

// @f4 0x142a83d80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a83d90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a67204;
extern float DAT_145a67208;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a67204 = fBS2HkScaleSC_f;
    DAT_145a67208 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a83d90

// @f4 0x142a83db0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a83dc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a671f4;
extern float DAT_145a671f8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a671f4 = fHk2BSScaleSC;
    DAT_145a671f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a83dc0

// @f4 0x142bcbfa0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcbfb0 {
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
void DestroyNiPtrArray_142bcbfb0() {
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
}   // namespace f4m_142bcbfb0

// @f4 0x142bcc060
// `anonymous namespace'::`dynamic atexit destructor for 'InputRepeatHandler''
namespace f4m_142bcc070 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c5fba8;
extern void* DAT_14377d758;

void destroy_InputRepeatHandler_2()
{
    DAT_14377d758 = &DAT_142c5fba8;
}
}   // namespace f4m_142bcc070
