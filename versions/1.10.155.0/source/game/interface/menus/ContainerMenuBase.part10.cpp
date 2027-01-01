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
