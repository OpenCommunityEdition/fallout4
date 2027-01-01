#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include <stdint.h>
#include "NiRefObject.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <atomic>
#include <type_traits>
#include "Setting.h"

// @f4 0x14104d800
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14104d810 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14104d810

// @f4 0x14104d850
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14104d860 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14104d860 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14104d860 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14104d860* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14104d860* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry14104d860** item)
{
    EntryManager14104d860* manager = DAT_1458cd0a0;
    Entry14104d860* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14104d860

// @f4 0x14104d8a0
// CombatInventoryItemSlot::GetSlotCount   combatinventoryitem.cpp:138
namespace f4m_14104d8b0 {
struct FUN_14104d8b0_Object;
uint32_t BGSEquipSlot_GetBaseSlotCount(FUN_14104d8b0_Object* object);

// Reasoned: BGSEquipSlot_GetBaseSlotCount of the held object, or 0.
struct FUN_14104d8b0_Ref
{
    FUN_14104d8b0_Object* object;
    uint32_t CombatInventoryItemSlot_GetSlotCount() const;
};

uint32_t FUN_14104d8b0_Ref::CombatInventoryItemSlot_GetSlotCount() const
{
    return object ? BGSEquipSlot_GetBaseSlotCount(object) : 0;
}
}   // namespace f4m_14104d8b0

// @f4 0x14104d8c0
// CombatInventoryItemSlot::GetSlotIndex   combatinventoryitem.cpp:146
namespace f4m_14104d8d0 {
struct FUN_14104d8d0_Object;
uint32_t BGSEquipSlot_GetBaseSlotIndex(FUN_14104d8d0_Object* object, FUN_14104d8d0_Object* other);

// Reasoned: BGSEquipSlot_GetBaseSlotIndex of the held object and another, unless they are the same (or there is none).
struct FUN_14104d8d0_Ref
{
    FUN_14104d8d0_Object* object;
    uint32_t CombatInventoryItemSlot_GetSlotIndex(FUN_14104d8d0_Object* other) const;
};

uint32_t FUN_14104d8d0_Ref::CombatInventoryItemSlot_GetSlotIndex(FUN_14104d8d0_Object* other) const
{
    FUN_14104d8d0_Object* o = object;
    if (o && o != other)
        return BGSEquipSlot_GetBaseSlotIndex(o, other);
    return 0;
}
}   // namespace f4m_14104d8d0

// @f4 0x14104d8e0
// CombatInventoryItemSlot::SaveGame   combatinventoryitem.cpp:153
namespace f4m_14104d8f0 {
// Writes an item's used and required slot counts into the save buffer.
// 0x14104d8f0  CombatInventoryItemSlot::SaveGame  // src: PDB 1.10.155

struct BGSEquipSlot;  // src: PDB 1.10.155

struct BGSSaveLoadBuffer
{
  char* pBuffer;
};

struct BGSSaveGameBuffer
{
  void* __vftable;
  BGSSaveLoadBuffer Buffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

struct BGSSaveFormBuffer : BGSSaveGameBuffer
{
};

struct CombatInventoryItemSlot
{
  struct Slots
  {
    unsigned short usUsedSlots;
    unsigned short usRequiredSlots;
  };

  const BGSEquipSlot* pEquipSlot;
  Slots Slot;

  void __fastcall SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

void __fastcall BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer* apBuffer, const BGSEquipSlot* apEquipSlot, unsigned int uiFormID);
void __fastcall BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apBuffer, unsigned int uiSize);

void __fastcall CombatInventoryItemSlot::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
  BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, pEquipSlot, 0);

  unsigned short usUsedSlots = Slot.usUsedSlots;
  unsigned int uiUsedSlotsEnd = apSaveGameBuffer->iBufferPosition + 2;
  if (uiUsedSlotsEnd > apSaveGameBuffer->iBufferSize)
    BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, uiUsedSlotsEnd);
  *(unsigned short*)&apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = usUsedSlots;
  apSaveGameBuffer->iBufferPosition = uiUsedSlotsEnd;

  unsigned short usRequiredSlots = Slot.usRequiredSlots;
  unsigned int uiRequiredSlotsEnd = uiUsedSlotsEnd + 2;
  if (uiRequiredSlotsEnd > apSaveGameBuffer->iBufferSize)
    BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, uiRequiredSlotsEnd);
  *(unsigned short*)&apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = usRequiredSlots;
  apSaveGameBuffer->iBufferPosition = uiRequiredSlotsEnd;
}
}   // namespace f4m_14104d8f0

// @f4 0x14104d970
// CombatInventoryItemSlot::LoadGame   combatinventoryitem.cpp:162
namespace f4m_14104d980 {
class BGSEquipSlot : public TESForm
{
};

class BGSLoadFormBuffer;

void BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);


struct EquipSlotData
{
    BGSEquipSlot* slot;  // 00
    uint16_t unk08;      // 08
    uint16_t unk0A;      // 0A

    void CombatInventoryItemSlot_LoadGame(BGSLoadFormBuffer* buffer);
};

// Reads the equip slot form id and the two 16-bit values from the save buffer.
void EquipSlotData::CombatInventoryItemSlot_LoadGame(BGSLoadFormBuffer* buffer)
{
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        slot = dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(formID));
    }
    BGSLoadGameBuffer_LoadDataEndian(buffer, &unk08, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &unk0A, 2, 2);
}
}   // namespace f4m_14104d980

// @f4 0x14104da70
// CombatInventoryItem::CombatInventoryItem   combatinventoryitem.cpp:183
namespace f4m_14104da80 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d5c048[];
extern uint32_t NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor(uint64_t, uint64_t, uint64_t);
void BGSObjectInstance_op_assign(uint64_t, uint64_t);

uint64_t * CombatInventoryItem_ctor(uint64_t *argument1,int64_t argument2)

{
  *argument1 = (uint64_t)DAT_142c4cc38;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *argument1 = (uint64_t)DAT_142d5c048;
  BGSObjectInstance_ctor((uint64_t)(argument1 + 2),(uint64_t)(0),(uint64_t)(0));
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0;
  argument1[5] = 0;
  *(uint32_t *)(argument1 + 6) = 0;
  BGSObjectInstance_op_assign((uint64_t)(argument1 + 2),(uint64_t)(argument2 + 0x10));
  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument2 + 0x20);
  argument1[5] = *(uint64_t *)(argument2 + 0x28);
  argument1[6] = *(uint64_t *)(argument2 + 0x30);
  return argument1;
}
}   // namespace f4m_14104da80

// @f4 0x14104db10
// CombatInventoryItem::Initialize   combatinventoryitem.cpp:192
namespace f4m_14104db20 {
class DispatchInterface14104db20_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14104db20_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14104db20_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14104db20_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint32_t CombatInventoryItem_Initialize(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value3;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14104db20_1b*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xfffffff0u);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | static_cast<uint32_t>(callResult1));
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface14104db20_2e*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xffffff0fu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | (static_cast<uint32_t>(callResult2) << 4));
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface14104db20_49*>(arg1)->Invoke(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xfffff0ffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | (static_cast<uint32_t>(callResult3) << 8));
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface14104db20_67*>(arg1)->Invoke(1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xffff0fffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | (static_cast<uint32_t>(callResult4) << 12));
    return (static_cast<uint32_t>(callResult4) << 12);
}
}   // namespace f4m_14104db20

// @f4 0x14104dba0
// CombatInventoryItem::GetMinRange   combatinventoryitem.cpp:68
namespace f4m_14104dbb0 {
float CombatInventoryItem_GetMinRange()
{
    return 0.0f;
}
}   // namespace f4m_14104dbb0

// @f4 0x14104dbb0
// CombatInventoryItem::GetMaxRange   combatinventoryitem.cpp:69
namespace f4m_14104dbc0 {
float CombatInventoryItem_GetMaxRange()
{
    return 0.0f;
}
}   // namespace f4m_14104dbc0

// @f4 0x14104dbc0
// CombatInventoryItem::GetOptimalRange   combatinventoryitem.cpp:70
namespace f4m_14104dbd0 {
float CombatInventoryItem_GetOptimalRange()
{
    return 0.0f;
}
}   // namespace f4m_14104dbd0

// @f4 0x14104dbd0
// CombatInventoryItem::GetEquipRange   combatinventoryitem.cpp:71
namespace f4m_14104dbe0 {
extern "C" float DAT_142c48d68;

// src: reasoned — getter for a global float
float CombatInventoryItem_GetEquipRange()
{
    return DAT_142c48d68;
}
}   // namespace f4m_14104dbe0

// @f4 0x14104dbe0
// CombatInventoryItem::GetMinEquipTime   combatinventoryitem.cpp:205
namespace f4m_14104dbf0 {
extern "C" {
    extern void* pCombatInventoryItemMinEquipTimeArray[];
}

float CombatInventoryItem_GetMinEquipTime(void* rcx) {
    struct Input {
        uint8_t unk00[0x24];
        uint32_t val24;
    };
    struct Target {
        uint64_t unk00;
        float val;
    };

    Input* input = (Input*)rcx;
    int32_t val = (int32_t)input->val24;
    void* ptr = pCombatInventoryItemMinEquipTimeArray[(val >> 4) & 0xF];
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace f4m_14104dbf0

// @f4 0x14104dc10
// CombatInventoryItem::CheckBusy   combatinventoryitem.cpp:74
namespace f4m_14104dc20 {
class CombatInventoryItem;

bool CombatInventoryItem_CheckBusy(const CombatInventoryItem*)
{
    return false;
}
}   // namespace f4m_14104dc20

// @f4 0x14104dc20
// CombatInventoryItem::CheckShouldEquip   combatinventoryitem.cpp:75
namespace f4m_14104dc30 {
uint8_t CombatController_IsFleeing(void*);

bool CombatInventoryItem_CheckShouldEquip(void*, void* object)
{
    return CombatController_IsFleeing(object) == 0;
}
}   // namespace f4m_14104dc30

// @f4 0x14104dc40
// CombatInventoryItem::GetResource   combatinventoryitem.cpp:76
namespace f4m_14104dc50 {
class CombatInventoryItem;

bool CombatInventoryItem_GetResource(const CombatInventoryItem*)
{
    return false;
}
}   // namespace f4m_14104dc50

// @f4 0x14104dc50
// CombatInventoryItem::Equip   combatinventoryitem.cpp:77
namespace f4m_14104dc60 {
class CombatInventoryItem;

// src: RTTI (slot 14 of CombatInventoryItem's vtable, shared with 12 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItem_Equip(CombatInventoryItem* object)
{
}
}   // namespace f4m_14104dc60

// @f4 0x14104dc60
// CombatInventoryItem::Unequip   combatinventoryitem.cpp:78
namespace f4m_14104dc70 {
class CombatInventoryItem;

// src: RTTI (slot 15 of CombatInventoryItem's vtable, shared with 12 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItem_Unequip(CombatInventoryItem* object)
{
}
}   // namespace f4m_14104dc70

// @f4 0x14104dc70
// CombatInventoryItem::IsValid   combatinventoryitem.cpp:79
namespace f4m_14104dc80 {
// CombatInventoryItem_IsValid: whether the pointer at +0x10 is set.
// src: reasoned (name unknown)
struct Object_14104dc80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10

    bool CombatInventoryItem_IsValid();
};

bool Object_14104dc80::CombatInventoryItem_IsValid()
{
    return value != 0;
}
}   // namespace f4m_14104dc80

// @f4 0x14104dc80
// CombatInventoryItem::SaveGame   combatinventoryitem.cpp:236
namespace f4m_14104dc90 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct InventoryItemSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(InventoryItemSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void InventoryItemWrite(InventoryItemSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void BGSObjectInstance_SaveGame(void* value, InventoryItemSaveBuffer* buffer);  // saves the item's member at +0x10
void CombatInventoryItemSlot_SaveGame(void* value, InventoryItemSaveBuffer* buffer);  // saves the item's member at +0x28
void CombatFlagsT_SaveGame(void* value, InventoryItemSaveBuffer* buffer);  // saves the item's member at +0x24

// src: RTTI (.?AVCombatInventoryItem@@, a CombatObject); fields from this function
struct CombatInventoryItemSaveView {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float unk20;          // 20
    uint32_t unk24;       // 24
    uint8_t unk28[8];     // 28
};

void CombatObjectT_SaveGame(CombatInventoryItemSaveView* item, InventoryItemSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatInventoryItem's vtable); the function's name is not known. Saves the base object, the
// member at +0x10, the float at +0x20, then the members at +0x28 and +0x24.
void CombatInventoryItem_SaveGame(CombatInventoryItemSaveView* item, InventoryItemSaveBuffer* buffer)
{
    CombatObjectT_SaveGame(item, buffer);
    BGSObjectInstance_SaveGame(item->unk10, buffer);
    InventoryItemWrite(buffer, item->unk20);
    CombatInventoryItemSlot_SaveGame(item->unk28, buffer);
    CombatFlagsT_SaveGame(&item->unk24, buffer);
}
}   // namespace f4m_14104dc90

// @f4 0x14104dd10
// CombatInventoryItem::LoadGame   combatinventoryitem.cpp:248
namespace f4m_14104dd20 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
};

void CombatObjectT_LoadGame();
void BGSObjectInstance_LoadGame(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatInventoryItemSlot_LoadGame(void*, unsigned __int64);
void CombatFlagsT_LoadGame(void*, unsigned __int64);

void CombatInventoryItem_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_LoadGame();
	BGSObjectInstance_LoadGame(&apThis->k10, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k20, 4, 4);
	CombatInventoryItemSlot_LoadGame(&apThis->k28, auiArg1);
	CombatFlagsT_LoadGame(&apThis->k24, auiArg1);
}
}   // namespace f4m_14104dd20

// @f4 0x14104dd70
// CombatInventoryItem::GetDescription   combatinventoryitem.cpp:228
namespace f4m_14104dd80 {
// Describes the item into a buffer: the item form's editor ID.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;
class TESForm;
class TESObjectREFR;
class TESBoundObject;
class TESWaterForm;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BSFixedString;
class TBO_InstanceData;
class NiAVObject;
class Actor;
struct FORM;
struct FORM_GROUP;
template <class Key, class Value> class BSTHashMap;
template <class T> class NiPointer;
template <class CharT> class BSStringT;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: CommonLibF4 FormComponents.h
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent();                                        // 02
    virtual void ClearDataComponent();                                             // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESForm); slots and members after CommonLibF4 TESForms.h.
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();                                                         // 07
    virtual void ClearData();                                                              // 08
    virtual bool Load(TESFile* file);                                                      // 09
    virtual bool LoadPartial(TESFile* file);                                               // 0A
    virtual bool LoadEdit(TESFile* file);                                                  // 0B
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // 0C
    virtual bool AddChange(uint32_t changeFlags);                                          // 0D
    virtual void RemoveChange(uint32_t changeFlags);                                       // 0E
    virtual bool FindInFileFast(TESFile* file);                                            // 0F
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;                           // 10
    virtual void SaveGame(BGSSaveFormBuffer* buffer);                                      // 11
    virtual void LoadGame(BGSLoadFormBuffer* buffer);                                      // 12
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);                                  // 13
    virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);                                // 14
    virtual void Revert(BGSLoadFormBuffer* buffer);                                        // 15
    virtual void InitItemImpl();                                                           // 16
    virtual TESFile* GetRevertFile() const;                                                // 17
    virtual TESFile* GetDescriptionOwnerFile() const;                                      // 18
    virtual uint8_t GetSavedFormType() const;                                              // 19 (ENUM_FORM_ID)
    virtual void GetFormDetailedString(char* buffer, uint32_t size) const;                 // 1A
    virtual bool GetKnown() const;                                                         // 1B
    virtual bool GetRandomAnim() const;                                                    // 1C
    virtual bool GetPlayable(const TBO_InstanceData* data) const;                          // 1D
    virtual bool IsHeadingMarker() const;                                                  // 1E
    virtual bool IsHeadtrackMarker() const;                                                // 1F
    virtual bool GetDangerous() const;                                                     // 20
    virtual bool QHasCurrents() const;                                                     // 21
    virtual bool GetObstacle() const;                                                      // 22
    virtual bool QIsLODLandObject() const;                                                 // 23
    virtual bool GetOnLocalMap() const;                                                    // 24
    virtual bool GetMustUpdate() const;                                                    // 25
    virtual void SetOnLocalMap(bool value);                                                // 26
    virtual bool GetIgnoredBySandbox() const;                                              // 27
    virtual void SetDelete(bool deleted);                                                  // 28
    virtual void SetAltered(bool altered);                                                 // 29
    virtual void SaveObjectBound();                                                        // 2A
    virtual void LoadObjectBound(TESFile* file);                                           // 2B
    virtual void SavePreviewTransform(uint32_t chunkID);                                   // 2C (CHUNK_ID)
    virtual void LoadPreviewTransform(TESFile* file);                                      // 2D
    virtual bool IsBoundObject() const;                                                    // 2E
    virtual bool IsObject() const;                                                         // 2F
    virtual bool IsMagicItem() const;                                                      // 30
    virtual bool IsWater() const;                                                          // 31
    virtual TESObjectREFR* IsReference();                                                  // 33
    virtual const TESObjectREFR* IsReference() const;                                      // 32
    virtual uint32_t GetRefCount() const;                                                  // 34
    virtual const char* GetTextForParsedSubTag(const BSFixedString& subTag) const;         // 35
    virtual void Copy(TESForm* copy);                                                      // 36
    virtual bool BelongsInGroup(FORM* groupFORM, bool allowParentGroups, bool currentOnly);   // 37
    virtual void CreateGroupData(FORM* outGroupFORM, FORM_GROUP* parentGroup);             // 38
    virtual uint32_t GetFormEditorIDLength() const;                                        // 39
    virtual const char* GetFormEditorID() const;                                           // 3A
    virtual bool SetFormEditorID(const char* editorID);                                    // 3B
    virtual bool IsParentForm();                                                           // 3C
    virtual bool IsParentFormTree();                                                       // 3D
    virtual bool IsFormTypeChild(uint8_t type);                                            // 3E
    virtual bool LoopingActivate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef);  // 3F
    virtual bool Activate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef, TESBoundObject* objectToGet,
                          int32_t count);                                                  // 40
    virtual void SetFormID(uint32_t id, bool updateFile);                                  // 41
    virtual const char* GetObjectTypeName() const;                                         // 42
    virtual bool QAvailableInGame() const;                                                 // 43
    virtual BGSMod::Template::Items* GetObjectTemplate();                                  // 44
    virtual BGSPreviewTransform* GetPreviewTransform();                                    // 45
    virtual BGSSoundTagComponent* GetSoundTagComponent();                                  // 46
    virtual uint32_t GetFilledSlots() const;                                               // 47
    virtual uint32_t GetFilledSlotsImpl() const;                                           // 48
    virtual float GetDesirability(TBO_InstanceData* instanceData, const TESForm* user) const;   // 49

    void* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
    unsigned char unknown01B[0x5];
};

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase); the item form is named by its offset
class CombatInventoryItem : public NiRefObject
{
public:
    void CombatInventoryItem_GetDescription(char* buffer, uint32_t length) const;

    TESForm* unknown010;   // 010
};

void CombatInventoryItem::CombatInventoryItem_GetDescription(char* buffer, uint32_t length) const
{
    strcpy_s(buffer, length, unknown010->GetFormEditorID());
}
}   // namespace f4m_14104dd80

// @f4 0x14104ddb0
// CombatInventoryItem::GetType   combatinventoryitem.cpp:72
namespace f4m_14104ddc0 {
class CombatInventoryItem;

int CombatInventoryItem_GetType(const CombatInventoryItem*)
{
    return 0;
}
}   // namespace f4m_14104ddc0

// @f4 0x14104ddc0
// CombatInventoryItem::GetEquipType   combatinventoryitem.cpp:73
namespace f4m_14104ddd0 {
struct Object;

struct Object
{
	char pad00[0x24];
	unsigned int u24;
};



unsigned int CombatInventoryItem_GetEquipType(Object* apThis)
{

	return ((int)apThis->u24 >> 4) & 0xf;
}
}   // namespace f4m_14104ddd0

// @f4 0x14104ddd0
// CombatInventoryItemComposite::IsValid   combatinventoryitem.cpp:80
namespace f4m_14104dde0 {
// Whether a composite item is valid: both of its items are set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
public:
    void* unknown010;   // 010
};

// src: RTTI (CombatInventoryItemComposite)
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    bool CombatInventoryItemComposite_IsValid() const;

    unsigned char unknown018[0x20];
    void* unknown038;   // 038
};

bool CombatInventoryItemComposite::CombatInventoryItemComposite_IsValid() const
{
    return unknown010 && unknown038;
}
}   // namespace f4m_14104dde0

// @f4 0x14104ddf0
// CombatInventoryItemComposite::SaveGame   combatinventoryitem.cpp:276
namespace f4m_14104de00 {
// src: RTTI
class CombatInventoryItemComposite
{
public:
    void CombatInventoryItemComposite_SaveGame(void* target);
    void CombatInventoryItem_SaveGame(void* target);

    uint8_t unk00[0x38];
    void*   item; // 0x38
};

void BGSSaveGameBuffer_SaveFormID(void* target, void* item, int flags);

// Virtual slot 3: updates the composite, then hands its item to the target.
void CombatInventoryItemComposite::CombatInventoryItemComposite_SaveGame(void* target)
{
    CombatInventoryItem_SaveGame(target);
    BGSSaveGameBuffer_SaveFormID(target, item, 0);
}
}   // namespace f4m_14104de00

// @f4 0x14104de30
// CombatInventoryItemComposite::LoadGame   combatinventoryitem.cpp:285
namespace f4m_14104de40 {
class CompositeLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(CompositeLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void BGSObjectInstance_LoadGame(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x10
void CombatInventoryItemSlot_LoadGame(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x28
void CombatFlagsT_LoadGame(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x24
void BGSLoadGameBuffer_LoadFormID(CompositeLoadBuffer* buffer, uint32_t* formID);                              // reads a form ID
void* TESForm_GetFormByNumericID(uint32_t formID);                                                            // TESForm::GetFormByID

// src: RTTI (.?AVCombatInventoryItemComposite@@, a CombatInventoryItem); fields from this function
struct CombatInventoryItemCompositeLoadView {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float unk20;          // 20
    uint32_t unk24;       // 24
    uint8_t unk28[0x10];  // 28
    void* unk38;          // 38 (a form)
};

void CombatObjectT_LoadGame(CombatInventoryItemCompositeLoadView* item, CompositeLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatInventoryItemComposite's vtable); the function's name is not known. Loads the base object,
// the member at +0x10, the float at +0x20, the members at +0x28 and +0x24, then the form at +0x38 (read as an ID).
void CombatInventoryItemComposite_LoadGame(CombatInventoryItemCompositeLoadView* item, CompositeLoadBuffer* buffer)
{
    CombatObjectT_LoadGame(item, buffer);
    BGSObjectInstance_LoadGame(item->unk10, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &item->unk20, 4, 4);
    CombatInventoryItemSlot_LoadGame(item->unk28, buffer);
    CombatFlagsT_LoadGame(&item->unk24, buffer);
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    item->unk38 = TESForm_GetFormByNumericID(formID);
}
}   // namespace f4m_14104de40

// @f4 0x14104dec0
// CombatInventoryItemComposite::GetDescription   combatinventoryitem.cpp:265
namespace f4m_14104ded0 {
extern "C" int BSsprintf(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_142d20044[];
extern "C" void* imp_strcpy_s;

struct Cls_14104ded0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x20];
    void* unk38;
};

extern "C" int CombatInventoryItemComposite_GetDescription(Cls_14104ded0* self, char* buffer, uint32_t size, int a4)
{
    void* r9 = self->unk38;
    if (r9 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(r9);
        void* rbx = self->unk10;
        const char* s1 = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(r9);
        void** vtbl2 = *reinterpret_cast<void***>(rbx);
        const char* s2 = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(rbx);
        return BSsprintf(buffer, size, DAT_142d20044, s2, s1);
    }
    void* rcx = self->unk10;
    void** vtbl = *reinterpret_cast<void***>(rcx);
    const char* s = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(rcx);
    return reinterpret_cast<int(*)(char*, size_t, const char*)>(imp_strcpy_s)(buffer, size, s);
}
}   // namespace f4m_14104ded0

// @f4 0x14104df60
// CombatInventoryItemMelee::CombatInventoryItemMelee   combatinventoryitem.cpp:300
namespace f4m_14104df70 {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;        // 0x08
};

struct Member_FUN_1402f7bf0
{
    Member_FUN_1402f7bf0(void* a) throw();
    char pad[0x10];
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem(void* a) throw() : member(a) {}
    virtual ~CombatInventoryItem() throw();

    Member_FUN_1402f7bf0 member;    // 0x10
};

struct Count_14104df70
{
    Count_14104df70() : value(0) {}
    uint32_t value;
};

struct MeleeData_14104df70
{
    MeleeData_14104df70(float f1, float f2) throw() : v20(f1), v28(0), v30(0), v38(f2) {}

    float v20;
    Count_14104df70 v24;
    void* v28;
    uint32_t v30;
    uint32_t pad34;
    float v38;
};

// src: RTTI (vtable ??_7CombatInventoryItemMelee@@6B@)
class CombatInventoryItemMelee : public CombatInventoryItem, public MeleeData_14104df70
{
public:
    CombatInventoryItemMelee(void* a, float f1, float f2) throw();
    virtual ~CombatInventoryItemMelee() throw();
};

CombatInventoryItemMelee::CombatInventoryItemMelee(void* a, float f1, float f2) throw()
    : CombatInventoryItem(a), MeleeData_14104df70(f1, f2)
{
}
}   // namespace f4m_14104df70

// @f4 0x14104dff0
// CombatInventoryItemMelee::GetMaxRange   combatinventoryitem.cpp:81
namespace f4m_14104e000 {
struct Self14104e000 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
float CombatInventoryItemMelee_GetMaxRange(Self14104e000* self)
{
    return self->value;
}
}   // namespace f4m_14104e000

// @f4 0x14104e000
// CombatInventoryItemMelee::GetOptimalRange   combatinventoryitem.cpp:82
namespace f4m_14104e010 {
// The optimal range of the item: the value at +0x38 scaled by a global factor.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_143722af0;   // a scale factor

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
public:
    void* unknown010;   // 010
};

// src: RTTI (CombatInventoryItemMelee)
class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    float CombatInventoryItemMelee_GetOptimalRange();

    unsigned char unknown018[0x20];
    float unknown038;   // 038
};

float CombatInventoryItemMelee::CombatInventoryItemMelee_GetOptimalRange()
{
    return DAT_143722af0 * unknown038;
}
}   // namespace f4m_14104e010

// @f4 0x14104e020
// CombatInventoryItemMelee::GetEquipRange   combatinventoryitem.cpp:306
namespace f4m_14104e030 {
extern "C" float DAT_1437229d0;
struct Obj {
    char m_pad_0[0x38];
    float m_f;
};

float CombatInventoryItemMelee_GetEquipRange(Obj* self) { return DAT_1437229d0 + self->m_f; }
}   // namespace f4m_14104e030

// @f4 0x14104e040
// CombatInventoryItemMelee::CalculateScore   combatinventoryitem.cpp:324
namespace f4m_14104e050 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
class BGSEquipSlot : public TESForm {
public:
  BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator> ParentSlotA;
  unsigned int uiFlags;
};
class BGSEquipIndex {
public:
  unsigned index;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern float DAT_143722c28;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refrData[0x2c0];
  const BGSEquipSlot *GetEquipSlot(BGSEquipIndex aEquipIndex) const throw();
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(const BGSObjectInstance &arCopy) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pdata = spInstanceData;
    if (pdata && _InterlockedDecrement(&pdata->refCount) == 0)
      delete pdata;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arCopy) throw() : BGSObjectInstance(arCopy) {}
};

class CombatController {
public:
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
};

class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  char itemHeader[8];
  BGSObjectInstance Item;
  char itemState[0x28 - 0x20];
  const BGSEquipSlot *pEquipSlot;
};
class CombatInventoryItemMelee : public CombatInventoryItem {
public:
  virtual float CalculateScore(CombatController *apCombatController) const throw();
  static float CalculateScore(CombatController *apCombatController,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) throw();
  float fMaxRange;
};

// src: PC_PDB_2019 0x14104e050
float CombatInventoryItemMelee::CalculateScore(CombatController *apCombatController) const throw() {
  float fScore = CalculateScore(apCombatController, BGSObjectInstanceT<TESObjectWEAP>(Item));
  const BGSEquipSlot *pSlot = pEquipSlot;
  fScore -= (pSlot->ParentSlotA.size == 0 &&
             pSlot != ActorRef(apCombatController->Attacker()).actor->GetEquipSlot(BGSEquipIndex_DEFAULT))
                ? DAT_143722c28
                : 0.0f;
  return fScore;
}
}   // namespace f4m_14104e050

// @f4 0x14104e190
// CombatInventoryItemMelee::CalculateScore   combatinventoryitem.cpp:335
namespace f4m_14104e1a0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
struct OBJ_REFR {
  char Angle[0x10];
  NiPoint3 Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xc0 - 0x30];
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class TESAmmo;
class TESCombatStyle;
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT;
class CombatFormulas {
public:
  static float CalcCombatWeaponDPS(TESForm *apActorForm, TESForm *apTargetForm,
                                   const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                   const TESAmmo *apAmmo, TESCombatStyle *apCombatStyle) throw();
};
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char pad70[0x80 - 0x70];
  TESCombatStyle *pCurrentCombatStyle;
  char behaviorState[0x178 - 0x88];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
  ActorSource Target() const throw() { return ActorSource(spCachedTarget, ActorHandle(hTarget)); }
};
class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  char itemState[0x40 - 8];
};
class CombatInventoryItemMelee : public CombatInventoryItem {
public:
  static float CalculateScore(CombatController *apCombatController,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
  float fMaxRange;
};

// src: PC_PDB_2019 0x14104e1a0
float CombatInventoryItemMelee::CalculateScore(CombatController *apCombatController,
                                               const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) {
  ActorRef spattacker(apCombatController->Attacker());
  ActorRef sptarget(apCombatController->Target());
  return CombatFormulas::CalcCombatWeaponDPS(spattacker.actor, sptarget.actor, arWeapon, 0,
                                             apCombatController->pCurrentCombatStyle);
}
}   // namespace f4m_14104e1a0

// @f4 0x14104e370
// CombatInventoryItemMelee::CheckBusy   combatinventoryitem.cpp:346
namespace f4m_14104e380 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x18];
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsMidAttack(BGSEquipIndex aIndex) const;
    bool GetBlocking() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const H& arRHS) : H(arRHS) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : H(arRHS) {}
};

// The null handle.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttackerProxy() { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    Actor* pCachedAttacker;
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();

    unsigned char pad08[0x20];
    BGSEquipSlot* pEquipSlot;
};

class CombatInventoryItemRanged : public CombatInventoryItem
{
public:
    virtual bool CheckBusy_14104e380(CombatController* apController) const;
};

// src: PC_PDB_2019 0x14104e380
bool CombatInventoryItemRanged::CheckBusy_14104e380(CombatController* apController) const
{
    CombatHandlePtr<Actor> spactor(apController->GetAttackerProxy());
    bool bBusy = spactor->IsMidAttack(spactor->GetEquipIndex(pEquipSlot)) || spactor->GetBlocking();
    if (spactor.spPtr.m_pObject)
        spactor.spPtr.m_pObject->DecRefCount();
    return bBusy;
}
}   // namespace f4m_14104e380

// @f4 0x14104e440
// CombatInventoryItemMelee::SaveGame   combatinventoryitem.cpp:354
namespace f4m_14104e450 {
struct Object
{
    uint8_t unknown000[0x38];
    float unknown038;
};

struct Array
{
    uint8_t unknown000[0x8];
    uint8_t* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

void CombatInventoryItem_SaveGame(Object* object, Array* array);
void BGSSaveGameBuffer_ExpandBuffer(Array* array, uint32_t size);

void CombatInventoryItemMelee_SaveGame(Object* object, Array* array)
{
    CombatInventoryItem_SaveGame(object, array);
    float value = object->unknown038;
    uint32_t newSize = array->unknown014 + 4;
    if (newSize > array->unknown010)
    {
        BGSSaveGameBuffer_ExpandBuffer(array, newSize);
    }
    uint32_t offset = array->unknown014;
    float* destination = (float*)(array->unknown008 + offset);
    *destination = value;
    array->unknown014 = newSize;
}
}   // namespace f4m_14104e450

// @f4 0x14104e4a0
// CombatInventoryItemMelee::LoadGame   combatinventoryitem.cpp:363
namespace f4m_14104e4b0 {
struct Stream_14104e4b0
{
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t alignment);
};

struct Part10_14104e4b0
{
    void BGSObjectInstance_LoadGame(Stream_14104e4b0* stream);
    char data[0x10];
};

struct Part28_14104e4b0
{
    void CombatInventoryItemSlot_LoadGame(Stream_14104e4b0* stream);
    char data[8];
};

struct Part24_14104e4b0
{
    void CombatFlagsT_LoadGame(Stream_14104e4b0* stream);
    char data[4];
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class CombatInventoryItem
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();

    void CombatObjectT_LoadGame(Stream_14104e4b0* stream);

    char pad08[8];
    Part10_14104e4b0 part10;    // 0x10
};

// src: RTTI (vtable ??_7CombatInventoryItemMelee@@6B@)
class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    virtual void Slot4(Stream_14104e4b0* stream);
    void CombatInventoryItemMelee_LoadGame(Stream_14104e4b0* stream);

    uint32_t v20;               // 0x20
    Part24_14104e4b0 part24;    // 0x24
    Part28_14104e4b0 part28;    // 0x28
    char pad30[8];
    uint32_t v38;               // 0x38
};

void CombatInventoryItemMelee::CombatInventoryItemMelee_LoadGame(Stream_14104e4b0* stream)
{
    CombatObjectT_LoadGame(stream);
    part10.BGSObjectInstance_LoadGame(stream);
    stream->BGSLoadGameBuffer_LoadDataEndian(&v20, 4, 4);
    part28.CombatInventoryItemSlot_LoadGame(stream);
    part24.CombatFlagsT_LoadGame(stream);
    stream->BGSLoadGameBuffer_LoadDataEndian(&v38, 4, 4);
}
}   // namespace f4m_14104e4b0

// @f4 0x14104e520
// CombatInventoryItemMelee::GetObjectType   combatinventoryitem.cpp:86
namespace f4m_14104e530 {
extern uint32_t DAT_145ad7804, DAT_145ad7800;
extern const char DAT_142d5c250[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemMelee; caches the registered type ID.
uint32_t CombatInventoryItemMelee_GetObjectType() {
    if (!(DAT_145ad7804 & 1)) {
        DAT_145ad7804 |= 1;
        return DAT_145ad7800 = CombatObjectBase_GenerateClassType(DAT_142d5c250);
    }
    return DAT_145ad7800;
}
}   // namespace f4m_14104e530

// @f4 0x14104e560
// CombatInventoryItemMelee::GetType   combatinventoryitem.cpp:83
namespace f4m_14104e570 {
class CombatInventoryItemMelee;

unsigned int CombatInventoryItemMelee_GetType(const CombatInventoryItemMelee*)
{
    return 0x1u;
}
}   // namespace f4m_14104e570

// @f4 0x14104e570
// CombatInventoryItemMelee::GetEquipType   combatinventoryitem.cpp:314
namespace f4m_14104e580 {
extern void* DAT_1459dc1b0;
void BGSObjectInstance_ctor_2(void*, void*);

struct Object
{
    uint8_t pad0[0x10];
    uint8_t m10;
};

struct Object2
{
    virtual void vf0(int);
    long m8;
};

struct Object3
{
    uint8_t pad0[0x158];
    uint8_t m158;
    uint8_t pad159[0x176];
    uint8_t m2cf;
};

struct Object4
{
    virtual void vf0();
    virtual unsigned char vf1(void*, void*);
};

struct StackObj20
{
    Object3* m0;
    Object2* m8;
};

int CombatInventoryItemMelee_GetEquipType(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    BGSObjectInstance_ctor_2(&tmp, &apArg1->m10);
    Object2* p = tmp.m8;
    if (p != 0)
    {
        if (_InterlockedDecrement(&p->m8) == 0)
        {
            p->vf0(1);
        }
    }
    if (apArg2 == 0)
    {
        return apArg2 + 1;
    }
    if (apArg2 == 1)
    {
        if (tmp.m0->m2cf == 0)
        {
            Object4* sub = (Object4*)&tmp.m0->m158;
            if (sub->vf1(DAT_1459dc1b0, tmp.m8) == 0)
            {
                return 0;
            }
        }
        return 3;
    }
    return 0;
}
}   // namespace f4m_14104e580

// @f4 0x14104e600
// CombatInventoryItemMelee::GetCategory   combatinventoryitem.cpp:84
namespace f4m_14104e610 {
// src: RTTI (CombatInventoryItemMelee, virtual slot 20; BGSObjectInstance copy). Returns 5 when the item's object
// instance passes CombatUtilities_IsSecondaryItem, otherwise 0. Real name unknown.

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;   // 08
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer() throw()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct BGSObjectInstance;
BGSObjectInstance* BGSObjectInstance_ctor_2(BGSObjectInstance* instance, const BGSObjectInstance& source) throw();   // copy
bool CombatUtilities_IsSecondaryItem(const BGSObjectInstance& instance) throw();

// src: RTTI/modding community (BGSObjectInstance: object + instance data)
struct BGSObjectInstance
{
    BGSObjectInstance(const BGSObjectInstance& rhs) { BGSObjectInstance_ctor_2(this, rhs); }

    void* object;                                  // 00
    BSTSmartPointer<TBO_InstanceData> instanceData; // 08
};

// src: RTTI (CombatInventoryItemMelee)
class CombatInventoryItemMelee
{
public:
    virtual ~CombatInventoryItemMelee();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual uint32_t CombatInventoryItemMelee_GetCategory();

    void* unk08;                 // 08
    BGSObjectInstance item;      // 10
};

uint32_t CombatInventoryItemMelee::CombatInventoryItemMelee_GetCategory()
{
    BGSObjectInstance instance(item);
    return CombatUtilities_IsSecondaryItem(instance) ? 5 : 0;
}
}   // namespace f4m_14104e610

// @f4 0x14104e790
// CombatInventoryItemRanged::QAmmo   combatinventoryitem.cpp:395
namespace f4m_14104e7a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* CombatInventoryItemRanged_QAmmo(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_14104e7a0

// @f4 0x14104e7a0
// CombatInventoryItemRanged::GetMinRange   combatinventoryitem.cpp:87
namespace f4m_14104e7b0 {
struct Self14104e7b0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - float accessor at offset 0x40
float CombatInventoryItemRanged_GetMinRange(Self14104e7b0* self)
{
    return self->value;
}
}   // namespace f4m_14104e7b0

// @f4 0x14104e7b0
// CombatInventoryItemRanged::GetMaxRange   combatinventoryitem.cpp:88
namespace f4m_14104e7c0 {
struct Self14104e7c0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; int f040;
    float value;
};

// src: reasoned - float accessor at offset 0x44
float CombatInventoryItemRanged_GetMaxRange(Self14104e7c0* self)
{
    return self->value;
}
}   // namespace f4m_14104e7c0

// @f4 0x14104e7c0
// CombatInventoryItemRanged::GetOptimalRange   combatinventoryitem.cpp:89
namespace f4m_14104e7d0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    float unk48;
};

float CombatInventoryItemRanged_GetOptimalRange(C* self)
{
    return self->unk48;
}
}   // namespace f4m_14104e7d0

// @f4 0x14104e7d0
// CombatInventoryItemRanged::GetEquipRange   combatinventoryitem.cpp:90
namespace f4m_14104e7e0 {
// The object whose float at 0x44 is read.
struct FloatHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    float value;
};

float CombatInventoryItemRanged_GetEquipRange(FloatHolder* self)
{
    return self->value;
}
}   // namespace f4m_14104e7e0

// @f4 0x14104e7e0
// CombatInventoryItemRanged::CalculateScore   combatinventoryitem.cpp:413
namespace f4m_14104e7f0 {
struct ItemForm;
struct Ammunition;
struct CombatContext;

struct ItemInstanceData
{
    virtual void Destroy(uint32_t deletionFlags);
    volatile long references;
};

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;

    void Release()
    {
        ItemInstanceData* instance = data;
        if (instance && !_InterlockedDecrement(&instance->references))
            instance->Destroy(1);
    }
};

struct RangedInventoryItem
{
    const void* dispatch;
    uint32_t references;
    ObjectInstance instance;
    uint8_t selectionState[0x18];
    Ammunition* ammo;
    uint32_t ammoCount;
    float range;
};

void BGSObjectInstance_ctor_2(ObjectInstance* destination, const ObjectInstance* source);
void BGSObjectInstance_ctor(ObjectInstance* destination, ItemForm* form, ItemInstanceData* data);
float CombatInventoryItemRanged_CalculateScore(CombatContext* context, ObjectInstance* instance, Ammunition* ammo, float range);

float CombatInventoryItemRanged_CalculateScore_2(const RangedInventoryItem* item, CombatContext* context)
{
    Ammunition* ammo = item->ammo;
    const float range = item->range;
    ObjectInstance current;
    BGSObjectInstance_ctor_2(&current, &item->instance);
    ObjectInstance argument;
    BGSObjectInstance_ctor(&argument, current.form, current.data);
    const float result = CombatInventoryItemRanged_CalculateScore(context, &argument, ammo, range);
    argument.Release();
    current.Release();
    return result;
}
}   // namespace f4m_14104e7f0

// @f4 0x14104eae0
// CombatInventoryItemRanged::Clone   combatinventoryitem.cpp:93
namespace f4m_14104eaf0 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatInventoryItem_ctor(Result1*, Object*);

Result1* CombatInventoryItemRanged_Clone(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x50, 0, false));
	if (r1)
	{
	CombatInventoryItem_ctor(r1, apThis);
	r1->pVtable = DAT_142d5c0f8;
	unsigned __int64 v0 = apThis->u38;
	r1->pVtable = DAT_142d5c278;
	r1->u38 = v0;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14104eaf0

// @f4 0x14104eb80
// CombatInventoryItemRanged::CheckBusy   combatinventoryitem.cpp:451
namespace f4m_14104eb90 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x18];
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsMidAttack(BGSEquipIndex aIndex) const;
    bool GetBlocking() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const H& arRHS) : H(arRHS) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : H(arRHS) {}
};

// The null handle.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttackerProxy() { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    Actor* pCachedAttacker;
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();

    unsigned char pad08[0x20];
    BGSEquipSlot* pEquipSlot;
};

class CombatInventoryItemRanged : public CombatInventoryItem
{
public:
    virtual bool CheckBusy(CombatController* apController) const;
};

// src: PC_PDB_2019 0x14104eb90
bool CombatInventoryItemRanged::CheckBusy(CombatController* apController) const
{
    CombatHandlePtr<Actor> spactor(apController->GetAttackerProxy());
    bool bBusy = spactor->IsMidAttack(spactor->GetEquipIndex(pEquipSlot)) || spactor->GetBlocking();
    if (spactor.spPtr.m_pObject)
        spactor.spPtr.m_pObject->DecRefCount();
    return bBusy;
}
}   // namespace f4m_14104eb90

// @f4 0x14104ec50
// CombatInventoryItemRanged::SaveGame   combatinventoryitem.cpp:459
namespace f4m_14104ec60 {
// Prepares the owner before the transfer.  src: reasoned name
extern "C" void CombatInventoryItem_SaveGame(void* self);

// Sets the first element of the buffer.  src: reasoned name
extern "C" void BGSSaveGameBuffer_SaveFormID(void* buffer, void* value, int mode);

// Copies the buffer into the target.  src: reasoned name
extern "C" void CombatRange_SaveGame(void* target, void* buffer);

// Grows the buffer to the given byte size.  src: reasoned name
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t size);

// Byte-addressed growable buffer.  src: reasoned name
struct GrowBuffer {
    char pad000[8];
    char* data;         // +8
    uint32_t capacity;  // +0x10
    uint32_t size;      // +0x14
};

// Object whose value is appended to the buffer.  src: reasoned name
struct Obj {
    char pad000[0x38];
    void* value38;      // +0x38
    char field40[8];    // +0x40
    float value48;      // +0x48
};

// Appends the object's float value to the buffer.  src: reasoned name
void CombatInventoryItemRanged_SaveGame(Obj* self, GrowBuffer* buffer)
{
    CombatInventoryItem_SaveGame(self);
    BGSSaveGameBuffer_SaveFormID(buffer, self->value38, 0);
    CombatRange_SaveGame(&self->field40, buffer);

    float value = self->value48;
    uint32_t newSize = buffer->size + 4;
    if (newSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    *(float*)(buffer->data + buffer->size) = value;
    buffer->size = newSize;
}
}   // namespace f4m_14104ec60

// @f4 0x14104ecd0
// CombatInventoryItemRanged::LoadGame   combatinventoryitem.cpp:469
namespace f4m_14104ece0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Member48_Object k48;
};

void CombatInventoryItemComposite_LoadGame();
void CombatRange_LoadGame(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatInventoryItemRanged_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatInventoryItemComposite_LoadGame();
	CombatRange_LoadGame(&apThis->k40, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k48, 4, 4);
}
}   // namespace f4m_14104ece0

// @f4 0x14104ed20
// CombatInventoryItemRanged::GetObjectType   combatinventoryitem.cpp:94
namespace f4m_14104ed30 {
extern uint32_t DAT_145ad780c, DAT_145ad7808;
extern const char DAT_142d5c320[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemRanged; caches the registered type ID.
uint32_t CombatInventoryItemRanged_GetObjectType() {
    if (!(DAT_145ad780c & 1)) {
        DAT_145ad780c |= 1;
        return DAT_145ad7808 = CombatObjectBase_GenerateClassType(DAT_142d5c320);
    }
    return DAT_145ad7808;
}
}   // namespace f4m_14104ed30

// @f4 0x14104ed60
// CombatInventoryItemRanged::GetType   combatinventoryitem.cpp:91
namespace f4m_14104ed70 {
class CombatInventoryItemRanged;

unsigned int CombatInventoryItemRanged_GetType(const CombatInventoryItemRanged*)
{
    return 0x2u;
}
}   // namespace f4m_14104ed70

// @f4 0x14104ed70
// CombatInventoryItemRanged::GetEquipType   combatinventoryitem.cpp:404
namespace f4m_14104ed80 {
extern "C" int32_t CombatInventoryItemRanged_GetEquipType(void* arg1, int32_t arg2)
{
    if (arg2 == 0)
    {
        return 2;
    }
    if (arg2 == 1)
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14104ed80

// @f4 0x14104ed90
// CombatInventoryItemRanged::GetCategory   combatinventoryitem.cpp:92
namespace f4m_14104eda0 {
struct TESForm;

struct TBO_InstanceData
{
    void* __vftable;
    volatile long uiRefCount;
};

struct BGSObjectInstance
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct CombatInventoryItemRanged
{
    void* __vftable;
    unsigned int m_uiRefCount;
    BGSObjectInstance Item;
};

bool CombatUtilities_IsSecondaryItem(const BGSObjectInstance* a_obj);
void BGSObjectInstance_ctor_2(BGSObjectInstance* a_dst, const BGSObjectInstance* a_src);

unsigned int CombatInventoryItemRanged_GetCategory(CombatInventoryItemRanged* a_this) // src: PDB 1.10.155
{
    BGSObjectInstance arItem;
    BGSObjectInstance_ctor_2(&arItem, &a_this->Item);
    bool isSecondary = CombatUtilities_IsSecondaryItem(&arItem);
    TBO_InstanceData* pPtr = arItem.spInstanceData;
    unsigned int category = isSecondary ? 5 : 0;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
    {
        ((void(__fastcall *)(TBO_InstanceData*, __int64))(void*)((void**)pPtr->__vftable)[0])(pPtr, 1);
    }
    return category;
}
}   // namespace f4m_14104eda0

// @f4 0x14104ede0
// CombatInventoryItemThrown::CombatInventoryItemThrown   combatinventoryitem.cpp:487
namespace f4m_14104edf0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142d5c348[];
void CombatInventoryItemRanged_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

Object* CombatInventoryItemThrown_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	CombatInventoryItemRanged_ctor(apThis, auiArg1, auiArg2, auiArg3, auiArg4);
	apThis->pVtable = DAT_142d5c348;
	return apThis;
}
}   // namespace f4m_14104edf0

// @f4 0x14104ee20
// CombatInventoryItemThrown::GetEquipRange   combatinventoryitem.cpp:95
namespace f4m_14104ee30 {
extern "C" float DAT_143722a00;
struct Obj {
    char m_pad_0[0x44];
    float m_f;
};

float CombatInventoryItemThrown_GetEquipRange(Obj* self) { return DAT_143722a00 + self->m_f; }
}   // namespace f4m_14104ee30

// @f4 0x14104ee40
// CombatInventoryItemThrown::Clone   combatinventoryitem.cpp:96
namespace f4m_14104ee50 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
extern void* DAT_142d5c348[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatInventoryItem_ctor(Result1*, Object*);

Result1* CombatInventoryItemThrown_Clone(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x50, 0, false));
	if (r1)
	{
	CombatInventoryItem_ctor(r1, apThis);
	r1->pVtable = DAT_142d5c0f8;
	unsigned __int64 v0 = apThis->u38;
	r1->pVtable = DAT_142d5c278;
	r1->u38 = v0;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	r1->pVtable = DAT_142d5c348;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14104ee50

// @f4 0x14104efb0
// CombatInventoryItemThrown::GetObjectType   combatinventoryitem.cpp:97
namespace f4m_14104efc0 {
extern uint32_t DAT_145ad7814, DAT_145ad7810;
extern const char DAT_142d5c3f0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemThrown; caches the registered type ID.
uint32_t CombatInventoryItemThrown_GetObjectType() {
    if (!(DAT_145ad7814 & 1)) {
        DAT_145ad7814 |= 1;
        return DAT_145ad7810 = CombatObjectBase_GenerateClassType(DAT_142d5c3f0);
    }
    return DAT_145ad7810;
}
}   // namespace f4m_14104efc0

// @f4 0x14104eff0
// CombatInventoryItemGrenade::CombatInventoryItemGrenade   combatinventoryitem.cpp:509
namespace f4m_14104f000 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142d5c418[];
void CombatInventoryItemRanged_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

Object* CombatInventoryItemGrenade_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	CombatInventoryItemRanged_ctor(apThis, auiArg1, auiArg2, auiArg3, auiArg4);
	apThis->pVtable = DAT_142d5c418;
	return apThis;
}
}   // namespace f4m_14104f000

// @f4 0x14104f030
// CombatInventoryItemGrenade::GetEquipRange   combatinventoryitem.cpp:98
namespace f4m_14104f040 {
// Returns the global base value plus the object's +0x44 offset.
// src: reasoned name unknown; kept as the placeholder.

extern float DAT_1437229e8;

struct Object14104f040 {
    uint8_t unk00[0x44];
    float offset;

    float CombatInventoryItemGrenade_GetEquipRange();
};

float Object14104f040::CombatInventoryItemGrenade_GetEquipRange()
{
    return DAT_1437229e8 + offset;
}
}   // namespace f4m_14104f040

// @f4 0x14104f050
// CombatInventoryItemGrenade::Clone   combatinventoryitem.cpp:100
namespace f4m_14104f060 {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
extern void* DAT_142d5c418[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatInventoryItem_ctor(Result1*, Object*);

Result1* CombatInventoryItemGrenade_Clone(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x50, 0, false));
	if (r1)
	{
	CombatInventoryItem_ctor(r1, apThis);
	r1->pVtable = DAT_142d5c0f8;
	unsigned __int64 v0 = apThis->u38;
	r1->pVtable = DAT_142d5c278;
	r1->u38 = v0;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	r1->pVtable = DAT_142d5c418;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14104f060

// @f4 0x14104f100
// CombatInventoryItemGrenade::GetObjectType   combatinventoryitem.cpp:101
namespace f4m_14104f110 {
extern uint32_t DAT_145ad781c, DAT_145ad7818;
extern const char DAT_142d5c4c0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemGrenade; caches the registered type ID.
uint32_t CombatInventoryItemGrenade_GetObjectType() {
    if (!(DAT_145ad781c & 1)) {
        DAT_145ad781c |= 1;
        return DAT_145ad7818 = CombatObjectBase_GenerateClassType(DAT_142d5c4c0);
    }
    return DAT_145ad7818;
}
}   // namespace f4m_14104f110

// @f4 0x14104f140
// CombatInventoryItemGrenade::GetCategory   combatinventoryitem.cpp:99
namespace f4m_14104f150 {
class CombatInventoryItemGrenade;

unsigned int CombatInventoryItemGrenade_GetCategory(const CombatInventoryItemGrenade*)
{
    return 0x5u;
}
}   // namespace f4m_14104f150

// @f4 0x14104f150
// CombatInventoryItemShield::CombatInventoryItemShield   combatinventoryitem.cpp:521
namespace f4m_14104f160 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    float m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    float m38; // +0x38
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d5c048[];
extern unsigned char DAT_142d5c4e8[];
void BGSObjectInstance_ctor_2(void*);

void* CombatInventoryItemShield_ctor(Object* apArg1, void* apArg2, float apArg3, float apArg4)
{
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = DAT_142d5c048;
    BGSObjectInstance_ctor_2(&apArg1->m10);
    apArg1->m20 = apArg3;
    apArg1->m24 = 0;
    apArg1->m28 = 0;
    (&apArg1->m30)[0] = 0;
    apArg1->m38 = apArg4;
    apArg1->m0 = DAT_142d5c4e8;
    return apArg1;
}
}   // namespace f4m_14104f160

// @f4 0x14104f1e0
// CombatInventoryItemShield::GetMaxRange   combatinventoryitem.cpp:102
namespace f4m_14104f1f0 {
struct Self14104f1f0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
float CombatInventoryItemShield_GetMaxRange(Self14104f1f0* self)
{
    return self->value;
}
}   // namespace f4m_14104f1f0

// @f4 0x14104f1f0
// CombatInventoryItemShield::GetOptimalRange   combatinventoryitem.cpp:103
namespace f4m_14104f200 {
struct ScaledFloatOwner {
    uint8_t unk00[0x38];
    float value;   // 38
};

extern float DAT_143722af0;   // the scale

// src: the function's name is not known. Returns the +0x38 value times DAT_143722af0.
float CombatInventoryItemShield_GetOptimalRange(ScaledFloatOwner* owner)
{
    return DAT_143722af0 * owner->value;
}
}   // namespace f4m_14104f200

// @f4 0x14104f210
// CombatInventoryItemShield::GetEquipRange   combatinventoryitem.cpp:527
namespace f4m_14104f220 {
extern "C" float DAT_143722a18;
struct Obj {
    char m_pad_0[0x38];
    float m_f;
};

float CombatInventoryItemShield_GetEquipRange(Obj* self) { return DAT_143722a18 + self->m_f; }
}   // namespace f4m_14104f220

// @f4 0x14104f230
// CombatInventoryItemShield::CalculateScore   combatinventoryitem.cpp:535
namespace f4m_14104f240 {
// addr: 0x14104f240
// src: public symbol name, PC_PDB_2019 0x14104f240
// CombatInventoryItemShield_14104f240::CombatInventoryItemShield_CalculateScore: the score this shield adds in a
// combat. The attacker handle is resolved to a smart pointer so the reference it
// holds is released again; the shield's own form is copied through its instance
// data, whose value is the score.

// Gamebryo's reference-counted base (private stand-in until include/ has it).
class NiRefObject_14104f240
{
public:
    virtual ~NiRefObject_14104f240() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        long uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((uiNewRefCount & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

// Gamebryo's reference-counting pointer (private stand-in until include/ has it).
template <class T>
class NiPointer_14104f240
{
public:
    NiPointer_14104f240() : m_pObject(0) {}
    ~NiPointer_14104f240() throw() { if (m_pObject) m_pObject->kRef.DecRefCount(); }

    T* m_pObject;
};

class Actor_14104f240
{
public:
    uint8_t unk000[0x20];
    NiRefObject_14104f240 kRef;                      // 0x20
};

// BSPointerHandleManagerInterface<Actor_14104f240, HandleManager>::GetSmartPointer
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(const void* apHandle, NiPointer_14104f240<Actor_14104f240>* apSmartPointer) throw();

// A 32-bit object handle (private stand-in for BSUntypedPointerHandle<21,5>).
class BSPointerHandle_14104f240
{
public:
    uint32_t uiHandle;
};

// The attacker handle is read from a shared zero slot once it has been resolved.
extern "C" BSPointerHandle_14104f240 BSUntypedPointerHandle_hNull;

class HandleHolder_14104f240
{
public:
    HandleHolder_14104f240(Actor_14104f240* apActor, BSPointerHandle_14104f240 ahHandle) throw() : pActor(apActor), hHandle(apActor ? BSUntypedPointerHandle_hNull : ahHandle) {}
    Actor_14104f240* pActor;
    BSPointerHandle_14104f240 hHandle;
    NiPointer_14104f240<Actor_14104f240> spActor;

    BSPointerHandle_14104f240 Resolve(BSPointerHandle_14104f240 ahHandle) const { return pActor ? BSUntypedPointerHandle_hNull : ahHandle; }
};

class CombatController_14104f240
{
public:
    uint8_t unk000[0x68];
    BSPointerHandle_14104f240 hAttacker;             // 0x68
    uint8_t unk06C[0x10C];
    Actor_14104f240* spCachedAttacker;               // 0x178
};

// The data of a shield's object instance: its own value overrides the form's.
// Its release is a virtual call through its own vtable at slot zero.
class TBO_InstanceData_14104f240
{
public:
    virtual void DeleteThis(unsigned int abDelete) throw();  // 0x00
    long refCount;                           // 0x08
    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
    uint8_t unk00C[0x54 - 0x0C];
    uint16_t uiValue;                        // 0x54
};

// An instance of a game object: the form and the instance data that overrides it.
// src: PC_PDB_2019 (BGSObjectInstance_14104f240)
class BGSObjectInstance_14104f240
{
public:
    BGSObjectInstance_14104f240(const BGSObjectInstance_14104f240& arOther) throw() { BGSObjectInstance_ctor_2(arOther); }
    BGSObjectInstance_14104f240(class TESForm_14104f240* apForm, class TBO_InstanceData_14104f240* apData) throw() { BGSObjectInstance_ctor(apForm, apData); }
    void BGSObjectInstance_ctor_2(const BGSObjectInstance_14104f240& arOther) throw();
    void BGSObjectInstance_ctor(class TESForm_14104f240* apForm, class TBO_InstanceData_14104f240* apData) throw();
    ~BGSObjectInstance_14104f240() throw() { if (pData) pData->DecRefCount(); }

    class TESForm_14104f240* pForm;                  // 0x00
    class TBO_InstanceData_14104f240* pData;         // 0x08
};

// The shield form itself, carrying the same value when there is no instance data.
class TESForm_14104f240
{
public:
    uint8_t unk000[0x2a4];
    uint16_t uiValue;                      // 0x2a4
};

// The common part of every combat inventory entry (its base class, 8 bytes).
class CombatInventoryItem_14104f240
{
public:
    uint32_t unk000;
    uint32_t unk004;
};

// The combat inventory entry the shield is used from.
class CombatInventoryItemShield_14104f240 : public CombatInventoryItem_14104f240
{
public:
    virtual float CombatInventoryItemShield_CalculateScore(CombatController_14104f240* apCombatController) const throw();

    BGSObjectInstance_14104f240 ObjectInstance;      // 0x10

};

float CombatInventoryItemShield_14104f240::CombatInventoryItemShield_CalculateScore(CombatController_14104f240* apCombatController) const throw()
{
    BGSObjectInstance_14104f240 instance(ObjectInstance);
    BGSObjectInstance_14104f240 data(instance.pForm, instance.pData);

    HandleHolder_14104f240 holder(apCombatController->spCachedAttacker, apCombatController->hAttacker);
    if (holder.hHandle.uiHandle)
        BSPointerHandleManagerInterface_GetSmartPointer(&holder.hHandle, &holder.spActor);

    uint16_t uiValue = data.pData ? data.pData->uiValue : data.pForm->uiValue;
    float score = (float)uiValue;

    return score;
}
}   // namespace f4m_14104f240

// @f4 0x14104f410
// CombatInventoryItemShield::Clone   combatinventoryitem.cpp:106
namespace f4m_14104f420 {
// src: PC_PDB_2019 0x14104f420 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d5c4e8[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void CombatInventoryItem_ctor(uint8_t*, uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* CombatInventoryItemShield_Clone(uint8_t* self)
{
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    uint8_t* r0 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)(0 + 0x40), 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        CombatInventoryItem_ctor(r0, self);
        *(uint64_t*)(r0) = (uint64_t)DAT_142d5c4e8;
        *(uint32_t*)(r0 + 0x38) = *(uint32_t*)(self + 0x38);
        return r0;
    } else {
        return r0;
    }
}
}   // namespace f4m_14104f420

// @f4 0x14104f4a0
// CombatInventoryItemShield::CheckBusy   combatinventoryitem.cpp:553
namespace f4m_14104f4b0 {
// addr: 0x14104f4b0
// src: Fallout 4 PC_PDB_2019 0x14104f4b0 (CombatInventoryItemShield::CheckBusy)

class NiRefObject_14104f4b0
{
public:
	virtual ~NiRefObject_14104f4b0();
	virtual void DeleteThis() throw();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm_14104f4b0
{
public:
	virtual ~TESForm_14104f4b0();

	unsigned char pad08[0x18];
};

class Actor_14104f4b0 : public TESForm_14104f4b0, public NiRefObject_14104f4b0
{
public:
};

template <class T>
class NiPointer_14104f4b0
{
public:
	NiPointer_14104f4b0(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer_14104f4b0(NiPointer_14104f4b0&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	NiPointer_14104f4b0& operator=(NiPointer_14104f4b0&& arPointer)
	{
		T* old = m_pObject;
		m_pObject = arPointer.m_pObject;
		arPointer.m_pObject = 0;
		if (old)
		{
			old->DecRefCount();
		}
		return *this;
	}
	~NiPointer_14104f4b0() throw()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_14104f4b0
{
public:
	BSUntypedPointerHandle_14104f4b0() : iHandle(0) {}
	BSUntypedPointerHandle_14104f4b0(const BSUntypedPointerHandle_14104f4b0& arHandle) : iHandle(arHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_14104f4b0<21, 5> >
class BSPointerHandle_14104f4b0
{
public:
	bool IsValid() const { return Handle.iHandle != 0; }

	HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle_14104f4b0<Actor_14104f4b0>& arHandle, NiPointer_14104f4b0<Actor_14104f4b0>& arSmartPointer) throw();
// Actor::IsBashing
bool Actor_IsBashing(const Actor_14104f4b0* apActor) throw();
// Actor::GetBlocking
bool Actor_GetBlocking(const Actor_14104f4b0* apActor) throw();

// The invalid (null) Actor_14104f4b0 handle (no symbol yet).
extern const BSPointerHandle_14104f4b0<Actor_14104f4b0> g_1438cce04;

class CombatController_14104f4b0
{
public:
	unsigned char pad00[0x68];
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hAttacker;
	unsigned char pad6c[0x178 - 0x6c];
	NiPointer_14104f4b0<Actor_14104f4b0> spCachedAttacker;
};

class CombatInventoryItem_14104f4b0
{
public:
	virtual ~CombatInventoryItem_14104f4b0();
	virtual bool CheckBusy(CombatController_14104f4b0* apCombatController) const;

	unsigned char pad08[0x38 - 8];
};

class CombatInventoryItemShield_14104f4b0 : public CombatInventoryItem_14104f4b0
{
public:
	bool CombatInventoryItemShield_CheckBusy(CombatController_14104f4b0* apCombatController) const;

	float fMaxRange;
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_14104f4b0
{
	CombatActorRef_14104f4b0(BSPointerHandle_14104f4b0<Actor_14104f4b0> aHandle, Actor_14104f4b0* apCachedActor) throw() :
		pCachedActor(apCachedActor),
		hActor(apCachedActor ? g_1438cce04 : aHandle)
	{
	}

	Actor_14104f4b0* pCachedActor;
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_14104f4b0
{
	CombatActorLookup_14104f4b0(const CombatActorRef_14104f4b0& arRef) throw()
	{
		if (arRef.hActor.IsValid())
		{
			BSPointerHandleManagerInterface_GetSmartPointer(arRef.hActor, spActor);
			pActor = spActor;
		}
		else
		{
			pActor = arRef.pCachedActor;
		}
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

struct CombatActorPointer_14104f4b0
{
	CombatActorPointer_14104f4b0(CombatActorLookup_14104f4b0&& arLookup) throw() :
		spActor(static_cast<NiPointer_14104f4b0<Actor_14104f4b0>&&>(arLookup.spActor)),
		pActor(arLookup.pActor)
	{
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

// CombatInventoryItemShield::CheckBusy
bool CombatInventoryItemShield_14104f4b0::CombatInventoryItemShield_CheckBusy(CombatController_14104f4b0* apCombatController) const
{
	CombatActorPointer_14104f4b0 spattacker(CombatActorLookup_14104f4b0(CombatActorRef_14104f4b0(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
	return Actor_IsBashing(spattacker.pActor) || Actor_GetBlocking(spattacker.pActor);
}
}   // namespace f4m_14104f4b0

// @f4 0x14104f550
// CombatInventoryItemShield::SaveGame   combatinventoryitem.cpp:561
namespace f4m_14104f560 {
// CombatInventoryItemShield::SaveGame  // src: PDB 1.10.155
struct CombatInventoryItem {
    unsigned char reserved[0x38];
};

struct CombatInventoryItemShield : CombatInventoryItem {
    float fMaxRange;
};

struct BGSSaveFormBuffer {
    unsigned char reserved[8];
    unsigned char* pBuffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void CombatInventoryItem_SaveGame(CombatInventoryItemShield* aThis, BGSSaveFormBuffer* aBuffer);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* aBuffer, uint32_t aNewSize);

void CombatInventoryItemShield_SaveGame(CombatInventoryItemShield* aThis, BGSSaveFormBuffer* aBuffer)
{
    CombatInventoryItem_SaveGame(aThis, aBuffer);
    float fMaxRange = aThis->fMaxRange;
    uint32_t newPos = aBuffer->iBufferPosition + 4;
    if (newPos > aBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(aBuffer, newPos);
    *(float*)(aBuffer->pBuffer + aBuffer->iBufferPosition) = fMaxRange;
    aBuffer->iBufferPosition = newPos;
}
}   // namespace f4m_14104f560

// @f4 0x14104f5b0
// CombatInventoryItemShield::LoadGame   combatinventoryitem.cpp:570
namespace f4m_14104f5c0 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x10];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
	Member38_Object k38;
};

void CombatObjectT_LoadGame();
void BGSObjectInstance_LoadGame(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatInventoryItemSlot_LoadGame(void*, unsigned __int64);
void CombatFlagsT_LoadGame(void*, unsigned __int64);

void CombatInventoryItemShield_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_LoadGame();
	BGSObjectInstance_LoadGame(&apThis->k10, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k20, 4, 4);
	CombatInventoryItemSlot_LoadGame(&apThis->k28, auiArg1);
	CombatFlagsT_LoadGame(&apThis->k24, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k38, 4, 4);
}
}   // namespace f4m_14104f5c0

// @f4 0x14104f630
// CombatInventoryItemShield::GetObjectType   combatinventoryitem.cpp:107
namespace f4m_14104f640 {
extern uint32_t DAT_145ad7824, DAT_145ad7820;
extern const char DAT_142d5c590[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemShield; caches the registered type ID.
uint32_t CombatInventoryItemShield_GetObjectType() {
    if (!(DAT_145ad7824 & 1)) {
        DAT_145ad7824 |= 1;
        return DAT_145ad7820 = CombatObjectBase_GenerateClassType(DAT_142d5c590);
    }
    return DAT_145ad7820;
}
}   // namespace f4m_14104f640

// @f4 0x14104f670
// CombatInventoryItemShield::GetType   combatinventoryitem.cpp:104
namespace f4m_14104f680 {
class CombatInventoryItemShield;

unsigned int CombatInventoryItemShield_GetType(const CombatInventoryItemShield*)
{
    return 0x3u;
}
}   // namespace f4m_14104f680

// @f4 0x14104f680
// CombatInventoryItemShield::GetCategory   combatinventoryitem.cpp:105
namespace f4m_14104f690 {
class CombatInventoryItemShield;

unsigned int CombatInventoryItemShield_GetCategory(const CombatInventoryItemShield*)
{
    return 0x3u;
}
}   // namespace f4m_14104f690

// @f4 0x14104f690
// CombatInventoryItemOneHandedBlock::CombatInventoryItemOneHandedBlock   combatinventoryitem.cpp:585
namespace f4m_14104f6a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    float m20;
    int m24;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    float m38;
};

struct Object2
{
    virtual void vf0(int);
    int m8;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object2* m8;
};

extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d5c048[];
extern unsigned char DAT_142d5c4e8[];
extern unsigned char DAT_142d5c5b8[];
void BGSObjectInstance_ctor(void*, void*, int);
void BGSObjectInstance_ctor_2(void*, void*);

void* CombatInventoryItemOneHandedBlock_ctor(Object* apArg1, void* apArg2, float apArg3, float apArg4)
{
    StackObj20 tmp;
    BGSObjectInstance_ctor(&tmp, apArg2, 0);
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = DAT_142d5c048;
    BGSObjectInstance_ctor_2(&apArg1->m10, &tmp);
    Object2* refCount = tmp.m8;
    apArg1->m20 = apArg3;
    apArg1->m24 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m38)[0] = apArg4;
    (&apArg1->m0)[0] = DAT_142d5c4e8;
    if (refCount != 0)
    {
        if (_InterlockedDecrement((long*)&refCount->m8) == 0)
        {
            void** vtable = *(void***)refCount;
            int arg = 0 + 1;
            ((void (__stdcall*)(Object2*, int))vtable[0])(refCount, arg);
        }
    }
    apArg1->m0 = DAT_142d5c5b8;
    return apArg1;
}
}   // namespace f4m_14104f6a0

// @f4 0x14104f750
// CombatInventoryItemOneHandedBlock::CalculateScore   combatinventoryitem.cpp:109
namespace f4m_14104f760 {
struct Self14104f760 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float CombatInventoryItemOneHandedBlock_CalculateScore(Self14104f760* self)
{
    return self->value;
}
}   // namespace f4m_14104f760

// @f4 0x14104f760
// CombatInventoryItemOneHandedBlock::Clone   combatinventoryitem.cpp:110
namespace f4m_14104f770 {
extern const void* const DAT_142d5c4e8[];
extern const void* const DAT_142d5c5b8[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

// src: RTTI
struct CombatInventoryItemOneHandedBlock
{
    const void* const* vtable; 
    uint8_t unk08[0x30];
    int unk38;                 
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void CombatInventoryItem_ctor(CombatInventoryItemOneHandedBlock* item, const void* source);

CombatInventoryItemOneHandedBlock* CombatInventoryItemOneHandedBlock_Clone(const void* source)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    CombatInventoryItemOneHandedBlock* item = (CombatInventoryItemOneHandedBlock*)MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, 0);
    if (item)
    {
        CombatInventoryItem_ctor(item, source);
        item->vtable = DAT_142d5c4e8;
        int value = *(const int*)((const uint8_t*)source + 0x38);
        item->vtable = DAT_142d5c5b8;
        item->unk38 = value;

        return item;
    }

    return 0;
}
}   // namespace f4m_14104f770

// @f4 0x14104f960
// CombatInventoryItemOneHandedBlock::GetObjectType   combatinventoryitem.cpp:111
namespace f4m_14104f970 {
extern uint32_t DAT_145ad782c, DAT_145ad7828;
extern const char DAT_142d5c660[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemOneHandedBlock; caches the registered type ID.
uint32_t CombatInventoryItemOneHandedBlock_GetObjectType() {
    if (!(DAT_145ad782c & 1)) {
        DAT_145ad782c |= 1;
        return DAT_145ad7828 = CombatObjectBase_GenerateClassType(DAT_142d5c660);
    }
    return DAT_145ad7828;
}
}   // namespace f4m_14104f970

// @f4 0x14104f9a0
// CombatInventoryItemOneHandedBlock::GetCategory   combatinventoryitem.cpp:108
namespace f4m_14104f9b0 {
class CombatInventoryItemOneHandedBlock;

unsigned int CombatInventoryItemOneHandedBlock_GetCategory(const CombatInventoryItemOneHandedBlock*)
{
    return 0x6u;
}
}   // namespace f4m_14104f9b0

// @f4 0x14104f9b0
// CombatInventoryItemTorch::CombatInventoryItemTorch   combatinventoryitem.cpp:622
namespace f4m_14104f9c0 {
uint64_t BGSObjectInstance_ctor(uint64_t, uint64_t, uint32_t);
uint64_t BGSObjectInstance_ctor_2(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14104f9c0_7d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142c4cc38[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char DAT_142d5c048[];
extern unsigned char DAT_142d5c698[];

uint64_t CombatInventoryItemTorch_ctor(uint64_t arg1, uint64_t arg2, float arg3, float arg4)
{
    struct LocalRecord1 {
        uint8_t unusedData0[8];
        uint64_t value8;
    };
    LocalRecord1 localRecord1;
    BGSObjectInstance_ctor(reinterpret_cast<uintptr_t>(&localRecord1), arg2, 0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d5c048);
    BGSObjectInstance_ctor_2(arg1 + 0x10, reinterpret_cast<uintptr_t>(&localRecord1));
    const uint64_t value881 = localRecord1.value8;
    *reinterpret_cast<float*>(arg1 + 0x20) = arg3;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    if (!(value881 == 0)) {
        const uint32_t atomicValue1131 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value881)->value));
        if (!(atomicValue1131 != 0)) {
            const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(value881);
            reinterpret_cast<DispatchInterface14104f9c0_7d*>(value881)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1));
        }
    }
    *reinterpret_cast<float*>(arg1 + 0x38) = arg4;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d5c698);
    return arg1;
}
}   // namespace f4m_14104f9c0

// @f4 0x14104fa60
// CombatInventoryItemTorch::GetMaxRange   combatinventoryitem.cpp:112
namespace f4m_14104fa70 {
// CombatInventoryItemTorch; src: RTTI. include/ does not define it yet.
struct CombatInventoryItemTorch {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    float unk38;
};

float CombatInventoryItemTorch_GetMaxRange(CombatInventoryItemTorch* self)
{
    return self->unk38;
}
}   // namespace f4m_14104fa70

// @f4 0x14104fa70
// CombatInventoryItemTorch::GetOptimalRange   combatinventoryitem.cpp:113
namespace f4m_14104fa80 {
struct ScaledFloatOwner {
    uint8_t unk00[0x38];
    float value;   // 38
};

extern float DAT_143722af0;   // the scale

// src: the function's name is not known. Returns the +0x38 value times DAT_143722af0.
float CombatInventoryItemTorch_GetOptimalRange(ScaledFloatOwner* owner)
{
    return DAT_143722af0 * owner->value;
}
}   // namespace f4m_14104fa80

// @f4 0x14104fa90
// CombatInventoryItemTorch::GetEquipRange   combatinventoryitem.cpp:628
namespace f4m_14104faa0 {
extern "C" float DAT_143722a30;
struct Obj {
    char m_pad_0[0x38];
    float m_f;
};

float CombatInventoryItemTorch_GetEquipRange(Obj* self) { return DAT_143722a30 + self->m_f; }
}   // namespace f4m_14104faa0

// @f4 0x14104fab0
// CombatInventoryItemTorch::CalculateScore   combatinventoryitem.cpp:636
namespace f4m_14104fac0 {
extern "C" void BGSObjectInstance_ctor_2(void* self, void* src);
extern "C" float CombatInventoryItemTorch_CalculateScore(void* self, void* ptr);

struct RefCounted_14104fac0 {
    void* vtable;
    volatile long refCount;
};

struct Holder_14104fac0 {
    void* ptr;
    RefCounted_14104fac0* ref;
};

extern "C" float CombatInventoryItemTorch_CalculateScore_2(void* self, void* out)
{
    Holder_14104fac0 holder;
    BGSObjectInstance_ctor_2(&holder, reinterpret_cast<uint8_t*>(self) + 0x10);
    float result = CombatInventoryItemTorch_CalculateScore(out, holder.ptr);
    RefCounted_14104fac0* ref = holder.ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = reinterpret_cast<void**>(ref->vtable);
            typedef void (__fastcall *ReleaseFn)(RefCounted_14104fac0*, int);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(vt[0]);
            fn(ref, 1);
        }
    }
    return result;
}
}   // namespace f4m_14104fac0

// @f4 0x14104fbd0
// CombatInventoryItemTorch::Clone   combatinventoryitem.cpp:117
namespace f4m_14104fbe0 {
// MemoryManager singleton state and the init fence guarding it.
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// Class vtable referenced by the clone.
extern const unsigned char DAT_142d5c698[];

// MemoryManager::UpdateInitState
void MemoryManager_UpdateInitState(unsigned char *state, unsigned int *initFence);
// MemoryManager::Allocate
void *MemoryManager_Allocate(unsigned char *state, unsigned int size, unsigned int align, bool zeroed);
// CombatInventoryItem copy constructor
void CombatInventoryItem_ctor(void *dest, void *source);

// CombatInventoryItemTorch // src: RTTI
struct CombatInventoryItemTorch // src: PDB 1.10.155
{
    void *__vftable;      // 0x00
    unsigned char pad[0x30]; // 0x08
    float fMaxRange;      // 0x38

    CombatInventoryItemTorch *Clone(); // src: PDB 1.10.155
};

// CombatInventoryItemTorch::Clone // src: PDB 1.10.155
CombatInventoryItemTorch *CombatInventoryItemTorch::Clone()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    CombatInventoryItemTorch *result =
        (CombatInventoryItemTorch *)MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, false);
    if (result != nullptr)
    {
        CombatInventoryItem_ctor(result, this);
        result->__vftable = (void *)DAT_142d5c698;
        result->fMaxRange = this->fMaxRange;
        return result;
    }
    return result;
}
}   // namespace f4m_14104fbe0

// @f4 0x14104fc60
// CombatInventoryItemTorch::CheckBusy   combatinventoryitem.cpp:654
namespace f4m_14104fc70 {
// addr: 0x14104f4b0
// src: Fallout 4 PC_PDB_2019 0x14104f4b0 (CombatInventoryItemShield::CheckBusy)

class NiRefObject_14104f4b0
{
public:
	virtual ~NiRefObject_14104f4b0();
	virtual void DeleteThis() throw();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm_14104f4b0
{
public:
	virtual ~TESForm_14104f4b0();

	unsigned char pad08[0x18];
};

class Actor_14104f4b0 : public TESForm_14104f4b0, public NiRefObject_14104f4b0
{
public:
};

template <class T>
class NiPointer_14104f4b0
{
public:
	NiPointer_14104f4b0(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer_14104f4b0(NiPointer_14104f4b0&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	NiPointer_14104f4b0& operator=(NiPointer_14104f4b0&& arPointer)
	{
		T* old = m_pObject;
		m_pObject = arPointer.m_pObject;
		arPointer.m_pObject = 0;
		if (old)
		{
			old->DecRefCount();
		}
		return *this;
	}
	~NiPointer_14104f4b0() throw()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_14104f4b0
{
public:
	BSUntypedPointerHandle_14104f4b0() : iHandle(0) {}
	BSUntypedPointerHandle_14104f4b0(const BSUntypedPointerHandle_14104f4b0& arHandle) : iHandle(arHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_14104f4b0<21, 5> >
class BSPointerHandle_14104f4b0
{
public:
	bool IsValid() const { return Handle.iHandle != 0; }

	HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle_14104f4b0<Actor_14104f4b0>& arHandle, NiPointer_14104f4b0<Actor_14104f4b0>& arSmartPointer) throw();
// Actor::IsBashing
bool Actor_IsBashing(const Actor_14104f4b0* apActor) throw();
// Actor::GetBlocking
bool Actor_GetBlocking(const Actor_14104f4b0* apActor) throw();

// The invalid (null) Actor_14104f4b0 handle (no symbol yet).
extern const BSPointerHandle_14104f4b0<Actor_14104f4b0> g_1438cce04;

class CombatController_14104f4b0
{
public:
	unsigned char pad00[0x68];
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hAttacker;
	unsigned char pad6c[0x178 - 0x6c];
	NiPointer_14104f4b0<Actor_14104f4b0> spCachedAttacker;
};

class CombatInventoryItem_14104f4b0
{
public:
	virtual ~CombatInventoryItem_14104f4b0();
	virtual bool CheckBusy(CombatController_14104f4b0* apCombatController) const;

	unsigned char pad08[0x38 - 8];
};

class CombatInventoryItemShield_14104f4b0 : public CombatInventoryItem_14104f4b0
{
public:
	bool CombatInventoryItemTorch_CheckBusy(CombatController_14104f4b0* apCombatController) const;

	float fMaxRange;
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_14104f4b0
{
	CombatActorRef_14104f4b0(BSPointerHandle_14104f4b0<Actor_14104f4b0> aHandle, Actor_14104f4b0* apCachedActor) throw() :
		pCachedActor(apCachedActor),
		hActor(apCachedActor ? g_1438cce04 : aHandle)
	{
	}

	Actor_14104f4b0* pCachedActor;
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_14104f4b0
{
	CombatActorLookup_14104f4b0(const CombatActorRef_14104f4b0& arRef) throw()
	{
		if (arRef.hActor.IsValid())
		{
			BSPointerHandleManagerInterface_GetSmartPointer(arRef.hActor, spActor);
			pActor = spActor;
		}
		else
		{
			pActor = arRef.pCachedActor;
		}
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

struct CombatActorPointer_14104f4b0
{
	CombatActorPointer_14104f4b0(CombatActorLookup_14104f4b0&& arLookup) throw() :
		spActor(static_cast<NiPointer_14104f4b0<Actor_14104f4b0>&&>(arLookup.spActor)),
		pActor(arLookup.pActor)
	{
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

// CombatInventoryItemShield::CheckBusy
bool CombatInventoryItemShield_14104f4b0::CombatInventoryItemTorch_CheckBusy(CombatController_14104f4b0* apCombatController) const
{
	CombatActorPointer_14104f4b0 spattacker(CombatActorLookup_14104f4b0(CombatActorRef_14104f4b0(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
	return Actor_IsBashing(spattacker.pActor) || Actor_GetBlocking(spattacker.pActor);
}
}   // namespace f4m_14104fc70

// @f4 0x14104fe80
// CombatInventoryItemTorch::SaveGame   combatinventoryitem.cpp:682
namespace f4m_14104fe90 {
struct Object
{
    uint8_t unknown000[0x38];
    float unknown038;
};

struct Array
{
    uint8_t unknown000[0x8];
    uint8_t* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

void CombatInventoryItem_SaveGame(Object* object, Array* array);
void BGSSaveGameBuffer_ExpandBuffer(Array* array, uint32_t size);

void CombatInventoryItemTorch_SaveGame(Object* object, Array* array)
{
    CombatInventoryItem_SaveGame(object, array);
    float value = object->unknown038;
    uint32_t newSize = array->unknown014 + 4;
    if (newSize > array->unknown010)
    {
        BGSSaveGameBuffer_ExpandBuffer(array, newSize);
    }
    uint32_t offset = array->unknown014;
    float* destination = (float*)(array->unknown008 + offset);
    *destination = value;
    array->unknown014 = newSize;
}
}   // namespace f4m_14104fe90

// @f4 0x14104fee0
// CombatInventoryItemTorch::LoadGame   combatinventoryitem.cpp:691
namespace f4m_14104fef0 {
class TorchLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(TorchLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void BGSObjectInstance_LoadGame(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x10
void CombatInventoryItemSlot_LoadGame(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x28
void CombatFlagsT_LoadGame(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x24

// src: RTTI (.?AVCombatInventoryItemTorch@@, a CombatInventoryItem); fields from this function
struct CombatInventoryItemTorchLoadView {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float unk20;          // 20
    uint32_t unk24;       // 24
    uint8_t unk28[0x10];  // 28
    float unk38;          // 38
};

void CombatObjectT_LoadGame(CombatInventoryItemTorchLoadView* item, TorchLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatInventoryItemTorch's vtable); the function's name is not known. Loads the base object,
// the member at +0x10, the float at +0x20, the members at +0x28 and +0x24, then the float at +0x38.
void CombatInventoryItemTorch_LoadGame(CombatInventoryItemTorchLoadView* item, TorchLoadBuffer* buffer)
{
    CombatObjectT_LoadGame(item, buffer);
    BGSObjectInstance_LoadGame(item->unk10, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &item->unk20, 4, 4);
    CombatInventoryItemSlot_LoadGame(item->unk28, buffer);
    CombatFlagsT_LoadGame(&item->unk24, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &item->unk38, 4, 4);
}
}   // namespace f4m_14104fef0

// @f4 0x14104ff60
// CombatInventoryItemTorch::GetObjectType   combatinventoryitem.cpp:118
namespace f4m_14104ff70 {
extern uint32_t DAT_145ad7834, DAT_145ad7830;
extern const char DAT_142d5c740[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemTorch; caches the registered type ID.
uint32_t CombatInventoryItemTorch_GetObjectType() {
    if (!(DAT_145ad7834 & 1)) {
        DAT_145ad7834 |= 1;
        return DAT_145ad7830 = CombatObjectBase_GenerateClassType(DAT_142d5c740);
    }
    return DAT_145ad7830;
}
}   // namespace f4m_14104ff70

// @f4 0x14104ffa0
// CombatInventoryItemTorch::GetType   combatinventoryitem.cpp:114
namespace f4m_14104ffb0 {
class CombatInventoryItemTorch;

unsigned int CombatInventoryItemTorch_GetType(const CombatInventoryItemTorch*)
{
    return 0x9u;
}
}   // namespace f4m_14104ffb0

// @f4 0x14104ffb0
// CombatInventoryItemTorch::GetEquipType   combatinventoryitem.cpp:115
namespace f4m_14104ffc0 {
class CombatInventoryItemTorch;

unsigned int CombatInventoryItemTorch_GetEquipType(const CombatInventoryItemTorch*)
{
    return 0x3u;
}
}   // namespace f4m_14104ffc0

// @f4 0x14104ffc0
// CombatInventoryItemTorch::GetCategory   combatinventoryitem.cpp:116
namespace f4m_14104ffd0 {
class CombatInventoryItemTorch;

unsigned int CombatInventoryItemTorch_GetCategory(const CombatInventoryItemTorch*)
{
    return 0x3u;
}
}   // namespace f4m_14104ffd0

// @f4 0x141050080
// CombatInventoryItemMagic::CheckShouldEquip   combatinventoryitem.cpp:120
namespace f4m_141050090 {
class CombatInventoryItemMagic;

bool CombatInventoryItemMagic_CheckShouldEquip(const CombatInventoryItemMagic*)
{
    return true;
}
}   // namespace f4m_141050090

// @f4 0x1410501b0
// CombatInventoryItemMagic::GetMinRange   combatinventoryitem.cpp:121
namespace f4m_1410501c0 {
struct Self1410501c0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; int f048;
    float value;
};

// src: reasoned - float accessor at offset 0x4c
float CombatInventoryItemMagic_GetMinRange(Self1410501c0* self)
{
    return self->value;
}
}   // namespace f4m_1410501c0

// @f4 0x1410501c0
// CombatInventoryItemMagic::GetMaxRange   combatinventoryitem.cpp:122
namespace f4m_1410501d0 {
struct Self1410501d0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048;
    float value;
};

// src: reasoned - float accessor at offset 0x50
float CombatInventoryItemMagic_GetMaxRange(Self1410501d0* self)
{
    return self->value;
}
}   // namespace f4m_1410501d0

// @f4 0x1410501d0
// CombatInventoryItemMagic::GetOptimalRange   combatinventoryitem.cpp:123
namespace f4m_1410501e0 {
// The optimal range of the item: the value at +0x4C plus a global share of the span up to the value at +0x50.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_143722af0;   // a share of the span

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
};

// src: RTTI (CombatInventoryItemMagic); the range fields are named by their offset
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    float CombatInventoryItemMagic_GetOptimalRange();

    unsigned char unknown010[0x3C];
    float unknown04C;   // 04C
    float unknown050;   // 050
};

float CombatInventoryItemMagic::CombatInventoryItemMagic_GetOptimalRange()
{
    return (unknown050 - unknown04C) * DAT_143722af0 + unknown04C;
}
}   // namespace f4m_1410501e0

// @f4 0x1410501f0
// CombatInventoryItemMagic::GetEquipRange   combatinventoryitem.cpp:124
namespace f4m_141050200 {
// The equip range of the item: the value at +0x50 when it is positive, otherwise the largest float.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
};

// src: RTTI (CombatInventoryItemMagic); the range fields are named by their offset
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    float CombatInventoryItemMagic_GetEquipRange();

    unsigned char unknown010[0x3C];
    float unknown04C;   // 04C
    float unknown050;   // 050
};

float CombatInventoryItemMagic::CombatInventoryItemMagic_GetEquipRange()
{
    return unknown050 > 0.0f ? unknown050 : FLT_MAX;
}
}   // namespace f4m_141050200

// @f4 0x141050210
// CombatInventoryItemMagic::CalculateScore   combatinventoryitem.cpp:748
namespace f4m_141050220 {
extern "C" void CombatInventoryItemMagic_CalculateScore(void* self, void* a, uint32_t b, float c);

struct Cls_141050220 {
    void* vtable;
    uint8_t unk08[0x1c];
    int32_t unk24;
};

extern "C" void CombatInventoryItemMagic_CalculateScore_2(Cls_141050220* self, void* a)
{
    uint32_t edi = static_cast<uint32_t>((self->unk24 >> 4) & 0xf);
    float xmm6 = reinterpret_cast<float(__fastcall*)(Cls_141050220*)>(
        reinterpret_cast<void**>(self->vtable)[6])(self);
    void* rax = reinterpret_cast<void*(__fastcall*)(Cls_141050220*)>(
        reinterpret_cast<void**>(self->vtable)[0x16])(self);
    CombatInventoryItemMagic_CalculateScore(a, rax, edi, xmm6);
}
}   // namespace f4m_141050220

// @f4 0x141050280
// CombatInventoryItemMagic::CalculateScore   combatinventoryitem.cpp:759
namespace f4m_141050290 {
// addr: 0x141050290
// src: Fallout 4 PC_PDB_2019 0x141050290 (CombatInventoryItemMagic::CalculateScore)

class TESForm_141050290;
class MagicItem_141050290;

class NiRefObject_141050290
{
public:
    virtual ~NiRefObject_141050290();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class TESFormBase_141050290
{
public:
    virtual ~TESFormBase_141050290();

    unsigned char pad08[0x18];
};

class Actor_141050290 : public TESFormBase_141050290, public NiRefObject_141050290
{
public:
};

template <class T>
class NiPointer_141050290
{
public:
    NiPointer_141050290(T* apObject = 0) : m_pObject(apObject) {}
    NiPointer_141050290(NiPointer_141050290&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
    ~NiPointer_141050290() throw()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle_141050290
{
public:
    BSUntypedPointerHandle_141050290() : iHandle(0) {}
    BSUntypedPointerHandle_141050290(const BSUntypedPointerHandle_141050290& arHandle) : iHandle(arHandle.iHandle) {}

    unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_141050290<21, 5> >
class BSPointerHandle_141050290
{
public:
    bool IsValid() const { return Handle.iHandle != 0; }

    HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle_141050290<Actor_141050290>& arHandle, NiPointer_141050290<Actor_141050290>& arSmartPointer) throw();

// The invalid (null) actor handle.
extern const BSPointerHandle_141050290<Actor_141050290> g_1438cce04;

class TBO_InstanceData_141050290
{
public:
    virtual void DeleteThis(unsigned int auiFlags) throw();

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }

    volatile long iRefCount;
};

class BGSObjectInstance_141050290
{
public:
    ~BGSObjectInstance_141050290() throw()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm_141050290* pObject;
    TBO_InstanceData_141050290* pInstanceData;
};

// BGSObjectInstance::BGSObjectInstance
void BGSObjectInstance_ctor(BGSObjectInstance_141050290* apInstance, TESForm_141050290* apObject, TBO_InstanceData_141050290* apInstanceData) throw();

class CombatController_141050290
{
public:
    unsigned char pad00[0x68];
    BSPointerHandle_141050290<Actor_141050290> hAttacker;
    unsigned char pad6c[0x178 - 0x6c];
    NiPointer_141050290<Actor_141050290> spCachedAttacker;
};

struct CombatInventoryItem_141050290
{
    enum TYPE_141050290
    {
        kType0 = 0
    };
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_141050290
{
    CombatActorRef_141050290(BSPointerHandle_141050290<Actor_141050290> aHandle, Actor_141050290* apCachedActor) throw() :
        pCachedActor(apCachedActor),
        hActor(apCachedActor ? g_1438cce04 : aHandle)
    {
    }

    Actor_141050290* pCachedActor;
    BSPointerHandle_141050290<Actor_141050290> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_141050290
{
    CombatActorLookup_141050290(const CombatActorRef_141050290& arRef) throw()
    {
        if (arRef.hActor.IsValid())
        {
            BSPointerHandleManagerInterface_GetSmartPointer(arRef.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arRef.pCachedActor;
        }
    }

    NiPointer_141050290<Actor_141050290> spActor;
    Actor_141050290* pActor;
};

struct CombatActorPointer_141050290
{
    CombatActorPointer_141050290(CombatActorLookup_141050290&& arLookup) throw() :
        spActor(static_cast<NiPointer_141050290<Actor_141050290>&&>(arLookup.spActor)),
        pActor(arLookup.pActor)
    {
    }

    NiPointer_141050290<Actor_141050290> spActor;
    Actor_141050290* pActor;
};

// CombatUtilities::CalculateItemMaxRange
float CombatUtilities_CalculateItemMaxRange(Actor_141050290* apActor, const BGSObjectInstance_141050290& arInstance, TESForm_141050290* apAmmo) throw();

// CombatInventoryItemMagic::CalculateScore (with a known maximum range)
float CombatInventoryItemMagic_CalculateScore(CombatController_141050290* apCombatController, MagicItem_141050290* apMagic, CombatInventoryItem_141050290::TYPE_141050290 aeType, float afMaxRange) throw();

class CombatInventoryItemMagic_141050290
{
public:
    static float CombatInventoryItemMagic_CalculateScore_3(CombatController_141050290* apCombatController, MagicItem_141050290* apMagic, CombatInventoryItem_141050290::TYPE_141050290 aeType);
};

// CombatInventoryItemMagic::CalculateScore
float CombatInventoryItemMagic_141050290::CombatInventoryItemMagic_CalculateScore_3(CombatController_141050290* apCombatController, MagicItem_141050290* apMagic, CombatInventoryItem_141050290::TYPE_141050290 aeType)
{
    CombatActorPointer_141050290 spattacker(CombatActorLookup_141050290(CombatActorRef_141050290(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
    BGSObjectInstance_141050290 kInstance;
    BGSObjectInstance_ctor(&kInstance, (TESForm_141050290*)apMagic, 0);
    return CombatInventoryItemMagic_CalculateScore(apCombatController, apMagic, aeType, CombatUtilities_CalculateItemMaxRange(spattacker.pActor, kInstance, 0));
}
}   // namespace f4m_141050290

// @f4 0x141050390
// CombatInventoryItemMagic::CalculateScore   combatinventoryitem.cpp:771
namespace f4m_1410503a0 {
// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESCombatStyle, reduced to the general-data score multipliers it reads)
class TESCombatStyle : public TESForm
{
public:
    float fOffensiveMult;         // 20
    float fDefensiveMult;         // 24
    float fGroupOffensiveMult;    // 28
    float fMeleeScoreMult;        // 2c
    float fMagicScoreMult;        // 30
    float fRangedScoreMult;       // 34
    float fShoutScoreMult;        // 38
    float fUnarmedScoreMult;      // 3c
    float fStaffScoreMult;        // 40
};

// src: PC_PDB_2019 (CombatController, reduced)
class CombatController
{
public:
    char cEventSource[0x80];                  // 00 CombatEventSource base and the fields up to the combat style
    TESCombatStyle* pCurrentCombatStyle;      // 80
};

class MagicItem;

// src: PC_PDB_2019 (CombatInventoryItem::TYPE)
class CombatInventoryItem
{
public:
    enum TYPE
    {
        kMagic = 4,
        kStaff = 6
    };
};

// src: RTTI (CombatMagicItemData)
class CombatMagicItemData
{
public:
    CombatMagicItemData(const MagicItem* apMagic, CombatController* apCombatController) throw();
    bool GatherData() throw();

    void* pVTable;                         // 00
    void* pEffect;                         // 08
    const MagicItem* pMagic;               // 10
    CombatController* pCombatController;   // 18
    NiPointer<TESObjectREFR> spCaster;     // 20
    NiPointer<TESObjectREFR> spTarget;     // 28
    void* pData30;                         // 30
    float fRange;                          // 38
    void* pData40;                         // 40
    float fScore;                          // 48
};

// src: reasoned name (the minimum range past which the score is doubled)
extern float DAT_14371ea70;
// src: reasoned name (the long-range multiplier)
extern float DAT_143722bf8;

// src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic
{
public:
    static float CalculateScore(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange) throw();
};

// src: PC_PDB_2019 0x1410503a0
float CombatInventoryItemMagic::CalculateScore(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange)
{
    float fScore = -1.0f;
    if (apMagic)
    {
        CombatMagicItemData data(apMagic, apCombatController);
        if (data.GatherData())
        {
            fScore = 1.0f;
            switch (aeType)
            {
            case CombatInventoryItem::kMagic:
                fScore = apCombatController->pCurrentCombatStyle->fMagicScoreMult;
                break;
            case CombatInventoryItem::kStaff:
                fScore = apCombatController->pCurrentCombatStyle->fStaffScoreMult;
                break;
            }
            if (afMaxRange > DAT_14371ea70)
                fScore *= DAT_143722bf8;
            fScore *= data.fScore;
        }
    }
    return fScore;
}
}   // namespace f4m_1410503a0

// @f4 0x141050490
// CombatInventoryItemMagic::CalculateScoreMult   combatinventoryitem.cpp:796
namespace f4m_1410504a0 {
extern float DAT_142c48d60;
extern float DAT_14371ea70[4];
extern float DAT_143722bf8;

struct Inner
{
    uint8_t unknown000[0x30];
    float unknown030;
    uint8_t unknown034[0xc];
    float unknown040;
};

struct Object
{
    uint8_t unknown000[0x80];
    Inner* inner;
};

float CombatInventoryItemMagic_CalculateScoreMult(Object* object, float value, uint32_t mode, float scale)
{
    float result = DAT_142c48d60;
    switch (mode)
    {
    case 4:
        result = object->inner->unknown030;
        break;
    case 6:
        result = object->inner->unknown040;
        break;
    }
    if (DAT_14371ea70[0] < scale)
        result *= DAT_143722bf8;
    return result;
}
}   // namespace f4m_1410504a0

// @f4 0x1410504e0
// CombatInventoryItemMagic::GetMagic   combatinventoryitem.cpp:721
namespace f4m_1410504f0 {
struct Owner { char pad00[0x10]; };
struct RefCountedRef;
struct LookupResult { void* value; RefCountedRef* keeper; };
struct RefCountedRef { virtual void DeleteThis(uint32_t flags); int32_t refCount; };
extern "C" void BGSObjectInstance_ctor_2(LookupResult* result, void* source);
void* CombatInventoryItemMagic_GetMagic(Owner* self)
{
    LookupResult result;
    BGSObjectInstance_ctor_2(&result, (char*)self + 0x10);

    RefCountedRef* keeper = result.keeper;
    void* value = result.value;
    if (keeper != NULL && _InterlockedDecrement((long*)&keeper->refCount) == 0)
        keeper->DeleteThis(1);

    return value;
}
}   // namespace f4m_1410504f0

// @f4 0x141050530
// CombatInventoryItemMagic::CheckBusy   combatinventoryitem.cpp:819
namespace f4m_141050540 {
struct ActorHandle_141050540 { unsigned iBits; };
struct CombatHandlePtr_141050540 { struct Actor_141050540* spObject; struct Actor_141050540* pObject; };
struct ActorLookup_141050540 { struct Actor_141050540* pCached; ActorHandle_141050540 h; };

struct MagicCaster_141050540
{
    virtual void m0() {}
    virtual void m1() {}
    virtual void m2() {}
    virtual void m3() {}
    virtual void m4() {}
    virtual void m5() {}
    virtual void m6() {}
    virtual void m7() {}
    virtual void m8() {}
    virtual void m9() {}
    virtual void m10() {}
    virtual void m11() {}
    virtual void m12() {}
    virtual void m13() {}
    virtual void m14() {}
    virtual void m15() {}
    virtual void m16() {}
    virtual void m17() {}
    virtual void m18() {}
    virtual void m19() {}
    virtual void m20() {}
    virtual void m21() {}
    virtual int GetState() { return 0; }
    char pad8[0x28 - 8];
    void* pCurrentSpell;
};

struct RefCountedObject_141050540
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor_141050540
{
    virtual void a0() {}
    virtual void a1() {}
    virtual void a2() {}
    virtual void a3() {}
    virtual void a4() {}
    virtual void a5() {}
    virtual void a6() {}
    virtual void a7() {}
    virtual void a8() {}
    virtual void a9() {}
    virtual void a10() {}
    virtual void a11() {}
    virtual void a12() {}
    virtual void a13() {}
    virtual void a14() {}
    virtual void a15() {}
    virtual void a16() {}
    virtual void a17() {}
    virtual void a18() {}
    virtual void a19() {}
    virtual void a20() {}
    virtual void a21() {}
    virtual void a22() {}
    virtual void a23() {}
    virtual void a24() {}
    virtual void a25() {}
    virtual void a26() {}
    virtual void a27() {}
    virtual void a28() {}
    virtual void a29() {}
    virtual void a30() {}
    virtual void a31() {}
    virtual void a32() {}
    virtual void a33() {}
    virtual void a34() {}
    virtual void a35() {}
    virtual void a36() {}
    virtual void a37() {}
    virtual void a38() {}
    virtual void a39() {}
    virtual void a40() {}
    virtual void a41() {}
    virtual void a42() {}
    virtual void a43() {}
    virtual void a44() {}
    virtual void a45() {}
    virtual void a46() {}
    virtual void a47() {}
    virtual void a48() {}
    virtual void a49() {}
    virtual void a50() {}
    virtual void a51() {}
    virtual void a52() {}
    virtual void a53() {}
    virtual void a54() {}
    virtual void a55() {}
    virtual void a56() {}
    virtual void a57() {}
    virtual void a58() {}
    virtual void a59() {}
    virtual void a60() {}
    virtual void a61() {}
    virtual void a62() {}
    virtual void a63() {}
    virtual void a64() {}
    virtual void a65() {}
    virtual void a66() {}
    virtual void a67() {}
    virtual void a68() {}
    virtual void a69() {}
    virtual void a70() {}
    virtual void a71() {}
    virtual void a72() {}
    virtual void a73() {}
    virtual void a74() {}
    virtual void a75() {}
    virtual void a76() {}
    virtual void a77() {}
    virtual void a78() {}
    virtual void a79() {}
    virtual void a80() {}
    virtual void a81() {}
    virtual void a82() {}
    virtual void a83() {}
    virtual void a84() {}
    virtual void a85() {}
    virtual void a86() {}
    virtual void a87() {}
    virtual void a88() {}
    virtual void a89() {}
    virtual void a90() {}
    virtual void a91() {}
    virtual void a92() {}
    virtual void a93() {}
    virtual void a94() {}
    virtual void a95() {}
    virtual void a96() {}
    virtual void a97() {}
    virtual void a98() {}
    virtual void a99() {}
    virtual void a100() {}
    virtual void a101() {}
    virtual void a102() {}
    virtual void a103() {}
    virtual void a104() {}
    virtual void a105() {}
    virtual void a106() {}
    virtual void a107() {}
    virtual void a108() {}
    virtual void a109() {}
    virtual void a110() {}
    virtual void a111() {}
    virtual void a112() {}
    virtual void a113() {}
    virtual void a114() {}
    virtual void a115() {}
    virtual void a116() {}
    virtual void a117() {}
    virtual void a118() {}
    virtual void a119() {}
    virtual void a120() {}
    virtual void a121() {}
    virtual void a122() {}
    virtual void a123() {}
    virtual MagicCaster_141050540* GetMagicCaster(unsigned source) { return 0; }
    char pad8[0x20 - 8];
    RefCountedObject_141050540 handleRefObject;
};

struct CombatController_141050540
{
    char pad0[0x68];
    ActorHandle_141050540 hAttacker;
    char pad6c[0x178 - 0x6c];
    Actor_141050540* spCachedAttacker;
};

extern unsigned char BSUntypedPointerHandle_hNull[];

void BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle_141050540* handle, CombatHandlePtr_141050540* result) throw();
bool Actor_GetIsDualCasting(const Actor_141050540* actor) throw();
unsigned Actor_GetMagicCastingSource(Actor_141050540* actor, void* source) throw();

struct CombatInventoryItemMagic_141050540
{
    virtual void b0() {}
    virtual void b1() {}
    virtual void b2() {}
    virtual void b3() {}
    virtual void b4() {}
    virtual void b5() {}
    virtual void b6() {}
    virtual void b7() {}
    virtual void b8() {}
    virtual void b9() {}
    virtual void b10() {}
    virtual bool CombatInventoryItemMagic_CheckBusy(CombatController_141050540* apCombatController) const throw();
    char pad8[0x28 - 8];
    void* pSource;
};

// addr: 0x141050540
// src: Fallout 4 PC_PDB_2019 0x141050540 (CombatInventoryItemMagic::CheckBusy)
bool CombatInventoryItemMagic_141050540::CombatInventoryItemMagic_CheckBusy(CombatController_141050540* apCombatController) const throw()
{
    CombatHandlePtr_141050540 spattacker;
    ActorLookup_141050540 attackerLookup;
    ActorHandle_141050540 hAttackerBits = apCombatController->hAttacker;
    Actor_141050540* pAttacker = apCombatController->spCachedAttacker;
    ActorHandle_141050540* pSelected = (ActorHandle_141050540*)BSUntypedPointerHandle_hNull;
    if (pAttacker == nullptr)
        pSelected = &hAttackerBits;
    unsigned iBits = pSelected->iBits;
    attackerLookup.pCached = pAttacker;
    attackerLookup.h.iBits = iBits;
    spattacker.spObject = nullptr;
    Actor_141050540* held = nullptr;
    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(&attackerLookup.h, &spattacker);
        held = spattacker.spObject;
        spattacker.pObject = held;
    }
    else
    {
        spattacker.pObject = pAttacker;
    }
    pAttacker = spattacker.pObject;

    MagicCaster_141050540* caster = pAttacker->GetMagicCaster(Actor_GetMagicCastingSource(pAttacker, pSource));
    bool busy = caster->pCurrentSpell != nullptr || (caster->GetState() == 1 && Actor_GetIsDualCasting(pAttacker));

    if (held != nullptr)
    {
        RefCountedObject_141050540* ref = &held->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return busy;
}
}   // namespace f4m_141050540

// @f4 0x141050630
// CombatInventoryItemMagic::IsValid   combatinventoryitem.cpp:125
namespace f4m_141050640 {
// Reasoned: whether both objects (0x10, 0x38) are set.
struct FUN_141050640_Object
{
    bool CombatInventoryItemMagic_IsValid() const;

    uint8_t unk00[0x10];
    void*   first;  // 0x10
    uint8_t unk18[0x20];
    void*   second; // 0x38
};

bool FUN_141050640_Object::CombatInventoryItemMagic_IsValid() const
{
    if (first && second)
        return true;
    return false;
}
}   // namespace f4m_141050640

// @f4 0x141050650
// CombatInventoryItemMagic::SaveGame   combatinventoryitem.cpp:828
namespace f4m_141050660 {
// src: PC_PDB_2019 0x141050660 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size
// to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// unsigned int 0x140043fe0, float 0x1400088c0; SaveSimpleData<unsigned int> 0x140041a70, SaveSimpleData<float>
// 0x1400086d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadFormBuffer;

class EffectItem;

// src: PDB 1.10.155 (base, GetEffectItemIndex)
class MagicItem : public TESForm
{
public:
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;
};

// src: PDB 1.10.155 (SaveGame; the size, 0xC)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0xC];
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4, slots 5
// to 20; the size, 0x38)
class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();

private:
    uint8_t unknown008[0x30];
};

// src: PDB 1.10.155 (base, members, SaveGame, CreateCaster and GetMagic in slots 21 and 22; the size, 0x58)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void unknown0a8() = 0;
    virtual MagicItem* GetMagic() const;

private:
    EffectItem* pEffect;
    float fDuration;
    float fMagnitude;
    float fCost;
    CombatRange Range;
};

// Saves the inventory item, then the spell's range, duration, magnitude and cost, and the index of its effect in its
// magic item. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatInventoryItemMagic::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    CombatInventoryItem::SaveGame(apSaveGameBuffer);
    Range.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fDuration, sizeof(fDuration), 0);
    apSaveGameBuffer->SaveData(&fMagnitude, sizeof(fMagnitude), 0);
    apSaveGameBuffer->SaveData(&fCost, sizeof(fCost), 0);
    unsigned int uieffectIndex = GetMagic()->GetEffectItemIndex(pEffect);
    apSaveGameBuffer->SaveData(&uieffectIndex, sizeof(uieffectIndex), 0);
}
}   // namespace f4m_141050660

// @f4 0x141050750
// CombatInventoryItemMagic::LoadGame   combatinventoryitem.cpp:843
namespace f4m_141050760 {
uint64_t CombatObjectT_LoadGame();
uint64_t BGSObjectInstance_LoadGame(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatInventoryItemSlot_LoadGame(uint64_t, uint64_t);
uint64_t CombatFlagsT_LoadGame(uint64_t, uint64_t);
uint64_t CombatRange_LoadGame(uint64_t, uint64_t);
class DispatchInterface141050760_bd {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke() = 0;
};

void CombatInventoryItemMagic_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    CombatObjectT_LoadGame();
    BGSObjectInstance_LoadGame(arg1 + 0x10, arg2);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x20, 4, 4);
    CombatInventoryItemSlot_LoadGame(arg1 + 0x28, arg2);
    CombatFlagsT_LoadGame(arg1 + 0x24, arg2);
    CombatRange_LoadGame(arg1 + 0x4c, arg2);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x40, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x44, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x48, 4, 4);
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadDataEndian(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4);
    const uint64_t callResult11 = reinterpret_cast<DispatchInterface141050760_bd*>(arg1)->Invoke();
    if (!(callResult11 == 0)) {
        const uint32_t value14 = outputValue1;
        const uint32_t value15 = *reinterpret_cast<const uint32_t*>(callResult11 + 0xa8);
        if (!(value15 <= value14)) {
            const uint64_t value16 = *reinterpret_cast<const uint64_t*>(callResult11 + 0x98);
            const uint64_t value17 = *reinterpret_cast<const uint64_t*>(value16 + (static_cast<uint64_t>(value14) * 8));
            *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value17;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = 0;
    return;
}
}   // namespace f4m_141050760

// @f4 0x141050860
// CombatInventoryItemMagic::GetType   combatinventoryitem.cpp:119
namespace f4m_141050870 {
class CombatInventoryItemMagic;

unsigned int CombatInventoryItemMagic_GetType(const CombatInventoryItemMagic*)
{
    return 0x4u;
}
}   // namespace f4m_141050870

// @f4 0x141050870
// CombatInventoryItemMagic::GetEquipType   combatinventoryitem.cpp:713
namespace f4m_141050880 {
uint32_t CombatInventoryItemMagic_GetEquipType(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x38);
    if (!((value2 & 1) == 0)) {
        if (!(static_cast<uint32_t>(arg2) == 0)) {
            return 0;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x24);
        return (static_cast<uint32_t>((static_cast<int32_t>(value3) >> 4)) & 15);
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x24);
    return (static_cast<uint32_t>((static_cast<int32_t>(value3) >> 4)) & 15);
}
}   // namespace f4m_141050880

// @f4 0x1410508a0
// CombatInventoryItemStaff::GetMagic   combatinventoryitem.cpp:865
namespace f4m_1410508b0 {
uint64_t BGSObjectInstance_ctor_2(uint64_t, uint64_t);
class DispatchInterface1410508b0_31 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t CombatInventoryItemStaff_GetMagic(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t result;
    BGSObjectInstance_ctor_2(reinterpret_cast<uintptr_t>(&localState1), arg1 + 0x10);
    const uint64_t value201 = localState1.value2;
    const uint64_t value251 = localState1.value1;
    if (!(value201 == 0)) {
        const uint32_t atomicValue351 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value201 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue351 != 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface1410508b0_31*>(value201)->Invoke(1);
        }
    }
    if (!(value251 == 0)) {
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(value251 + 0xd0);
        result = value561;
    } else {
        result = static_cast<uint64_t>(0);
    }
    return result;
}
}   // namespace f4m_1410508b0

// @f4 0x141050900
// CombatInventoryItemStaff::GetType   combatinventoryitem.cpp:126
namespace f4m_141050910 {
class CombatInventoryItemStaff;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemStaff*)
{
    return CombatInventoryItemType::kStaff;
}
}   // namespace f4m_141050910

// @f4 0x141050910
// CombatInventoryItemPotion::CheckBusy   combatinventoryitem.cpp:128
namespace f4m_141050920 {
class CombatInventoryItemPotion;

// src: RTTI (slot 11 of CombatInventoryItemPotion's vtable, shared with 16 other vtables); the function's name is not known. It returns false.
bool CombatInventoryItemPotion_CheckBusy(CombatInventoryItemPotion* object)
{
    return false;
}
}   // namespace f4m_141050920

// @f4 0x141050920
// CombatInventoryItemPotion::GetType   combatinventoryitem.cpp:127
namespace f4m_141050930 {
class CombatInventoryItemPotion;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemPotion*)
{
    return CombatInventoryItemType::kPotion;
}
}   // namespace f4m_141050930

// @f4 0x141050930
// CombatInventoryItemScroll::GetType   combatinventoryitem.cpp:129
namespace f4m_141050940 {
class CombatInventoryItemScroll;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemScroll*)
{
    return CombatInventoryItemType::kScroll;
}
}   // namespace f4m_141050940

// @f4 0x141050940
// <lambda_8c7ba30d1c94e71f236d57d923114518>::<lambda_8c7ba30d1c94e71f236d57d923114518>   aiprocess.h:1380
namespace f4m_141050950 {
unsigned __int64* lambda_8c7ba30d_ctor(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_141050950

// @f4 0x141050950
// <lambda_8c7ba30d1c94e71f236d57d923114518>::operator()   aiprocess.h:1380
namespace f4m_141050960 {
void BSTArray_Add(void* target);

int32_t lambda_8c7ba30d_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_141050960

// @f4 0x141050980
// <lambda_dd021312006c59e4bb6f6401eb56b2cd>::operator()   aiprocess.h:1395
namespace f4m_141050990 {
void BSTArray_Add_2(void* target);

int32_t lambda_dd021312_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_141050990

// @f4 0x1410509e0
// <lambda_22098a7e6d8c238cdb0a4b45c404b397>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410509f0 {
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
bool lambda_22098a7e_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410509f0

// @f4 0x141050a60
// <lambda_844623042d7dcc1a8ae60011627b011c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141050a70 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_84462304_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141050a70

// @f4 0x141050ae0
// <lambda_3a27307fc92ef677ecfe6bbd941578e2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141050af0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3a27307f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141050af0

// @f4 0x141050b70
// <lambda_0b06886482df0b29cb1c49054d18d349>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141050b80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0b068864_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141050b80

// @f4 0x141050b90
// <lambda_0b06886482df0b29cb1c49054d18d349>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141050ba0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_0b068864(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_141050ba0

// @f4 0x141050be0
// <lambda_38fb29f9f47ea8f84659e905a6406264>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141050bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_38fb29f9_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141050bf0

// @f4 0x141050c30
// <lambda_38fb29f9f47ea8f84659e905a6406264>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141050c40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_38fb29f9(ManagedObject* const& object)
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
}   // namespace f4m_141050c40

// @f4 0x141050cb0
// <lambda_1954d151b5e062d0757f11f766fa21e1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141050cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1954d151_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141050cc0

// @f4 0x141050d00
// <lambda_1954d151b5e062d0757f11f766fa21e1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141050d10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1954d151(ManagedObject* const& object)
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
}   // namespace f4m_141050d10

// @f4 0x141050d80
// <lambda_3b7719f94aadea7023cb98489670544c>::operator()   aiprocess.h:1441
namespace f4m_141050d90 {
// src: modding community (TESForm_141050d90, formType at 0x1A)
struct TESForm_141050d90
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_141050d90* const& form);

struct FormTypeFilter_141050d90
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_3b7719f9_op_call(const FormTypeFilter_141050d90* filter, TESForm_141050d90* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141050d90

// @f4 0x141050dc0
// <lambda_574c384f2db94425d1f6739ed7d3d260>::operator()   aiprocess.h:1453
namespace f4m_141050dd0 {
void BSTArray_Add_2(void* apArg1);

int lambda_574c384f_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_141050dd0

// @f4 0x141050e50
// <lambda_e60a71fa7f77327b5490d4cdba27b942>::operator()   aiprocess.h:1441
namespace f4m_141050e60 {
struct Form_141050e60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141050e60
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141050e60** form);

struct Functor_141050e60
{
    const uint8_t* formType;
    Collector_141050e60** collector;

    uint32_t operator()(Form_141050e60** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_e60a71fa_op_call(Functor_141050e60* self, Form_141050e60** form)
{
    return (*self)(form);
}
}   // namespace f4m_141050e60

// @f4 0x141050ed0
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_60978a962e734ce99da4b017bf18beab> >   bstarray.h:712
namespace f4m_141050ee0 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141050ee0

// @f4 0x141050f50
// BGSEquipSlot::ForEachBaseSlot<<lambda_35195831b7d6d66580a6bbf93b9a2175>,<lambda_6ea6e817582520c7fc9c75f5ab151de1> >   bgsequipslot.h:126
namespace f4m_141050f60 {
struct SearchTreeNode;

// A pointer walk over a node array.
struct SearchTreeNodeIter {
    SearchTreeNode** ptr;
    SearchTreeNodeIter(SearchTreeNode** p) : ptr(p) {}
    bool operator!=(const SearchTreeNodeIter& other) const { return ptr != other.ptr; }
    void operator++() { ++ptr; }
    SearchTreeNode* operator*() const { return *ptr; }
};

struct SearchTreeNodeArray {
    SearchTreeNode** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    SearchTreeNodeIter begin() const { return SearchTreeNodeIter(size == 0 ? 0 : data); }
    SearchTreeNodeIter end() const { return SearchTreeNodeIter(size == 0 ? 0 : data + size); }
};

struct SearchTreeKey {
    void* value;
};

struct SearchTreeNode {
    char header[0x20];
    SearchTreeNodeArray children;
    uint32_t flags;
    void* value;

    bool IsSearchable() const { return !((flags >> 1) & 1); }
};

// src: reasoned name (walks the tree; returns 0 once a leaf holding the key's value is found, 1 to keep searching)
int SearchTreeNode_FindValue(SearchTreeNode* node, void* context, SearchTreeKey** key)
{
    if (node->children.size != 0) {
        if (node->IsSearchable()) {
            int result = 1;
            for (SearchTreeNode* child : node->children) {
                result = SearchTreeNode_FindValue(child, context, key);
                if (result != 1) {
                    break;
                }
            }
            return result;
        }
        return 1;
    }
    return node->value != (*key)->value;
}
}   // namespace f4m_141050f60

// @f4 0x141051020
// AutoRegisterCombatObject<CombatInventoryItemGrenade>::AutoRegisterCombatObject<CombatInventoryItemGrenade>   combatobject.h:106
namespace f4m_141051030 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5c948;
extern char DAT_142d5c988;
extern unsigned int DAT_145ad7818;
extern unsigned int DAT_145ad781c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145ad781c & 1) == 0) {
        DAT_145ad781c |= 1;
        DAT_145ad7818 = CombatObjectBase_GenerateClassType("CombatInventoryItemGrenade");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7818;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5c948;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d5c988;
    return object;
}
}   // namespace f4m_141051030

// @f4 0x141051110
// AutoRegisterCombatObject<CombatInventoryItemMelee>::AutoRegisterCombatObject<CombatInventoryItemMelee>   combatobject.h:106
namespace f4m_141051120 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5c848;
extern char DAT_142d5c888;
extern unsigned int DAT_145ad7800;
extern unsigned int DAT_145ad7804;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_2(Registrant* object)
{
    if ((DAT_145ad7804 & 1) == 0) {
        DAT_145ad7804 |= 1;
        DAT_145ad7800 = CombatObjectBase_GenerateClassType("CombatInventoryItemMelee");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7800;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5c848;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d5c888;
    return object;
}
}   // namespace f4m_141051120

// @f4 0x141051200
// AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>::AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>   combatobject.h:106
namespace f4m_141051210 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5cac8;
extern char DAT_142d5cb08;
extern unsigned int DAT_145ad7828;
extern unsigned int DAT_145ad782c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_3(Registrant* object)
{
    if ((DAT_145ad782c & 1) == 0) {
        DAT_145ad782c |= 1;
        DAT_145ad7828 = CombatObjectBase_GenerateClassType("CombatInventoryItemOneHandedBlock");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7828;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5cac8;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d5cb08;
    return object;
}
}   // namespace f4m_141051210

// @f4 0x1410512f0
// AutoRegisterCombatObject<CombatInventoryItemRanged>::AutoRegisterCombatObject<CombatInventoryItemRanged>   combatobject.h:106
namespace f4m_141051300 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5c8c8;
extern char DAT_142d5c908;
extern unsigned int DAT_145ad7808;
extern unsigned int DAT_145ad780c;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_4(Registrant* object)
{
    if ((DAT_145ad780c & 1) == 0) {
        DAT_145ad780c |= 1;
        DAT_145ad7808 = CombatObjectBase_GenerateClassType("CombatInventoryItemRanged");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7808;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5c8c8;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d5c908;
    return object;
}
}   // namespace f4m_141051300

// @f4 0x1410513e0
// AutoRegisterCombatObject<CombatInventoryItemShield>::AutoRegisterCombatObject<CombatInventoryItemShield>   combatobject.h:106
namespace f4m_1410513f0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5ca48;
extern char DAT_142d5ca88;
extern unsigned int DAT_145ad7820;
extern unsigned int DAT_145ad7824;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_5(Registrant* object)
{
    if ((DAT_145ad7824 & 1) == 0) {
        DAT_145ad7824 |= 1;
        DAT_145ad7820 = CombatObjectBase_GenerateClassType("CombatInventoryItemShield");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7820;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5ca48;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d5ca88;
    return object;
}
}   // namespace f4m_1410513f0

// @f4 0x1410514d0
// AutoRegisterCombatObject<CombatInventoryItemThrown>::AutoRegisterCombatObject<CombatInventoryItemThrown>   combatobject.h:106
namespace f4m_1410514e0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5c9c8;
extern char DAT_142d5ca08;
extern unsigned int DAT_145ad7810;
extern unsigned int DAT_145ad7814;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_6(Registrant* object)
{
    if ((DAT_145ad7814 & 1) == 0) {
        DAT_145ad7814 |= 1;
        DAT_145ad7810 = CombatObjectBase_GenerateClassType("CombatInventoryItemThrown");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7810;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5c9c8;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d5ca08;
    return object;
}
}   // namespace f4m_1410514e0

// @f4 0x1410515c0
// AutoRegisterCombatObject<CombatInventoryItemTorch>::AutoRegisterCombatObject<CombatInventoryItemTorch>   combatobject.h:106
namespace f4m_1410515d0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d5cb48;
extern char DAT_142d5cb88;
extern unsigned int DAT_145ad7830;
extern unsigned int DAT_145ad7834;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_7(Registrant* object)
{
    if ((DAT_145ad7834 & 1) == 0) {
        DAT_145ad7834 |= 1;
        DAT_145ad7830 = CombatObjectBase_GenerateClassType("CombatInventoryItemTorch");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad7830;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d5cb48;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d5cb88;
    return object;
}
}   // namespace f4m_1410515d0

// @f4 0x1410516b0
// AutoRegisterCreator<CombatInventoryItemGrenade,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatInventoryItemGrenade,BSTCreateFactoryManager<unsigned int,CombatO   bstcreatefactory.h:124
namespace f4m_1410516c0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemGrenade;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410516c0

// @f4 0x141051700
// AutoRegisterCreator<CombatInventoryItemMelee,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatInventoryItemMelee,BSTCreateFactoryManager<unsigned int,CombatObjec   bstcreatefactory.h:124
namespace f4m_141051710 {
class CombatObjectBase;
class CombatInventoryItemMelee;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap_141051710
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap_141051710 creators; // 0x08
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> CombatFactory_141051710;

CombatFactory_141051710* BSTSingletonImplicit_QInstance();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given id.
    AutoRegisterFactory(const uint32_t& id)
    {
        AutoRegisterFactory* self = this;
        BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->creators, id, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, CombatFactory_141051710> MeleeRegisterFactory_141051710;

void BSTScatterTableBase_SetAtImpl(CreatorMap_141051710* creators, const uint32_t& id, MeleeRegisterFactory_141051710** creator);

// src: RTTI
template <class Derived, class Factory>
class AutoRegisterCreator : public MeleeRegisterFactory_141051710
{
public:
    AutoRegisterCreator(const uint32_t& id);
    virtual ~AutoRegisterCreator() {}
};

// Constructor: registers the melee item creator.
template <>
AutoRegisterCreator<CombatInventoryItemMelee, CombatFactory_141051710>::AutoRegisterCreator(const uint32_t& id) :
    MeleeRegisterFactory_141051710(id)
{
}
}   // namespace f4m_141051710

// @f4 0x141051750
// AutoRegisterCreator<CombatInventoryItemOneHandedBlock,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatInventoryItemOneHandedBlock,BSTCreateFactoryManager<unsign   bstcreatefactory.h:124
namespace f4m_141051760 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemOneHandedBlock;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141051760

// @f4 0x1410517a0
// AutoRegisterCreator<CombatInventoryItemRanged,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatInventoryItemRanged,BSTCreateFactoryManager<unsigned int,CombatObj   bstcreatefactory.h:124
namespace f4m_1410517b0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d5c8c8[];
extern const void* const DAT_142d5c8e8[];

struct FixedString1410517b0 {
    const char* data;
};

struct FactoryManager1410517b0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1410517b0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString1410517b0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410517b0 {
    const void* const* vftable;

    AutoRegisterCreator1410517b0* AutoRegisterCreator_ctor(const FixedString1410517b0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410517b0* AutoRegisterCreator1410517b0::AutoRegisterCreator_ctor(const FixedString1410517b0& name)
{
    vftable = DAT_142d5c8c8;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d5c8e8;
    return this;
}
}   // namespace f4m_1410517b0

// @f4 0x1410517f0
// AutoRegisterCreator<CombatInventoryItemShield,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatInventoryItemShield,BSTCreateFactoryManager<unsigned int,CombatObj   bstcreatefactory.h:124
namespace f4m_141051800 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemShield;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_141051800

// @f4 0x141051840
// AutoRegisterCreator<CombatInventoryItemThrown,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatInventoryItemThrown,BSTCreateFactoryManager<unsigned int,CombatObj   bstcreatefactory.h:124
namespace f4m_141051850 {
// vtables of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, ...> and
// AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const DAT_142d5c9c8;
extern const void* const DAT_142d5c9e8;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<...>> (constructor): registers
// the creator under its key with the combat object factory manager.
const void** AutoRegisterCreator_CombatInventoryItemThrown(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142d5c9c8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142d5c9e8;
    return creator;
}
}   // namespace f4m_141051850

// @f4 0x141051890
// AutoRegisterCreator<CombatInventoryItemTorch,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatInventoryItemTorch,BSTCreateFactoryManager<unsigned int,CombatObjec   bstcreatefactory.h:124
namespace f4m_1410518a0 {
class CombatObjectBase;
class CombatInventoryItemTorch;

template <class Product, class Base>
struct BSTDerivedCreator;

template <class Key, class Product, int Capacity>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();

    void* dispatchTable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_2(const uint32_t& key);
};

typedef AutoRegisterCreator<CombatInventoryItemTorch,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > TorchCreator;

template <>
TorchCreator* TorchCreator::AutoRegisterCreator_ctor_2(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1410518a0

// @f4 0x1410518e0
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatInventoryIt   bstfactory.h:205
namespace f4m_1410518f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemGrenade;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1410518f0

// @f4 0x141051930
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItem   bstfactory.h:205
namespace f4m_141051940 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMelee;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_141051940

// @f4 0x141051980
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatInve   bstfactory.h:205
namespace f4m_141051990 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemOneHandedBlock;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_141051990

// @f4 0x1410519d0
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatInventoryIte   bstfactory.h:205
namespace f4m_1410519e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemRanged;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1410519e0

// @f4 0x141051a20
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatInventoryIte   bstfactory.h:205
namespace f4m_141051a30 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemShield;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_141051a30

// @f4 0x141051a70
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatInventoryIte   bstfactory.h:205
namespace f4m_141051a80 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemThrown;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_141051a80

// @f4 0x141051ac0
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItem   bstfactory.h:205
namespace f4m_141051ad0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemTorch;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_141051ad0

// @f4 0x141051be0
// CombatInventoryItem::CombatInventoryItem   combatinventoryitem.h:82
namespace f4m_141051bf0 {
uint64_t BGSObjectInstance_ctor(uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4cc38[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char DAT_142d5c048[];

uint64_t CombatInventoryItem_ctor_2(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4cc38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142d5c048);
    BGSObjectInstance_ctor((arg1 + 16), 0, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    return arg1;
}
}   // namespace f4m_141051bf0

// @f4 0x141051c40
// CombatInventoryItemComposite::CombatInventoryItemComposite
namespace f4m_141051c50 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};

struct Source
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void CombatInventoryItem_ctor(Object* apThis, Source* apOther);
extern void* DAT_142d5c0f8[];

Object* CombatInventoryItemComposite_ctor(Object* apThis, Source* apOther)
{
	CombatInventoryItem_ctor(apThis, apOther);
	apThis->pVtable = DAT_142d5c0f8;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace f4m_141051c50

// @f4 0x141051c80
// CombatInventoryItemComposite::CombatInventoryItemComposite   combatinventoryitem.h:147
namespace f4m_141051c90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    float m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d5c048[];
extern unsigned char DAT_142d5c0f8[];
void BGSObjectInstance_ctor_2(void*, void*, void*);

void* CombatInventoryItemComposite_ctor_2(Object* apArg1, void* apArg2, void* apArg3, float apArg4)
{
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = DAT_142d5c048;
    BGSObjectInstance_ctor_2(&apArg1->m10, apArg2, apArg3);
    apArg1->m20 = apArg4;
    (&apArg1->m24)[0] = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m0)[0] = DAT_142d5c0f8;
    apArg1->m38 = apArg3;
    return apArg1;
}
}   // namespace f4m_141051c90

// @f4 0x141051d00
// CombatInventoryItemComposite::CombatInventoryItemComposite   combatinventoryitem.h:146
namespace f4m_141051d10 {
// Object instance counter shared by the engine's reference-counted objects.
extern "C" volatile long NiRefObject_ms_uiObjects;

// Constructs the reference-holding subobject embedded at +0x10.
extern "C" void BGSObjectInstance_ctor(void* self, void* first, void* second);

// Reference-counted root of the hierarchy.  // src: RTTI (??_7NiRefObject@@6B@)
struct NiRefObject {
    virtual void Release();
    uint32_t refCount;      // +0x08
    NiRefObject();
};
inline NiRefObject::NiRefObject() : refCount(0)
{
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
}

// Two-pointer reference holder whose construction is delegated to a helper.
struct RefHolder {
    void* obj;              // +0x00
    void* other;            // +0x08
    RefHolder();
};
inline RefHolder::RefHolder()
{
    BGSObjectInstance_ctor(this, 0, 0);
}

// Base inventory item.  // src: RTTI (??_7CombatInventoryItem@@6B@)
struct CombatInventoryItem : NiRefObject {
    virtual void Reset();
    RefHolder holder;       // +0x10
    CombatInventoryItem();
};
inline CombatInventoryItem::CombatInventoryItem() {}

// Plain-data tail of the composite item, laid out at +0x20.
struct ExtraFields {
    uint32_t reserved20;    // +0x20 (unused)
    uint32_t count;         // +0x24
    void* target;           // +0x28
    ExtraFields();
};
inline ExtraFields::ExtraFields() : count(0), target(nullptr) {}

// Composite inventory item.  // src: RTTI (??_7CombatInventoryItemComposite@@6B@)
struct CombatInventoryItemComposite : CombatInventoryItem, ExtraFields {
    virtual void Rebuild();
    uint32_t flags;         // +0x30
    CombatInventoryItemComposite();
};

CombatInventoryItemComposite::CombatInventoryItemComposite() : flags(0) {}
}   // namespace f4m_141051d10

// @f4 0x141051d60
// CombatInventoryItemGrenade::CombatInventoryItemGrenade
namespace f4m_141051d70 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
extern void* DAT_142d5c418[];
void CombatInventoryItem_ctor();

Object* CombatInventoryItemGrenade_ctor_2(Object* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor();
	apThis->pVtable = DAT_142d5c0f8;
	apThis->u38 = apArg1->u38;
	apThis->pVtable = DAT_142d5c278;
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	apThis->pVtable = DAT_142d5c418;
	return apThis;
}
}   // namespace f4m_141051d70

// @f4 0x141051dc0
// CombatInventoryItemGrenade::CombatInventoryItemGrenade   combatinventoryitem.h:247
namespace f4m_141051dd0 {
// Live NiRefObject count.
extern long NiRefObject_ms_uiObjects;

class TESForm;
class TBO_InstanceData;

// A form plus its instance data; the instance data is reference counted.
struct ObjectInstance
{
    ObjectInstance(TESForm* form, TBO_InstanceData* data) { BGSObjectInstance_ctor(form, data); }
    void BGSObjectInstance_ctor(TESForm* form, TBO_InstanceData* data);

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: RTTI
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    uint32_t refCount;
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class CombatFormObject;
class CombatObjectSaveLoadManager;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;

// src: RTTI
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

// src: RTTI
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
{
public:
    CombatFormObject() {}
};

// src: RTTI
class CombatInventoryItem : public CombatFormObject
{
public:
    CombatInventoryItem() : instance(0, 0), unk24(0), unk28(0)
    {
        uint32_t* slot = &unk30;
        *slot = 0;
    }

    ObjectInstance instance;    // 10
    uint32_t unk20;             // 20
    uint32_t unk24;             // 24
    void* unk28;                // 28
    uint32_t unk30;             // 30
    uint32_t unk34;             // 34
    uint64_t unk38;             // 38
};

struct ZeroPointer
{
    ZeroPointer() : value(0) {}
    void* value;
};

// src: RTTI
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    CombatInventoryItemComposite() {}

    ZeroPointer unk40;          // 40
    uint64_t unk48;             // 48
};

// src: RTTI
class CombatInventoryItemRanged : public CombatInventoryItemComposite
{
public:
    CombatInventoryItemRanged() {}
};

// src: RTTI
class CombatInventoryItemThrown : public CombatInventoryItemRanged
{
public:
    CombatInventoryItemThrown() {}
};

// src: RTTI
class CombatInventoryItemGrenade : public CombatInventoryItemThrown
{
public:
    CombatInventoryItemGrenade();
};

// src: RTTI (constructor of CombatInventoryItemGrenade)
CombatInventoryItemGrenade::CombatInventoryItemGrenade()
{
}
}   // namespace f4m_141051dd0

// @f4 0x141051e30
// CombatInventoryItemMelee::CombatInventoryItemMelee
namespace f4m_141051e40 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void CombatInventoryItem_ctor(Object* apThis, Source* apOther);
extern void* DAT_142d5c1a8[];

Object* CombatInventoryItemMelee_ctor(Object* apThis, Source* apOther)
{
	CombatInventoryItem_ctor(apThis, apOther);
	apThis->pVtable = DAT_142d5c1a8;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace f4m_141051e40

// @f4 0x141051e70
// CombatInventoryItemMelee::CombatInventoryItemMelee   combatinventoryitem.h:166
namespace f4m_141051e80 {
// CombatInventoryItemMelee default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner
{
    CombatItemOwner() { BGSObjectInstance_ctor(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    CombatInventoryItemMelee();
    virtual ~CombatInventoryItemMelee();
};

CombatInventoryItemMelee::CombatInventoryItemMelee()
{
}
}   // namespace f4m_141051e80

// @f4 0x141051ed0
// CombatInventoryItemOneHandedBlock::CombatInventoryItemOneHandedBlock
namespace f4m_141051ee0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

extern void* DAT_142d5c4e8[];
extern void* DAT_142d5c5b8[];
void CombatInventoryItem_ctor();

Object* CombatInventoryItemOneHandedBlock_ctor_2(Object* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor();
	apThis->pVtable = DAT_142d5c4e8;
	apThis->u38 = apArg1->u38;
	apThis->pVtable = DAT_142d5c5b8;
	return apThis;
}
}   // namespace f4m_141051ee0

// @f4 0x141051f10
// CombatInventoryItemOneHandedBlock::CombatInventoryItemOneHandedBlock   combatinventoryitem.h:293
namespace f4m_141051f20 {
// CombatInventoryItemOneHandedBlock default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner_141051f20
{
    CombatItemOwner_141051f20() { BGSObjectInstance_ctor(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget_141051f20
{
    CombatItemTarget_141051f20() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner_141051f20 itemOwner;  // 10
    CombatItemTarget_141051f20 target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemOneHandedBlock : public CombatInventoryItem
{
public:
    CombatInventoryItemOneHandedBlock();
    virtual ~CombatInventoryItemOneHandedBlock();
};

CombatInventoryItemOneHandedBlock::CombatInventoryItemOneHandedBlock()
{
}
}   // namespace f4m_141051f20

// @f4 0x141051f70
// CombatInventoryItemRanged::CombatInventoryItemRanged
namespace f4m_141051f80 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern void* DAT_142d5c0f8[];
extern void* DAT_142d5c278[];
void CombatInventoryItem_ctor();

Object* CombatInventoryItemRanged_ctor_2(Object* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor();
	apThis->pVtable = DAT_142d5c0f8;
	apThis->u38 = apArg1->u38;
	apThis->pVtable = DAT_142d5c278;
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace f4m_141051f80

// @f4 0x141051fc0
// CombatInventoryItemRanged::CombatInventoryItemRanged   combatinventoryitem.h:196
namespace f4m_141051fd0 {
extern "C" uint8_t DAT_142c4cc38[];
extern "C" uint8_t DAT_142d5c048[];
extern "C" uint8_t DAT_142d5c278[];
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" void BGSObjectInstance_ctor(void* self, uint32_t a, uint32_t b);

struct Cls_141051fd0 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x14];
    uint32_t unk24;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" Cls_141051fd0* CombatInventoryItemRanged_ctor_3(Cls_141051fd0* self)
{
    self->vtable = DAT_142c4cc38;
    self->unk08 = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = DAT_142d5c048;
    BGSObjectInstance_ctor(&self->unk10, 0, 0);
    self->unk24 = 0;
    self->unk28 = nullptr;
    self->unk30 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&self->vtable)[0] = DAT_142d5c278;
    self->unk40 = nullptr;
    return self;
}
}   // namespace f4m_141051fd0

// @f4 0x141052040
// CombatInventoryItemShield::CombatInventoryItemShield
namespace f4m_141052050 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void CombatInventoryItem_ctor(Object* apThis, Source* apOther);
extern void* DAT_142d5c4e8[];

Object* CombatInventoryItemShield_ctor_2(Object* apThis, Source* apOther)
{
	CombatInventoryItem_ctor(apThis, apOther);
	apThis->pVtable = DAT_142d5c4e8;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace f4m_141052050

// @f4 0x141052080
// CombatInventoryItemShield::CombatInventoryItemShield   combatinventoryitem.h:264
namespace f4m_141052090 {
// CombatInventoryItemShield default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner_141052090
{
    CombatItemOwner_141052090() { BGSObjectInstance_ctor(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget_141052090
{
    CombatItemTarget_141052090() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner_141052090 itemOwner;  // 10
    CombatItemTarget_141052090 target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemShield : public CombatInventoryItem
{
public:
    CombatInventoryItemShield();
    virtual ~CombatInventoryItemShield();
};

CombatInventoryItemShield::CombatInventoryItemShield()
{
}
}   // namespace f4m_141052090

// @f4 0x1410520e0
// CombatInventoryItemThrown::CombatInventoryItemThrown
namespace f4m_1410520f0 {
// The three base-class vtables this constructor re-tags.  src: RTTI
extern "C" char DAT_142d5c0f8[];   // ??_7CombatInventoryItemComposite@@6B@
extern "C" char DAT_142d5c278[];   // ??_7CombatInventoryItemRanged@@6B@
extern "C" char DAT_142d5c348[];   // ??_7CombatInventoryItemThrown@@6B@

// The base constructor this chains to.  src: reasoned name
extern "C" void CombatInventoryItem_ctor(void* self, const void* pSrc);

// Builds a thrown item from another combat inventory item.  src: reasoned name
void* CombatInventoryItemThrown_ctor_2(void* self, const void* pSrc)
{
    CombatInventoryItem_ctor(self, pSrc);

    *(void**)self = DAT_142d5c0f8;
    *(void**)((char*)self + 0x38) = *(void**)((char*)pSrc + 0x38);
    *(void**)self = DAT_142d5c278;
    *(void**)((char*)self + 0x40) = *(void**)((char*)pSrc + 0x40);
    *(uint32_t*)((char*)self + 0x48) = *(uint32_t*)((char*)pSrc + 0x48);
    *(void**)self = DAT_142d5c348;

    return self;
}
}   // namespace f4m_1410520f0

// @f4 0x141052140
// CombatInventoryItemThrown::CombatInventoryItemThrown   combatinventoryitem.h:231
namespace f4m_141052150 {
// addr: 0x141052150
// src: RTTI CombatInventoryItemThrown, PC_PDB_2019 0x141052150
// CombatInventoryItemThrown::CombatInventoryItemThrown()

extern volatile long NiRefObject_ms_uiObjects; // NiRefObject::ms_uiObjects
extern void* DAT_142c4cc38[];       // NiRefObject vftable
extern void* DAT_142d5c048[];       // CombatInventoryItem vftable
extern void* DAT_142d5c348[];       // CombatInventoryItemThrown vftable

class TESForm_141052150;
class TBO_InstanceData_141052150;

struct BGSObjectInstance_141052150;

// BGSObjectInstance::BGSObjectInstance(TESForm*, TBO_InstanceData*)
extern void BGSObjectInstance_ctor(BGSObjectInstance_141052150* self, TESForm_141052150* apObject, TBO_InstanceData_141052150* apInstanceData);

struct BGSObjectInstance_141052150
{
    __forceinline BGSObjectInstance_141052150(TESForm_141052150* apObject, TBO_InstanceData_141052150* apInstanceData) { BGSObjectInstance_ctor(this, apObject, apInstanceData); }
    TESForm_141052150* pObject;
    TBO_InstanceData_141052150* pInstanceData;
};

struct ZeroInt_141052150
{
    __forceinline ZeroInt_141052150() : v(0) {}
    int v;
};

struct ZeroPtr_141052150
{
    __forceinline ZeroPtr_141052150() : p(0) {}
    void* p;
};

struct NiRefObject_141052150
{
    __forceinline NiRefObject_141052150(void** apVtbl) : vftable(DAT_142c4cc38), m_uiRefCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        vftable = apVtbl;
    }
    void** vftable;                      // 0x00
    unsigned int m_uiRefCount;           // 0x08
};

struct CombatInventoryItem_141052150 : NiRefObject_141052150
{
    __forceinline CombatInventoryItem_141052150() : NiRefObject_141052150(DAT_142d5c048), kItem(0, 0) {}
    BGSObjectInstance_141052150 kItem;   // 0x10
    float fValue;                        // 0x20
    ZeroInt_141052150 iSlot;             // 0x24
    ZeroPtr_141052150 pSource;           // 0x28
    ZeroInt_141052150 iCount;            // 0x30
    int pad34;
    void* pad38;
    ZeroPtr_141052150 pTarget;           // 0x40
    void* pad48;
};

struct CombatInventoryItemThrown_141052150 : CombatInventoryItem_141052150
{
    CombatInventoryItemThrown_141052150();
};

CombatInventoryItemThrown_141052150::CombatInventoryItemThrown_141052150()
{
    vftable = DAT_142d5c348;
}
}   // namespace f4m_141052150

// @f4 0x1410521b0
// CombatInventoryItemTorch::CombatInventoryItemTorch
namespace f4m_1410521c0 {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void CombatInventoryItem_ctor(Object* apThis, Source* apOther);
extern void* DAT_142d5c698[];

Object* CombatInventoryItemTorch_ctor_2(Object* apThis, Source* apOther)
{
	CombatInventoryItem_ctor(apThis, apOther);
	apThis->pVtable = DAT_142d5c698;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace f4m_1410521c0

// @f4 0x1410521f0
// CombatInventoryItemTorch::CombatInventoryItemTorch   combatinventoryitem.h:312
namespace f4m_141052200 {
// CombatInventoryItemTorch default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner_141052200
{
    CombatItemOwner_141052200() { BGSObjectInstance_ctor(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget_141052200
{
    CombatItemTarget_141052200() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner_141052200 itemOwner;  // 10
    CombatItemTarget_141052200 target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemTorch : public CombatInventoryItem
{
public:
    CombatInventoryItemTorch();
    virtual ~CombatInventoryItemTorch();
};

CombatInventoryItemTorch::CombatInventoryItemTorch()
{
}
}   // namespace f4m_141052200

// @f4 0x141052430
// CombatInventoryItem::~CombatInventoryItem
namespace f4m_141052440 {
struct RefCounted
{
    virtual ~RefCounted();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x18];
    RefCounted* refCounted;
};

void CombatObjectBase_dtor(Owner* object);

void CombatInventoryItem_dtor(Owner* object)
{
    RefCounted* target = object->refCounted;
    if (target != NULL && _InterlockedDecrement(&target->refCount) == 0)
        delete target;
    CombatObjectBase_dtor(object);
}
}   // namespace f4m_141052440

// @f4 0x141052460
// CombatInventoryItemComposite::~CombatInventoryItemComposite
namespace f4m_141052470 {
// CombatInventoryItemComposite_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052470 {
public:
    virtual ~Shared_141052470();

    volatile long refCount;  // 08
};

struct Object_141052470 {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemComposite_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052470* shared;  // 18
};

void Object_141052470::CombatInventoryItemComposite_dtor()
{
    Shared_141052470* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace f4m_141052470

// @f4 0x141052490
// CombatInventoryItemGrenade::~CombatInventoryItemGrenade
namespace f4m_1410524a0 {
// CombatInventoryItemGrenade_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1410524a0 {
public:
    virtual ~Shared_1410524a0();

    volatile long refCount;  // 08
};

struct Object_1410524a0 {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemGrenade_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1410524a0* shared;  // 18
};

void Object_1410524a0::CombatInventoryItemGrenade_dtor()
{
    Shared_1410524a0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace f4m_1410524a0

// @f4 0x1410524c0
// CombatInventoryItemMagic::~CombatInventoryItemMagic
namespace f4m_1410524d0 {
// CombatInventoryItemMagic_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1410524d0 {
public:
    virtual ~Shared_1410524d0();

    volatile long refCount;  // 08
};

struct Object_1410524d0 {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagic_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1410524d0* shared;  // 18
};

void Object_1410524d0::CombatInventoryItemMagic_dtor()
{
    Shared_1410524d0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace f4m_1410524d0

// @f4 0x1410524f0
// CombatInventoryItemMelee::~CombatInventoryItemMelee
namespace f4m_141052500 {
// CombatInventoryItemMelee_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052500 {
public:
    virtual ~Shared_141052500();

    volatile long refCount;  // 08
};

struct Object_141052500 {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMelee_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052500* shared;  // 18
};

void Object_141052500::CombatInventoryItemMelee_dtor()
{
    Shared_141052500* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace f4m_141052500

// @f4 0x141052520
// CombatInventoryItemOneHandedBlock::~CombatInventoryItemOneHandedBlock
namespace f4m_141052530 {
// CombatInventoryItemOneHandedBlock_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052530 {
public:
    virtual ~Shared_141052530();

    volatile long refCount;  // 08
};

struct Object_141052530 {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemOneHandedBlock_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052530* shared;  // 18
};

void Object_141052530::CombatInventoryItemOneHandedBlock_dtor()
{
    Shared_141052530* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace f4m_141052530

// @f4 0x141052550
// CombatInventoryItemRanged::~CombatInventoryItemRanged
namespace f4m_141052560 {
// CombatInventoryItemRanged_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052560 {
public:
    virtual ~Shared_141052560();

    volatile long refCount;  // 08
};

struct Object_141052560 {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemRanged_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052560* shared;  // 18
};

void Object_141052560::CombatInventoryItemRanged_dtor()
{
    Shared_141052560* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace f4m_141052560

// @f4 0x141052580
// CombatInventoryItemShield::~CombatInventoryItemShield
namespace f4m_141052590 {
// CombatInventoryItemShield_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_141052590 {
public:
    virtual ~Shared_141052590();

    volatile long refCount;  // 08
};

struct Object_141052590 {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemShield_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_141052590* shared;  // 18
};

void Object_141052590::CombatInventoryItemShield_dtor()
{
    Shared_141052590* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace f4m_141052590

// @f4 0x1410525b0
// CombatInventoryItemThrown::~CombatInventoryItemThrown
namespace f4m_1410525c0 {
// CombatInventoryItemThrown_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1410525c0 {
public:
    virtual ~Shared_1410525c0();

    volatile long refCount;  // 08
};

struct Object_1410525c0 {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemThrown_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1410525c0* shared;  // 18
};

void Object_1410525c0::CombatInventoryItemThrown_dtor()
{
    Shared_1410525c0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace f4m_1410525c0

// @f4 0x1410525e0
// CombatInventoryItemTorch::~CombatInventoryItemTorch
namespace f4m_1410525f0 {
// CombatInventoryItemTorch_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1410525f0 {
public:
    virtual ~Shared_1410525f0();

    volatile long refCount;  // 08
};

struct Object_1410525f0 {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemTorch_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1410525f0* shared;  // 18
};

void Object_1410525f0::CombatInventoryItemTorch_dtor()
{
    Shared_1410525f0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace f4m_1410525f0

// @f4 0x141052610
// AutoRegisterCombatObject<CombatInventoryItemGrenade>::`scalar deleting destructor'
namespace f4m_141052620 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemGrenade@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemGrenade@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemGrenade> : public AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemGrenade>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemGrenade>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemGrenade>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052620

// @f4 0x141052660
// AutoRegisterCombatObject<CombatInventoryItemMelee>::`scalar deleting destructor'
namespace f4m_141052670 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemMelee@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMelee> : public AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMelee>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMelee>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMelee>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052670

// @f4 0x1410526b0
// AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>::`scalar deleting destructor'
namespace f4m_1410526c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemOneHandedBlock@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemOneHandedBlock@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock> : public AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410526c0

// @f4 0x141052700
// AutoRegisterCombatObject<CombatInventoryItemRanged>::`scalar deleting destructor'
namespace f4m_141052710 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemRanged@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemRanged@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemRanged> : public AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemRanged>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemRanged>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemRanged>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052710

// @f4 0x141052750
// AutoRegisterCombatObject<CombatInventoryItemShield>::`scalar deleting destructor'
namespace f4m_141052760 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemShield@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemShield@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemShield> : public AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemShield>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemShield>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemShield>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052760

// @f4 0x1410527a0
// AutoRegisterCombatObject<CombatInventoryItemThrown>::`scalar deleting destructor'
namespace f4m_1410527b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemThrown@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemThrown@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemThrown> : public AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemThrown>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemThrown>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemThrown>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410527b0

// @f4 0x1410527f0
// AutoRegisterCombatObject<CombatInventoryItemTorch>::`scalar deleting destructor'
namespace f4m_141052800 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemTorch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemTorch@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemTorch> : public AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemTorch>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemTorch>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemTorch>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052800

// @f4 0x141052840
// AutoRegisterCreator<CombatInventoryItemGrenade,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052850 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemGrenade@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052850

// @f4 0x141052890
// AutoRegisterCreator<CombatInventoryItemMelee,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410528a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410528a0

// @f4 0x1410528e0
// AutoRegisterCreator<CombatInventoryItemOneHandedBlock,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410528f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemOneHandedBlock@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410528f0

// @f4 0x141052930
// AutoRegisterCreator<CombatInventoryItemRanged,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052940 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemRanged@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052940

// @f4 0x141052980
// AutoRegisterCreator<CombatInventoryItemShield,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052990 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemShield@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052990

// @f4 0x1410529d0
// AutoRegisterCreator<CombatInventoryItemThrown,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410529e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemThrown@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410529e0

// @f4 0x141052a20
// AutoRegisterCreator<CombatInventoryItemTorch,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052a30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemTorch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052a30

// @f4 0x141052a70
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052a80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052a80

// @f4 0x141052ac0
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052ad0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052ad0

// @f4 0x141052b10
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052b20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052b20

// @f4 0x141052b60
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052b70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052b70

// @f4 0x141052bb0
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052bc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052bc0

// @f4 0x141052c00
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052c10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052c10

// @f4 0x141052c50
// AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_141052c60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052c60

// @f4 0x141052ca0
// BSTDerivedCreator<CombatInventoryItemGrenade,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_141052cb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052cb0

// @f4 0x141052cf0
// BSTDerivedCreator<CombatInventoryItemMelee,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_141052d00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052d00

// @f4 0x141052d40
// BSTDerivedCreator<CombatInventoryItemOneHandedBlock,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_141052d50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052d50

// @f4 0x141052d90
// BSTDerivedCreator<CombatInventoryItemRanged,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_141052da0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052da0

// @f4 0x141052de0
// BSTDerivedCreator<CombatInventoryItemShield,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_141052df0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052df0

// @f4 0x141052e30
// BSTDerivedCreator<CombatInventoryItemThrown,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_141052e40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052e40

// @f4 0x141052e80
// BSTDerivedCreator<CombatInventoryItemTorch,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_141052e90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052e90

// @f4 0x141052ed0
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::`scalar deleting destructor'
namespace f4m_141052ee0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGSLoadFormBuffer;

class BGSSaveFormBuffer;

class CombatFormObject;

class CombatObjectSaveLoadManager;

template <class T0, class T1, class T2, class T3> class CombatObjectT;

void CombatObjectBase_dtor(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>* object);  // CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>'s destructor

// src: RTTI (slot 0 of CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>'s vtable, .?AV?$CombatObjectT@VCombatFormObject@@VCombatObjectSaveLoadManager@@VBGSSaveFormBuffer@@VBGSLoadFormBuffer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052ee0

// @f4 0x141052f30
// CombatFormObject::`scalar deleting destructor'
namespace f4m_141052f40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: RTTI (slot 0 of CombatFormObject's vtable, .?AVCombatFormObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatFormObject* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141052f40

// @f4 0x141052f90
// CombatInventoryItem::`scalar deleting destructor'
namespace f4m_141052fa0 {
struct RefCounted
{
    void** vtable;
    long   count;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);
void CombatObjectBase_dtor(ManagedObject*);

ManagedObject* CombatInventoryItem_scalar_deleting_destructor(ManagedObject* object, uint32_t flags)
{
    RefCounted* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_141052fa0

// @f4 0x141053010
// CombatInventoryItemComposite::`scalar deleting destructor'
namespace f4m_141053020 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemComposite_scalar_deleting_destructor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141053020

// @f4 0x141053090
// CombatInventoryItemGrenade::`scalar deleting destructor'
namespace f4m_1410530a0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemGrenade_scalar_deleting_destructor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410530a0

// @f4 0x141053110
// CombatInventoryItemMagic::`scalar deleting destructor'
namespace f4m_141053120 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct MagicResource
{
    virtual void Delete(unsigned flags);
    volatile long references;
};

struct CombatInventoryItemMagic
{
    std::aligned_storage<0x18, 8>::type inventoryItem;
    MagicResource* resource;
};

void CombatObjectBase_dtor(CombatInventoryItemMagic* item);

CombatInventoryItemMagic* CombatInventoryItemMagic_scalar_deleting_destructor(CombatInventoryItemMagic* item, unsigned flags)
{
    MagicResource* resource = item->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        resource->Delete(1);
    CombatObjectBase_dtor(item);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, item, false);
    }
    return item;
}
}   // namespace f4m_141053120

// @f4 0x141053190
// CombatInventoryItemMelee::`scalar deleting destructor'
namespace f4m_1410531a0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMelee_scalar_deleting_destructor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410531a0

// @f4 0x141053210
// CombatInventoryItemOneHandedBlock::`scalar deleting destructor'
namespace f4m_141053220 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemOneHandedBlock_scalar_deleting_destructor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141053220

// @f4 0x141053290
// CombatInventoryItemRanged::`scalar deleting destructor'
namespace f4m_1410532a0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemRanged_scalar_deleting_destructor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410532a0

// @f4 0x141053310
// CombatInventoryItemShield::`scalar deleting destructor'
namespace f4m_141053320 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemShield_scalar_deleting_destructor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141053320

// @f4 0x141053390
// CombatInventoryItemThrown::`scalar deleting destructor'
namespace f4m_1410533a0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemThrown_scalar_deleting_destructor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410533a0

// @f4 0x141053410
// CombatInventoryItemTorch::`scalar deleting destructor'
namespace f4m_141053420 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemTorch_scalar_deleting_destructor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141053420

// @f4 0x1410534b0
// BSTDerivedCreator<CombatInventoryItemGrenade,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410534c0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemGrenade_ctor_3(void* memory);  // CombatInventoryItemGrenade's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemGrenade on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, false);
    if (memory) {
        return CombatInventoryItemGrenade_ctor_3(memory);
    }
    return 0;
}
}   // namespace f4m_1410534c0

// @f4 0x141053500
// BSTDerivedCreator<CombatInventoryItemMelee,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_141053510 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMelee_ctor_2(void* memory);  // CombatInventoryItemMelee's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMelee on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemMelee_ctor_2(memory);
    }
    return 0;
}
}   // namespace f4m_141053510

// @f4 0x141053550
// BSTDerivedCreator<CombatInventoryItemOneHandedBlock,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_141053560 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemOneHandedBlock_ctor_3(void* memory);  // CombatInventoryItemOneHandedBlock's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemOneHandedBlock on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemOneHandedBlock_ctor_3(memory);
    }
    return 0;
}
}   // namespace f4m_141053560

// @f4 0x1410535a0
// BSTDerivedCreator<CombatInventoryItemRanged,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410535b0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemRanged_ctor_3(void* memory);  // CombatInventoryItemRanged's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemRanged on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, false);
    if (memory) {
        return CombatInventoryItemRanged_ctor_3(memory);
    }
    return 0;
}
}   // namespace f4m_1410535b0

// @f4 0x1410535f0
// BSTDerivedCreator<CombatInventoryItemShield,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_141053600 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemShield_ctor_3(void* memory);  // CombatInventoryItemShield's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemShield on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemShield_ctor_3(memory);
    }
    return 0;
}
}   // namespace f4m_141053600

// @f4 0x141053640
// BSTDerivedCreator<CombatInventoryItemThrown,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_141053650 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemThrown_ctor_3(void* memory);  // CombatInventoryItemThrown's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemThrown on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, false);
    if (memory) {
        return CombatInventoryItemThrown_ctor_3(memory);
    }
    return 0;
}
}   // namespace f4m_141053650

// @f4 0x141053690
// BSTDerivedCreator<CombatInventoryItemTorch,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410536a0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemTorch_ctor_3(void* memory);  // CombatInventoryItemTorch's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemTorch on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemTorch_ctor_3(memory);
    }
    return 0;
}
}   // namespace f4m_1410536a0

// @f4 0x1410536e0
// BSTDerivedCreator<CombatInventoryItemGrenade,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410536f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410536f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053700
// BSTDerivedCreator<CombatInventoryItemMelee,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053710 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053710
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053720
// BSTDerivedCreator<CombatInventoryItemOneHandedBlock,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053730 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053730
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053740
// BSTDerivedCreator<CombatInventoryItemRanged,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053750 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_4(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053750
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053760
// BSTDerivedCreator<CombatInventoryItemShield,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053770 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_5(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053770
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053780
// BSTDerivedCreator<CombatInventoryItemThrown,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141053790 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_6(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141053790
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410537a0
// BSTDerivedCreator<CombatInventoryItemTorch,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410537b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_7(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410537b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410537c0
// CombatInventoryItemGrenade::GetClassType   combatinventoryitem.h:255
namespace f4m_1410537d0 {
extern uint32_t DAT_145ad781c, DAT_145ad7818;
extern const char DAT_142d5c4c0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemGrenade; caches the registered type ID.
uint32_t CombatInventoryItemGrenade_GetClassType() {
    if (!(DAT_145ad781c & 1)) {
        DAT_145ad781c |= 1;
        return DAT_145ad7818 = CombatObjectBase_GenerateClassType(DAT_142d5c4c0);
    }
    return DAT_145ad7818;
}
}   // namespace f4m_1410537d0

// @f4 0x141053800
// CombatInventoryItemMelee::GetClassType   combatinventoryitem.h:183
namespace f4m_141053810 {
extern uint32_t DAT_145ad7804, DAT_145ad7800;
extern const char DAT_142d5c250[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemMelee; caches the registered type ID.
uint32_t CombatInventoryItemMelee_GetClassType() {
    if (!(DAT_145ad7804 & 1)) {
        DAT_145ad7804 |= 1;
        return DAT_145ad7800 = CombatObjectBase_GenerateClassType(DAT_142d5c250);
    }
    return DAT_145ad7800;
}
}   // namespace f4m_141053810

// @f4 0x141053840
// CombatInventoryItemOneHandedBlock::GetClassType   combatinventoryitem.h:302
namespace f4m_141053850 {
extern uint32_t DAT_145ad782c, DAT_145ad7828;
extern const char DAT_142d5c660[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemOneHandedBlock; caches the registered type ID.
uint32_t CombatInventoryItemOneHandedBlock_GetClassType() {
    if (!(DAT_145ad782c & 1)) {
        DAT_145ad782c |= 1;
        return DAT_145ad7828 = CombatObjectBase_GenerateClassType(DAT_142d5c660);
    }
    return DAT_145ad7828;
}
}   // namespace f4m_141053850

// @f4 0x141053880
// CombatInventoryItemRanged::GetClassType   combatinventoryitem.h:217
namespace f4m_141053890 {
extern uint32_t DAT_145ad780c, DAT_145ad7808;
extern const char DAT_142d5c320[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemRanged; caches the registered type ID.
uint32_t CombatInventoryItemRanged_GetClassType() {
    if (!(DAT_145ad780c & 1)) {
        DAT_145ad780c |= 1;
        return DAT_145ad7808 = CombatObjectBase_GenerateClassType(DAT_142d5c320);
    }
    return DAT_145ad7808;
}
}   // namespace f4m_141053890

// @f4 0x1410538c0
// CombatInventoryItemShield::GetClassType   combatinventoryitem.h:281
namespace f4m_1410538d0 {
extern uint32_t DAT_145ad7824, DAT_145ad7820;
extern const char DAT_142d5c590[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemShield; caches the registered type ID.
uint32_t CombatInventoryItemShield_GetClassType() {
    if (!(DAT_145ad7824 & 1)) {
        DAT_145ad7824 |= 1;
        return DAT_145ad7820 = CombatObjectBase_GenerateClassType(DAT_142d5c590);
    }
    return DAT_145ad7820;
}
}   // namespace f4m_1410538d0

// @f4 0x141053900
// CombatInventoryItemThrown::GetClassType   combatinventoryitem.h:240
namespace f4m_141053910 {
extern uint32_t DAT_145ad7814, DAT_145ad7810;
extern const char DAT_142d5c3f0[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemThrown; caches the registered type ID.
uint32_t CombatInventoryItemThrown_GetClassType() {
    if (!(DAT_145ad7814 & 1)) {
        DAT_145ad7814 |= 1;
        return DAT_145ad7810 = CombatObjectBase_GenerateClassType(DAT_142d5c3f0);
    }
    return DAT_145ad7810;
}
}   // namespace f4m_141053910

// @f4 0x141053940
// CombatInventoryItemTorch::GetClassType   combatinventoryitem.h:330
namespace f4m_141053950 {
extern uint32_t DAT_145ad7834, DAT_145ad7830;
extern const char DAT_142d5c740[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemTorch; caches the registered type ID.
uint32_t CombatInventoryItemTorch_GetClassType() {
    if (!(DAT_145ad7834 & 1)) {
        DAT_145ad7834 |= 1;
        return DAT_145ad7830 = CombatObjectBase_GenerateClassType(DAT_142d5c740);
    }
    return DAT_145ad7830;
}
}   // namespace f4m_141053950

// @f4 0x142ab91d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab91e0 {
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
}   // namespace f4m_142ab91e0

// @f4 0x142ab9200
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab9210 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab9210

// @f4 0x142ab9210
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab9220 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab9220

// @f4 0x142ab9220
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab9230 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab9230

// @f4 0x142ab9230
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab9240 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab9240

// @f4 0x142ab9240
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab9250 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab9250

// @f4 0x142ab9250
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142ab9260 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142ab9260

// @f4 0x142ab9260
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab9270 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab9270

// @f4 0x142ab9280
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab9290 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab9290

// @f4 0x142ab92a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab92b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab92b0

// @f4 0x142ab92b0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab92c0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab92c0

// @f4 0x142ab92d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab92e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab92e0

// @f4 0x142ab92f0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab9300 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab9300

// @f4 0x142ab9310
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab9320 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab9320

// @f4 0x142ab9330
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab9340 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab9340

// @f4 0x142ab9350
// `anonymous namespace'::`dynamic initializer for 'registerCombatInventoryItemGrenade''   combatinventoryitem.cpp:57
namespace f4m_142ab9360 {
struct GlobalObject;
extern GlobalObject DAT_145ad77b8;
void AutoRegisterCombatObject_ctor(GlobalObject* object);
void destroy_registerCombatInventoryItemGrenade();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemGrenade()
{
    AutoRegisterCombatObject_ctor(&DAT_145ad77b8);
    return atexit_f(destroy_registerCombatInventoryItemGrenade);
}
}   // namespace f4m_142ab9360

// @f4 0x142ab9370
// `anonymous namespace'::`dynamic initializer for 'registerCombatInventoryItemMelee''   combatinventoryitem.cpp:55
namespace f4m_142ab9380 {
struct GlobalObject;
extern GlobalObject DAT_145ad77a8;
void AutoRegisterCombatObject_ctor_2(GlobalObject* object);
void destroy_registerCombatInventoryItemMelee();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemMelee()
{
    AutoRegisterCombatObject_ctor_2(&DAT_145ad77a8);
    return atexit_f(destroy_registerCombatInventoryItemMelee);
}
}   // namespace f4m_142ab9380

// @f4 0x142ab9390
// `anonymous namespace'::`dynamic initializer for 'registerCombatInventoryItemOneHandedBlock''   combatinventoryitem.cpp:60
namespace f4m_142ab93a0 {
struct GlobalObject;
extern GlobalObject DAT_145ad77d0;
void AutoRegisterCombatObject_ctor_3(GlobalObject* object);
void destroy_registerCombatInventoryItemOneHandedBlock();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemOneHandedBlock()
{
    AutoRegisterCombatObject_ctor_3(&DAT_145ad77d0);
    return atexit_f(destroy_registerCombatInventoryItemOneHandedBlock);
}
}   // namespace f4m_142ab93a0

// @f4 0x142ab93b0
// `anonymous namespace'::`dynamic initializer for 'registerCombatInventoryItemRanged''   combatinventoryitem.cpp:56
namespace f4m_142ab93c0 {
struct GlobalObject;
extern GlobalObject DAT_145ad77b0;
void AutoRegisterCombatObject_ctor_4(GlobalObject* object);
void destroy_registerCombatInventoryItemRanged();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemRanged()
{
    AutoRegisterCombatObject_ctor_4(&DAT_145ad77b0);
    return atexit_f(destroy_registerCombatInventoryItemRanged);
}
}   // namespace f4m_142ab93c0

// @f4 0x142ab93d0
// `anonymous namespace'::`dynamic initializer for 'registerCombatInventoryItemShield''   combatinventoryitem.cpp:59
namespace f4m_142ab93e0 {
struct GlobalObject;
extern GlobalObject DAT_145ad77c8;
void AutoRegisterCombatObject_ctor_5(GlobalObject* object);
void destroy_registerCombatInventoryItemShield();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemShield()
{
    AutoRegisterCombatObject_ctor_5(&DAT_145ad77c8);
    return atexit_f(destroy_registerCombatInventoryItemShield);
}
}   // namespace f4m_142ab93e0

// @f4 0x142ab93f0
// `anonymous namespace'::`dynamic initializer for 'registerCombatInventoryItemThrown''   combatinventoryitem.cpp:58
namespace f4m_142ab9400 {
struct GlobalObject;
extern GlobalObject DAT_145ad77c0;
void AutoRegisterCombatObject_ctor_6(GlobalObject* object);
void destroy_registerCombatInventoryItemThrown();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemThrown()
{
    AutoRegisterCombatObject_ctor_6(&DAT_145ad77c0);
    return atexit_f(destroy_registerCombatInventoryItemThrown);
}
}   // namespace f4m_142ab9400

// @f4 0x142ab9410
// `anonymous namespace'::`dynamic initializer for 'registerCombatInventoryItemTorch''   combatinventoryitem.cpp:61
namespace f4m_142ab9420 {
struct GlobalObject;
extern GlobalObject DAT_145ad77d8;
void AutoRegisterCombatObject_ctor_7(GlobalObject* object);
void destroy_registerCombatInventoryItemTorch();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemTorch()
{
    AutoRegisterCombatObject_ctor_7(&DAT_145ad77d8);
    return atexit_f(destroy_registerCombatInventoryItemTorch);
}
}   // namespace f4m_142ab9420

// @f4 0x142ab9430
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab9440 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad77f4;
extern float DAT_145ad77f8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad77f4 = fBS2HkScaleSC_f;
	DAT_145ad77f8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab9440

// @f4 0x142ab9460
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab9470 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad77e4;
extern float DAT_145ad77e8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad77e4 = fHk2BSScaleSC;
	DAT_145ad77e8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab9470

// @f4 0x142bea5a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bea5b0 {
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
void DestroyNiPtrArray_142bea5b0() {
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
}   // namespace f4m_142bea5b0

// @f4 0x142bea600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bea610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bea610

// @f4 0x142bea610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bea620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bea620

// @f4 0x142bea620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bea630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bea630

// @f4 0x142bea630
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bea640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bea640

// @f4 0x142bea640
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bea650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437b8a68;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_1437b8a68); }
}   // namespace f4m_142bea650

// @f4 0x142bea650
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatInventoryItemGrenade''
namespace f4m_142bea660 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77b8;

void destroy_registerCombatInventoryItemGrenade()
{
    DAT_145ad77b8 = &DAT_142d096b8;
}
}   // namespace f4m_142bea660

// @f4 0x142bea660
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatInventoryItemMelee''
namespace f4m_142bea670 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77a8;

void destroy_registerCombatInventoryItemMelee()
{
    DAT_145ad77a8 = &DAT_142d096b8;
}
}   // namespace f4m_142bea670

// @f4 0x142bea670
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatInventoryItemOneHandedBlock''
namespace f4m_142bea680 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77d0;

void destroy_registerCombatInventoryItemOneHandedBlock()
{
    DAT_145ad77d0 = &DAT_142d096b8;
}
}   // namespace f4m_142bea680

// @f4 0x142bea680
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatInventoryItemRanged''
namespace f4m_142bea690 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77b0;

void destroy_registerCombatInventoryItemRanged()
{
    DAT_145ad77b0 = &DAT_142d096b8;
}
}   // namespace f4m_142bea690

// @f4 0x142bea690
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatInventoryItemShield''
namespace f4m_142bea6a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77c8;

void destroy_registerCombatInventoryItemShield()
{
    DAT_145ad77c8 = &DAT_142d096b8;
}
}   // namespace f4m_142bea6a0

// @f4 0x142bea6a0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatInventoryItemThrown''
namespace f4m_142bea6b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77c0;

void destroy_registerCombatInventoryItemThrown()
{
    DAT_145ad77c0 = &DAT_142d096b8;
}
}   // namespace f4m_142bea6b0

// @f4 0x142bea6b0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatInventoryItemTorch''
namespace f4m_142bea6c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad77d8;

void destroy_registerCombatInventoryItemTorch()
{
    DAT_145ad77d8 = &DAT_142d096b8;
}
}   // namespace f4m_142bea6c0
