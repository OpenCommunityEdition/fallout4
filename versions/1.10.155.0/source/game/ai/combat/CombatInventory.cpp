#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <stddef.h>

// @f4 0x14103d5d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14103d5e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14103d5e0

// @f4 0x14103d620
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14103d630 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14103d630 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14103d630 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14103d630* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14103d630* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry14103d630** item)
{
    EntryManager14103d630* manager = DAT_1458cd0a0;
    Entry14103d630* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14103d630

// @f4 0x14103d670
// CombatEquipment::CombatEquipment   combatinventory.cpp:69
namespace f4m_14103d680 {
uint64_t BSTArrayHeapAllocator_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern uint32_t DAT_1437b8830;
extern unsigned char DAT_142c4a948[];
extern float DAT_14371cc40;

uint64_t CombatEquipment_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = DAT_1437b8830;
    BSTArrayHeapAllocator_ctor(arg1, arg2, arg3, arg4);
    BSTArrayBase_ctor(arg1 + 0x10);
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    localState1.value2 = arg1;
    BSTArrayBase_InitialReserve(arg1 + 0x10, reinterpret_cast<uintptr_t>(&localState1), value1, 8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    const float value8 = DAT_14371cc40;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    const float value10 = DAT_14371cc40;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<uint16_t*>(arg1 + 0x28) = static_cast<uint16_t>(0);
    *reinterpret_cast<float*>(arg1 + 0x20) = value10;
    return arg1;
}
}   // namespace f4m_14103d680

// @f4 0x14103d770
// CombatEquipment::AddItem   combatinventory.cpp:114
namespace f4m_14103d780 {
extern const float DAT_143722b80; // src: equipment score threshold factor.

// src: PC_PDB_2019 CombatEquipment item array element type.
template <class T>
class NiPointer
{
public:
    NiPointer(T* object);
    ~NiPointer();

private:
    T* m_pObject;
};

// src: PC_PDB_2019 CombatEquipment item array type.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                          Allocator::capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(Allocator::data) + index) T(item);
        return index;
    }
};

class BGSEquipSlot;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class TESForm;
class TBO_InstanceData;

// src: PC_PDB_2019 CombatInventoryItem base.
class CombatFormObject : public NiRefObject
{
public:
    virtual uint32_t GetClassType() const; // src: combat object class type registry.
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: PC_PDB_2019 CombatInventoryItem item type and object instance constructor.
class BGSObjectInstance
{
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019 CombatInventoryItem slot type.
class CombatInventoryItemSlot
{
public:
    const BGSEquipSlot* equipSlot; // src: combat inventory looks up slots by equipment slot.
    uint16_t usSlots; // src: mask of occupied equipment slots.

    uint16_t GetSlotMask() const { return usSlots; } // src: returns the occupied slots.
};

// src: PC_PDB_2019 CombatInventoryItem flags type.
template <class T>
class CombatFlagsT
{
public:
    bool HasAny(T flags) const { return (value & flags) != 0; } // src: tests a group of combat flags.

private:
    T value;
};

// src: PC_PDB_2019 CombatEquipment parameter type and item layout.
class CombatInventoryItem : public CombatFormObject
{
public:
    virtual uint32_t GetType() const; // src: CombatEquipment::GetItemType.
    virtual float GetMaxRange() const; // src: used to limit the equipment maximum range.
    virtual float GetOptimalRange() const; // src: used to limit the equipment optimal range.

    const CombatInventoryItemSlot& GetSlot() const { return Slot; } // src: returns the item slot.

    BGSObjectInstance Item;
    float fScore;
    CombatFlagsT<int> Flags;
    CombatInventoryItemSlot Slot;
};

// src: PC_PDB_2019 CombatEquipment layout.
class CombatEquipment
{
public:
    bool AddItem(CombatInventoryItem* apItem);

private:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
    float fEquipmentScore;
    float fEquipmentMaxRange;
    float fEquipmentOptimalRange;
    float fEquipmentMinimumRange;
    uint16_t usUsedSlots;
};

// src: PC_PDB_2019 0x14103d780
bool CombatEquipment::AddItem(CombatInventoryItem* apItem)
{
    const CombatInventoryItem& item = *apItem;
    const uint16_t itemSlots = item.GetSlot().GetSlotMask();
    if (!(itemSlots & usUsedSlots))
    {
        usUsedSlots |= itemSlots;
        ItemArray.Add(apItem);
        if (!item.Flags.HasAny(0xF) && !(apItem->fScore <= fEquipmentScore * DAT_143722b80))
        {
            float fMaxRange = item.GetMaxRange();
            if (fMaxRange >= fEquipmentMinimumRange)
            {
                    fEquipmentScore += item.fScore;
                if (fMaxRange > 0.0f)
                {
                    fEquipmentMaxRange = !(fEquipmentMaxRange >= fMaxRange) ? fEquipmentMaxRange : fMaxRange;
                    float fOptimalRange = item.GetOptimalRange();
                    fEquipmentOptimalRange =
                        !(fEquipmentOptimalRange >= fOptimalRange) ? fEquipmentOptimalRange : fOptimalRange;
                }
            }
        }
        return true;
    }
    return false;
}


// src: acquires a reference when a smart pointer is constructed from an item.
template <class T>
inline NiPointer<T>::NiPointer(T* object) : m_pObject(object)
{
    // Q14: An empty reference has a zero address.
    if (reinterpret_cast<uintptr_t>(m_pObject) > 0)
        m_pObject->IncRefCount();
}
}   // namespace f4m_14103d780

// @f4 0x14103d870
// CombatEquipment::RemoveItems   combatinventory.cpp:146
namespace f4m_14103d880 {
class CombatInventoryItem : public NiRefObject
{
public:
    uint64_t itemFields[4];
    uint16_t usSlots;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apPtr = 0) : pCurrent(apPtr) {}
        iterator(BSTArray* apArray, uint32_t auiIndex)
        {
            if (auiIndex == 0)
            {
                pCurrent = 0;
            }
            else
            {
                pCurrent = apArray->QData() + auiIndex;
            }
        }
        ~iterator() {}

        bool IsValid() const { return true; }
        T& operator*() const { return *pCurrent; }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++() { ++pCurrent; return *this; }

        T* pCurrent;
    };

    T* QData() { return static_cast<T*>(this->data); }

    T* begin()
    {
        if (this->size == 0)
            return 0;
        return QData();
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    T* erase(const iterator& aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        Remove(uiIndex, 1);
        if (this->size == 0)
            return 0;
        return QData() + uiIndex;
    }
};

class CombatEquipment
{
public:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
    float fEquipmentScore;
    float fEquipmentMaxRange;
    float fEquipmentOptimalRange;
    float fEquipmentMinimumRange;
    uint16_t usUsedSlots;

    void RemoveItems(unsigned short ausSlots);
};

// src: PC_PDB_2019 0x14103d880
void CombatEquipment::RemoveItems(unsigned short ausSlots)
{
    if ((usUsedSlots & ausSlots) == 0)
    {
        return;
    }

    for (BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::iterator it = ItemArray.begin();
         it.IsValid() && it != BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::iterator(&ItemArray, ItemArray.size); )
    {
        CombatInventoryItem* pItem = (*it).m_pObject;
        if ((pItem->usSlots & ausSlots) != 0)
        {
            usUsedSlots &= ~pItem->usSlots;
            it = ItemArray.erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_14103d880

// @f4 0x14103d940
// CombatEquipment::GetItem   combatinventory.cpp:165
namespace f4m_14103d950 {
class TESForm;
class TBO_InstanceData;

// src: modding community, stored pointer in a NiPointer.
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019, return type of BSTArray::begin() const.
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* first) : element(first) {}

    const T& operator*() const { return *element; }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    const T* element; // src: reasoned name, element at the current iterator position.
};

// src: PC_PDB_2019, ItemArray type in CombatEquipment.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data) + size);
    }
};

// src: modding community, form and instance data of an inventory object.
class BGSObjectInstance {
    TESForm* form;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019, CombatInventoryItem base. Reference-counted by NiPointer.
class CombatFormObject : public NiRefObject {};

// src: PC_PDB_2019, CombatInventoryItem::Flags type.
template <class T>
class CombatFlagsT {
    T flags; // src: reasoned name, underlying flag bits.
};

// src: PC_PDB_2019, CombatInventoryItem::Slot type.
class CombatInventoryItemSlot {
public:
    uint64_t slotData; // src: reasoned name, Slots value returned by GetSlots.
    unsigned short slotMask; // src: reasoned name, bits tested against the requested slots.
};

// src: PC_PDB_2019, CombatInventoryItem layout.
class CombatInventoryItem : public CombatFormObject {
public:
    BGSObjectInstance Item;
    float fScore;
    CombatFlagsT<int> Flags;
    CombatInventoryItemSlot Slot;
};

// src: PC_PDB_2019, CombatEquipment layout.
class CombatEquipment {
public:
    CombatInventoryItem* GetItem(unsigned short ausSlots) const;

private:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
    float fEquipmentScore;
    float fEquipmentMaxRange;
    float fEquipmentOptimalRange;
    float fEquipmentMinimumRange;
    unsigned short usUsedSlots;
};

// src: PC_PDB_2019 0x14103d950
CombatInventoryItem* CombatEquipment::GetItem(unsigned short ausSlots) const
{
    CombatInventoryItem* result = nullptr;
    if (usUsedSlots & ausSlots) {
        auto item = ItemArray.begin();
        const auto end = ItemArray.end();
        if (item != end) {
            do {
                CombatInventoryItem* inventoryItem = *item;
                if (inventoryItem->Slot.slotMask & ausSlots) {
                    result = inventoryItem;
                    break;
                }
                ++item;
            } while (item != end);
        }
    }
    return result;
}
}   // namespace f4m_14103d950

// @f4 0x14103d990
// CombatEquipment::GetItemType   combatinventory.cpp:187
namespace f4m_14103d9a0 {
class CombatInventoryItem {
public:
    enum TYPE { TYPE_NONE };
    char unknown00[0x24];
    int flags;
    char unknown28[8];
    unsigned short slots;
};

template<class T> struct NiPointer { T* ptr; };
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const {
        if (!size) return 0;
        return static_cast<const T*>(data);
    }
    const T* end() const {
        if (!size) return 0;
        return static_cast<const T*>(data) + size;
    }
};

class CombatEquipment {
public:
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
    float fEquipmentScore, fEquipmentMaxRange, fEquipmentOptimalRange, fEquipmentMinimumRange;
    unsigned short usUsedSlots;
    CombatInventoryItem::TYPE GetItemType(unsigned short ausSlots) const;
};

// src: PC_PDB_2019 0x14103d9a0
CombatInventoryItem::TYPE CombatEquipment::GetItemType(unsigned short ausSlots) const {
    CombatInventoryItem* found = 0;
    if (usUsedSlots & ausSlots) {
        for (const auto& item : ItemArray) {
            if (item.ptr->slots & ausSlots) {
                found = item.ptr;
                break;
            }
        }
    }
    return found ? static_cast<CombatInventoryItem::TYPE>((found->flags >> 4) & 15) : CombatInventoryItem::TYPE_NONE;
}
}   // namespace f4m_14103d9a0

// @f4 0x14103d9f0
// CombatEquipment::Clear   combatinventory.cpp:74
namespace f4m_14103da00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    int32_t m10;
    uint8_t pad14[0x4];
    int m18;
    float m1c;
    float m20;
    int m24;
    uint16_t m28;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0() throw();
    virtual void vf1();
    int m8;
};

extern float DAT_14371cc40;

void CombatEquipment_Clear(Object* apArg1)
{
    Object2* value8 = (Object2*)apArg1->m0;
    if (0 != apArg1->m0)
    {
        Object2* value7 = (Object2*)apArg1->m0;
        if (apArg1->m10)
        {
            Object2* cur;
            cur = (Object2*)(apArg1->m0);
            unsigned __int64 cur2 = (unsigned int)((&apArg1->m10)[0]);
            do
            {
                if (cur->m0 != 0)
                {
                    Object3* value5 = (&cur->m0)[0];
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (0 == count0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object2*)(0x8 + (uint8_t*)cur);
                cur2 = cur2 - 1;
            } while (0 != (cur2));
            value7 = cur;
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
    apArg1->m28 = 0;
    apArg1->m18 = 0;
    apArg1->m1c = DAT_14371cc40;
    float value = DAT_14371cc40;
    apArg1->m24 = 0;
    apArg1->m20 = value;
}
}   // namespace f4m_14103da00

// @f4 0x14103daf0
// CombatEquipment::SaveGame   combatinventory.cpp:224
namespace f4m_14103db00 {
struct Writer_14103db00
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;      
    uint32_t capacity;  
    uint32_t used;      
};

struct List_14103db00
{
    void** items;       
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;     
};

struct Data_14103db00
{
    List_14103db00 list;   
    float unk18;           
    float unk1c;           
    float unk20;           
    float unk24;           
    uint16_t unk28;        
};

void BGSSaveGameBuffer_SaveVariableSizedValue(Writer_14103db00* writer, uint32_t count);
void CombatObjectT_Save(Writer_14103db00* writer, void* item);
void BGSSaveGameBuffer_ExpandBuffer(Writer_14103db00* writer, uint32_t size);

inline void WriterU16_14103db00(Writer_14103db00* writer, uint16_t value)
{
    uint32_t end = writer->used + 2;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);
    *(uint16_t*)&writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterFloat_14103db00(Writer_14103db00* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);
    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

void CombatEquipment_SaveGame(Data_14103db00* data, Writer_14103db00* writer)
{
    uint32_t count = data ? data->list.count : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer, count);

    for (uint32_t i = 0; i < count; ++i)
        CombatObjectT_Save(writer, data->list.items[i]);

    WriterU16_14103db00(writer, data->unk28);
    WriterFloat_14103db00(writer, data->unk18);
    WriterFloat_14103db00(writer, data->unk1c);
    WriterFloat_14103db00(writer, data->unk20);
    WriterFloat_14103db00(writer, data->unk24);
}
}   // namespace f4m_14103db00

// @f4 0x14103dc30
// CombatEquipment::LoadGame   combatinventory.cpp:239
namespace f4m_14103dc40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x10];
    unsigned char m18;
    uint8_t pad19[0x3];
    unsigned char m1c;
    uint8_t pad1d[0x3];
    unsigned char m20;
    uint8_t pad21[0x3];
    unsigned char m24;
    uint8_t pad25[0x3];
    unsigned char m28;
};

struct Object2
{
    Object4* m0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual unsigned char vf16();
    int m8;
};

extern "C" int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
extern "C" void BSTArray_Remove(void*, int, int);
extern "C" void BSTArray_SetSize(void*, int);
extern "C" Object3* CombatObjectT_Load(void*);

void CombatEquipment_LoadGame(Object* apArg1, void* apArg2)
{
    int count = BGSLoadGameBuffer_LoadVariableSizedValue(apArg2);
    BSTArray_SetSize(apArg1, count);
    int remaining = count;
    int index = 0;
    if (remaining != 0)
    {
        do
        {
            Object2* item = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)index) * 8);
            Object3* loaded = CombatObjectT_Load(apArg2);
            if ((void*)item->m0 != (void*)loaded)
            {
                Object4* old = item->m0;
                if (loaded != 0)
                {
                    _InterlockedIncrement((long*)&loaded->m8);
                }
                item->m0 = (Object4*)loaded;
                if (old != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&old->m8);
                    if (count0 == 0)
                    {
                        old->vf1();
                    }
                }
            }
            if (item->m0->vf16() == 0)
            {
                BSTArray_Remove(apArg1, index, 1);
                remaining--;
                index--;
            }
            index++;
        } while ((unsigned int)index < (unsigned int)remaining);
    }
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m28, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m18, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m1c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m20, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apArg2, &apArg1->m24, 4, 4);
}
}   // namespace f4m_14103dc40

// @f4 0x14103dd50
// CombatEquippedItem::SaveGame   combatinventory.cpp:283
namespace f4m_14103dd60 {
void AITimeStamp_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatEquippedItem_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    AITimeStamp_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_14103dd60

// @f4 0x14103dd90
// CombatEquippedItem::LoadGame   combatinventory.cpp:291
namespace f4m_14103dda0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimeStamp_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatEquippedItem_LoadGame.
struct PointerAndMember_14103dda0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatEquippedItem_LoadGame(void* a_source);
};

void PointerAndMember_14103dda0::CombatEquippedItem_LoadGame(void* a_source)
{
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimeStamp_LoadGame(&m_member, a_source);
}
}   // namespace f4m_14103dda0

// @f4 0x14103ddf0
// CombatInventoryItemDataMap::SaveGame   combatinventory.cpp:304
namespace f4m_14103de00 {
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(void* self, uint32_t count);
extern "C" void BSTScatterTableBase_ForEachImpl(void* self, void* out);

struct Cls_14103de00 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void CombatInventoryItemDataMap_SaveGame(Cls_14103de00* self, void* arg)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    uint32_t count = *reinterpret_cast<uint32_t*>(rbx + 4) - *reinterpret_cast<uint32_t*>(rbx + 8);
    BGSSaveGameBuffer_SaveVariableSizedValue(arg, count);
    void* local = &arg;
    BSTScatterTableBase_ForEachImpl(rbx, &local);
}
}   // namespace f4m_14103de00

// @f4 0x14103de40
// CombatInventoryItemDataMap::LoadGame   combatinventory.cpp:314
namespace f4m_14103de50 {
class TESForm;

// src: PC_PDB_2019 (BSIntrusiveRefCounted instance data)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;   // 08
};

class BGSLoadFormBuffer;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, const void* __restrict apData, uint32_t auiSize, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance* BGSObjectInstance_ctor(const BGSObjectInstance& arOther);   // copy constructor
    void LoadGame(BGSLoadFormBuffer* apBuffer);

    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && spInstanceData == arOther.spInstanceData;
    }

    // The smart pointer's release, inlined.  src: reasoned name
    void ReleaseInstanceData()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->m_refCount) == 0)
            delete pData;
    }

    TESForm* pObject;                       // 00
    TBO_InstanceData* spInstanceData;       // 08
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BGSObjectInstance, unsigned int, BSTScatterTableDefaultKVStorage>)
struct ItemDataEntry
{
    BGSObjectInstance key;      // 00
    uint32_t value;             // 10
    ItemDataEntry* next;        // 18
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTHashMap; layout from the code)
struct ItemDataTable
{
    void BSTScatterTableBase_Rehash();                                         // Rehash (grows the table)

    static uint32_t CalcHash(const BGSObjectInstance& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, &arKey, sizeof(arKey), 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    ItemDataEntry* GetFreeEntry(ItemDataEntry* apEntries)
    {
        ItemDataEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                ItemDataEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert (or assign), inlined.  src: reasoned name
    __forceinline void Insert(const BGSObjectInstance& arKey, const uint32_t& arValue)
    {
        const uint64_t hash = CalcHash(arKey);
        for (;;) {
            ItemDataEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                ItemDataEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    ItemDataEntry* sentinel = m_sentinel;
                    entry->key.BGSObjectInstance_ctor(arKey);
                    entry->value = arValue;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                ItemDataEntry* iter = entry;
                do {
                    if (arKey == iter->key) {
                        iter->value = arValue;
                        return;
                    }
                    iter = iter->next;
                } while (iter != m_sentinel);
                ItemDataEntry* free = GetFreeEntry(entries);
                if (free) {
                    ItemDataEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        ItemDataEntry* next = entry->next;
                        free->key.BGSObjectInstance_ctor(arKey);
                        free->value = arValue;
                        free->next = next;
                        entry->next = free;
                    } else {
                        ItemDataEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(ItemDataEntry), entry, sizeof(ItemDataEntry));
                        prev->next = free;
                        ItemDataEntry* sentinel = m_sentinel;
                        entry->key.BGSObjectInstance_ctor(arKey);
                        entry->value = arValue;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    ItemDataEntry* m_sentinel;      // 10
    uint8_t pad18[0x20 - 0x18];
    ItemDataEntry* m_entries;       // 20
};

// src: PC_PDB_2019 (BSTHashMap<BGSObjectInstance, unsigned int, BSTDefaultScatterTable>)
struct ItemDataMap
{
    uint8_t pad00[0x08];
    ItemDataTable m_table;          // 08
};

// src: PC_PDB_2019
class CombatInventoryItemDataMap
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ItemDataMap Map;                // 00
};

// src: PC_PDB_2019 0x14103de50
void CombatInventoryItemDataMap::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        BGSObjectInstance objectInstance(0, 0);
        objectInstance.LoadGame(apLoadGameBuffer);
        uint32_t value;
        apLoadGameBuffer->LoadDataEndian(&value, sizeof(value), sizeof(value));
        Map.m_table.Insert(objectInstance, value);
        objectInstance.ReleaseInstanceData();
    }
}
}   // namespace f4m_14103de50

// @f4 0x14103e1e0
// CombatInventory::~CombatInventory   combatinventory.cpp:334
namespace f4m_14103e1f0 {
void BSTArray_dtor(void*);
void BSTArray_dtor_2(void*);
void BSTArray_dtor_3(void*);
void BSTScatterTableBase_dtor(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct Arr18 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    ~Arr18()
    {
        if (data != 0)
        {
            if (size != 0)
            {
                uint8_t* item = (uint8_t*)data;
                uint64_t remaining = size;
                while (remaining != 0)
                {
                    void* ptr = *(void**)item;
                    if (ptr != 0)
                    {
                        long ref = _InterlockedDecrement((long*)((uint8_t*)ptr + 8));
                        if (ref == 0)
                        {
                            void* vtbl = *(void**)ptr;
                            ((void* (__stdcall*)(void*))(*(void**)((uint8_t*)vtbl + 8)))(ptr);
                        }
                    }
                    item += 8;
                    --remaining;
                }
            }
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct CombatInventory
{
    uint8_t pad0[0x8];
    Arr18 InventoryArray[7];
    unsigned char mb0;
    uint8_t padb1[0x17];
    void* mc8;
    uint8_t padd0[0x8];
    int md8;
    uint8_t paddc[0x14];
    unsigned char mf0;
    uint8_t padf1[0x27];
    unsigned char m118;
    uint8_t pad119[0x17];
    unsigned char m130;
    uint8_t pad131[0x2f];
    unsigned char m160;
    uint8_t pad161[0x2f];
    unsigned char m190;
};

__forceinline void DestroyInventoryArray(Arr18* arr, int count)
{
    Arr18* cur = arr + count;
    while (--count >= 0)
    {
        --cur;
        cur->~Arr18();
    }
}

void CombatInventory_dtor(CombatInventory* apThis)
{
    BSTArray_dtor_3((uint8_t*)apThis + 0x190);
    BSTArray_dtor_2((uint8_t*)apThis + 0x160);
    BSTArray_dtor_2((uint8_t*)apThis + 0x130);
    BSTArray_dtor((uint8_t*)apThis + 0x118);
    BSTScatterTableBase_dtor((uint8_t*)apThis + 0xf0);
    void* zero = 0;
    if (*(void**)((uint8_t*)apThis + 0xc8) != zero)
    {
        BSTArrayHeapAllocator_Deallocate((uint8_t*)apThis + 0xc8);
        *(uint32_t*)((uint8_t*)apThis + 0xd8) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apThis + 0xd8);
    BSTArrayHeapAllocator_dtor((uint8_t*)apThis + 0xc8);
    BSTArray_dtor((uint8_t*)apThis + 0xb0);
    DestroyInventoryArray(apThis->InventoryArray, 7);
}
}   // namespace f4m_14103e1f0

// @f4 0x14103e2f0
// CombatInventory::Clear   combatinventory.cpp:339
namespace f4m_14103e300 {
struct Counted {
    virtual void Dtor0();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct Elem8 {
    Counted* object;
};

struct Elem16 {
    Counted* object;
    void* extra;
};

struct SubObject_FUN_14103da00 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
};
void CombatEquipment_Clear(SubObject_FUN_14103da00* self);

struct Holder_FUN_14103e300 {
    void* unk000;
    PtrArray lists[7];
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    SubObject_FUN_14103da00 subA;
    SubObject_FUN_14103da00 subB;
    PtrArray pairs;
};

static inline void Release(Counted* c)
{
    if (c) {
        uint32_t remaining = _InterlockedDecrement((long*)&c->refCount);
        if (remaining == 0)
            c->DeleteThis();
    }
}

template <class E>
static inline void ClearElems(PtrArray* a)
{
    if (a->data) {
        uint32_t n = a->size;
        if (n) {
            E* p = (E*)a->data;
            size_t cnt = n;
            do {
                Release(p->object);
                ++p;
                --cnt;
            } while (cnt);
        }
        a->Deallocate();
        a->size = 0;
    }
}

void CombatInventory_Clear(Holder_FUN_14103e300* self)
{
    CombatEquipment_Clear(&self->subA);
    CombatEquipment_Clear(&self->subB);
    ClearElems<Elem16>(&self->pairs);
    size_t i = 0;
    do {
        ClearElems<Elem8>(&self->lists[i]);
        ++i;
    } while (i < 7);
}
}   // namespace f4m_14103e300

// @f4 0x14103e720
// CombatInventory::GetEquipSlot   combatinventory.cpp:992
namespace f4m_14103e730 {
uint64_t CombatInventory_GetEquipSlot(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if (!(static_cast<uint32_t>(arg2) >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + static_cast<uint64_t>(static_cast<uint32_t>(arg2))) * 8));
        return value4;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_14103e730

// @f4 0x14103e750
// CombatInventory::GetItem   combatinventory.cpp:1001
namespace f4m_14103e760 {
extern "C" void CombatInventory_ForEachItem(void* a1, void* ctx);

uint64_t CombatInventory_GetItem(void* a1, void* a2)
{
    struct Context
    {
        uint64_t* out;
        void* arg;
    } ctx;
    uint64_t result = 0;
    ctx.out = &result;
    ctx.arg = a2;
    CombatInventory_ForEachItem(a1, &ctx);
    return result;
}
}   // namespace f4m_14103e760

// @f4 0x14103e790
// CombatInventory::HasItem   combatinventory.cpp:1011
namespace f4m_14103e7a0 {
class TESForm;
class TBO_InstanceData;
class CombatController;

class BGSObjectInstance {
public:
    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && spInstanceData == arOther.spInstanceData;
    }

    TESForm* pObject;                    // 0x0
    TBO_InstanceData* spInstanceData;    // 0x8
};

class CombatInventoryItem;

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Allocator>
inline uint32_t Find(const BSTArray<T, Allocator>& arArray, const T& arItem, uint32_t auiStart)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = arArray.size;
    for (uint32_t i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arItem == ArrayAt(arArray, i))
            uiIndex = i;
    }
    return uiIndex;
}

template <class T, class Allocator, class Key>
bool IsInArray(const BSTArray<T, Allocator>& arArray, const Key& aKey);

class CombatInventory;

// the closure of HasItem's lambda: [&pFoundItem, &arItem]
struct HasItemFunctor {
    CombatInventoryItem** ppFoundItem;    // 0x0
    const BGSObjectInstance* pItem;       // 0x8
};

// CombatInventory::ForEachItem<HasItem's lambda>
int CombatInventory_ForEachItem(const CombatInventory* apInventory, const HasItemFunctor& arFunctor);

class CombatInventory {
public:
    bool HasItem(const BGSObjectInstance& arItem) const;

    CombatController* pCombatController;                                        // 0x0
    BSTArray<void*, BSTArrayHeapAllocator> InventoryArray[7];                   // 0x8
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;        // 0xb0
    BSTArray<TESForm*, BSTArrayHeapAllocator> SecondaryItemArray;               // 0xc8
};

// src: PC_PDB_2019 0x14103e7a0
bool CombatInventory::HasItem(const BGSObjectInstance& arItem) const
{
    bool bResult = false;
    CombatInventoryItem* pFoundItem = 0;
    const HasItemFunctor kFunctor = { &pFoundItem, &arItem };
    CombatInventory_ForEachItem(this, kFunctor);
    if (pFoundItem)
        bResult = true;
    else if (Find(PrimaryItemArray, arItem, 0) != 0xFFFFFFFF)
        bResult = true;
    else if (IsInArray(SecondaryItemArray, arItem))
        bResult = true;
    return bResult;
}
}   // namespace f4m_14103e7a0

// @f4 0x14103ea20
// CombatInventory::Equip   combatinventory.cpp:1704
namespace f4m_14103ea30 {
class CombatController;
class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  virtual void Method01();
  virtual void Method02();
  virtual void Method03();
  virtual void Method04();
  virtual void Method05();
  virtual void Method06();
  virtual void Method07();
  virtual void Method08();
  virtual void Method09();
  virtual void Method10();
  virtual void Method11();
  virtual void Method12();
  virtual void Method13();
  virtual void Equip(CombatController *apCombatController);
  virtual void Unequip(CombatController *apCombatController);
  long refCount;   // 8
  char pad0c[0x30 - 0xc];
  unsigned short usEquipSlots;   // 30
};

extern float AITimer_fTimer;

class CombatEquippedItem {
public:
  explicit CombatEquippedItem(CombatInventoryItem *apItem) : pItem(apItem) {
    if (pItem)
      _InterlockedIncrement(&pItem->refCount);
    fEquipTime = AITimer_fTimer;
  }
  CombatInventoryItem *pItem;
  float fEquipTime;
  unsigned pad;
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Remove(unsigned int aiIndex, unsigned int aiHowMany);
  void Add(CombatInventoryItem *apItem) {
    unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(CombatEquippedItem));
    if (index != 0xffffffff)
      new (static_cast<CombatEquippedItem *>(data) + index) CombatEquippedItem(apItem);
  }
  CombatEquippedItem &operator[](unsigned i) { return *reinterpret_cast<CombatEquippedItem *>(static_cast<char *>(data) + i * sizeof(CombatEquippedItem)); }
};

class CombatInventory {
public:
  CombatController *pCombatController;
  char pad08[0x190 - 0x8];
  BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> EquippedItemArray;   // 190
  void Equip(unsigned auiSlot, CombatInventoryItem *apItem);
};

// src: PC_PDB_2019 0x14103ea30
void CombatInventory::Equip(unsigned auiSlot, CombatInventoryItem *apItem) {
  BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> &arr = EquippedItemArray;
  unsigned idx = 0xffffffff;
  for (unsigned i = 0; i < arr.size; ++i) {
    if (idx != 0xffffffff)
      break;
    if (arr[i].pItem == apItem)
      idx = i;
  }
  if (idx != 0xffffffff)
    return;
  unsigned short usSlots = apItem ? apItem->usEquipSlots : 1 << auiSlot;
  for (unsigned i = 0; i < EquippedItemArray.size; ++i) {
    CombatEquippedItem &rItem = arr[i];
    if (rItem.pItem->usEquipSlots & usSlots) {
      rItem.pItem->Unequip(pCombatController);
      arr.Remove(i, 1);
      --i;
    }
  }
  if (apItem) {
    arr.Add(apItem);
    apItem->Equip(pCombatController);
  }
}
}   // namespace f4m_14103ea30

// @f4 0x14103eb70
// CombatInventory::IsItemEquipped   combatinventory.cpp:450
namespace f4m_14103eb80 {
struct Cls_14103eb80 {
    uint8_t unk00[0x190];
    void** data;
    uint8_t unk198[0x8];
    uint32_t count;
};

extern "C" bool CombatInventory_IsItemEquipped(Cls_14103eb80* self, void* value)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->data) + offset) == value) {
                idx = i;
            }
            ++i;
            offset += 0x10;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_14103eb80

// @f4 0x14103ebd0
// CombatInventory::IsItemEquipped   combatinventory.cpp:458
namespace f4m_14103ebe0 {
struct Table14103ebe0 {
    uint64_t value;
};
struct Owner14103ebe0 {
    uint8_t pad00[0x190];
    Table14103ebe0 table;   // 0x190
};
int Find_f(Table14103ebe0* table, void* key, void* hint, void* out);

bool CombatInventory_IsItemEquipped_2(Owner14103ebe0* owner, void* b, void* c)
{
    uint64_t out;
    return Find_f(&owner->table, b, NULL, &out) != -1;
}
}   // namespace f4m_14103ebe0

// @f4 0x14103ed20
// CombatInventory::CheckCanEquip   combatinventory.cpp:474
namespace f4m_14103ed30 {
class BGSObjectInstance;
class CombatInventory;


template <class T>
struct EquipSlotArray_14103ed30 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator { T* p; iterator(T* a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } T& operator*() const { return *p; } };
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
    bool empty() const { return size == 0; }
};

class BGSEquipSlot
{
public:
    char pad00[0x20];
    EquipSlotArray_14103ed30<BGSEquipSlot*> parentArray;
    unsigned int flags;
};

class BGSEquipType
{
public:
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& arItem);
};

struct ForEachTag_14103ed30
{
    bool bValue;
};

struct CanEquipFunctor_14103ed30
{
    bool* pResult;
    const CombatInventory* pInventory;

    int lambda_ea74cc97_op_call(const BGSEquipSlot* apSlot) const;
};

int BGSEquipSlot_ForEachSlot(const BGSEquipSlot* apSlot, const ForEachTag_14103ed30& tag, CanEquipFunctor_14103ed30& f);

inline int ForEachLeafSlot_14103ed30(const BGSEquipSlot* apSlot, CanEquipFunctor_14103ed30& f)
{
    ForEachTag_14103ed30 tag = ForEachTag_14103ed30();
    if (!apSlot->parentArray.empty() && !(apSlot->flags & 1)) {
        int result = 1;
        
        for (BGSEquipSlot* p : apSlot->parentArray) {
            result = BGSEquipSlot_ForEachSlot(p, tag, f);
            if (result != 1)
                break;
        }
        return result;
    }
    return f.lambda_ea74cc97_op_call(apSlot);
}

class CombatInventory
{
public:
    bool CheckCanEquip(const BGSObjectInstance& arItem) const;
};

// src: PC_PDB_2019 0x14103ed30
bool CombatInventory::CheckCanEquip(const BGSObjectInstance& arItem) const
{
    bool bresult = false;
    const BGSEquipSlot* pSlot = BGSEquipType::GetEquipSlot(arItem);
    if (pSlot) {
        CanEquipFunctor_14103ed30 f = { &bresult, this };
        ForEachLeafSlot_14103ed30(pSlot, f);
    }
    return bresult;
}
}   // namespace f4m_14103ed30

// @f4 0x14103edd0
// CombatInventory::CalculateDesiredEquipmentScore   combatinventory.cpp:1203
namespace f4m_14103ede0 {
extern float DAT_142c4b1f0;
extern float DAT_143722c10;

struct ObjectA_14103ede0
{
    char unk00[0x1a0];              
    uint32_t unk1a0;                
    char unk1a4[0x3c];              
    uint32_t unk1e0;                
};

struct ObjectB_14103ede0
{
    char unk00[0x20];               
    float unk20;                    
    int32_t unk24;                  
};

bool CombatInventory_IsItemValid(ObjectA_14103ede0* object, ObjectB_14103ede0* other);
bool CombatInventory_CheckMinimumRange(ObjectA_14103ede0* object, ObjectB_14103ede0* other);
bool CombatInventory_IsItemEquipped(ObjectA_14103ede0* object, ObjectB_14103ede0* other);

float CombatInventory_CalculateDesiredEquipmentScore(ObjectA_14103ede0* object, ObjectB_14103ede0* other)
{
    float result = DAT_142c4b1f0;
    if (CombatInventory_IsItemValid(object, other)) {
        uint32_t mask = 1u << ((other->unk24 >> 4) & 0xf);
        if ((mask & object->unk1e0) <= 0u) {
            if (CombatInventory_CheckMinimumRange(object, other)) {
                result = other->unk20;
                result += (object->unk1a0 == 0 || CombatInventory_IsItemEquipped(object, other)) ? DAT_143722c10 : 0.0f;
            }
        }
    }
    return result;
}
}   // namespace f4m_14103ede0

// @f4 0x14103ee70
// CombatInventory::CalculateCurrentEquipmentScore   combatinventory.cpp:1219
namespace f4m_14103ee80 {
struct ObjectA_14103ede0;
struct ObjectB_14103ede0;

extern float DAT_142c4b1f0;
extern float DAT_143722a48;
extern float DAT_143722a60;
extern float DAT_143722a78;
extern float DAT_143722a90;
extern float DAT_143722c10;

struct Target_14103ee80
{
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
    uint32_t field1a0; 
    uint32_t unk1a4;   
    uint64_t unk1a8;   
    uint64_t unk1b0;   
    uint32_t unk1b8;   
    float field1bc;    
    uint32_t unk1c0;   
    float field1c4;    
    float field1c8;    
    uint32_t unk1cc;   
    uint32_t unk1d0;   
    uint32_t unk1d4;   
    uint32_t unk1d8;   
    uint32_t unk1dc;   
    uint32_t field1e0; 
};

struct Source_14103ee80
{
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual float unk28(); 
    virtual void unk30();  
    virtual void unk38();  
    virtual float unk40(); 

    uint64_t pad08;  
    uint64_t pad10;  
    uint64_t pad18;  
    float value;     
    int32_t flags;   
};
bool CombatInventory_IsItemValid(ObjectA_14103ede0*,ObjectB_14103ede0*);
bool CombatInventory_CheckMinimumRange(ObjectA_14103ede0*,ObjectB_14103ede0*);
bool CombatInventory_IsItemEquipped(ObjectA_14103ede0*,ObjectB_14103ede0*);

float CombatInventory_CalculateCurrentEquipmentScore(Target_14103ee80* target, Source_14103ee80* source)
{
    float result = DAT_142c4b1f0;

    if (!CombatInventory_IsItemValid((ObjectA_14103ede0*)target, (ObjectB_14103ede0*)source))
        goto done;

    uint32_t mask = 1u << ((source->flags >> 4) & 0xf);
    if ((target->field1e0 & mask) > 0)
        goto done;

    if (!CombatInventory_CheckMinimumRange((ObjectA_14103ede0*)target, (ObjectB_14103ede0*)source))
        goto done;

    result = source->value;

    bool sil = (target->field1a0 == 0) || CombatInventory_IsItemEquipped((ObjectA_14103ede0*)target, (ObjectB_14103ede0*)source);

    float v = source->unk40();
    float sum = v + target->field1bc;

    float limit = (sil ? DAT_143722a60 : 0.0f) + sum;
    if (target->field1c4 > limit)
    {
        result *= (DAT_143722a78 * sum) / target->field1c4;
    }
    else
    {
        float v2 = source->unk28();
        if (v2 > 0.0f)
        {
            float t = (sil ? 0.0f : DAT_143722a48) + target->field1bc + v2;
            if (t > target->field1c8)
                result *= DAT_143722a90;
        }
    }

    result += (sil ? DAT_143722c10 : 0.0f);

done:
    return result;
}
}   // namespace f4m_14103ee80

// @f4 0x14103f150
// CombatInventory::CalculateCurrentMaximumRange   combatinventory.cpp:1535
namespace f4m_14103f160 {
extern "C" void* CombatInventory_FindCurrentMaximumRangeItem(void* arg1, int32_t arg2);

// src: reasoned name
struct Object
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
typedef float (*VFunc)(void* self);

// src: reasoned name — reads the value from the looked-up object, or zero.
float CombatInventory_CalculateCurrentMaximumRange(void* arg1, int32_t arg2)
{
    Object* object = (Object*)CombatInventory_FindCurrentMaximumRangeItem(arg1, arg2);
    if (object)
        return ((VFunc*)object->m_pVtable)[6](object);

    return 0.0f;
}
}   // namespace f4m_14103f160

// @f4 0x14103f180
// CombatInventory::CalculateCurrentMaximumRanges   combatinventory.cpp:1545
namespace f4m_14103f190 {
struct TimingSource
{
    typedef float (*ReadTime)(TimingSource*);
    static const size_t CurrentTimeSlot = 0x30 / sizeof(ReadTime);
    const ReadTime* vtable;

    float GetCurrentTime()
    {
        return vtable[CurrentTimeSlot](this);
    }
};

struct TimingManager
{
    void CombatInventory_CalculateCurrentMaximumRanges(int32_t trackIndex, float* currentTime, float* limit);
};

TimingSource* CombatInventory_FindCurrentMaximumRangeItem(TimingManager* manager, int32_t trackIndex);
float CombatInventory_CalculateModifiedOptimalRange(TimingManager* manager, TimingSource* source);

void TimingManager::CombatInventory_CalculateCurrentMaximumRanges(int32_t trackIndex, float* currentTime, float* limit)
{
    TimingSource* source = CombatInventory_FindCurrentMaximumRangeItem(this, trackIndex);
    const float fallbackTime = 0.0f;
    *currentTime = source ? source->GetCurrentTime() : fallbackTime;
    *limit = source ? CombatInventory_CalculateModifiedOptimalRange(this, source) : fallbackTime;
}
}   // namespace f4m_14103f190

// @f4 0x14103f720
// CombatInventory::GetMaximumScore   combatinventory.cpp:1616
namespace f4m_14103f730 {
// src: reasoned layout from this function: the found object (a float at +0x20)
struct FoundFloatObject {
    uint8_t unk00[0x20];
    float value;   // 20
};

class FoundFloatKey;
FoundFloatObject* CombatInventory_FindCurrentMaximumScoreItem(FoundFloatKey* key);   // finds the object

// src: the function's name is not known. Returns the found object's +0x20 float, or 0 when there is none.
float CombatInventory_GetMaximumScore(FoundFloatKey* key)
{
    FoundFloatObject* object = CombatInventory_FindCurrentMaximumScoreItem(key);
    return object ? object->value : 0.0f;
}
}   // namespace f4m_14103f730

// @f4 0x14103f8c0
// CombatInventory::ForceEquipmentUpdate   combatinventory.cpp:1657
namespace f4m_14103f8d0 {
uint64_t CombatEquipment_Clear(uint64_t, uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14103f8d0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void CombatInventory_ForceEquipmentUpdate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    CombatEquipment_Clear((arg1 + 0x160), arg2, arg3, arg4);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x190);
    if (value251 == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x1ac) = 0xbf800000u;
        return;
    } else {
        const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1a0);
        if (value371 == 0) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x1a0) = 0;
            *reinterpret_cast<uint32_t*>(arg1 + 0x1ac) = 0xbf800000u;
            return;
        } else {
            uint64_t loopValue1 = static_cast<uint64_t>(value371);
            uint64_t loopValue2 = value251;
            uint64_t loopValue3 = static_cast<uint64_t>(value371);
            for (;;) {
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(loopValue2);
                if (!(value541 == 0)) {
                    const uint32_t atomicValue621 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value541)->value));
                    if (!(atomicValue621 != 0)) {
                        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value541);
                        loopValue1 = value681;
                        const uint64_t callResult711 = reinterpret_cast<DispatchInterface14103f8d0_47*>(value541)->Invoke();
                        loopValue1 = callResult711;
                    }
                }
                loopValue2 = (loopValue2 + 16);
                loopValue3 = (loopValue3 - 1);
                if (loopValue3 != 0) {
                    continue;
                } else {
                    *reinterpret_cast<uint32_t*>(arg1 + 0x1a0) = 0;
                    *reinterpret_cast<uint32_t*>(arg1 + 0x1ac) = 0xbf800000u;
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_14103f8d0

// @f4 0x14103f940
// CombatInventory::CheckSlot   combatinventory.cpp:1067
namespace f4m_14103f950 {
// src: PC_PDB_2019 0x14103f950 (Game/AI/Combat/CombatInventory.cpp)

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

// src: PC_PDB_2019 (BGSEquipSlot)
class BGSEquipSlot
{
public:
    enum
    {
        kRequireAllParents = 1   // reasoned: the slot needs every parent slot, not just one
    };

    char m_cForm[0x20];                     // 00 TESForm
    BSTArray<BGSEquipSlot*> ParentSlotA;    // 20
    unsigned int uiFlags;                   // 38
};

// src: PC_PDB_2019 (EquipSlotData, 16 bytes)
struct EquipSlotData
{
    const BGSEquipSlot* pSlot;      // 00
    void* pItem;                    // 08
};

// src: PC_PDB_2019 (CombatInventory)
class CombatInventory
{
public:
    bool CheckSlot(const BGSEquipSlot* apSlot) const;

    char m_pad000[0xE0];
    const BSTArray<EquipSlotData>* pEquipSlotArray;   // E0
};

bool CombatInventory::CheckSlot(const BGSEquipSlot* apSlot) const
{
    bool bResult = false;
    if (apSlot)
    {
        if (apSlot->ParentSlotA.GetSize())
        {
            bool bRequireAll = (apSlot->uiFlags & BGSEquipSlot::kRequireAllParents) != 0;
            bResult = bRequireAll;
            for (uint32_t i = 0; i < apSlot->ParentSlotA.GetSize(); ++i)
            {
                if (CheckSlot(apSlot->ParentSlotA[i]) != bRequireAll)
                {
                    bResult = !bRequireAll;
                    break;
                }
            }
        }
        else
        {
            const BSTArray<EquipSlotData>& kSlots = *pEquipSlotArray;
            uint32_t uiIndex = (uint32_t)-1;
            for (uint32_t i = 0; i < kSlots.GetSize() && uiIndex == (uint32_t)-1; ++i)
            {
                if (kSlots[i].pSlot == apSlot)
                    uiIndex = i;
            }
            bResult = uiIndex != (uint32_t)-1;
        }
    }
    return bResult;
}
}   // namespace f4m_14103f950

// @f4 0x14103fa20
// CombatInventory::CreateSlot   combatinventory.cpp:1097
namespace f4m_14103fa30 {
struct Result
{
    uint32_t value;
};

struct Flags
{
    uint32_t value;
    uint32_t unknown004;
};

struct Entry
{
    uint64_t unknown000;
    Flags flags;
};

struct Output
{
    void* pointer;
    Flags flags;
};

void CombatInventory_GetSlots(void* object, Result* result, void* source);

bool CombatInventory_CreateSlot(void* object, void* source, Output* destination)
{
    Result result;
    CombatInventory_GetSlots(object, &result, source);
    Entry entry;
    entry.flags.value = result.value;
    destination->pointer = source;
    destination->flags = entry.flags;
    return (uint16_t)destination->flags.value != 0;
}
}   // namespace f4m_14103fa30

// @f4 0x14103fa70
// CombatInventory::GetSlots   combatinventory.cpp:1107
namespace f4m_14103fa80 {
struct MaskNode
{
	bool IsExclusive() const { return ((flags >> 1) & 1) != 0; }

	uint8_t    unk00[0x20];
	MaskNode** children;    // 20
	uint8_t    unk28[8];
	uint32_t   childCount;  // 30
	uint32_t   pad34;       // 34
	uint32_t   flags;       // 38
};

struct MaskEntry
{
	MaskNode* node;   // 00
	uint64_t  unk08;  // 08
};

struct MaskEntryArray
{
	MaskEntry* data;      // 00
	uint64_t   capacity;  // 08
	uint32_t   size;      // 10
};

struct NodeMask
{
	uint16_t primary;    // 00
	uint16_t secondary;  // 02
};

class MaskBuilder
{
public:
	NodeMask CombatInventory_GetSlots(MaskNode* a_node);

	static int32_t FindEntry(const MaskEntryArray& array, MaskNode* a_node)
	{
		int32_t index = -1;
		for (uint32_t i = 0; i < array.size; ++i) {
			if (index != -1)
				break;
			if (array.data[i].node == a_node)
				index = i;
		}
		return index;
	}

	uint8_t         unk00[0xE0];
	MaskEntryArray* entries;  // E0
};

NodeMask MaskBuilder::CombatInventory_GetSlots(MaskNode* a_node)
{
	NodeMask result;
	result.primary = 0;
	result.secondary = 0;
	if (a_node->childCount) {
		for (uint32_t i = 0; i < a_node->childCount; ++i) {
			NodeMask child = CombatInventory_GetSlots(a_node->children[i]);
			result.primary |= child.primary;
			if (!a_node->IsExclusive())
				result.secondary |= child.secondary;
		}
	} else {
		int32_t index = FindEntry(*entries, a_node);
		if (index != -1) {
			uint16_t bit = static_cast<uint16_t>(1 << index);
			result.primary = bit;
			result.secondary = bit;
		}
	}
	return result;
}
}   // namespace f4m_14103fa80

// @f4 0x14103fb40
// CombatInventory::CanChangeEquipment   combatinventory.cpp:1730
namespace f4m_14103fb50 {
// CombatInventory::CanChangeEquipment: the combat inventory may switch equipment only once every equipped item has
// been held for its minimum time and is still the current item for its slots.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const T* operator->() const { return p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatInventoryItem
{
public:
    float GetMinEquipTime() const;

    unsigned short QEquipSlots() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x30); }
};

class CombatEquipment
{
public:
    CombatInventoryItem* GetItem(unsigned short ausEquipSlots) const
    {
        CombatInventoryItem* pFound = 0;
        if (QEquipSlots() & ausEquipSlots)
        {
            for (BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::const_iterator it = ItemArray.begin(), itEnd = ItemArray.end(); it != itEnd; ++it)
            {
                if ((*it)->QEquipSlots() & ausEquipSlots)
                {
                    pFound = *it;
                    break;
                }
            }
        }
        return pFound;
    }

    unsigned short QEquipSlots() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x28); }

    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;  // 00
};

struct CombatEquippedItem
{
    NiPointer<CombatInventoryItem> spItem;  // 00
    float fEquipTime;                       // 08
};

extern float AITimer_fTimer;   // the current combat time

class CombatInventory
{
public:
    bool CanChangeEquipment() const;

    const CombatEquipment& QCurrentEquipment() const { return *reinterpret_cast<const CombatEquipment*>(reinterpret_cast<const char*>(this) + 0x160); }
    const BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>& QEquippedItems() const { return *reinterpret_cast<const BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>*>(reinterpret_cast<const char*>(this) + 0x190); }
};

// src: PC_PDB_2019 0x14103fb50
bool CombatInventory::CanChangeEquipment() const
{
    bool bResult = true;
    for (unsigned int i = 0; i < QEquippedItems().size; ++i)
    {
        const CombatEquippedItem* pEquipped = static_cast<const CombatEquippedItem*>(QEquippedItems().data);
        if (pEquipped[i].spItem)
        {
            float fElapsed = AITimer_fTimer - pEquipped[i].fEquipTime;
            if (pEquipped[i].spItem->GetMinEquipTime() > fElapsed
                || QCurrentEquipment().GetItem(pEquipped[i].spItem->QEquipSlots()) != pEquipped[i].spItem)
            {
                bResult = false;
                break;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14103fb50

// @f4 0x14103fc50
// CombatInventory::SaveGame   combatinventory.cpp:1844
namespace f4m_14103fc60 {
struct Writer;
void BGSSaveGameBuffer_ExpandBuffer(Writer*, unsigned);
struct Writer {
    void* dispatch;
    unsigned char* buffer;
    unsigned capacity, cursor;
    template<class T> void Write(T value) {
        unsigned end = cursor + sizeof(T);
        if (end > capacity) BGSSaveGameBuffer_ExpandBuffer(this,end);
        *reinterpret_cast<T*>(buffer + cursor) = value;
        cursor = end;
    }
};
struct InventoryItem;
struct Form;
struct Record { void* reference; unsigned flags, value; };
struct TimedItem { InventoryItem* item; float timestamp; };
template<class T> struct ArrayStorage {
    T* entries;
    unsigned capacity;
};
template<class T> struct Array : ArrayStorage<T> { unsigned size; };
struct Interval { float start, end; };
struct ItemMap {
    unsigned policy, capacity, freeSlots, lastFree;
    void* sentinel;
    void* allocator;
    void* entries;
};
struct SavedGroup { Array<InventoryItem*> items; Array<Record> records; };
struct Inventory {
    void* dispatch;
    Array<InventoryItem*> equipment[7];
    Array<Record> records;
    Array<Form*> forms;
    void* formLookup;
    void* itemLookup;
    ItemMap map;
    Array<Record> pending;
    SavedGroup groups[2];
    Array<TimedItem> timed;
    Interval interval;
    float weights[12];
    unsigned flags;
    unsigned short selected, previous, category;
};
struct WriteContext { Writer* writer; };
struct MapVisitor {
    WriteContext* context;
    explicit MapVisitor(WriteContext* value) : context(value) {}
    MapVisitor(const MapVisitor& other) : context(other.context) {}
};
void AITimer_SaveGame(Interval*, Writer*);
void CombatFlagsT_SaveGame(unsigned short*, Writer*);
void BGSSaveGameBuffer_SaveVariableSizedValue(Writer*, unsigned);
void CombatObjectT_Save(Writer*, InventoryItem*);
void CombatEquipment_SaveGame(SavedGroup*, Writer*);
void AITimeStamp_SaveGame(float*, Writer*);
void BGSObjectInstance_SaveGame(Record*, Writer*);
void BGSSaveGameBuffer_SaveFormID(Writer*, Form*, bool);
void BSTScatterTableBase_ForEachImpl(ItemMap*, MapVisitor);

void CombatInventory_SaveGame(Inventory* inventory, Writer* writer) {
    writer->Write(inventory->weights[0]);
    writer->Write(inventory->weights[1]);
    writer->Write(inventory->weights[2]);
    writer->Write(inventory->weights[3]);
    writer->Write(inventory->weights[4]);
    writer->Write(inventory->weights[5]);
    writer->Write(inventory->weights[6]);
    writer->Write(inventory->weights[7]);
    writer->Write(inventory->weights[8]);
    writer->Write(inventory->weights[9]);
    writer->Write(inventory->weights[10]);
    writer->Write(inventory->weights[11]);
    writer->Write(inventory->flags);
    writer->Write(inventory->selected);
    writer->Write(inventory->previous);
    AITimer_SaveGame(&inventory->interval,writer);
    CombatFlagsT_SaveGame(&inventory->category,writer);
    for (unsigned group=0; group<7; ++group) {
        Array<InventoryItem*>* current = &inventory->equipment[group];
        unsigned count = current ? inventory->equipment[group].size : 0;
        BGSSaveGameBuffer_SaveVariableSizedValue(writer, count);
        for (unsigned index=0; index<count; ++index)
            CombatObjectT_Save(writer, inventory->equipment[group].entries[index]);
    }
    CombatEquipment_SaveGame(&inventory->groups[0],writer);
    CombatEquipment_SaveGame(&inventory->groups[1],writer);
    Array<TimedItem>* timedArray = &inventory->timed;
    unsigned count = timedArray ? inventory->timed.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer,count);
    for (unsigned index = 0; index < count; ++index) {
        TimedItem& item = inventory->timed.entries[index];
        CombatObjectT_Save(writer,item.item);
        AITimeStamp_SaveGame(&item.timestamp,writer);
    }
    Array<Record>* recordsArray = &inventory->records;
    count = recordsArray ? inventory->records.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer,count);
    for (unsigned index = 0; index < count; ++index)
        BGSObjectInstance_SaveGame(&inventory->records.entries[index],writer);
    Array<Form*>* formsArray = &inventory->forms;
    count = formsArray ? inventory->forms.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer,count);
    for (unsigned index = 0; index < count; ++index)
        BGSSaveGameBuffer_SaveFormID(writer,inventory->forms.entries[index],false);
    WriteContext context = { writer };
    ItemMap& itemMap = inventory->map;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer,itemMap.capacity - itemMap.freeSlots);
    BSTScatterTableBase_ForEachImpl(&itemMap, MapVisitor(&context));
    Array<Record>* pendingArray = &inventory->pending;
    count = pendingArray ? inventory->pending.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(writer,count);
    for (unsigned index = 0; index < count; ++index)
        BGSObjectInstance_SaveGame(&inventory->pending.entries[index],writer);
}
}   // namespace f4m_14103fc60

// @f4 0x1410413b0
// CombatInventory::UpdateItemScores   combatinventory.cpp:608
namespace f4m_1410413c0 {
// A reference-counted object.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// Walks a BSTArray's elements; null at both ends when the array is empty.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    T& operator[](unsigned int auiIndex) { T* p = static_cast<T*>(this->data); return p[auiIndex]; }
};

// Swaps two array elements as raw bytes (the sort moves smart pointers without touching their counts).
template <class T>
inline void ArraySwap(T& arA, T& arB)
{
    unsigned __int64& rA = reinterpret_cast<unsigned __int64&>(arA);
    unsigned __int64& rB = reinterpret_cast<unsigned __int64&>(arB);
    unsigned __int64 uiTemp = rA;
    rA = rB;
    rB = uiTemp;
}


// src: PC_PDB_2019 (ArrayQuickSortRecursive<T, F, Allocator>; the game keeps an out-of-line copy per element type)
template <class T, class F, class Allocator>
__forceinline void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const F& arCompare, unsigned int auiLow, unsigned int auiHigh)
{
    if (auiLow < auiHigh) {
        const T& rPivot = arArray[auiLow];
        unsigned int i = auiLow;
        unsigned int j = auiHigh;
        while (i < j) {
            while (i < j && arCompare(arArray[j], rPivot) > 0)
                --j;
            while (i < j && arCompare(arArray[i], rPivot) <= 0)
                ++i;
            if (i < j)
                ArraySwap(arArray[i], arArray[j]);
        }
        ArraySwap(arArray[auiLow], arArray[j]);
        if (j != auiLow)
            ArrayQuickSortRecursive(arArray, arCompare, auiLow, j - 1);
        if (j < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, arCompare, j + 1, auiHigh);
    }
}

template <class T, class F, class Allocator>
__forceinline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const F& arCompare)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, arCompare, 0, arArray.size - 1);
}

class CombatController;

// src: PC_PDB_2019 CombatInventoryItem (the scoring slot is pure in the base; its name is reasoned)
class CombatInventoryItem : public NiRefObject
{
public:
    virtual void Unk02() = 0;
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual float CalculateScore(CombatController* apController) = 0;  // +0x48

    void* pUnk10;
    void* pUnk18;
    float fScore;  // +0x20
};

// The inventory's item order: compares two items' scores (its code is folded with CompareInventoryItems, 0x141045940).
int CompareInventoryItems_f(const NiPointer<CombatInventoryItem>& arA, const NiPointer<CombatInventoryItem>& arB);

// src: PC_PDB_2019 CombatInventory (the fields this function uses)
class CombatInventory
{
public:
    void UpdateItemScores();

    CombatController* pCombatController;                         // +0x00
    BSTArray<NiPointer<CombatInventoryItem> > InventoryArray[7];  // +0x08
};

// src: PC_PDB_2019 0x1410413c0
void CombatInventory::UpdateItemScores()
{
    for (BSTArray<NiPointer<CombatInventoryItem> >& rArray : InventoryArray) {
        for (NiPointer<CombatInventoryItem>& rspItem : rArray)
        {
            const float fScore = rspItem->CalculateScore(pCombatController);
            rspItem->fScore = fScore;
        }
        int (*pCompare)(const NiPointer<CombatInventoryItem>&, const NiPointer<CombatInventoryItem>&) = CompareInventoryItems_f;
        ArrayQuickSort(rArray, pCompare);
    }
}
}   // namespace f4m_1410413c0

// @f4 0x141041750
// CombatInventory::AddItem   combatinventory.cpp:666
namespace f4m_141041760 {
class TESAmmo;
class TESForm {
public:
  enum {
    Spell = 25, Scroll = 26, Armor = 29, Light = 34, Weapon = 43, Ammo = 44,
    Alchemy = 48
  };
  char header[0x1a];
  unsigned char cFormType;
};
class SpellItem;
class ScrollItem;
class AlchemyItem;
class TESObjectLIGH;
class TESObjectARMO;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};
class TESObjectWEAP : public TESForm {
public:
  enum WEAPON_TYPE {
    HandToHand, OneHandSword, OneHandDagger, OneHandAxe, OneHandMace,
    TwoHandSword, TwoHandAxe, Bow, Staff, Gun, Grenade, Mine
  };
  class InstanceData : public TBO_InstanceData {
  public:
    char data[0x68 - 0x10];
    TESAmmo *pAmmo;
    char rest[0x137 - 0x70];
    char eType;
    WEAPON_TYPE GetType() const { return static_cast<WEAPON_TYPE>(eType); }
  };
  char weapData[0x198 - sizeof(TESForm)];
  InstanceData weaponData;
};
template <class T> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() throw() {
    T *old = pointer;
    if (old && _InterlockedDecrement(&old->refCount) == 0)
      delete old;
  }
  operator T *() const { return pointer; }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &source)
      : BGSObjectInstance(source.pObject, source.spInstanceData) {}
};

class CombatInventory {
protected:
  bool AddItem(const BGSObjectInstance &arItem) throw();
  bool AddMeleeWeapon(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) throw();
  bool AddStaff(TESObjectWEAP *apStaff) throw();
  bool AddPrimaryItem(const BGSObjectInstance &arItem) throw();
  bool AddRangedWeapon(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                       TESAmmo *apAmmo) throw();
  bool AddSecondaryItem(TESForm *apItem) throw();
  bool AddArmor(const BGSObjectInstanceT<TESObjectARMO> &arArmor) throw();
  bool AddTorch(TESObjectLIGH *apTorch) throw();
  bool AddPotion(AlchemyItem *apPotion) throw();
  bool AddSpell(SpellItem *apSpell) throw();
  bool AddScroll(ScrollItem *apScroll) throw();
};

// src: PC_PDB_2019 0x141041760
bool CombatInventory::AddItem(const BGSObjectInstance &arItem) {
  bool added = false;
  switch (arItem.pObject->cFormType) {
  case TESForm::Weapon: {
    BGSObjectInstanceT<TESObjectWEAP> weapon(arItem);
    TESObjectWEAP *pWeapon = static_cast<TESObjectWEAP *>(weapon.pObject);
    switch (pWeapon->weaponData.GetType()) {
    case TESObjectWEAP::Staff:
      added = AddStaff(pWeapon);
      break;
    case TESObjectWEAP::Bow:
    case TESObjectWEAP::Gun:
    case TESObjectWEAP::Grenade: {
      TESAmmo *pAmmo = weapon.spInstanceData
                           ? static_cast<TESObjectWEAP::InstanceData *>(
                                 weapon.spInstanceData.pointer)->pAmmo
                           : pWeapon->weaponData.pAmmo;
      if (pAmmo)
        added = AddPrimaryItem(weapon);
      else
        added = AddRangedWeapon(weapon, 0);
      break;
    }
    case TESObjectWEAP::Mine:
      added = false;
      break;
    default:
      added = AddMeleeWeapon(weapon);
      break;
    }
    break;
  }
  case TESForm::Ammo:
    added = AddSecondaryItem(arItem.pObject);
    break;
  case TESForm::Armor:
    added = AddArmor(BGSObjectInstanceT<TESObjectARMO>(arItem));
    break;
  case TESForm::Light:
    added = AddTorch(reinterpret_cast<TESObjectLIGH *>(arItem.pObject));
    break;
  case TESForm::Alchemy:
    added = AddPotion(reinterpret_cast<AlchemyItem *>(arItem.pObject));
    break;
  case TESForm::Spell:
    added = AddSpell(reinterpret_cast<SpellItem *>(arItem.pObject));
    break;
  case TESForm::Scroll:
    added = AddScroll(reinterpret_cast<ScrollItem *>(arItem.pObject));
    break;
  }
  return added;
}
}   // namespace f4m_141041760

// @f4 0x141041920
// CombatInventory::AddInventoryItem   combatinventory.cpp:702
namespace f4m_141041930 {
struct TESForm
{
    const void* const* vtable;  // 00
    void* sourceFiles;  // 08
    uint32_t formFlags;  // 10
    uint32_t formID;  // 14
    uint16_t inGameFormFlags;  // 18
    uint8_t formType;  // 1A
};

struct ObjectInstance
{
    TESForm* object;  // 00
    void* instanceData;  // 08

    bool BGSInventoryItem_IsQuestObject(int depth);
};

struct ItemTarget;

struct ItemHandler
{
    bool CombatInventory_AddItem(ItemTarget* target);
    void CombatInventory_StoreItemData(ItemTarget* target, ObjectInstance* item);
    bool CombatInventory_AddInventoryItem(ItemTarget* target, ObjectInstance* item);
};

// Rejects potions that fail the instance test, then hands the item on when the target accepts it.
bool ItemHandler::CombatInventory_AddInventoryItem(ItemTarget* target, ObjectInstance* item)
{
    bool result = false;
    if (item->object->formType != 0x30 || !item->BGSInventoryItem_IsQuestObject(0))
    {
        if (CombatInventory_AddItem(target))
        {
            CombatInventory_StoreItemData(target, item);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141041930

// @f4 0x1410419a0
// CombatInventory::CanUseInventoryItem   combatinventory.cpp:718
namespace f4m_1410419b0 {
struct Form_1410419b0
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

bool BGSInventoryItem_IsQuestObject(Form_1410419b0** form, int flags);

struct Object_1410419b0
{
    bool CombatInventory_CanUseInventoryItem(Form_1410419b0** form);
};

// False only for type-0x30 forms that BGSInventoryItem_IsQuestObject accepts.
bool Object_1410419b0::CombatInventory_CanUseInventoryItem(Form_1410419b0** form)
{
    bool result = true;
    if ((*form)->formType == 0x30)
    {
        if (BGSInventoryItem_IsQuestObject(form, 0))
        {
            result = false;
        }
    }
    return result;
}
}   // namespace f4m_1410419b0

// @f4 0x1410419e0
// CombatInventory::StoreItemData   combatinventory.cpp:732
namespace f4m_1410419f0 {
// src: PC_PDB_2019 0x1410419f0
class Actor;
class MagicItem
{
public:
    float GetCost(Actor* apCaster) const;
};

class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

class TESObjectWEAP : public TESForm
{
public:
    char pad1b[0xb5];
    MagicItem* pEnchanting;   // +0xd0
    char padD8[0x1f7];
    unsigned char ucType;     // +0x2cf
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    void* pInstanceData;
};

class BGSInventoryItem;
class CombatInventory;

// lambda: [&arItem, &fenchantmentCost, &uicount, this]
struct Lambda_1410419f0
{
    const BGSObjectInstance& rItem;
    float& rEnchantmentCost;
    unsigned int& rCount;
    CombatInventory* pThis;
};
int BGSInventoryItem_ForEachStack(const BGSInventoryItem* apItem, const Lambda_1410419f0& arFunctor); // BGSInventoryItem::ForEachStack<lambda>

class CombatInventoryItemDataMap
{
public:
    void SetCount(const BGSObjectInstance& arItem, unsigned int auiCount);
};

class CombatInventory
{
public:
    char pad[0xe8];
    CombatInventoryItemDataMap kItemDataMap; // +0xe8
protected:
    void StoreItemData(const BGSObjectInstance& arItem, const BGSInventoryItem& arInventoryItem);
};

void CombatInventory::StoreItemData(const BGSObjectInstance& arItem, const BGSInventoryItem& arInventoryItem)
{
    unsigned int uicount = 0;
    TESForm* pObject = arItem.pObject;
    float fenchantmentCost;
    if (pObject->formType == 0x2b && static_cast<TESObjectWEAP*>(pObject)->ucType == 8)
        fenchantmentCost = static_cast<TESObjectWEAP*>(pObject)->pEnchanting->GetCost(0);
    else
        fenchantmentCost = 0.0f;
    Lambda_1410419f0 functor = { arItem, fenchantmentCost, uicount, this };
    BGSInventoryItem_ForEachStack(&arInventoryItem, functor);
    kItemDataMap.SetCount(arItem, uicount);
}
}   // namespace f4m_1410419f0

// @f4 0x141041a80
// CombatInventory::AddCompositeItem   combatinventory.cpp:761
namespace f4m_141041a90 {
// src: PC_PDB_2019 0x141041a90
class TESForm
{
public:
    char pad[0x1a];
    unsigned char cFormType;
};

class TESAmmo;

class TESObjectWEAP : public TESForm
{
public:
    char pad1b[0x200 - 0x1b];
    TESAmmo* pAmmo;          // +0x200
    char pad208[0x2cf - 0x208];
    unsigned char eType;     // +0x2cf
};

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags = 1);
    long uiRefCount;
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
};

class TESObjectWEAPInstanceData : public TBO_InstanceData
{
public:
    char pad10[0x58];
    TESAmmo* pAmmo; // +0x68
};

template <class T> class BSTSmartPointer
{
public:
    T* pObject;
    ~BSTSmartPointer() { T* p = pObject; if (p && !p->DecRef()) p->DeleteThis(); }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
    T* GetObject() const { return (T*)pObject; }
};

class CombatInventory
{
protected:
    bool AddRangedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESAmmo* apAmmo) throw();
    bool AddCompositeItem(const BGSObjectInstance& arPrimaryItem, TESForm* apSecondaryItem);
};

bool CombatInventory::AddCompositeItem(const BGSObjectInstance& arPrimaryItem, TESForm* apSecondaryItem)
{
    bool bResult = false;
    if (arPrimaryItem.pObject->cFormType == 0x2b)
    {
        BGSObjectInstanceT<TESObjectWEAP> weapon(arPrimaryItem.pObject, arPrimaryItem.spInstanceData.pObject);
        unsigned char eType = weapon.GetObject()->eType;
        if (eType == 7 || eType == 9)
        {
            TESObjectWEAPInstanceData* pData = (TESObjectWEAPInstanceData*)weapon.spInstanceData.pObject;
            TESAmmo* pAmmo = pData ? pData->pAmmo : weapon.GetObject()->pAmmo;
            if (pAmmo == (TESAmmo*)apSecondaryItem)
                bResult = AddRangedWeapon(weapon, (TESAmmo*)apSecondaryItem);
        }
    }
    return bResult;
}
}   // namespace f4m_141041a90

// @f4 0x141041b30
// CombatInventory::AddPrimaryItem   combatinventory.cpp:782
namespace f4m_141041b40 {
// src: PC_PDB_2019 0x141041b40
class BGSObjectInstance;
class CombatController;
class CombatInventoryItem;
class TESForm;

template <class T>
class NiPointer;

// src: PC_PDB_2019 0x140343d10
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : element(nullptr) {}
    explicit BSTArrayIterator(T* element) : element(element) {}

    T& operator*() const { return *element; }
    BSTArrayIterator& operator++()
    {
        ++element;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return element != other.element; }

private:
    T* element; // src: reasoned name for the current array element
};

// src: PC_PDB_2019 0x1401c80e0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);

    BSTArrayIterator<T> begin()
    {
        BSTArrayIterator<T> first;
        if (size) {
            first = BSTArrayIterator<T>(static_cast<T*>(this->data));
        }
        return first;
    }
    BSTArrayIterator<T> end()
    {
        BSTArrayIterator<T> last;
        if (size) {
            last = BSTArrayIterator<T>(static_cast<T*>(this->data) + size);
        }
        return last;
    }
};

// src: PC_PDB_2019 0x141041b40
class CombatInventory {
protected:
    bool AddPrimaryItem(const BGSObjectInstance& arItem);
    bool AddCompositeItem(const BGSObjectInstance& arItem, TESForm* secondaryItem); // src: PC_PDB_2019 0x141041a90

private:
    CombatController* pCombatController;
    BSTArray<NiPointer<CombatInventoryItem>> InventoryArray[7];
    BSTArray<BGSObjectInstance> PrimaryItemArray;
    BSTArray<TESForm*> SecondaryItemArray;
};

// src: PC_PDB_2019 0x141041b40
bool CombatInventory::AddPrimaryItem(const BGSObjectInstance& arItem)
{
    PrimaryItemArray.Add(arItem);
    for (TESForm* secondaryItem : SecondaryItemArray) {
        AddCompositeItem(arItem, secondaryItem);
    }
    return true;
}
}   // namespace f4m_141041b40

// @f4 0x141041bc0
// CombatInventory::AddSecondaryItem   combatinventory.cpp:795
namespace f4m_141041bd0 {
struct Listener;

struct Watcher16 {
    uint64_t first;
    uint64_t second;
};

struct ListenerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ListenerOwner {
    char field_00[0xb0];
    Watcher16* watchers;
    uint32_t watcherCapacity;
    uint32_t field_bc;
    uint32_t watcherCount;
    uint32_t field_c4;
    ListenerArray listeners;
};

bool CombatInventory_AddCompositeItem(ListenerOwner* owner, Watcher16* watcher, Listener* listener);

bool CombatInventory_AddSecondaryItem(ListenerOwner* owner, Listener* listener)
{
    ListenerArray& array = owner->listeners;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array.allocator);
    uint32_t index = array.base.AddUninitialized(functor, array.allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Listener** slot = &static_cast<Listener**>(array.allocator.data)[index];
        if (slot) {
            *slot = listener;
        }
    }
    Watcher16* end = 0;
    Watcher16* begin = end;
    if (owner->watcherCount) {
        begin = owner->watchers;
        end = begin + owner->watcherCount;
    }
    for (Watcher16* it = begin; it != end; ++it) {
        CombatInventory_AddCompositeItem(owner, it, listener);
    }
    return true;
}
}   // namespace f4m_141041bd0

// @f4 0x141041e30
// CombatInventory::AddRangedWeapon   combatinventory.cpp:833
namespace f4m_141041e40 {
class BGSEquipSlot;
class CombatInventoryItem;
class CombatInventoryItemGrenade;
class CombatInventoryItemRanged;
class CombatInventoryItemThrown;
class HandleManager;

// src: PC_PDB_2019 class and method names
class TESBoundObject : public TESForm {};
class TESAmmo : public TESBoundObject {};

enum COMBAT_WEAPON_TYPE
{
    CombatWeaponGrenade = 3, // src: reasoned from the corresponding item constructor
    CombatWeaponThrown = 4
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData;
    COMBAT_WEAPON_TYPE GetCombatWeaponType(const InstanceData* instanceData) const;
};

class BGSObjectInstance
{
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* GetObject() const { return static_cast<T*>(object); }
};

class BGSEquipType
{
public:
    static BGSEquipSlot* GetEquipSlotForForm(TESForm* form, const TBO_InstanceData* instanceData);
};

class Actor : public TESObjectREFR
{
public:
    bool CanUseWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, bool checkAmmo) const;
};

// src: PC_PDB_2019 smart pointer and handle types
template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(nullptr) {}
    T* pointer;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle
{
public:
    Handle handle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

typedef BSPointerHandle<Actor> ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 type names, with members inferred from handle resolution
template <class T>
class CombatHandlePtr
{
public:
    T* object;
    BSPointerHandle<T> handle;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* object, const BSPointerHandle<T>& handle)
    {
        source.object = object;
        source.handle = handle;
    }

    NiPointer<T> owner;
    T* object;
    CombatHandlePtr<T> source;
};

// src: reasoned names for the attacker's handle and cached pointer
class CombatController
{
public:
    // The controller members before and between these fields are unresolved.
    std::aligned_storage<0x68, 8>::type controllerState;
    ActorHandle attackerHandle;
    std::aligned_storage<0x10c, 4>::type combatState;
    Actor* cachedAttacker;
};

class CombatRange
{
public:
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}

    float minRange;
    float maxRange;
};

class CombatUtilities
{
public:
    static void CalculateItemRanges(Actor* attacker, const BGSObjectInstance& weapon,
                                    CombatRange& range, TESForm* ammo);
};

// src: PC_PDB_2019 allocation routine
void* AllocateDefaultAlignedBytes(size_t size);

// src: PC_PDB_2019 item constructors
class CombatInventoryItem
{
protected:
    // The item declarations omit members beyond the constructors used here.
    static const size_t kRangedItemSize = 0x50;
};

class CombatInventoryItemRanged : public CombatInventoryItem
{
public:
    CombatInventoryItemRanged(const BGSObjectInstance& weapon, TESForm* ammo, float score, const CombatRange& range) throw(); // Q14: Construction has no unwind cleanup here.

    static void* operator new(size_t) throw()
    {
        return AllocateDefaultAlignedBytes(kRangedItemSize);
    }

    static float CalculateScore(CombatController* controller,
                                const BGSObjectInstanceT<TESObjectWEAP>& weapon,
                                TESAmmo* ammo, float maxRange);
};

class CombatInventoryItemThrown : public CombatInventoryItemRanged
{
public:
    CombatInventoryItemThrown(const BGSObjectInstance& weapon, TESForm* ammo, float score, const CombatRange& range) throw(); // Q14: Construction has no unwind cleanup here.
};

class CombatInventoryItemGrenade : public CombatInventoryItemRanged
{
public:
    CombatInventoryItemGrenade(const BGSObjectInstance& weapon, TESForm* ammo, float score,
                               const CombatRange& range) throw(); // Q14: Construction has no unwind cleanup here.

    static void* operator new(size_t) throw()
    {
        return MemoryManager::Instance().Allocate(kRangedItemSize, 0, false);
    }
};

class CombatInventory
{
public:
    bool CheckSlot(const BGSEquipSlot* slot) const;

protected:
    bool AddItem(CombatInventoryItem* item, const BGSEquipSlot* slot);
    bool AddRangedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESAmmo* apAmmo);

    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x141041e40
bool CombatInventory::AddRangedWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESAmmo* apAmmo)
{
    const ActorHandle attackerHandle = pCombatController->attackerHandle;
    Actor* cachedAttacker = pCombatController->cachedAttacker;
    bool added = false;
    CombatHandlePtrProxy<Actor> spattacker(cachedAttacker, cachedAttacker ? BSUntypedPointerHandle_hNull : attackerHandle);
    // Q14: Keep the handle reference separate from the borrowed actor.
    Actor* referencedAttacker = nullptr;
    spattacker.owner.pointer = nullptr;
    if (spattacker.source.handle.handle.value)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
            spattacker.source.handle, spattacker.owner);
        spattacker.object = spattacker.owner.pointer;
        referencedAttacker = spattacker.object;
    }
    else
    {
        spattacker.object = spattacker.source.object;
    }
    Actor* attacker = spattacker.object;
    if (attacker->CanUseWeapon(arWeapon, true))
    {
        const BGSEquipSlot* slot = BGSEquipType::GetEquipSlotForForm(arWeapon.object, arWeapon.instanceData);
        if (CheckSlot(slot))
        {
            CombatInventoryItem* item = nullptr;
            CombatRange range;
            CombatUtilities::CalculateItemRanges(attacker, arWeapon, range, apAmmo);
            float score = CombatInventoryItemRanged::CalculateScore(pCombatController, arWeapon, apAmmo, range.maxRange);
            COMBAT_WEAPON_TYPE weaponType = arWeapon.GetObject()->GetCombatWeaponType(
                reinterpret_cast<const TESObjectWEAP::InstanceData*>(arWeapon.instanceData));

            if (weaponType == CombatWeaponGrenade)
            {
                item = new CombatInventoryItemGrenade(arWeapon, apAmmo, score, range);
            }
            else if (weaponType == CombatWeaponThrown)
            {
                item = new CombatInventoryItemThrown(arWeapon, apAmmo, score, range);
            }
            else
            {
                item = new CombatInventoryItemRanged(arWeapon, apAmmo, score, range);
            }
            added = AddItem(item, slot);
        }
    }
    if (referencedAttacker)
        referencedAttacker->DecRefCount();
    return added;
}
}   // namespace f4m_141041e40

// @f4 0x141042070
// CombatInventory::AddArmor   combatinventory.cpp:859
namespace f4m_141042080 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
    static void UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

public:
    void *Allocate(unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();
    static MemoryManager *GetSingleton() throw() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
    }
};

class HandleManager;
class TESForm {
public:
    virtual ~TESForm() throw();
    char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void Release() throw() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() throw() : ptr(0) {}
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
    BGSObjectInstance(TESForm *apForm, TBO_InstanceData *apData) throw();
    ~BGSObjectInstance() throw() {
        TBO_InstanceData *pdata = spInstanceData;
        if (pdata && _InterlockedDecrement(&pdata->refCount) == 0)
            delete pdata;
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

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
enum BIPED_OBJECT {};
class TESRace {
public:
    char raceData[0x1c0];
    BIPED_OBJECT eShieldObject;
};
class Actor : public TESObjectREFR {
public:
    char actorData[0x418 - 0x30];
    TESRace *race;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                                NiPointer<T> &spSmartPointerOut) throw();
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

class CombatController {
public:
    char state[0x68];
    unsigned hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
    ActorSource Attacker() throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
};

class BGSEquipSlot;
class BGSEquipType {
public:
    static BGSEquipSlot *GetEquipSlotForForm(TESForm *apForm, const TBO_InstanceData *apData) throw();
};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor *apAttacker, const BGSObjectInstance &arItem,
                                       TESForm *apSecondaryItem) throw();
};

class CombatInventoryItem {
public:
    static void *operator new(size_t aSize) throw() {
        return MemoryManager::GetSingleton()->Allocate(aSize, 0, false);
    }
};

class TESObjectARMO : public TESForm {
public:
    bool GetShield(BIPED_OBJECT aeShieldObject) const throw();
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class CombatInventoryItemShield : public CombatInventoryItem {
public:
    char data[0x40];
    CombatInventoryItemShield(const BGSObjectInstance &arItem, float afScore, float afMaxRange) throw();
    static float CalculateScore(CombatController *apCombatController, const BGSObjectInstanceT<TESObjectARMO> &arShield) throw();
};

class CombatInventory {
public:
    CombatController *pCombatController;
    bool CheckSlot(const BGSEquipSlot *apSlot) const throw();

protected:
    bool AddItem(CombatInventoryItem *apItem, const BGSEquipSlot *apSlot) throw();
    bool AddArmor(const BGSObjectInstanceT<TESObjectARMO> &arArmor);
};

// src: PC_PDB_2019 0x141042080
bool CombatInventory::AddArmor(const BGSObjectInstanceT<TESObjectARMO> &arArmor) {
    bool bresult = false;
    ActorRef spattacker(pCombatController->Attacker());
    Actor *pattacker = spattacker.actor;
    Actor *pheld = spattacker.held.ptr;
    if (static_cast<TESObjectARMO *>(arArmor.pObject)->GetShield(pattacker->race->eShieldObject)) {
        BGSEquipSlot *pslot = BGSEquipType::GetEquipSlotForForm(arArmor.pObject, arArmor.spInstanceData);
        if (CheckSlot(pslot)) {
            float fscore = CombatInventoryItemShield::CalculateScore(pCombatController, arArmor);
            float frange = CombatUtilities::CalculateItemMaxRange(pattacker, arArmor, 0);
            bresult = AddItem(new CombatInventoryItemShield(arArmor, fscore, frange), pslot);
        }
    }
    if (pheld)
        pheld->Release();
    return bresult;
}
}   // namespace f4m_141042080

// @f4 0x141042550
// CombatInventory::AddPotion   combatinventory.cpp:932
namespace f4m_141042560 {
struct Result0;

struct Result0
{
	char pad00[0xa8];
	unsigned __int64 ua8;
};

Result0* BSTSingletonImplicit_QInstance();
unsigned char CombatInventory_CheckSlot(unsigned __int64, unsigned __int64);
unsigned __int64 CombatInventory_CreateMagicInventoryItem(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);
unsigned char CombatInventory_AddItem_2(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned char CombatInventory_AddPotion(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Result0* r0 = BSTSingletonImplicit_QInstance();
	unsigned __int64 v0 = r0->ua8;
	unsigned char r1 = CombatInventory_CheckSlot(auiArg0, v0);
	if ((unsigned char)r1)
	{
	unsigned __int64 r2 = CombatInventory_CreateMagicInventoryItem(auiArg0, 7, auiArg1, auiArg1);
	return CombatInventory_AddItem_2(auiArg0, r2, v0);

	}
	return 0;
}
}   // namespace f4m_141042560

// @f4 0x141042740
// CombatInventory::AddScroll   combatinventory.cpp:973
namespace f4m_141042750 {
struct EvaluationContext;
struct SourceRecord;
struct ConditionList;
struct EvaluationEntry;

ConditionList* BGSEquipType_GetEquipSlotForForm(SourceRecord* source, const char* name);
bool CombatInventory_CheckSlot(EvaluationContext* context, ConditionList* conditions);
EvaluationEntry* CombatInventory_CreateMagicInventoryItem(EvaluationContext* context, uint32_t kind,
                                SourceRecord* subject, SourceRecord* source);
bool CombatInventory_AddItem_2(EvaluationContext* context, EvaluationEntry* entry, ConditionList* conditions);

bool CombatInventory_AddScroll(EvaluationContext* context, SourceRecord* source)
{
    ConditionList* conditions = BGSEquipType_GetEquipSlotForForm(source, 0);
    if (CombatInventory_CheckSlot(context, conditions))
    {
        EvaluationEntry* entry = CombatInventory_CreateMagicInventoryItem(context, 8, source, source);
        return CombatInventory_AddItem_2(context, entry, conditions);
    }
    return false;
}
}   // namespace f4m_141042750

// @f4 0x141044610
// CombatInventory::CalculateMaximumRange   combatinventory.cpp:1467
namespace f4m_141044620 {
// Largest value (virtual slot 6) among the items of list `index` (arrays of item pointers from +0x08, 0x18 bytes
// apiece) that CombatInventory_CalculateMaximumRange's owner accepts (CombatInventory_IsItemValid); 0 when none qualifies. Real names unknown.

class Item141044620
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual float GetValue();   // slot 6
};

struct List141044620 : BSTArrayHeapAllocator, BSTArrayBase
{
    Item141044620* operator[](uint32_t i) const { return ((Item141044620**)data)[i]; }
};

struct Owner141044620
{
    float GetLargestValue(int32_t index);
    bool CombatInventory_IsItemValid(Item141044620* item);

    void* vtable;                 // 00
    List141044620 lists[1];       // 08
};

float Owner141044620::GetLargestValue(int32_t index)
{
    float largest = 0.0f;
    for (uint32_t i = 0; i < lists[index].size; ++i) {
        Item141044620* item = lists[index][i];
        if (CombatInventory_IsItemValid(item)) {
            float value = item->GetValue();
            largest = value < largest ? largest : value;
        }
    }
    return largest;
}
}   // namespace f4m_141044620

// @f4 0x1410446a0
// CombatInventory::CalculateMaximumOptimalRange   combatinventory.cpp:1483
namespace f4m_1410446b0 {
struct Slot {
    uint64_t a;
    void** items;
    uint64_t b;
};

struct Manager {
    Slot slots[1];
};

uint8_t CombatInventory_IsItemValid(Manager* self, void* item);
float CombatInventory_CalculateModifiedOptimalRange(Manager* self, void* item);

float CombatInventory_CalculateMaximumOptimalRange(Manager* self, int index)
{
    float best = 0.0f;
    Slot* slot = &self->slots[index];
    for (uint32_t i = 0; i < *(uint32_t*)((uint8_t*)slot + 0x18); i++)
    {
        void* item = slot->items[i];
        if (CombatInventory_IsItemValid(self, item))
        {
            float v = CombatInventory_CalculateModifiedOptimalRange(self, item);
            if (!(best > v))
            {
                best = v;
            }
        }
    }
    return best;
}
}   // namespace f4m_1410446b0

// @f4 0x141044760
// CombatInventory::CalculateModifiedOptimalRange   combatinventory.cpp:1509
namespace f4m_141044770 {
// src: PC_PDB_2019 0x141044770

extern float DAT_143722b08;  // range cap before the optimal-range multiplier
extern float DAT_143722b20;  // extra clearance added to the actor extents

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual float GetMinRange() const;      // +0x30
    virtual float GetOptimalRange() const;  // +0x38
};

class CombatInventory
{
public:
    float CalculateModifiedOptimalRange(const CombatInventoryItem* apItem) const;

    char Padding[0x1bc];
    float fActorExtents;           // 0x1bc
    float fActorCollisionExtents;  // 0x1c0
    float fEffectiveDistanceMin;   // 0x1c4
    float fEffectiveDistanceMax;   // 0x1c8
    float fMaximumOffensiveRange;  // 0x1cc
    float fMaximumOptimalOffensiveRange;  // 0x1d0
    float fMinimumRange;           // 0x1d4
    float fOptimalRangeMult;       // 0x1d8
};

float CombatInventory::CalculateModifiedOptimalRange(const CombatInventoryItem* apItem) const
{
    float fOptimalRange = apItem->GetOptimalRange();
    float fCappedRange = fOptimalRange >= DAT_143722b08 ? DAT_143722b08 : fOptimalRange;
    float fModifiedRange = fOptimalRange * fOptimalRangeMult;
    if (!(fModifiedRange > fCappedRange))
        fModifiedRange = fCappedRange;
    float fClearance = (fActorCollisionExtents - fActorExtents) + DAT_143722b20;
    if (fModifiedRange > 0.0f && !(fModifiedRange >= fClearance))
    {
        float fMinRange = apItem->GetMinRange();
        return fClearance >= fMinRange ? fMinRange : fClearance;
    }
    return fModifiedRange;
}
}   // namespace f4m_141044770

// @f4 0x141044ad0
// CombatInventory::SetupItemRestrictions   combatinventory.cpp:1775
namespace f4m_141044ae0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    operator bool() const { return kHandle.uiBits != 0; }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// The data of the process that runs an actor (its flags at 0x1d8; names assumed).
class MiddleHighProcessData
{
public:
    char cData[0x1d8];
    unsigned int uiFlags;   // 0x1d8

    bool GetIgnoreKnockdown() const { return (uiFlags >> 7) & 1; }
};

// src: PC_PDB_2019 (Actor: its life state in bits 17-20 at 0x130, process data at 0x418)
class Actor : public TESObjectREFR
{
public:
    bool IsKnockedDown() const throw();
    bool IsInvisible() const throw();

    bool IsDead() const { return (uiActorFlags & 0x1e0000) == 0xe0000; }

    char cData30[0x130 - 0x30];
    unsigned int uiActorFlags;               // 0x130
    char cData134[0x418 - 0x134];
    MiddleHighProcessData* pProcessData;     // 0x418
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;   // the invalid actor handle

// A target given either directly or by its handle.
struct CombatTargetRef
{
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_hNull : ahActor) {}

    Actor* pActor;                      // 0x00
    BSPointerHandle<Actor> hActor;      // 0x08
};

// The actor a target reference names, held while in use.
class CombatActorPtr
{
public:
    explicit CombatActorPtr(const CombatTargetRef& arTarget)
    {
        if (arTarget.hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arTarget.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arTarget.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;           // 0x00
    Actor* pActor;                      // 0x08
};

// src: PC_PDB_2019 (CombatController, 400 bytes: hAttacker 0x68, spCachedAttacker 0x178)
class CombatController
{
public:
    // The attacker: the cached one when there is one, else the attacker handle.
    CombatTargetRef GetAttackerRef() const { return CombatTargetRef(spCachedAttacker, hAttacker); }

    char cData00[0x68];
    BSPointerHandle<Actor> hAttacker;           // 0x68
    char cData6C[0x178 - 0x6c];
    NiPointer<Actor> spCachedAttacker;          // 0x178
};

// src: PC_PDB_2019 (CombatInventoryItem: its category in bits 4-7 at 0x24)
class CombatInventoryItem
{
public:
    enum CATEGORY
    {
        CATEGORY_0 = 0
    };

    char cData[0x24];
    unsigned int uiFlags0 : 4;     // 0x24
    unsigned int eCategory : 4;
};

// src: PC_PDB_2019 (CombatInventory, 504 bytes: pCombatController 0x00, DesiredEquipment 0x130, uiItemRestrictions 0x1e0)
class CombatInventory
{
public:
    CombatInventoryItem* GetItem(CombatInventoryItem::CATEGORY aeCategory, unsigned int auiIndex) const throw();

protected:
    void SetupItemRestrictions();

public:
    CombatController* pCombatController;      // 0x00
    char cData08[0x1e0 - 0x08];
    unsigned int uiItemRestrictions;          // 0x1e0
};

// Works out which kinds of items the attacker may not use now: none at all when dead, some when knocked down, others
// when invisible.
// src: PC_PDB_2019 0x141044ae0
void CombatInventory::SetupItemRestrictions()
{
    uiItemRestrictions = 0;
    CombatActorPtr spAttacker(pCombatController->GetAttackerRef());
    if (spAttacker->IsDead())
    {
        uiItemRestrictions = 0xffffffff;
    }
    else if (spAttacker->IsKnockedDown() && !spAttacker->pProcessData->GetIgnoreKnockdown())
    {
        uiItemRestrictions |= 0xa;
    }
    else if (spAttacker->IsInvisible())
    {
        CombatInventoryItem* pItem = GetItem(CombatInventoryItem::CATEGORY_0, 0);
        if (pItem && pItem->eCategory == 1)
            uiItemRestrictions |= 0x1d4;
    }
}
}   // namespace f4m_141044ae0

// @f4 0x141044fd0
// CombatInventory::CheckCanEquip   combatinventory.cpp:1175
namespace f4m_141044fe0 {
struct Item_141044fe0
{
    uint8_t unk00[0x24];
    int32_t flags; // 0x24, bits 4-7 select a slot
};

struct Object_141044fe0;
bool CombatInventory_CheckMinimumRange(Object_141044fe0* object, Item_141044fe0* item);

struct Object_141044fe0
{
    bool CombatInventory_CheckCanEquip(Item_141044fe0* item);

    uint8_t  unk000[0x1e0];
    uint32_t blocked; // 0x1e0
};

bool Object_141044fe0::CombatInventory_CheckCanEquip(Item_141044fe0* item)
{
    return !((blocked & (1 << ((item->flags >> 4) & 0xf))) > 0) && CombatInventory_CheckMinimumRange(this, item);
}
}   // namespace f4m_141044fe0

// @f4 0x1410450b0
// CombatInventoryResourceManager::CombatInventoryResourceManager   combatinventory.cpp:2025
namespace f4m_1410450c0 {
uint64_t BSTArrayBase_ctor(uint64_t);

uint64_t CombatInventoryResourceManager_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, float arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x8) = 0;
    BSTArrayBase_ctor((arg1 + 0x18));
    *reinterpret_cast<float*>(arg1 + 0x30) = arg4;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = arg3;
    *reinterpret_cast<float*>(arg1 + 0x34) = arg5;
    return arg1;
}
}   // namespace f4m_1410450c0

// @f4 0x141045120
// CombatInventoryResourceManager::CheckResource   combatinventory.cpp:2043
namespace f4m_141045130 {
extern "C" void* CombatInventoryResourceManager_GetActorValueEntry(void* self, void* a, void* b);

struct Cls_141045130 {
    uint8_t unk00[0x28];
    void* unk28;
    float unk30;
    float unk34;
};

struct Vtbl_141045130 {
    uint8_t unk00[0x68];
    bool (*unk68)(void* self, void* a, void* b);
};

struct Arg_141045130 {
    void* vtbl;
};

struct Out_141045130 {
    void* ptr;
    float value;
};

struct Res_141045130 {
    uint8_t unk00[0xc];
    float unk0c;
    float unk10;
};

extern "C" bool CombatInventoryResourceManager_CheckResource(Cls_141045130* self, Arg_141045130* arg)
{
    Vtbl_141045130* vtbl = *reinterpret_cast<Vtbl_141045130**>(arg);
    void* rax = self->unk28;
    Out_141045130 out;
    out.ptr = nullptr;
    out.value = 0.0f;
    void* rdx = *reinterpret_cast<void**>(rax);
    if (vtbl->unk68(arg, rdx, &out)) {
        Res_141045130* res = reinterpret_cast<Res_141045130*>(CombatInventoryResourceManager_GetActorValueEntry(self, arg, out.ptr));
        float xmm2 = out.value;
        float xmm1 = res->unk0c;
        if (xmm2 * self->unk30 >= xmm1) {
            if (xmm2 >= res->unk10 * self->unk34) {
                return false;
            }
        }
        res->unk0c = xmm1 - xmm2;
    }
    return true;
}
}   // namespace f4m_141045130

// @f4 0x141045540
// <lambda_dc6a94af6f2860e7758c7b90fdcd03b0>::operator()   aiprocess.h:1380
namespace f4m_141045550 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_dc6a94af_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141045550

// @f4 0x141045570
// <lambda_2ce9bbe418d77e0c51dabb2e73f82834>::operator()   aiprocess.h:1395
namespace f4m_141045580 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2ce9bbe4_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141045580

// @f4 0x141045620
// <lambda_e5e79c0612f9fdb6483665cf8b1c3795>::operator()   combatinventory.cpp:308
namespace f4m_141045630 {
uint64_t BGSObjectInstance_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint32_t lambda_e5e79c06_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value181);
    BGSObjectInstance_SaveGame(arg2, value241);
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg3);
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value401);
    const uint32_t value461 = *reinterpret_cast<const uint32_t*>(value431 + 0x14);
    const uint32_t value521 = *reinterpret_cast<const uint32_t*>(value431 + 0x10);
    if (!((value461 + 4) <= value521)) {
        BGSSaveGameBuffer_ExpandBuffer(value431, (value461 + 4));
    }
    const uint32_t value671 = *reinterpret_cast<const uint32_t*>(value431 + 0x14);
    const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value431 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value671) + value701) = value381;
    *reinterpret_cast<uint32_t*>(value431 + 0x14) = (value461 + 4);
    return 1;
}
}   // namespace f4m_141045630

// @f4 0x1410456a0
// <lambda_259552b63676dd634a5c50d5c4f4a2ed>::operator()   combatinventory.cpp:381
namespace f4m_1410456b0 {
// Runs the operation with the context.  src: reasoned name
extern "C" void BGSInventoryItem_ForEachStack_2(void* a2, void** aContext);

// Runs the operation with a fresh context.
// src: reasoned name
int lambda_259552b6_op_call(void* a1, void* a2)
{
    unsigned char flag = 0;
    void* context[3];
    context[0] = &flag;
    context[1] = a2;
    context[2] = a1;
    BGSInventoryItem_ForEachStack_2(a2, context);
    return 1;
}
}   // namespace f4m_1410456b0

// @f4 0x1410456f0
// <lambda_74d47e067d27bfae8c7df29fba23a31e>::operator()   combatinventory.cpp:401
namespace f4m_141045700 {
struct RefObject_141045700
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Handle_141045700
{
    ~Handle_141045700() throw()
    {
        RefObject_141045700* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    void* pad00;
    RefObject_141045700* object;    // 0x08
};

struct Owner_141045700
{
    void* target;
    int lambda_74d47e06_op_call(void* source);
};

void BGSObjectInstance_ctor_2(Handle_141045700* out, void* source, void* extra) throw();
void CombatInventory_AddItem(void* target, const Handle_141045700& handle) throw();

int Owner_141045700::lambda_74d47e06_op_call(void* source)
{
    Handle_141045700 h;
    BGSObjectInstance_ctor_2(&h, source, 0);
    CombatInventory_AddItem(target, h);
    return 1;
}
}   // namespace f4m_141045700

// @f4 0x141045930
// CompareInventoryItems   combatinventory.cpp:424
namespace f4m_141045940 {
// src: PDB 1.10.155
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

// src: PC_PDB_2019 0x1402f7bf0
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& other);

    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019 0x14104c410
class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    uint64_t QID() const;

    uint32_t refCount;
    BGSObjectInstance item;
    float score;
    TESForm* equipSlot;
};

// src: reasoned name for an inventory item smart pointer
struct CombatItemHandle
{
    CombatInventoryItem* item;
};

// src: PC_PDB_2019 0x141045940
int CompareInventoryItems(const CombatItemHandle& arspItem1, const CombatItemHandle& arspItem2)
{
    const float score1 = arspItem1.item->score;
    const float score2 = arspItem2.item->score;
    if (!(score1 >= score2))
        return 1;
    if (score1 > score2)
        return -1;

    uint64_t objectID1;
    {
        const BGSObjectInstance instance(arspItem1.item->item);
        objectID1 = (static_cast<uint64_t>(instance.object->iFormID) << 32) ^
                    reinterpret_cast<uint64_t>(instance.instanceData);
    }

    uint64_t objectID2;
    {
        const BGSObjectInstance instance(arspItem2.item->item);
        objectID2 = (static_cast<uint64_t>(instance.object->iFormID) << 32) ^
                    reinterpret_cast<uint64_t>(instance.instanceData);
    }

    if (objectID1 == objectID2)
        return arspItem1.item->equipSlot->iFormID < arspItem2.item->equipSlot->iFormID ? 1 : -1;

    const CombatInventoryItem* item1 = arspItem1.item;
    const uint64_t itemID2 = arspItem2.item->QID();
    return item1->QID() < itemID2 ? 1 : -1;
}
}   // namespace f4m_141045940

// @f4 0x141045a80
// <lambda_ea74cc97997f5b249ae0998f9579b5cc>::operator()   combatinventory.cpp:483
namespace f4m_141045a90 {
class BGSEquipSlot;
struct CombatInventoryItemSlot
{
    struct Slots {
        uint16_t possible;
        uint16_t required;
        Slots() : possible(0), required(0) {}

    };
    const BGSEquipSlot* equipSlot;
    Slots slots;
    CombatInventoryItemSlot() : equipSlot(0) {}
    CombatInventoryItemSlot(const BGSEquipSlot* equip, Slots masks) : equipSlot(equip), slots(masks) {}
    unsigned GetSlotCount() const;
    bool Available(uint16_t occupied) const {
        return slots.required ? (slots.required & occupied) == slots.required : (slots.possible & occupied) != 0 || GetSlotCount() == 1;
    }
};

class CombatInventory
{
public:
    CombatInventoryItemSlot::Slots GetSlots(const BGSEquipSlot*) const;
    uint8_t inventoryState[0x1e4];
    uint16_t occupiedSlots;
};

struct lambda_ea74cc97997f5b249ae0998f9579b5cc
{
    bool& found;
    const CombatInventory* inventory;
    unsigned operator()(const BGSEquipSlot* equip) const;
};

unsigned lambda_ea74cc97997f5b249ae0998f9579b5cc::operator()(const BGSEquipSlot* equip) const
{
    const CombatInventory* owner = inventory;
    CombatInventoryItemSlot slot;
    CombatInventoryItemSlot::Slots masks = owner->GetSlots(equip);
    slot = CombatInventoryItemSlot(equip, masks);
    found = slot.slots.possible && slot.Available(owner->occupiedSlots);
    return !found;
}
}   // namespace f4m_141045a90

// @f4 0x141045b80
// <lambda_a09df8409ef6df6f6e9fd23918956761>::operator()   combatinventory.cpp:549
namespace f4m_141045b90 {
struct Pair_141045b90
{
    void* first;    // 0x00
    char second[8]; // 0x08
};

struct Closure_141045b90
{
    bool* flag;
    void* target;
    void* first;
    void* second;
};

void BGSInventoryItem_ForEachStack_3(void* target, Closure_141045b90* closure);

int lambda_a09df840_op_call(Pair_141045b90* self, void* target)
{
    bool flag = false;
    Closure_141045b90 closure;
    closure.flag = &flag;
    closure.target = target;
    closure.first = self->first;
    closure.second = self->second;
    BGSInventoryItem_ForEachStack_3(target, &closure);
    return 1;
}
}   // namespace f4m_141045b90

// @f4 0x141045bf0
// <lambda_7f2e9e9062ce8d44ebd94a5be87bcf37>::operator()   combatinventory.cpp:572
namespace f4m_141045c00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0;
    void* m8;
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object5 m8;
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    Object4* m8;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* BGSObjectInstance_ctor_2(void*, void*, int);
void* CombatInventory_AddItem(void*, void*);
unsigned char BSTScatterTableKernel_ConditionalRemoveAt(void*, void*, int, void*, void*);
void* BSCRC32_GenerateCRC(void*, void*, int, int);

int lambda_7f2e9e90_op_call(Object* apArg1, void* apArg2)
{
    StackObj30 tmp;
    int tmp2;
    char tmp3;
    StackObj40 tmp4;
    BGSObjectInstance_ctor_2(&tmp, apArg2, 0);
    Object2* value2 = apArg1->m0;
    Object5* sub = &value2->m8;
    BSCRC32_GenerateCRC(&tmp2, &tmp, 0 + 0x10, 0);
    unsigned char result3 = BSTScatterTableKernel_ConditionalRemoveAt(sub, (&sub->m20)[0], tmp2, &tmp, &tmp3);
    Object4* value4 = (Object4*)(tmp.m8);
    bool removed = (result3 == 0);
    if (value4 != 0)
    {
        if (_InterlockedDecrement((long*)&value4->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    if (removed)
    {
        BGSObjectInstance_ctor_2(&tmp4, apArg2, 0);
        CombatInventory_AddItem(apArg1->m8, &tmp4);
        Object4* value5 = tmp4.m8;
        if (value5 != 0)
        {
            if (_InterlockedDecrement((long*)&value5->m8) == 0)
            {
                value5->vf0(1);
            }
        }
    }
    return 1;
}
}   // namespace f4m_141045c00

// @f4 0x141046120
// <lambda_50067714015d3baec1dc0fb693f381d2>::operator()   combatinventory.cpp:738
namespace f4m_141046130 {
struct Target_141046130 {
    void* pad;
    void* key;                  // 0x08
};

struct Object_141046130;

struct Item_141046130 {
    uint8_t pad0[0x18];
    Object_141046130* object;   // 0x18
    int32_t count;              // 0x20
    uint16_t bit0 : 1;
    uint16_t bit1 : 1;
    uint16_t bit2 : 1;
    uint16_t bit3 : 1;

    bool IsBit3() const { return bit3; }
};

struct Owner_141046130 {
    uint8_t pad[0x118];
    uint8_t list[8];            // 0x118
};

extern float DAT_142c48d68;

void* ExtraDataList_GetInstanceData(Object_141046130* object);
float ExtraDataList_GetCurrentCharge(Object_141046130* object);
void BSTArray_Add_3(void* list, Target_141046130* target);

struct Visitor_141046130 {
    Target_141046130* target;   // 0x00
    float* threshold;           // 0x08
    int32_t* total;             // 0x10
    Owner_141046130* owner;     // 0x18

    int lambda_50067714_op_call(Item_141046130* item);
};

int Visitor_141046130::lambda_50067714_op_call(Item_141046130* item)
{
    void* key = target->key;
    if (ExtraDataList_GetInstanceData(item->object) == key) {
        float value;
        if (!(0.0f >= *threshold)) {
            value = ExtraDataList_GetCurrentCharge(item->object);
            if (!(value > 0.0f))
                goto add;
        } else {
            value = DAT_142c48d68;
        }
        if (value >= *threshold) {
add:
            *total += item->count;
        }
        if (item->IsBit3())
            BSTArray_Add_3(owner->list, target);
    }
    return 1;
}
}   // namespace f4m_141046130

// @f4 0x1410461f0
// <lambda_559f23a03c6176983d45b17483ca12e3>::operator()   combatinventory.cpp:1003
namespace f4m_141046200 {
// Copies the 16-byte key value and adds a reference to its second word.  src: reasoned name
extern "C" void BGSObjectInstance_ctor(void* dst, void* src);

// Reference-counted object.  src: reasoned name
struct RefObj {
    void** vtable;      // +0
    volatile long refs; // +8
};

struct RefVtbl {
    void (*destroy)(RefObj* self, int flags);   // +0
};

// Key/token pair compared here.  src: reasoned name
struct KeyValue {
    uint64_t token;     // +0
    RefObj* object;     // +8
};

// Object holding the expected key and a slot for the current value.  src: reasoned name
struct Owner {
    KeyValue** slot;    // +0
    KeyValue* expected; // +8
};

// Installs the value when it matches the expected key, then reports whether none is set.  src: reasoned name
int lambda_559f23a0_op_call(Owner* self, KeyValue* value)
{
    KeyValue local;
    BGSObjectInstance_ctor(&local, (char*)value + 0x10);

    KeyValue* expected = self->expected;
    int equal = expected->token == local.token && expected->object == local.object ? 1 : 0;

    *self->slot = (uint8_t)equal ? value : 0;

    RefObj* obj = local.object;
    if (obj) {
        if (_InterlockedDecrement(&obj->refs) == 0)
            ((RefVtbl*)obj->vtable)->destroy(obj, 1);
    }
    int result = *(uint64_t*)self->slot == 0;
    return result;
}
}   // namespace f4m_141046200

// @f4 0x1410462a0
// <lambda_28fddbdbf52f758678853f5dd61123e9>::<lambda_28fddbdbf52f758678853f5dd61123e9>   bsqueuedresourcecollection.h:216
namespace f4m_1410462b0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_28fddbdb_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410462b0

// @f4 0x1410462b0
// <lambda_28fddbdbf52f758678853f5dd61123e9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410462c0 {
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
bool lambda_28fddbdb_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410462c0

// @f4 0x141046330
// <lambda_845f7c925203c46946cc51a666d13078>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141046340 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_845f7c92_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141046340

// @f4 0x1410463b0
// <lambda_14e8ea6ffedc2a1d0b68e9f04694510d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410463c0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_14e8ea6f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410463c0

// @f4 0x141046440
// <lambda_893f1f1feea8d6b699d6721b15a4f697>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141046450 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_893f1f1f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141046450

// @f4 0x141046460
// <lambda_893f1f1feea8d6b699d6721b15a4f697>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141046470 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_893f1f1f(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141046470

// @f4 0x1410464b0
// <lambda_289479c916cfc8ce7fdf295a28c36bfe>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410464c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_289479c9_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410464c0

// @f4 0x141046500
// <lambda_289479c916cfc8ce7fdf295a28c36bfe>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141046510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_289479c9(ManagedObject* const& object)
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
}   // namespace f4m_141046510

// @f4 0x141046580
// <lambda_31dc6f374133f7779d6721cb555c6e45>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141046590 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141046590 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141046590 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141046590* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141046590* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_31dc6f37_op_call(void* context, Entry141046590** item)
{
    EntryManager141046590* manager = DAT_1458cd0a0;
    Entry141046590* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141046590

// @f4 0x1410465d0
// <lambda_31dc6f374133f7779d6721cb555c6e45>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410465e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_31dc6f37(ManagedObject* const& object)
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
}   // namespace f4m_1410465e0

// @f4 0x141046650
// <lambda_28f2ea9ad19075676dd8f2301c7a1cb2>::operator()   aiprocess.h:1441
namespace f4m_141046660 {
struct EntryFilter141046660 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_28f2ea9a_op_call(const EntryFilter141046660* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141046660

// @f4 0x141046690
// <lambda_e7ac98fbeeda1a5a6cae3abdeb990d05>::operator()   aiprocess.h:1453
namespace f4m_1410466a0 {
void BSTArray_Add_2(void* apArg1);

int lambda_e7ac98fb_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1410466a0

// @f4 0x141046720
// <lambda_cd692fed7494918454e325c550d09426>::operator()   tesobjectrefr.h:1015
namespace f4m_141046730 {
// src: PC_PDB_2019 0x141046730 (declaration types; members are read and written at byte offsets)

void BGSInventoryItem_ForEachStack_2(uint64_t, uint8_t*);

uint32_t lambda_cd692fed_op_call(uint8_t* a0, uint8_t* a1)
{
    uint64_t l28[4];
    uint8_t h10;
    uint64_t v0;
    uint64_t t0;
    uint32_t t1;
    uint64_t t2;
    uint64_t t3;
    if (((uint64_t)a1 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a0);
        t1 = *(uint32_t*)(a1);
        *(uint64_t*)((uint8_t*)(uint8_t*)t0) = *(uint64_t*)(a1 + 0x8);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8);
        if ((t2 != (uint64_t)0)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) = ((t1 < 1) ? 1 : t1);
            v0 = t2;
        } else {
            v0 = (uint64_t)0;
        }
        t3 = *(uint64_t*)(a0);
        *(uint64_t*)((uint8_t*)l28 + 0x10) = *(uint64_t*)(a0 + 0x8);
        h10 = (uint8_t)0x0;
        *(uint64_t*)((uint8_t*)l28) = (uint64_t)(uint8_t*)&h10;
        *(uint64_t*)((uint8_t*)l28 + 0x8) = t3;
        BGSInventoryItem_ForEachStack_2(t3, ((uint8_t*)l28));
        return 1;
    } else {
        return 1;
    }
}
}   // namespace f4m_141046730

// @f4 0x1410467f0
// <lambda_53770f84212a96bb2a60ddac45f25052>::operator()   tesobjectrefr.h:1015
namespace f4m_141046800 {
void BGSInventoryItem_ForEachStack_3(__int64, __int64, __int64, int);

struct Closure
{
    __int64 item; // +0
    __int64 inventory; // +8
    int lambda_53770f84_op_call(__int64 a1);
};

int Closure::lambda_53770f84_op_call(__int64 a1)
{
    struct { __int64 q[4]; } frame;
    __int64 item;
    __int64 value;
    uint32_t count;
    __int64 target;
    uint32_t one;
    __int64 held;
    __int64 first;
    __int64 stored;
    uint8_t flag;
    __int64 tail;
    __int64 frameAddr;
    uint32_t result;
    int fallback;

    if (a1 != 0)
    {
        item = *(__int64*)this;
        value = *(__int64*)((uint8_t*)a1 + 8);
        count = *(uint32_t*)a1;
        *(__int64*)item = value;
        target = *(__int64*)((uint8_t*)item + 8);
        one = (uint32_t)1;
        if (target != 0)
        {
            count = (count < one) ? one : count;
            *(int*)((uint8_t*)target + 32) = (int)count;
        }
        first = *(__int64*)this;
        held = *(__int64*)((uint8_t*)this + 8);
        stored = (__int64)(uintptr_t)&flag;
        tail = *(__int64*)held;
        flag = 0;
        frame.q[0] = stored;
        frame.q[2] = tail;
        tail = held + 8;
        frame.q[1] = first;
        frame.q[3] = tail;
        frameAddr = (__int64)(uintptr_t)&frame;
        BGSInventoryItem_ForEachStack_3(first, frameAddr, held, (int)count);
        result = one;
        return (int)result;
    }
    else
    {
        fallback = (int)1;
        return (int)fallback;
    }
}
}   // namespace f4m_141046800

// @f4 0x1410468a0
// <lambda_88bd68bffc31ad52f1821335b34d42db>::operator()   aiprocess.h:1441
namespace f4m_1410468b0 {
struct Form_1410468b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1410468b0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1410468b0** form);

struct Functor_1410468b0
{
    const uint8_t* formType;
    Collector_1410468b0** collector;

    uint32_t operator()(Form_1410468b0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_88bd68bf_op_call(Functor_1410468b0* self, Form_1410468b0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1410468b0

// @f4 0x141046970
// BSTArray<CombatInventoryResourceManager::ActorValueEntry,BSScrapArrayAllocator>::Add<std::nullptr_t,float,float>   bstarray.inl:653
namespace f4m_141046980 {
struct Element_141046980
{
    Element_141046980(float a, float b) : x(a), y(a), z(b) { first = 0; }

    void* first;                // 0x00
    float x;                    // 0x08
    float y;                    // 0x0c
    float z;                    // 0x10
    float pad14;
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Element_141046980* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_141046980 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t BSTArray_Add_4(ScrapArray_141046980* array, void* unused, float a, float b)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_141046980));
    if (index != 0xffffffff)
        new (array->data + index) Element_141046980(a, b);
    return index;
}
}   // namespace f4m_141046980

// @f4 0x141046a00
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::Add<CombatInventoryItem *>   bstarray.inl:629
namespace f4m_141046a10 {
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
unsigned int BSTArray_Add_5(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_141046a10

// @f4 0x141046a70
// BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>::Add<CombatInventoryItem *>   bstarray.inl:629
namespace f4m_141046a80 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	char pad00[0x8];
	volatile long u8;
};

struct Elem2_0
{
	Arg1* p0;
	float f8;
	char pad0c[0x4];
};

extern float AITimer_fTimer;

unsigned int BSTArray_Add_6(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->p0 = apArg1;
	if (apArg1)
	{
	_InterlockedIncrement(&apArg1->u8);
	}
	float v2 = AITimer_fTimer;
	v1->f8 = v2;
	}
	}
	return r0;
}
}   // namespace f4m_141046a80

// @f4 0x141046ae0
// BSTArray<CombatInventoryResourceManager::ActorValueEntry,BSScrapArrayAllocator>::Add<ActorValueInfo const *,float,float>   bstarray.inl:653
namespace f4m_141046af0 {
struct Element_141046af0
{
    Element_141046af0(void* f, float a, float b) : x(a), y(a), z(b) { first = f; }

    void* first;                // 0x00
    float x;                    // 0x08
    float y;                    // 0x0c
    float z;                    // 0x10
    float pad14;
};

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Element_141046af0* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_141046af0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t BSTArray_Add_7(ScrapArray_141046af0* array, void* p, float a, float b)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_141046af0));
    if (index != 0xffffffff)
        new (array->data + index) Element_141046af0(p, a, b);
    return index;
}
}   // namespace f4m_141046af0

// @f4 0x141046b70
// ArrayPartitionRecursive<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_141046b80 {
class CombatInventoryItem;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef NiPointer<CombatInventoryItem> ItemPtr;
typedef int (*ItemOrder)(const ItemPtr&, const ItemPtr&);

// src: PC_PDB_2019 0x141046b80
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            CombatInventoryItem* temp = lower->m_pObject;
            lower->m_pObject = upper->m_pObject;
            upper->m_pObject = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    CombatInventoryItem* temp = first.m_pObject;
    first.m_pObject = end.m_pObject;
    end.m_pObject = temp;
    return last;
}
}   // namespace f4m_141046b80

// @f4 0x141046c40
// ArrayQuickSortRecursive<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_141046c50 {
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
}   // namespace f4m_141046c50

// @f4 0x141046cd0
// BSCRC32::CRC<BGSObjectInstance>   bscrc32.h:107
namespace f4m_141046ce0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-16 handle for the object and value.
uint32_t BSCRC32_CRC(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, object, 16, value);
    return handle.value;
}
}   // namespace f4m_141046ce0

// @f4 0x141046d00
// BSCRC32::CRC<BGSObjectInstance,BSIntToType<16> >   bscrc32.h:71
namespace f4m_141046d10 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// class key unknown (no RTTI)
class BGSObjectInstance;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 16 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<BGSObjectInstance, 16>(BGSObjectInstance& data, uint32_t seed, BSIntToType<16>)
{
    uint32_t result;
    BSCRC32_GenerateCRC(result, &data, 16, seed);
    return result;
}
}   // namespace f4m_141046d10

// @f4 0x141047230
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048> >::ConstructItems<BSTTuple<float,CombatInventoryItem *> const &>   bstarray.inl:1352
namespace f4m_141047240 {
// A 16-byte element: a floating-point amount and the value it belongs to.  Which of the two members is the
// floating-point one is not known; the copy loop only shows that one of them is.
struct Item {
    Item(const Item& other) : amount(other.amount), value(other.value) {}

    float amount;
    uint64_t value;
};

// Array that keeps its first elements inside itself and moves to the heap when it grows past them.
// src: modding community (BSTSmallArray layout)
struct SmallArray {
    void BSTArray_ConstructItems(uint32_t index, uint32_t count, const Item& value);

    Item* GetData() { return local ? reinterpret_cast<Item*>(&storage) : storage.heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union Storage {
        Item* heap;
        uint64_t inlineItems;
    } storage;
};

// Constructs count copies of a value starting at an index.
void SmallArray::BSTArray_ConstructItems(uint32_t index, uint32_t count, const Item& value)
{
    Item* item = &GetData()[index];
    for (uint32_t i = 0; i < count; ++i) {
        new (item) Item(value);
        ++item;
    }
}
}   // namespace f4m_141047240

// @f4 0x141047300
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSScrapArrayAllocator>::ConstructItems<BSTTuple<float,CombatInventoryItem *> const &>   bstarray.inl:1352
namespace f4m_141047310 {
class ScrapHeap;
class CombatInventoryItem;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};
typedef BSTTuple<float, CombatInventoryItem*> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x141047310
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_141047310

// @f4 0x141047500
// Find<TESForm *,ArrayEqualFunctor<TESForm *,BGSObjectInstance>,BSTArrayHeapAllocator,BGSObjectInstance>   bstarrayalg.h:197
namespace f4m_141047510 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141047510

// @f4 0x141047550
// Find<CombatInventoryResourceManager::ActorValueEntry,FindResourceFunctor,BSScrapArrayAllocator,CombatInventoryResourceManager::ActorValueEntry>   bstarrayalg.h:197
namespace f4m_141047560 {
class ActorValueInfo;
class CombatInventoryResourceManager {
public:
    struct ActorValueEntry {
        ActorValueInfo* actorValue;
        unsigned char resourceData[16];
    };
};

class ScrapHeap;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

struct FindResourceFunctor {
    bool operator()(const CombatInventoryResourceManager::ActorValueEntry& entry,
                    const CombatInventoryResourceManager::ActorValueEntry& value) const {
        return entry.actorValue == value.actorValue;
    }
};

template <class Item, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x141047560
unsigned int Find(const BSTArray<Item, Allocator>& arArray, const Value& arValue,
                  unsigned int aiStartIndex, const Predicate& arFunctor)
{
    unsigned int found = ~0u;
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

typedef CombatInventoryResourceManager::ActorValueEntry ResourceEntry;
template unsigned int Find<ResourceEntry, FindResourceFunctor, BSScrapArrayAllocator, ResourceEntry>(
    const BSTArray<ResourceEntry, BSScrapArrayAllocator>&, const ResourceEntry&,
    unsigned int, const FindResourceFunctor&);
}   // namespace f4m_141047560

// @f4 0x1410475a0
// Find<CombatEquippedItem,FindEquippedItemFunctor2,BSTArrayHeapAllocator,BGSObjectInstance>   bstarrayalg.h:197
namespace f4m_1410475b0 {
class TESForm;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = spInstanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class CombatInventoryItem {
public:
    unsigned char base[16];
    BGSObjectInstance Item;
};

class CombatEquippedItem {
public:
    CombatInventoryItem* item;
    unsigned char state[8];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct FindEquippedItemFunctor2 {
    bool operator()(const CombatEquippedItem& equipped, const BGSObjectInstance& value) const {
        BGSObjectInstance instance(equipped.item->Item);
        const bool equal = value.pObject == instance.pObject && value.spInstanceData == instance.spInstanceData;
        return equal;
    }
};

template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>&, const V&, unsigned int, const Functor&);

// src: PC_PDB_2019 0x1410475b0
template <>
unsigned int Find<CombatEquippedItem, FindEquippedItemFunctor2, BSTArrayHeapAllocator, BGSObjectInstance>(
    const BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>& arArray,
    const BGSObjectInstance& arValue, unsigned int aiStartIndex, const FindEquippedItemFunctor2& arFunctor)
{
    unsigned int found = ~0u;
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const CombatEquippedItem*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_1410475b0

// @f4 0x141047670
// Find<CombatEquippedItem,FindEquippedItemFunctor,BSTArrayHeapAllocator,CombatInventoryItem *>   bstarrayalg.h:197
namespace f4m_141047680 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_3(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_141047680

// @f4 0x1410476c0
// FindFirstGreaterEqualSorted<BSTTuple<float,CombatInventoryItem *>,int (__cdecl*)(BSTTuple<float,CombatInventoryItem *> const &,BSTTuple<float,CombatInventoryItem *> const &),BSScrapArrayAllocator,BSTT   bstarrayalg.inl:262
namespace f4m_1410476d0 {
class ScrapHeap;
class CombatInventoryItem;

// src: PC_PDB_2019 BSTTuple<float,CombatInventoryItem *>
template <class FirstType, class SecondType>
struct BSTTuple {
    FirstType First;
    SecondType Second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

typedef BSTTuple<float, CombatInventoryItem*> CombatInventoryEntry;
typedef int (*CompareCombatInventoryEntries)(const CombatInventoryEntry&, const CombatInventoryEntry&);

// src: PC_PDB_2019 0x1410476d0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<CombatInventoryEntry, BSScrapArrayAllocator>& arArray,
    const CombatInventoryEntry& arValue, const CompareCombatInventoryEntries& arFunctor) {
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
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1410476d0

// @f4 0x141047760
// FindFirstGreaterEqualSorted<BSTTuple<float,CombatInventoryItem *>,int (__cdecl*)(BSTTuple<float,CombatInventoryItem *> const &,BSTTuple<float,CombatInventoryItem *> const &),BSScrapArrayAllocator,BSTT   bstarrayalg.inl:210
namespace f4m_141047770 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray,
                                                           const Value& arValue,
                                                           const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }

    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }


        const int iMid = iLow + ((iHigh - iLow) >> 1);
        const int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }

    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Functor& arFunctor,
                                         bool& arbFoundExact);

class CombatInventoryItem;

typedef BSTTuple<float, CombatInventoryItem*> SearchKey;
typedef int (*CompareKeys)(const SearchKey&, const SearchKey&);

// Returns the insertion index and reports whether the value is already present.
// src: PC_PDB_2019 0x141047770
template <>
unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSScrapArrayAllocator, SearchKey>(
    const BSTArray<SearchKey, BSScrapArrayAllocator>& arArray,
    const SearchKey& arValue,
    const CompareKeys& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}
}   // namespace f4m_141047770

// @f4 0x141047800
// FindFirstGreaterEqualSorted<BSTTuple<float,CombatInventoryItem *>,TupleUtils::FirstObjectSortingFunctor<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048>,BSTTuple<float,CombatInventoryItem   bstarrayalg.inl:262
namespace f4m_141047810 {
// addr: 0x141047810
// src: Fallout 4 PC_PDB_2019 0x141047810 (FindFirstGreaterEqualSorted, BSTTuple of float and CombatInventoryItem pointer, TupleUtils::FirstObjectSortingFunctor, BSTSmallArrayHeapAllocator of 2048 bytes)

class CombatInventoryItem;

// BSTTuple<float, CombatInventoryItem*>
struct CombatItemTuple_141047810 {
    float first;
    CombatInventoryItem* second;
};

// BSTArray<BSTTuple<float, CombatInventoryItem*>, BSTSmallArrayHeapAllocator<2048>>
struct CombatItemArray_141047810 {
    uint32_t capacity;  // the high bit set: the items are in the local buffer
    uint32_t pad04;
    union {
        CombatItemTuple_141047810* heap;
        unsigned char local[2048];
    } storage;
    uint32_t size;

    const CombatItemTuple_141047810& operator[](uint32_t auiIndex) const
    {
        return (capacity & 0x80000000u ? reinterpret_cast<const CombatItemTuple_141047810*>(storage.local)
                                       : storage.heap)[auiIndex];
    }
};

// TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem*>: compares the first members.
struct CombatItemCompare_141047810 {
};

// Binary search of a sorted array: the index of an element equal to the value,
// else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_f(const CombatItemArray_141047810& arArray, const CombatItemTuple_141047810& arValue,
                           const CombatItemCompare_141047810& arFunctor)
{
    int iFound = -1;
    if (arArray.size == 0) {
        iFound = 0;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        int iLow = 0;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const CombatItemTuple_141047810& kElement = arArray[iMid];
            int iResult;
            if (arValue.first > kElement.first) {
                iResult = 1;
            } else if (kElement.first > arValue.first) {
                iResult = -1;
            } else {
                iResult = 0;
            }
            if (iResult <= 0) {
                if (iResult < 0) {
                    iHigh = iMid - 1;
                } else {
                    iFound = iMid;
                }
            } else {
                iLow = iMid + 1;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace f4m_141047810

// @f4 0x141047890
// FindFirstGreaterEqualSorted<BSTTuple<float,CombatInventoryItem *>,TupleUtils::FirstObjectSortingFunctor<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048>,BSTTuple<float,CombatInventoryItem   bstarrayalg.inl:210
namespace f4m_1410478a0 {
// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    const void* QBuffer() const { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};
class CombatInventoryItem;
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};
namespace TupleUtils {
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T value_type;
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        const typename Array::value_type& elem = array[mid];
        if (!compare(elem, key)) {
            if (compare(key, elem))
                high = mid - 1;
            else {
                found = mid;
                foundExact = true;
            }
        } else
            low = mid + 1;
    }
    return low;
}

// src: PC_PDB_2019 0x1410478a0
template <>
unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, CombatInventoryItem*>, TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem*>, BSTSmallArrayHeapAllocator<2048>, BSTTuple<float, CombatInventoryItem*>>(const BSTArray<BSTTuple<float, CombatInventoryItem*>, BSTSmallArrayHeapAllocator<2048>>& arArray, const BSTTuple<float, CombatInventoryItem*>& arKey, const TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem*>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_1410478a0

// @f4 0x141047930
// FindFirstGreaterEqualSorted<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator,NiPointer<CombatInventory   bstarrayalg.inl:262
namespace f4m_141047940 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
};

class CombatInventoryItem;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray,
                                                           const Value& arValue,
                                                           const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }

    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }

        const T* items = arArray.GetData();
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        const int comparison = arFunctor(arValue, items[static_cast<uint32_t>(iMid)]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }

    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Functor& arFunctor);

typedef NiPointer<CombatInventoryItem> SearchKey;
typedef int (*CompareKeys)(const SearchKey&, const SearchKey&);

// Returns the index of an equal value or the insertion index.
// src: PC_PDB_2019 0x141047940
template <>
unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arArray,
    const SearchKey& arValue,
    const CompareKeys& arFunctor)
{
    bool foundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, foundExact);
}
}   // namespace f4m_141047940

// @f4 0x1410479d0
// FindFirstGreaterEqualSorted<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator,NiPointer<CombatInventory   bstarrayalg.inl:210
namespace f4m_1410479e0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) return iFound;
        const T* items = static_cast<const T*>(arArray.data);
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, items[static_cast<uint32_t>(iMid)]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1410479e0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class CombatInventoryItem;
template<class T> class NiPointer { public: T* ptr; };
typedef NiPointer<CombatInventoryItem> SearchKey;
typedef int (*CompareKeys)(const SearchKey&, const SearchKey&);
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const CompareKeys& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_1410479e0

// @f4 0x141047a80
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_259552b63676dd634a5c50d5c4f4a2ed> >   bstarray.h:688
namespace f4m_141047a90 {
struct Entry16 {
    uint64_t unk00;
    uint64_t unk08;
};

// Walks the items of an EntryArray.
class EntryIterator {
public:
    EntryIterator() : position(0) {}
    Entry16& operator*() const { return *position; }
    EntryIterator& operator++() {
        ++position;
        return *this;
    }
    bool operator!=(const EntryIterator& other) const { return position != other.position; }

    Entry16* position;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    EntryIterator begin() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry16*>(data);
        }
        return it;
    }
    EntryIterator end() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry16*>(data) + size;
        }
        return it;
    }
};

// What each entry visit gets: a result flag, the entry and the caller's context.
struct EntryVisit {
    bool* result;
    Entry16* entry;
    void* context;
};

void BGSInventoryItem_ForEachStack_2(Entry16* entry, EntryVisit* visit);

// Visits every entry with context; always succeeds.
uint32_t BSTArray_ForEach(EntryArray* entries, void* context) {
    for (Entry16& entry : *entries) {
        bool result = false;
        EntryVisit visit = { &result, &entry, context };
        BGSInventoryItem_ForEachStack_2(&entry, &visit);
    }
    return 1;
}
}   // namespace f4m_141047a90

// @f4 0x141047b00
// BGSInventoryList::ForEach<<lambda_259552b63676dd634a5c50d5c4f4a2ed> >   bgsinventorylist.h:147
namespace f4m_141047b10 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock141047b10 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock141047b10* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock141047b10* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard141047b10 {
    explicit ReadLockGuard141047b10(ReadWriteLock141047b10* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard141047b10() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock141047b10* lock;
};

struct Collection141047b10 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock141047b10 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection141047b10::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard141047b10 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_141047b10

// @f4 0x141047b50
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_33d822d6b966e2ebb669bfb8a62f4342> >   bstarray.h:712
namespace f4m_141047b60 {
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
int BSTArray_ForEach_2(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141047b60

// @f4 0x141047bd0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::ForEach<<lambda_559f23a03c6176983d45b17483ca12e3> >   bstarray.h:712
namespace f4m_141047be0 {
// src: PC_PDB_2019 0x141047be0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TBO_InstanceData;
class CombatInventoryItem;

struct RefCountedBase {
    void** vtbl;                // 0x00
    volatile long refCount;     // 0x08
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() throw()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

class BGSObjectInstance {
public:
    void* pObject;                                        // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;     // 0x08
    BGSObjectInstance(BGSObjectInstance const&);
};

struct CombatItem {
    char pad00[0x10];
    BGSObjectInstance instance;   // 0x10
};

struct LambdaFunctor {
    CombatInventoryItem** out;        // 0x00
    BGSObjectInstance const* target;  // 0x08
};

struct ItemRef {
    CombatItem* p;
    void* dummy;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_ForEach_3(
    BSTArrayT<BSTSmartPointer<CombatInventoryItem>, BSTArrayHeapAllocator> const* self,
    LambdaFunctor const& functor)
{
    BSTSmartPointer<CombatInventoryItem>* it = self->begin();
    BSTSmartPointer<CombatInventoryItem>* last = self->end();
    BSContainer::ForEachResult result = BSContainer::CONTINUE;
    ItemRef cur;
    for (; it != last; ++it) {
        cur.p = (CombatItem*)it->ptr;
        {
            BGSObjectInstance tmp(cur.p->instance);
            unsigned int eq = (functor.target->pObject == tmp.pObject &&
                       functor.target->spInstanceData.ptr == tmp.spInstanceData.ptr) ? 1u : 0u;
            *functor.out = (*(unsigned char*)&eq) ? (CombatInventoryItem*)cur.p : 0;
        }
        result = (*functor.out == 0) ? BSContainer::CONTINUE : BSContainer::STOP;
        if (result != BSContainer::CONTINUE)
            break;
    }
    return result;
}
}   // namespace f4m_141047be0

// @f4 0x141047cb0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_a09df8409ef6df6f6e9fd23918956761> >   bstarray.h:688
namespace f4m_141047cc0 {
struct Elem_141047cc0 { void* a; void* b; };

struct Arg_141047cc0 {
    void* first;
    char second[8];
};

struct Functor_141047cc0 {
    char* flag;
    Elem_141047cc0* elem;
    void* first;
    void* second;
};

void BGSInventoryItem_ForEachStack_3(Elem_141047cc0* elem, Functor_141047cc0* f);

struct List_141047cc0 {
    Elem_141047cc0* data;
    uint64_t pad08;
    uint32_t size;

    Elem_141047cc0* begin() { return size == 0 ? 0 : data; }
    Elem_141047cc0* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_4(List_141047cc0* list, Arg_141047cc0* arg)
{
    Elem_141047cc0* it = list->begin();
    Elem_141047cc0* last = list->end();
    for (; it != last; ++it) {
        char flag = 0;
        Functor_141047cc0 f;
        f.flag = &flag;
        f.elem = it;
        f.first = arg->first;
        f.second = arg->second;
        BGSInventoryItem_ForEachStack_3(it, &f);
    }
    return 1;
}
}   // namespace f4m_141047cc0

// @f4 0x141047d50
// BGSInventoryList::ForEach<<lambda_a09df8409ef6df6f6e9fd23918956761> >   bgsinventorylist.h:147
namespace f4m_141047d60 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock141047d60 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock141047d60* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock141047d60* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard141047d60 {
    explicit ReadLockGuard141047d60(ReadWriteLock141047d60* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard141047d60() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock141047d60* lock;
};

struct Collection141047d60 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock141047d60 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_4(void* items, void* argument) throw();

// Run BSTArray_ForEach_4 on the items under the read lock.
void Collection141047d60::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard141047d60 guard(&lock);
    BSTArray_ForEach_4(items, argument);
}
}   // namespace f4m_141047d60

// @f4 0x141047da0
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_b55210255a5199bf3ea28d83d0b67f73> >   bstarray.h:712
namespace f4m_141047db0 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachSlot(void* element, void* first, void* second);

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
int BSTArray_ForEach_5(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141047db0

// @f4 0x141047e30
// BGSEquipSlot::ForEachBaseSlot<<lambda_2a4da8b53edb3ddaf4194eb0f9a9def2>,<lambda_6415bff63f4afe5e37e0092bf8db5f90> >   bgsequipslot.h:126
namespace f4m_141047e40 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_141047e40

// @f4 0x141047f00
// TESContainer::ForEachContainerObject<<lambda_53770f84212a96bb2a60ddac45f25052> >   tescontainer.h:183
namespace f4m_141047f10 {
struct Stack_141047f10 {
    uint8_t pad00[0x20];
    uint32_t uiCount;
};

struct InventoryItem_141047f10 {
    void* pObject;
    Stack_141047f10* pStacks;
};

struct ContainerObject_141047f10 {
    uint32_t uiCount;
    void* pObject;
};

struct Object_141047f10 {
    void* pFirst;
    void* pSecond;
};

struct Func_141047f10 {
    InventoryItem_141047f10* pItem;
    Object_141047f10* pPair;
};

struct StackFunc_141047f10 {
    bool* pFlag;
    InventoryItem_141047f10* pItem;
    void* pFirst;
    void** pSecond;
};

struct Holder_141047f10 {
    void* vtbl;
    ContainerObject_141047f10** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

void BGSInventoryItem_ForEachStack_3(InventoryItem_141047f10*, StackFunc_141047f10*);

// src: PC_PDB_2019 0x141047f10
uint32_t TESContainer_ForEachContainerObject(Holder_141047f10* self, const Func_141047f10& arFunc)
{
    for (uint32_t i = 0; i < self->uiNumContainerObjects; ++i) {
        ContainerObject_141047f10* obj = self->pContainerObjectsA[i];
        if (obj) {
            uint32_t count = obj->uiCount;
            InventoryItem_141047f10* item = arFunc.pItem;
            item->pObject = obj->pObject;
            Stack_141047f10* stack = item->pStacks;
            if (stack) {
                stack->uiCount = count < 1 ? 1 : count;
            }
            Object_141047f10* pair = arFunc.pPair;
            InventoryItem_141047f10* target = arFunc.pItem;
            void* first = pair->pFirst;
            bool flag = false;
            StackFunc_141047f10 f;
            f.pFlag = &flag;
            f.pFirst = first;
            f.pSecond = &pair->pSecond;
            f.pItem = target;
            BGSInventoryItem_ForEachStack_3(target, &f);
        }
    }
    return 1;
}
}   // namespace f4m_141047f10

// @f4 0x141047fc0
// TESContainer::ForEachContainerObject<<lambda_cd692fed7494918454e325c550d09426> >   tescontainer.h:183
namespace f4m_141047fd0 {
struct SubState
{
	uint8_t  unk00[0x20];
	uint32_t count;  // 20
};

struct VisitTarget;
struct VisitExtra;

// Arguments handed to the target's visit.
struct VisitArgs
{
	bool*        done;    // 00
	VisitTarget* target;  // 08
	VisitExtra*  extra;   // 10
};

struct VisitTarget
{
	void BGSInventoryItem_ForEachStack_2(VisitArgs& a_args);

	void*     current;  // 00
	SubState* sub;      // 08
};

struct VisitContext
{
	VisitTarget* target;  // 00
	VisitExtra*  extra;   // 08
};

struct SourceItem
{
	uint32_t count;  // 00
	uint32_t pad04;  // 04
	void*    value;  // 08
};

// src: reasoned - for every item: make it current on the target (count at least 1), then let the target visit it.
struct SourceItemArray
{
	uint32_t TESContainer_ForEachContainerObject_2(VisitContext& a_context);

	uint64_t     unk00;  // 00
	SourceItem** items;  // 08
	uint32_t     count;  // 10
};

uint32_t SourceItemArray::TESContainer_ForEachContainerObject_2(VisitContext& a_context)
{
	for (uint32_t i = 0; i < count; ++i) {
		SourceItem* item = items[i];
		if (item) {
			uint32_t itemCount = item->count;
			VisitTarget* target = a_context.target;
			target->current = item->value;
			if (target->sub)
				target->sub->count = itemCount < 1 ? 1 : itemCount;
			bool done = false;
			VisitArgs args = { &done, a_context.target, a_context.extra };
			a_context.target->BGSInventoryItem_ForEachStack_2(args);
		}
	}
	return 1;
}
}   // namespace f4m_141047fd0

// @f4 0x141048070
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1505
namespace f4m_141048080 {
extern "C" {
    void BSCRC32_GenerateCRC(void* outHash, const void* keyPtr, uint32_t len, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(void* tbl, void* entries, uint32_t hash, const void* keyPtr, const uint32_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash(void* tbl);
}

struct ObjKey_141048080 {
    uint64_t a;
    uint64_t b;
};

struct Entry_141048080 {
    ObjKey_141048080 key;
    uint32_t val;
    uint32_t pad14;
    Entry_141048080* next;
};

struct Table_141048080 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_141048080* entries;

    void InsertOrGrow(const ObjKey_141048080& k, const uint32_t& v) {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC(&h, &k, sizeof(ObjKey_141048080), 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash(this);
            } while (!BSTScatterTableKernel_SetAt(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_141048080 {
    uint64_t pad0;
    Table_141048080 tbl;
};

struct DstWrap_141048080 {
    Outer_141048080* inner;
};

struct SrcTable_141048080 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_141048080* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x141048080
    void ForEachImpl_141048080(DstWrap_141048080* dst);
};

void SrcTable_141048080::ForEachImpl_141048080(DstWrap_141048080* dst) {
    Entry_141048080* cur = NULL;
    Entry_141048080* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_141048080* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_141048080

// @f4 0x1410481a0
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1505
namespace f4m_1410481b0 {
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

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the
// data at +8, its capacity at +0x10, the bytes written at +0x14)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID_2(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::ExpandBuffer  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);

    // Writes one value.  src: modding community (Buffout 4 PDB, name)
    template <class T>
    void SaveSimpleData(T value)
    {
        uint32_t newSize = size + sizeof(T);
        if (newSize > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        }
        *reinterpret_cast<T*>(data + size) = value;
        size = newSize;
    }

    uint64_t pad00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// The save buffer of one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// An object with its instance data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
class BGSObjectInstance {
public:
    // BGSObjectInstance::SaveGame  // src: modding community (Buffout 4 PDB)
    void BGSObjectInstance_SaveGame(BGSSaveFormBuffer* buffer);

    void* object;
    void* instanceData;
};

// A hash table: object instances to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CountTable {
public:
    struct Entry {
        BGSObjectInstance key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_e5e79c0612f9fdb6483665cf8b1c3795_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e5e79c0612f9fdb6483665cf8b1c3795_: saves each key with its count (its type has no name in C++).
struct SaveCounts {
    BSContainer::ForEachResult operator()(BGSObjectInstance& key, uint32_t& count)
    {
        key.BGSObjectInstance_SaveGame(buffer);
        buffer->SaveSimpleData(count);
        return BSContainer::kContinue;
    }

    BGSSaveFormBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CountTable::BSTScatterTableBase_ForEachImpl<SaveCounts>(SaveCounts& functor)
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
}   // namespace f4m_1410481b0

// @f4 0x141048290
// TESObjectREFR::ForEachInventoryItem<<lambda_259552b63676dd634a5c50d5c4f4a2ed> >   tesobjectrefr.h:1004
namespace f4m_1410482a0 {
struct RegistryEntry;
struct Registry;
struct FallbackRegistry;
struct ThreadRegistry;
struct RegistryOwner;

struct RegistryLock {
    uint64_t state;
};

void BSReadWriteLock_LockForRead(RegistryLock*);
void BSReadWriteLock_UnlockRead(RegistryLock*);
void BSTArray_ForEach(Registry*, RegistryEntry*);
FallbackRegistry* TESObjectREFR_HasContainer(RegistryOwner*);
ThreadRegistry* BGSInventoryItem_GetScratchItem();

struct RegistryRequest {
    ThreadRegistry* context;
    RegistryEntry* entry;
};

void TESContainer_ForEachContainerObject_2(FallbackRegistry*, const RegistryRequest*);

struct LockHolder {
    RegistryLock* held;

    void Enter(RegistryLock* lock)
    {
        held = lock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (held) {
            BSReadWriteLock_UnlockRead(held);
        }
    }
};

struct RegistryOwner {
    struct LocalRegistry {
        Registry* Entries()
        {
            return reinterpret_cast<Registry*>(reinterpret_cast<char*>(this) + 0x58);
        }

        RegistryLock* Lock()
        {
            return reinterpret_cast<RegistryLock*>(reinterpret_cast<char*>(this) + 0x78);
        }
    };

    LocalRegistry* GetLocalRegistry()
    {
        return *reinterpret_cast<LocalRegistry**>(reinterpret_cast<char*>(this) + 0xf8);
    }

    void TESObjectREFR_ForEachInventoryItem(RegistryEntry* entry, bool localOnly);
};

void RegistryOwner::TESObjectREFR_ForEachInventoryItem(RegistryEntry* entry, bool localOnly)
{
    LocalRegistry* local = GetLocalRegistry();
    if (local) {
        LockHolder holder;
        holder.Enter(local->Lock());
        BSTArray_ForEach(local->Entries(), entry);
        holder.Leave();
    } else if (!localOnly) {
        FallbackRegistry* fallback = TESObjectREFR_HasContainer(this);
        if (fallback) {
            const RegistryRequest request = { BGSInventoryItem_GetScratchItem(), entry };
            TESContainer_ForEachContainerObject_2(fallback, &request);
        }
    }
}
}   // namespace f4m_1410482a0

// @f4 0x1410483b0
// CombatInventory::ForEachItem<<lambda_559f23a03c6176983d45b17483ca12e3> >   combatinventory.h:307
namespace f4m_1410483c0 {
// src: PC_PDB_2019 0x1410483c0
// CombatInventory::ForEachItem<<lambda_559f23a03c6176983d45b17483ca12e3> >
// Walks the seven inventory arrays; for every item it builds a BGSObjectInstance
// copy, compares it against the functor's target and stores the hit (or null) in
// the functor's result. Iteration stops as soon as the result is non-null.

// src: RTTI (TBO_InstanceData)
struct InstanceData_1410483c0 {
    virtual void Release(int flags) = 0;
    uint32_t refCount;
};

// src: modding community (BGSObjectInstance)
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& other) throw();
    void* object;
    InstanceData_1410483c0* instanceData;
};

// src: reasoned (CombatInventoryItem: the instance sits at +0x10)
struct CombatItem_1410483c0 {
    uint8_t pad[0x10];
    BGSObjectInstance instance;
};

// src: PC_PDB_2019 (BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>)
struct ItemArray_1410483c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0;
    uint32_t size;
    uint32_t pad1;
};

// src: reasoned (the lambda's captured state)
struct lambda_559f23a03c6176983d45b17483ca12e3 {
    CombatItem_1410483c0** result;
    BGSObjectInstance* target;
};

// src: PC_PDB_2019 (CombatInventory)
class CombatInventory {
public:
    void* controller;
    ItemArray_1410483c0 arrays[7];

    int ForEachItem(const lambda_559f23a03c6176983d45b17483ca12e3& arFunctor) const;
};

int CombatInventory::ForEachItem(const lambda_559f23a03c6176983d45b17483ca12e3& arFunctor) const
{
    int result = 1;
    for (uint32_t index = 0; index < 7 && result == 1; ++index)
    {
        const ItemArray_1410483c0& array = arrays[index];
        CombatItem_1410483c0** begin;
        if (!array.size)
            begin = 0;
        else
            begin = static_cast<CombatItem_1410483c0**>(array.data);
        CombatItem_1410483c0** end;
        if (!array.size)
            end = 0;
        else
            end = static_cast<CombatItem_1410483c0**>(array.data) + array.size;
        for (CombatItem_1410483c0** it = begin; it != end; ++it)
        {
            CombatItem_1410483c0* item = *it;
            BGSObjectInstance temp(item->instance);
            int matched = arFunctor.target->object == temp.object && arFunctor.target->instanceData == temp.instanceData;
            *arFunctor.result = (unsigned char)matched ? item : 0;
            InstanceData_1410483c0* data = temp.instanceData;
            if (data != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&data->refCount)) == 0)
                data->Release(1);
            result = *arFunctor.result == 0;
            if (result != 1)
                break;
        }
    }
    return result;
}
}   // namespace f4m_1410483c0

// @f4 0x1410484d0
// BGSEquipSlot::ForEachSlot<<lambda_b98759fa8ee3beaa5891b66a868d90fb>,<lambda_ea74cc97997f5b249ae0998f9579b5cc> >   bgsequipslot.h:140
namespace f4m_1410484e0 {
// Visits a node and its children: a node without children (or marked as a leaf) is handed to the visitor
// directly; otherwise every child is visited in turn until one of them returns something other than 1.

class Unknown1410484e0Visitor;
struct Unknown1410484e0Node;

// The node's child list: an array of node pointers.
struct Unknown1410484e0ChildArray
{
    Unknown1410484e0Node** begin()
    {
        if (!base.size) {
            return 0;
        }
        return static_cast<Unknown1410484e0Node**>(allocator.data);
    }

    Unknown1410484e0Node** end()
    {
        Unknown1410484e0Node** result = 0;
        if (base.size) {
            result = static_cast<Unknown1410484e0Node**>(allocator.data) + base.size;
        }
        return result;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Unknown1410484e0Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1410484e0ChildArray children;
    uint8_t flags;
};

int lambda_ea74cc97_op_call(Unknown1410484e0Visitor* visitor, Unknown1410484e0Node* node);

int BGSEquipSlot_ForEachSlot(Unknown1410484e0Node* node, void* context, Unknown1410484e0Visitor* visitor)
{
    if (node->children.base.size == 0 || (node->flags & 1) != 0) {
        return lambda_ea74cc97_op_call(visitor, node);
    }

    int result = 1;
    Unknown1410484e0Node** it = node->children.begin();
    Unknown1410484e0Node** end = node->children.end();
    for (; it != end; ++it) {
        result = BGSEquipSlot_ForEachSlot(*it, context, visitor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1410484e0

// @f4 0x141048570
// BGSEquipSlot::ForEachSlot<<lambda_ea74cc97997f5b249ae0998f9579b5cc> >   bgsequipslot.h:82
namespace f4m_141048580 {
namespace BSContainer {
enum ForEachResult {
	kStop = 0,
	kContinue = 1
};
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	typedef T* iterator;
	uint32_t GetSize() const { return size; }
	bool empty() const { return size == 0; }
	T* begin() const
	{
		T* p = 0;
		if (size)
			p = (T*)data;
		return p;
	}
	T* end() const
	{
		T* p = 0;
		if (size)
			p = (T*)data + size;
		return p;
	}
};

class BGSEquipSlot;

struct SlotFunctor {
	unsigned int lambda_ea74cc97_op_call(const BGSEquipSlot* apSlot) const;
};

struct ParentFunctor {
};

class BGSEquipSlot : public TESForm {
public:
	BSTArray<BGSEquipSlot*> ParentSlotA;
	unsigned int uiFlags;
	void* pConditionActorValue;

	BSContainer::ForEachResult BGSEquipSlot_ForEachSlot(const ParentFunctor& arParent, const SlotFunctor& arFunctor) const;
	BSContainer::ForEachResult BGSEquipSlot_ForEachSlot_2(const SlotFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x141048580 (named by its address stand-in; real name BGSEquipSlot::ForEachSlot<lambda>)
BSContainer::ForEachResult BGSEquipSlot::BGSEquipSlot_ForEachSlot_2(const SlotFunctor& arFunctor) const
{
	ParentFunctor parent = {};
	if (!ParentSlotA.empty() && !(uiFlags & 1)) {
		BSContainer::ForEachResult eResult = BSContainer::kContinue;
		BGSEquipSlot* const* it = ParentSlotA.begin();
		BGSEquipSlot* const* itEnd = ParentSlotA.end();
		for (; it != itEnd; ++it) {
			eResult = (*it)->BGSEquipSlot_ForEachSlot(parent, arFunctor);
			if (eResult != BSContainer::kContinue)
				break;
		}
		return eResult;
	}
	return (BSContainer::ForEachResult)arFunctor.lambda_ea74cc97_op_call(this);
}
}   // namespace f4m_141048580

// @f4 0x1410487e0
// BGSInventoryItem::ForEachStack<<lambda_50067714015d3baec1dc0fb693f381d2> >   bgsinventoryitem.h:265
namespace f4m_1410487f0 {
struct Target_1410487f0 {
    void* pad;
    void* key;                  // 0x08
};

struct Object_1410487f0;

struct Item_1410487f0;
struct Item_1410487f0 {
    uint8_t pad0[0x10];
    Item_1410487f0* next;       // 0x10
    Object_1410487f0* object;   // 0x18
    int32_t count;              // 0x20
    uint16_t bit0 : 1;
    uint16_t bit1 : 1;
    uint16_t bit2 : 1;
    uint16_t bit3 : 1;

    bool IsBit3() const { return bit3; }
};

struct Owner_1410487f0 {
    uint8_t pad[0x118];
    uint8_t list[8];            // 0x118
};

extern float DAT_142c48d68;

void* ExtraDataList_GetInstanceData(Object_1410487f0* object);
float ExtraDataList_GetCurrentCharge(Object_1410487f0* object);
void BSTArray_Add_3(void* list, Target_1410487f0* target);

struct Visitor_1410487f0 {
    Target_1410487f0* target;   // 0x00
    float* threshold;           // 0x08
    int32_t* total;             // 0x10
    Owner_1410487f0* owner;     // 0x18

    int Visit(Item_1410487f0* item)
    {
        void* key = target->key;
        if (ExtraDataList_GetInstanceData(item->object) == key) {
            float value;
            if (!(0.0f >= *threshold)) {
                value = ExtraDataList_GetCurrentCharge(item->object);
                if (!(value > 0.0f))
                    goto add;
            } else {
                value = DAT_142c48d68;
            }
            if (value >= *threshold) {
add:
                *total += item->count;
            }
            if (item->IsBit3())
                BSTArray_Add_3(owner->list, target);
        }
        return 1;
    }
};

struct List_1410487f0 {
    void* pad;
    Item_1410487f0* head;       // 0x08

    int BGSInventoryItem_ForEachStack(Visitor_1410487f0* v);
};

int List_1410487f0::BGSInventoryItem_ForEachStack(Visitor_1410487f0* v)
{
    int result = 1;
    Item_1410487f0* item = head;
    do {
        if (!item)
            break;
        result = v->Visit(item);
        item = item->next;
    } while (result == 1);
    return result;
}
}   // namespace f4m_1410487f0

// @f4 0x141048bf0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:342
namespace f4m_141048c00 {
// A 16-byte key.
struct PairKey {
    uint64_t first;
    uint64_t second;

    bool operator==(const PairKey& other) const { return first == other.first && second == other.second; }
};

struct PairEntry {
    PairKey key;
    PairEntry* next;
};

struct PairMap {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    PairEntry* sentinel;
};

struct PairValue;
void BGSObjectInstance_op_assign(PairValue* value, PairEntry* entry);

// Looks key up in the hash map's entries and copies the found value out.  src: modding community (BSTHashMap::find)
bool BSTScatterTableKernel_GetAt(PairMap* map, PairEntry* entries, uint32_t hash, const PairKey* key, PairValue* value) {
    PairEntry* found = 0;
    if (entries) {
        PairEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (*key == entry->key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != 0;
    if (result) {
        BGSObjectInstance_op_assign(value, found);
    }
    return result;
}
}   // namespace f4m_141048c00

// @f4 0x141048c70
// IsInArray<TESForm *,ArrayEqualFunctor<TESForm *,BGSObjectInstance>,BSTArrayHeapAllocator,BGSObjectInstance>   bstarrayalg.h:305
namespace f4m_141048c80 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141048c80

// @f4 0x141048cd0
// IsInArray<TESForm *,BSTArrayHeapAllocator,BGSObjectInstance>   bstarrayalg.h:310
namespace f4m_141048ce0 {
struct Item;

// BSTArray<Item*>.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool IsInArray_2(Item* const& item) const;
};

// Returns whether the array holds the item.
bool ItemArray::IsInArray_2(Item* const& item) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<Item**>(data)[i] == item)
            index = i;
    }
    return index != -1;
}
}   // namespace f4m_141048ce0

// @f4 0x141048d30
// IsInArray<CombatEquippedItem,FindEquippedItemFunctor2,BSTArrayHeapAllocator,BGSObjectInstance>   bstarrayalg.h:305
namespace f4m_141048d40 {
int Find_f(void* self, void* arg0, int arg1, void* arg2);

bool IsInArray_3(void* self, void* arg0, void* arg2)
{
    return Find_f(self, arg0, 0, arg2) != -1;
}
}   // namespace f4m_141048d40

// @f4 0x141048d50
// IsInArray<CombatEquippedItem,FindEquippedItemFunctor,BSTArrayHeapAllocator,CombatInventoryItem *>   bstarrayalg.h:305
namespace f4m_141048d60 {
bool IsInArray_4(const void* arr, const uint64_t* key)
{
    const uint8_t* base = static_cast<const uint8_t*>(arr);
    uint32_t size = *reinterpret_cast<const uint32_t*>(base + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(base) + i * 16ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 0x0) == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_141048d60

// @f4 0x141048db0
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:962
namespace f4m_141048dc0 {
// The game's process-wide heap, and the state word of its guard.  src: reasoned name
// (the same pair every operator delete path in this unit uses).
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* owner, int32_t* lockState);
void MemoryManager_Deallocate(void* manager, void* block, bool unaligned);

extern "C" long _InterlockedDecrement(long volatile* value);

// An engine object with a reference count behind its vtable; the first virtual
// slot destroys it.  src: reasoned name (the increment/decrement sites agree)
class RefCounted {
public:
    virtual void Destroy(int dispose);   // +0x00
    volatile long refCount;              // +0x08

    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }
};

// One slot of the table's backing store: a key, the reference-counted object the
// slot reports to, and a payload pointer.  src: reasoned name
struct TableEntry {
    uint64_t key;          // +0x00
    RefCounted* owner;     // +0x08
    void* payload;         // +0x10
};

// A hash table that keeps its slots in one heap block.  src: reasoned name
// (bucket count at +0x04, slots at +0x20, as the neighbouring lookups read them)
class EntryTable {
public:
    uint32_t unk00;    // +0x00
    uint32_t count;    // +0x04
    uint32_t unk08;    // +0x08
    uint32_t unk0C;    // +0x0C
    uint32_t unk10;    // +0x10
    uint32_t unk14;    // +0x14
    uint32_t unk18;    // +0x18
    uint32_t unk1C;    // +0x1C
    TableEntry* entries;   // +0x20

    void BSTScatterTableBase_KillTable(void (*visitor)(TableEntry*, uint64_t*), bool freeStorage);
};

// Visits every occupied slot, drops its reference, and optionally frees the
// backing store.
void EntryTable::BSTScatterTableBase_KillTable(void (*visitor)(TableEntry*, uint64_t*), bool freeStorage)
{
    TableEntry* entry = this->entries;
    if (entry) {
        uint32_t remaining = this->count;
        while (remaining--) {
            if (entry->payload) {
                visitor(entry, &entry->key);
                entry->payload = 0;
                if (entry->owner) {
                    entry->owner->Release();
                }
            }
            ++entry;
        }
        if (freeStorage) {
            TableEntry* block = this->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, block, false);
            this->count = 0;
            this->entries = 0;
        }
    } else {
        this->count = 0;
    }
    this->unk08 = this->count;
    this->unk0C = this->count;
}
}   // namespace f4m_141048dc0

// @f4 0x141048e90
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:962
namespace f4m_141048ea0 {
// addr: 0x141048ea0
// src: public symbol name, PC_PDB_2019 0x141048ea0

struct RefCounted_141048ea0
{
    virtual void Release(int flags) = 0;

    long refCount;                  
    uint64_t unk10;                 
};

struct MapEntry_141048ea0
{
    uint32_t unk00;                 
    uint32_t unk04;                 
    RefCounted_141048ea0* ref;      
    uint64_t unk10;                 
    uint64_t unk18;                 
};

struct HashMap_141048ea0
{
    uint32_t unk00;                 
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
    uint64_t unk18;                 
    MapEntry_141048ea0* buckets;    
};

typedef void (*EntryCallback_141048ea0)(MapEntry_141048ea0* entry, uint64_t* value);

extern "C" {
    extern uint8_t DAT_1438cc980;
    extern int DAT_1438cce00;
    void MemoryManager_UpdateInitState(void* global, int* flag);
    void MemoryManager_Deallocate(void* global, void* block, bool mode);
}

void BSTScatterTableBase_KillTable_2(HashMap_141048ea0* map, EntryCallback_141048ea0 callback, bool freeBuckets)
{
    MapEntry_141048ea0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk18 != 0) {
                    callback(entry, &entry->unk10);
                    RefCounted_141048ea0* ref = entry->ref;
                    entry->unk18 = 0;
                    if (ref != 0) {
                        if (_InterlockedDecrement(&ref->refCount) == 0)
                            ref->Release(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_141048ea0

// @f4 0x141048f70
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::Load<CombatInventoryItem>   combatobject.h:47
namespace f4m_141048f80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load(void* apThis);

void CombatObjectT_Load_2(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_141048f80

// @f4 0x141048fb0
// QuickSort<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_141048fc0 {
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
}   // namespace f4m_141048fc0

// @f4 0x141049030
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:438
namespace f4m_141049040 {
struct ObjInst_141049040 { void* obj; void* data; };
extern "C" void BGSObjectInstance_ctor(ObjInst_141049040* dst, const ObjInst_141049040* src);
struct ScatterEntry_141049040;
struct ScatterTable_141049040;

extern "C" {
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141049040* dst, ScatterEntry_141049040* next, const ObjInst_141049040* key, const uint32_t* value);
}
extern ScatterEntry_141049040* BSTScatterTableKernel_GetNewEntry(ScatterTable_141049040* table, ScatterEntry_141049040* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry_141049040 {
    ObjInst_141049040 key;
    uint32_t value;
    ScatterEntry_141049040* next;

    __forceinline ScatterEntry_141049040(ScatterEntry_141049040* nextEntry, const ObjInst_141049040& newKey, const uint32_t& newValue) {
        BGSObjectInstance_ctor(&key, &newKey); value = newValue; next = nextEntry;
    }
};

struct ScatterTable_141049040 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141049040* sentinel;

    bool SetAt(ScatterEntry_141049040* entries, uint32_t hash, const ObjInst_141049040* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141049040
bool ScatterTable_141049040::SetAt(ScatterEntry_141049040* entries, uint32_t hash, const ObjInst_141049040* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141049040* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141049040(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141049040* cur = entry;
            do {
                if (key->obj == cur->key.obj && key->data == cur->key.data) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141049040* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, &entry->key, 16, 0);
                    ScatterEntry_141049040* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141049040), entry, sizeof(ScatterEntry_141049040));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141049040

// @f4 0x1410491a0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:438
namespace f4m_1410491b0 {
struct ObjInst_1410491b0 { void* obj; void* data; };
struct ScatterEntry_1410491b0;
struct ScatterTable_1410491b0;

extern "C" {
void BGSObjectInstance_ctor(ObjInst_1410491b0* dst, const ObjInst_1410491b0* src);
}
extern ScatterEntry_1410491b0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_1410491b0* table, ScatterEntry_1410491b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry_1410491b0 {
    ObjInst_1410491b0 key;
    ScatterEntry_1410491b0* next;

    __forceinline ScatterEntry_1410491b0(ScatterEntry_1410491b0* nextEntry, const ObjInst_1410491b0& newKey) {
        BGSObjectInstance_ctor(&key, &newKey); next = nextEntry;
    }
};

struct ScatterTable_1410491b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1410491b0* sentinel;

    bool SetAt(ScatterEntry_1410491b0* entries, uint32_t hash, const ObjInst_1410491b0* key, const ObjInst_1410491b0* unusedVal);
};

// src: PC_PDB_2019 0x1410491b0
bool ScatterTable_1410491b0::SetAt(ScatterEntry_1410491b0* entries, uint32_t hash, const ObjInst_1410491b0* key, const ObjInst_1410491b0* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_1410491b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1410491b0(sentinel, *key);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1410491b0* cur = entry;
            do {
                if (key->obj == cur->key.obj && key->data == cur->key.data) {
                    
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1410491b0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, &entry->key, 16, 0);
                    ScatterEntry_1410491b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1410491b0(entry->next, *key);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1410491b0), entry, sizeof(ScatterEntry_1410491b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1410491b0(sentinel, *key);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1410491b0

// @f4 0x141049300
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1058
namespace f4m_141049310 {
struct PairKey
{
    uint64_t first;
    uint64_t second;
};

struct PairEntry
{
    PairKey key;
    uint32_t value;
    PairEntry* next;
};

struct PairTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    PairEntry* sentinel;
    void* allocator;
    PairEntry* entries;

    void BSTScatterTableBase_SetAtImpl(const PairKey& key, const uint32_t& value, bool* inserted);
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* data, uint32_t bytes, uint32_t seed);
bool BSTScatterTableKernel_SetAt(PairTable* table, PairEntry* entries, uint32_t hash,
                   const PairKey& key, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash(PairTable* table);

void PairTable::BSTScatterTableBase_SetAtImpl(const PairKey& key, const uint32_t& value, bool* inserted)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC(&computedHash, &key, sizeof(key), 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, value, inserted))
        BSTScatterTableBase_Rehash(this);
}
}   // namespace f4m_141049310

// @f4 0x141049390
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1058
namespace f4m_1410493a0 {
struct Table_1410493a0
{
    uint8_t pad[0x20];
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, void* key, uint32_t seed, uint32_t flags);
bool BSTScatterTableKernel_SetAt_2(Table_1410493a0* self, void* entries, uint32_t hash, void* key, void* a, void* b);
void BSTScatterTableBase_Rehash_2(Table_1410493a0* self);

void BSTScatterTableBase_SetAtImpl_2(Table_1410493a0* self, void* key, void* a, void* b)
{
    uint32_t tmp;
    BSCRC32_GenerateCRC(&tmp, key, 0x10, 0);
    uint32_t hash = tmp;
    bool done = BSTScatterTableKernel_SetAt_2(self, self->entries, hash, key, a, b);
    while (!done) {
        BSTScatterTableBase_Rehash_2(self);
        done = BSTScatterTableKernel_SetAt_2(self, self->entries, hash, key, a, b);
    }
}
}   // namespace f4m_1410493a0

// @f4 0x141049420
// SortEquipmentItems<CalculateCurrentEquipmentScoreFunctor>   combatinventory.cpp:1155
namespace f4m_141049430 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class CombatInventoryItem;

class CombatInventory
{
public:
    float CalculateCurrentEquipmentScore(CombatInventoryItem* apItem) const;
};

struct CalculateCurrentEquipmentScoreFunctor
{
    CombatInventory* pInventory;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data_() const { return static_cast<T*>(this->data); }
};

class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

class CombatSortedInventoryItemArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void InsertItem(CombatInventoryItem* apItem, uint32_t aIndex, float afScore);
    uint32_t pad1c;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t a, uint32_t b, uint32_t itemSize);

template <class F>
void SortEquipmentItems(const BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>& arItemArray, CombatSortedInventoryItemArray& arSortedArray, const F& arFunctor);

// src: PC_PDB_2019 0x141049430
template <>
void SortEquipmentItems<CalculateCurrentEquipmentScoreFunctor>(const BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>& arItemArray, CombatSortedInventoryItemArray& arSortedArray, const CalculateCurrentEquipmentScoreFunctor& arFunctor)
{
    if (arItemArray.size == 0)
        return;
    if (arSortedArray.BSScrapArrayAllocator::data)
        arSortedArray.BSTArrayBase::size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arSortedArray);
    BSTArrayBase_SetAllocSize(&arSortedArray, allocator, arSortedArray.capacity, arItemArray.size, 16);
    for (uint32_t i = 0; i < arItemArray.size; ++i)
    {
        NiPointer<CombatInventoryItem>* items = arItemArray.data_();
        float score = arFunctor.pInventory->CalculateCurrentEquipmentScore(items[i]);
        if (score > 0.0f)
            arSortedArray.InsertItem(items[i], i, score);
    }
}
}   // namespace f4m_141049430

// @f4 0x1410494f0
// SortEquipmentItems<CalculateDesiredEquipmentScoreFunctor>   combatinventory.cpp:1155
namespace f4m_141049500 {
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class CombatInventoryItem;

class CombatInventory
{
public:
    float CalculateDesiredEquipmentScore(CombatInventoryItem* apItem) const;
};

struct CalculateDesiredEquipmentScoreFunctor
{
    CombatInventory* pInventory;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data_() const { return static_cast<T*>(this->data); }
};

class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

class CombatSortedInventoryItemArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void InsertItem(CombatInventoryItem* apItem, uint32_t aIndex, float afScore);
    uint32_t pad1c;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t a, uint32_t b, uint32_t itemSize);

template <class F>
void SortEquipmentItems(const BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>& arItemArray, CombatSortedInventoryItemArray& arSortedArray, const F& arFunctor);

// src: PC_PDB_2019 0x141049500
template <>
void SortEquipmentItems<CalculateDesiredEquipmentScoreFunctor>(const BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>& arItemArray, CombatSortedInventoryItemArray& arSortedArray, const CalculateDesiredEquipmentScoreFunctor& arFunctor)
{
    if (arItemArray.size == 0)
        return;
    if (arSortedArray.BSScrapArrayAllocator::data)
        arSortedArray.BSTArrayBase::size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arSortedArray);
    BSTArrayBase_SetAllocSize(&arSortedArray, allocator, arSortedArray.capacity, arItemArray.size, 16);
    for (uint32_t i = 0; i < arItemArray.size; ++i)
    {
        NiPointer<CombatInventoryItem>* items = arItemArray.data_();
        float score = arFunctor.pInventory->CalculateDesiredEquipmentScore(items[i]);
        if (score > 0.0f)
            arSortedArray.InsertItem(items[i], i, score);
    }
}
}   // namespace f4m_141049500

// @f4 0x1410495c0
// SortedInsert<BSTTuple<float,CombatInventoryItem *>,int (__cdecl*)(BSTTuple<float,CombatInventoryItem *> const &,BSTTuple<float,CombatInventoryItem *> const &),BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_1410495d0 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FindFirstGreaterEqualSorted_2(const SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_f(SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_2(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_1410495d0

// @f4 0x141049600
// SortedInsert<BSTTuple<float,CombatInventoryItem *>,TupleUtils::FirstObjectSortingFunctor<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048> >   bstarrayalg.inl:336
namespace f4m_141049610 {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert_2(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_2(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert_2(entries, index, entry);
    return index;
}
}   // namespace f4m_141049610

// @f4 0x141049640
// SortedInsert<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_141049650 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FindFirstGreaterEqualSorted_3(const SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare);
extern void BSTArray_Insert_3(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_3(SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_3(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert_3(entries, index, entry);
    return index;
}
}   // namespace f4m_141049650

// @f4 0x141049680
// BSScrapArray<CombatInventoryItem *>::BSScrapArray<CombatInventoryItem *>   bsscraparray.inl:35
namespace f4m_141049690 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSScrapArray_ctor(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_141049690

// @f4 0x1410496f0
// BSScrapArray<BSTTuple<float,CombatInventoryItem *> >::BSScrapArray<BSTTuple<float,CombatInventoryItem *> >   bsscraparray.inl:23
namespace f4m_141049700 {
struct InitializedOwner141049700 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141049700* BSScrapArray_ctor_2(InitializedOwner141049700* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141049700

// @f4 0x141049720
// BSScrapArray<CombatInventoryResourceManager::ActorValueEntry>::BSScrapArray<CombatInventoryResourceManager::ActorValueEntry>   bsscraparray.inl:23
namespace f4m_141049730 {
struct InitializedOwner141049730 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141049730* BSScrapArray_ctor_3(InitializedOwner141049730* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141049730

// @f4 0x141049750
// BSTArray<CombatInventoryItem *,BSScrapArrayAllocator>::BSTArray<CombatInventoryItem *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141049760 {
class CombatInventoryItem;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<CombatInventoryItem*, BSScrapArrayAllocator>
class CombatInventoryItemPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    CombatInventoryItemPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
CombatInventoryItemPtrScrapBSTArray* CombatInventoryItemPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(CombatInventoryItem*));
    return this;
}
}   // namespace f4m_141049760

// @f4 0x1410497c0
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048> >::BSTArray<BSTTuple<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048> >   bstarray.inl:43
namespace f4m_1410497d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x808.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x804];
    Member member;

    Holder* BSTArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_1410497d0

// @f4 0x1410497f0
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSScrapArrayAllocator>::BSTArray<BSTTuple<float,CombatInventoryItem *>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141049800 {
struct InitializedOwner141049800 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141049800* BSTArray_ctor_2(InitializedOwner141049800* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141049800

// @f4 0x141049820
// BSTArray<CombatInventoryResourceManager::ActorValueEntry,BSScrapArrayAllocator>::BSTArray<CombatInventoryResourceManager::ActorValueEntry,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_141049830 {
struct InitializedOwner141049830 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141049830* BSTArray_ctor_3(InitializedOwner141049830* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141049830

// @f4 0x141049850
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141049860 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_4(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141049860

// @f4 0x1410498b0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1410498c0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_5(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1410498c0

// @f4 0x1410498d0
// BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>::BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1410498e0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_6: construct the array allocator and base, then return it.
void* BSTArray_ctor_6(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410498e0

// @f4 0x141049970
// BSTDefaultScatterTable<BGSObjectInstance,unsigned int>::BSTDefaultScatterTable<BGSObjectInstance,unsigned int>   bstscattertable.h:1679
namespace f4m_141049980 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141049980

// @f4 0x1410499b0
// BSTHashMap<BGSObjectInstance,unsigned int,BSTDefaultScatterTable>::BSTHashMap<BGSObjectInstance,unsigned int,BSTDefaultScatterTable>   bsthashmap.h:457
namespace f4m_1410499c0 {
// Scatter table bookkeeping (BSTScatterTable layout, public modding-community facts).
struct EntryTable
{
    uint32_t pad;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
};

// Object holding one scatter table after its vtable.
struct TableOwner
{
    void* vtable;
    EntryTable table;  // 0x08
};

// Visitor that adds every entry it is shown to target.
struct CopyInto
{
    TableOwner* target;
};

void BSTScatterTableBase_ctor(EntryTable* table, uint32_t count);
void BSTScatterTableBase_ForEachImpl_2(const EntryTable* table, CopyInto* visitor);

// Copy assignment: makes room for other's entries, then inserts each of them.
TableOwner* BSTHashMap_ctor(TableOwner* owner, const TableOwner* other)
{
    const EntryTable* source = &other->table;
    BSTScatterTableBase_ctor(&owner->table, source->capacity - source->freeCount);
    CopyInto visitor = { owner };
    BSTScatterTableBase_ForEachImpl_2(source, &visitor);
    return owner;
}
}   // namespace f4m_1410499c0

// @f4 0x141049a10
// BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance,unsigned int,BSTDefaultScatterTable<BGSObjectInstance,unsigned int> > >::BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance,unsigned int,BSTDefaultScat   bsthashmap.inl:16
namespace f4m_141049a20 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl_2(void* detail, Context* context);

Object* BSTHashMapBase_ctor(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    BSTScatterTableBase_ctor(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl_2(detail, &context);
    return object;
}
}   // namespace f4m_141049a20

// @f4 0x141049a70
// BSTScatterTable<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<BGSObjectInstance,unsigned int,BSTScatt   bstscattertable.h:1593
namespace f4m_141049a80 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141049a80

// @f4 0x141049ad0
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1012
namespace f4m_141049ae0 {
class BGSObjectInstance
{
public:
    void* pForm;
    void* pInstanceData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    uint32_t uiPad14;
    BSTScatterTableEntry* pNext;
};

extern uint32_t DAT_1437b88ac;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apInitFence);
extern void* MemoryManager_Allocate(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

inline void* AllocateMemory(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint8_t ucPad;

    Entry* Allocate(uint32_t auiSize)
    {
        return static_cast<Entry*>(AllocateMemory(static_cast<size_t>(auiSize) * sizeof(Entry)));
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;

    static uint32_t NextPowerOfTwo(uint32_t auiSize)
    {
        if (auiSize)
        {
            uint32_t uiPower = 1;
            uint32_t uiShift = 31;
            while (uiPower < auiSize && uiShift--)
            {
                uiPower <<= 1;
            }
            return uiPower;
        }
        return 0;
    }

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t uiCap = NextPowerOfTwo(auiSize);
        uiSize = uiCap;
        uiFreeCount = uiCap;
        uiFreeOffset = uiCap;
        pSentinel = reinterpret_cast<entry_type*>(&DAT_1437b88ac);
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    BSTScatterTableBase(uint32_t auiSize);

    entry_type* pTable;
};

typedef BSTScatterTableTraits<
    BGSObjectInstance,
    unsigned int,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8>
    ObjectInstanceTableTraits;

// src: PC_PDB_2019 0x141049ae0
template <>
BSTScatterTableBase<ObjectInstanceTableTraits>::BSTScatterTableBase(unsigned int auiSize)
    : BSTScatterTableKernel<ObjectInstanceTableTraits>(auiSize),
      pTable(auiSize ? Allocate(uiSize) : 0)
{
    if (auiSize && pTable)
    {
        uint32_t uiCount = uiSize;
        entry_type* pEntry = pTable;
        while (uiCount--)
        {
            pEntry->pNext = 0;
            ++pEntry;
        }
    }
}
}   // namespace f4m_141049ae0

// @f4 0x141049c00
// BSTScatterTableDefaultKVStorage<BGSObjectInstance,unsigned int>::BSTScatterTableDefaultKVStorage<BGSObjectInstance,unsigned int>   bstscattertable.h:1611
namespace f4m_141049c10 {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

void BGSObjectInstance_ctor();

Object* BSTScatterTableDefaultKVStorage_ctor(Object* apThis, void*, Arg2* apArg2)
{
	BGSObjectInstance_ctor();
	apThis->u10 = apArg2->u0;
	return apThis;
}
}   // namespace f4m_141049c10

// @f4 0x141049c30
// BSTScatterTableEntry<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141049c40 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

void BGSObjectInstance_ctor(Object*, unsigned __int64);

Object* BSTScatterTableEntry_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3)
{
	BGSObjectInstance_ctor(apThis, auiArg2);
	apThis->u10 = apArg3->u0;
	apThis->u18 = auiArg1;
	return apThis;
}
}   // namespace f4m_141049c40

// @f4 0x141049c70
// BSTScatterTableEntry<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy>::BSTScatterTableEntry<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy>   bstscattertable.h:70
namespace f4m_141049c80 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void BGSObjectInstance_ctor(Object*, unsigned __int64);

Object* BSTScatterTableEntry_ctor_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	BGSObjectInstance_ctor(apThis, auiArg2);
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_141049c80

// @f4 0x141049d90
// BSTSetKeyValuePolicy<BGSObjectInstance,BGSObjectInstance>::BSTSetKeyValuePolicy<BGSObjectInstance,BGSObjectInstance>   bstset.h:29
namespace f4m_141049da0 {
void BGSObjectInstance_ctor(void* apThis);

void* BSTSetKeyValuePolicy_ctor(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141049da0

// @f4 0x141049db0
// BSTSmallArray<BSTTuple<float,CombatInventoryItem *>,128>::BSTSmallArray<BSTTuple<float,CombatInventoryItem *>,128>   bstsmallarray.inl:129
namespace f4m_141049dc0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x808.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x804];
    Member member;

    Holder* BSTSmallArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTSmallArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_141049dc0

// @f4 0x141049f40
// CombatInventoryItemDataMap::CombatInventoryItemDataMap
namespace f4m_141049f50 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl_2(void* detail, Context* context);

Object* CombatInventoryItemDataMap_ctor(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    BSTScatterTableBase_ctor(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl_2(detail, &context);
    return object;
}
}   // namespace f4m_141049f50

// @f4 0x141049fd0
// CombatSortedInventoryItemArray::CombatSortedInventoryItemArray
namespace f4m_141049fe0 {
struct InitializedOwner141049fe0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141049fe0* CombatSortedInventoryItemArray_ctor(InitializedOwner141049fe0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141049fe0

// @f4 0x14104a020
// BSScrapArray<CombatInventoryItem *>::~BSScrapArray<CombatInventoryItem *>
namespace f4m_14104a030 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14104a030

// @f4 0x14104a050
// BSScrapArray<BSTTuple<float,CombatInventoryItem *> >::~BSScrapArray<BSTTuple<float,CombatInventoryItem *> >
namespace f4m_14104a060 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14104a060

// @f4 0x14104a080
// BSScrapArray<CombatInventoryResourceManager::ActorValueEntry>::~BSScrapArray<CombatInventoryResourceManager::ActorValueEntry>
namespace f4m_14104a090 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14104a090

// @f4 0x14104a0b0
// BSTArray<CombatInventoryItem *,BSScrapArrayAllocator>::~BSTArray<CombatInventoryItem *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14104a0c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14104a0c0

// @f4 0x14104a0e0
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048> >::~BSTArray<BSTTuple<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048> >   bstarray.inl:155
namespace f4m_14104a0f0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x7f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor_5(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_14104a0f0

// @f4 0x14104a120
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<float,CombatInventoryItem *>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14104a130 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_6();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_6()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14104a130

// @f4 0x14104a150
// BSTArray<CombatInventoryResourceManager::ActorValueEntry,BSScrapArrayAllocator>::~BSTArray<CombatInventoryResourceManager::ActorValueEntry,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14104a160 {
// src: RTTI (class key, via BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;    // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// A BSTArray on the scrap heap: the allocator block, then the element count.
class ScrapHeapArray
{
public:
    void BSTArray_dtor_7();

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void ScrapHeapArray::BSTArray_dtor_7()
{
    if (allocator.data) {
        BSScrapArrayAllocator_Deallocate(&allocator);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_14104a160

// @f4 0x14104a180
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14104a190 {
struct RefBase_14104a190 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_14104a190 { RefBase_14104a190* obj; };

struct ScrapArr_14104a190 {
    Elem_14104a190* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_14104a190::BSTArray_dtor_2() {
    Elem_14104a190* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_14104a190

// @f4 0x14104a1f0
// BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>::~BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14104a200 {
struct RefBase_14104a200 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_14104a200 { RefBase_14104a200* obj; uint64_t unk08; };

struct ScrapArr_14104a200 {
    Elem_14104a200* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_3();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_14104a200::BSTArray_dtor_3() {
    Elem_14104a200* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_14104a200

// @f4 0x14104a2e0
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1024
namespace f4m_14104a2f0 {
// src: PC_PDB_2019 0x14104a2f0
// BSTScatterTableBase<...BGSObjectInstance -> unsigned int map...>::~BSTScatterTableBase (Game/AI/Combat/CombatInventory.cpp):
// runs the no-op functor and releases the instance data of every used entry, then frees the entry table.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage (cbuffer)
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// src: PC_PDB_2019 (TBO_InstanceData, reduced: BSIntrusiveRefCounted with a virtual destructor)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance, reduced)
class BGSObjectInstance
{
public:
    void* pObject;                      // 00
    TBO_InstanceData* pInstanceData;    // 08
};

struct BGSObjectInstanceCountEntry
{
    BGSObjectInstance key;                // 00
    unsigned int value;                   // 10
    BGSObjectInstanceCountEntry* pNext;   // 18
};

// BSTScatterTableKernel<...>::NoOpFunctor
void BSTScatterTableKernel_NoOpFunctor(BGSObjectInstanceCountEntry* apEntry, unsigned int* apValue);

struct BGSObjectInstanceCountMapTraits {};
struct BGSObjectInstanceCountMapHashPolicy {};

class BGSObjectInstanceCountMapBase : BGSObjectInstanceCountMapTraits, BGSObjectInstanceCountMapHashPolicy
{
public:
    ~BGSObjectInstanceCountMapBase();

    uint32_t uiSize;                        // 04
    uint32_t uiFree;                        // 08
    uint32_t uiLastFree;                    // 0C
    BGSObjectInstanceCountEntry* pSentinel;   // 10
    uint64_t uiAllocatorSize;               // 18
    BGSObjectInstanceCountEntry* pTable;      // 20
};

BGSObjectInstanceCountMapBase::~BGSObjectInstanceCountMapBase()
{
    if (pTable)
    {
        BGSObjectInstanceCountEntry* pEntry = pTable;
        for (uint32_t i = uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(pEntry, &pEntry->value);
                TBO_InstanceData* pData = pEntry->key.pInstanceData;
                pEntry->pNext = 0;
                if (pData && !_InterlockedDecrement(&pData->uiRefCount))
                    delete pData;
            }
            ++pEntry;
        }
        pEntry = pTable;
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
        uiLastFree = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
}   // namespace f4m_14104a2f0

// @f4 0x14104a3c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1024
namespace f4m_14104a3d0 {
// src: PC_PDB_2019 0x14104a3d0
// BSTScatterTableBase<...BGSObjectInstance set...>::~BSTScatterTableBase (Game/AI/Combat/CombatInventory.cpp):
// runs the no-op functor and releases the instance data of every used entry, then frees the entry table.

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage (cbuffer)
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// src: PC_PDB_2019 (TBO_InstanceData, reduced: BSIntrusiveRefCounted with a virtual destructor)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BGSObjectInstance, reduced)
class BGSObjectInstance
{
public:
    void* pObject;                      // 00
    TBO_InstanceData* pInstanceData;    // 08
};

struct BGSObjectInstanceSetEntry
{
    BGSObjectInstance value;            // 00
    BGSObjectInstanceSetEntry* pNext;   // 10
};

// BSTScatterTableKernel<...>::NoOpFunctor
void BSTScatterTableKernel_NoOpFunctor_2(BGSObjectInstanceSetEntry* apEntry, BGSObjectInstanceSetEntry* apValue);

struct BGSObjectInstanceSetTraits {};
struct BGSObjectInstanceSetHashPolicy {};

class BGSObjectInstanceSetBase : BGSObjectInstanceSetTraits, BGSObjectInstanceSetHashPolicy
{
public:
    ~BGSObjectInstanceSetBase();

    uint32_t uiSize;                        // 04
    uint32_t uiFree;                        // 08
    uint32_t uiLastFree;                    // 0C
    BGSObjectInstanceSetEntry* pSentinel;   // 10
    uint64_t uiAllocatorSize;               // 18
    BGSObjectInstanceSetEntry* pTable;      // 20
};

BGSObjectInstanceSetBase::~BGSObjectInstanceSetBase()
{
    BGSObjectInstanceSetEntry* pEntry = pTable;
    if (pEntry)
    {
        for (uint32_t i = uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_2(pEntry, pEntry);
                TBO_InstanceData* pData = pEntry->value.pInstanceData;
                pEntry->pNext = 0;
                if (pData && !_InterlockedDecrement(&pData->uiRefCount))
                    delete pData;
            }
            ++pEntry;
        }
        pEntry = pTable;
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
        uiLastFree = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
}   // namespace f4m_14104a3d0

// @f4 0x14104a5b0
// BSTSmallArray<BSTTuple<float,CombatInventoryItem *>,128>::~BSTSmallArray<BSTTuple<float,CombatInventoryItem *>,128>
namespace f4m_14104a5c0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x7f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_14104a5c0

// @f4 0x14104a670
// CombatInventoryResourceManager::~CombatInventoryResourceManager
namespace f4m_14104a680 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void CombatInventoryResourceManager_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::CombatInventoryResourceManager_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14104a680

// @f4 0x14104a6a0
// CombatMagicItemData::~CombatMagicItemData
namespace f4m_14104a6b0 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long refCount; // 0x08
};

struct Reference_14104a6b0
{
    uint8_t           unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

// A counted pointer to a reference.
struct ReferencePtr_14104a6b0
{
    ~ReferencePtr_14104a6b0()
    {
        if (reference)
        {
            BSHandleRefObject* counted = &reference->handleRef;
            if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
            {
                counted->DeleteThis();
            }
        }
    }

    Reference_14104a6b0* reference;
};

// src: RTTI
class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor() {}

    uint8_t unk08[0x18];
};

struct Functor_14104a6b0 : MagicItemTraversalFunctor
{
    void CombatMagicItemData_dtor();

    ReferencePtr_14104a6b0 first;  // 0x20
    ReferencePtr_14104a6b0 second; // 0x28
};

// Destructor: releases both references, then runs the base destructor.
void Functor_14104a6b0::CombatMagicItemData_dtor()
{
    second.~ReferencePtr_14104a6b0();
    first.~ReferencePtr_14104a6b0();
    this->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
}
}   // namespace f4m_14104a6b0

// @f4 0x14104a720
// CombatSortedInventoryItemArray::~CombatSortedInventoryItemArray
namespace f4m_14104a730 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void CombatSortedInventoryItemArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::CombatSortedInventoryItemArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14104a730

// @f4 0x14104a780
// NiPointer<CombatInventoryItem>::operator=   nismartpointer.h:155
namespace f4m_14104a790 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14104a790

// @f4 0x14104a970
// BSTHashMapBase<BSTHashMapTraits<BGSObjectInstance,unsigned int,BSTDefaultScatterTable<BGSObjectInstance,unsigned int> > >::CopyKV<BSTHashMapTraits<BGSObjectInstance,unsigned int,BSTDefaultScatterTable   bsthashmap.h:435
namespace f4m_14104a980 {
struct Target14104a980 {
    void* vftable;  // 00
    char data[1];   // 08
};
void BSTScatterTableBase_SetAtImpl_3(void* data, void* item);

// Visitor functor holding the target; forwards each item to the target's data and continues.
struct Visitor14104a980 {
    Target14104a980* target;

    int32_t BSTHashMapBase_CopyKV_op_call(void* item);
};

int32_t Visitor14104a980::BSTHashMapBase_CopyKV_op_call(void* item)
{
    BSTScatterTableBase_SetAtImpl_3(target->data, item);
    return 1;
}
}   // namespace f4m_14104a980

// @f4 0x14104a9b0
// ForEachFunctorAdapter<SpellItem &,Actor::ForEachSpellVisitor,<lambda_74d47e067d27bfae8c7df29fba23a31e> >::operator()   combatinventory.cpp:358
namespace f4m_14104a9c0 {
struct Counted_14104a9c0 {
    virtual void* Delete(uint32_t flags);
    long refCount;
};

struct Handle_14104a9c0 {
    void* object;
    Counted_14104a9c0* counted;
};

void BGSObjectInstance_ctor_2(Handle_14104a9c0* out, void* item, uint32_t flag);
void CombatInventory_AddItem(void* target, Handle_14104a9c0* handle);

struct Adapter_14104a9c0 {
    void* vtable;
    void* target;

    int ForEachFunctorAdapter_op_call(void* item);
};

int Adapter_14104a9c0::ForEachFunctorAdapter_op_call(void* item)
{
    Handle_14104a9c0 handle;
    BGSObjectInstance_ctor_2(&handle, item, 0);
    CombatInventory_AddItem(target, &handle);
    Counted_14104a9c0* c = handle.counted;
    if (c) {
        if (_InterlockedDecrement(&c->refCount) == 0)
            c->Delete(1);
    }
    return 1;
}
}   // namespace f4m_14104a9c0

// @f4 0x14104aa00
// ForEachFunctorAdapter<SpellItem &,Actor::ForEachSpellVisitor,<lambda_7f2e9e9062ce8d44ebd94a5be87bcf37> >::operator()   combatinventory.cpp:358
namespace f4m_14104aa10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_7f2e9e90_op_call(void*);

void ForEachFunctorAdapter_op_call_2(Object* apArg1)
{
    lambda_7f2e9e90_op_call(&apArg1->m8);
}
}   // namespace f4m_14104aa10

// @f4 0x14104aa10
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:128
namespace f4m_14104aa20 {
// Always true (a trivial override).
bool BSTScatterTableKernel_AlwaysMatchFunctor_op_call()
{
    return true;
}
}   // namespace f4m_14104aa20

// @f4 0x14104aa20
// CalculateCurrentEquipmentScoreFunctor::operator()   combatinventory.cpp:1261
namespace f4m_14104aa30 {
void CombatInventory_CalculateCurrentEquipmentScore(void*);

void CalculateCurrentEquipmentScoreFunctor_op_call(void* apArg1)
{
    CombatInventory_CalculateCurrentEquipmentScore(*(void**)apArg1);
}
}   // namespace f4m_14104aa30

// @f4 0x14104aa30
// CalculateDesiredEquipmentScoreFunctor::operator()   combatinventory.cpp:1253
namespace f4m_14104aa40 {
void CombatInventory_CalculateDesiredEquipmentScore(void*);

void CalculateDesiredEquipmentScoreFunctor_op_call(void* apArg1)
{
    CombatInventory_CalculateDesiredEquipmentScore(*(void**)apArg1);
}
}   // namespace f4m_14104aa40

// @f4 0x14104aa40
// FindEquippedItemFunctor2::operator()   combatinventory.cpp:444
namespace f4m_14104aa50 {
extern "C" void BGSObjectInstance_ctor(void* out, void* src);

struct RefCounted_14104aa50 {
    void* vtable;
    volatile long refCount;
};

extern "C" bool FindEquippedItemFunctor2_op_call(void* a, void** b, void** c)
{
    void* out[2];
    BGSObjectInstance_ctor(out, reinterpret_cast<uint8_t*>(*b) + 0x10);
    bool result;
    if (c[0] == out[0] && c[1] == out[1]) {
        result = true;
    } else {
        result = false;
    }
    RefCounted_14104aa50* rc = static_cast<RefCounted_14104aa50*>(out[1]);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vt = static_cast<void**>(rc->vtable);
            typedef void (*Fn)(RefCounted_14104aa50*, int);
            reinterpret_cast<Fn>(vt[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_14104aa50

// @f4 0x14104aac0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048> >::`scalar deleting destructor'
namespace f4m_14104aad0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104aad0

// @f4 0x14104ab10
// BSTScatterTableEntry<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14104ab20 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14104ab20 {
    void* vtable;
    void* refObj;
    uint64_t unk10;
    uint64_t unk18;
};

struct RefObj_14104ab20 {
    void** vtable;
    volatile long refCount;
};

extern "C" Cls_14104ab20* BSTScatterTableEntry_scalar_deleting_destructor(Cls_14104ab20* self, uint32_t flags)
{
    self->unk18 = 0;
    RefObj_14104ab20* ref = static_cast<RefObj_14104ab20*>(self->refObj);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*Fn)(void*, int);
            reinterpret_cast<Fn>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14104ab20

// @f4 0x14104ab90
// BSTScatterTableEntry<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_14104aba0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_1407740e0)(void*, int);

struct RefCounted_1407740e0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1407740e0_Struct {
    uint64_t unk00;
    RefCounted_1407740e0* ptr08;
    uint64_t unk10;
};

extern "C" FUN_1407740e0_Struct* BSTScatterTableEntry_scalar_deleting_destructor_2(FUN_1407740e0_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted_1407740e0* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_1407740e0 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1407740e0>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14104aba0

// @f4 0x14104ac10
// ForEachFunctorAdapter<SpellItem &,Actor::ForEachSpellVisitor,<lambda_74d47e067d27bfae8c7df29fba23a31e> >::`scalar deleting destructor'
namespace f4m_14104ac20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d41818[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* ForEachFunctorAdapter_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d41818;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104ac20

// @f4 0x14104ac60
// ForEachFunctorAdapter<SpellItem &,Actor::ForEachSpellVisitor,<lambda_7f2e9e9062ce8d44ebd94a5be87bcf37> >::`scalar deleting destructor'
namespace f4m_14104ac70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d41818[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* ForEachFunctorAdapter_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d41818;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104ac70

// @f4 0x14104acb0
// NiPointer<CombatInventoryItem>::`scalar deleting destructor'
namespace f4m_14104acc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104acc0

// @f4 0x14104ad20
// CombatEquippedItem::`scalar deleting destructor'
namespace f4m_14104ad30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatEquippedItem_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104ad30

// @f4 0x14104ada0
// BSTArray<CombatInventoryItem *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14104adb0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_8(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_14104adb0

// @f4 0x14104ae10
// BSTArray<CombatInventoryItem *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14104ae20 {
struct CombatInventoryItem;  // CombatInventoryItem
class ScrapHeap;

// BSTArray<CombatInventoryItem*, BSScrapArrayAllocator>
struct CombatInventoryItemPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatInventoryItemPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatInventoryItem*));
}
}   // namespace f4m_14104ae20

// @f4 0x14104ae50
// BSTArray<CombatInventoryResourceManager::ActorValueEntry,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14104ae60 {
struct CombatInventoryResourceManager_ActorValueEntry;  // CombatInventoryResourceManager::ActorValueEntry
class ScrapHeap;

// BSTArray<CombatInventoryResourceManager::ActorValueEntry, BSScrapArrayAllocator>
struct CombatInventoryResourceManager_ActorValueEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatInventoryResourceManager_ActorValueEntryArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatInventoryResourceManager::ActorValueEntry) */);
}
}   // namespace f4m_14104ae60

// @f4 0x14104ae90
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14104aea0 {
struct NiPointerCombatInventoryItem;  // NiPointer<CombatInventoryItem>

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerCombatInventoryItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<CombatInventoryItem>) */);
}
}   // namespace f4m_14104aea0

// @f4 0x14104aed0
// BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14104aee0 {
struct CombatEquippedItem;  // CombatEquippedItem

// BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>
struct CombatEquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatEquippedItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CombatEquippedItem) */);
}
}   // namespace f4m_14104aee0

// @f4 0x14104af10
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048> >::Allocate   bstarray.h:838
namespace f4m_14104af20 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 2048); }
}   // namespace f4m_14104af20

// @f4 0x14104af20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14104af30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14104af30

// @f4 0x14104af70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_14104af80 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14104af80

// @f4 0x14104b080
// CombatInventoryItemSlot::CheckRequiredSlots   combatinventoryitem.h:52
namespace f4m_14104b090 {
struct Matcher_14104b090 {
    char pad0[8];
    uint16_t flags;
    uint16_t required;

    int Check(uint16_t mask);
    uint8_t CombatInventoryItemSlot_CheckRequiredSlots(uint16_t mask);
};

int CombatInventoryItemSlot_GetSlotCount(Matcher_14104b090* self, uint16_t mask);

int Matcher_14104b090::Check(uint16_t mask)
{
    uint16_t req = required;
    if (req)
        return (req & mask) == req;
    if (!(flags & mask) && CombatInventoryItemSlot_GetSlotCount(this, mask) != 1)
        return 0;
    return 1;
}
uint8_t Matcher_14104b090::CombatInventoryItemSlot_CheckRequiredSlots(uint16_t mask)
{
    return Check(mask);
}
}   // namespace f4m_14104b090

// @f4 0x14104b0e0
// BSTArray<CombatInventoryItem *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14104b0f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14104b0f0

// @f4 0x14104b110
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048> >::Clear   bstarray.inl:1188
namespace f4m_14104b120 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct Cls_14104b120 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x7f8];
    uint32_t unk808;
};

extern "C" void BSTArray_Clear_2(Cls_14104b120* self, uint8_t flag)
{
    void* p;
    if (self->flags & 0x80000000U) {
        p = &self->data;
    } else {
        p = self->data;
    }
    if (p != nullptr) {
        if (flag != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        }
        self->unk808 = 0;
    }
}
}   // namespace f4m_14104b120

// @f4 0x14104b150
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14104b160 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14104b160

// @f4 0x14104b180
// BSTArray<CombatInventoryResourceManager::ActorValueEntry,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14104b190 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14104b190

// @f4 0x14104b1b0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14104b1c0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class CombatInventoryItem : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: releases every item; frees the block too when freeMemory is set.
void NiPointerCombatInventoryItemArray::Clear(bool freeMemory)
{
    if (data) {
        NiPointer<CombatInventoryItem>* items = (NiPointer<CombatInventoryItem>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatInventoryItem>();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14104b1c0

// @f4 0x14104b230
// BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14104b240 {
struct RefBase_14104b240 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_14104b240 {
    RefBase_14104b240* obj;
};
struct Elem16_14104b240 {
    RefBase_14104b240* obj;
    uint64_t unk08;
};

struct ScrapArr_14104b240 {
    Elem16_14104b240* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_5(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_14104b240::BSTArray_Clear_5(bool freeMem) {
    Elem16_14104b240* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14104b240

// @f4 0x14104b2d0
// CombatInventoryItemDataMap::Clear   combatinventory.h:100
namespace f4m_14104b2e0 {
class RefObj_14104b2e0
{
public:
    virtual void* DeleteThis(uint32_t flags) throw();
    volatile long refCount;   // 0x08
};

struct Entry_14104b2e0
{
    void* key;               // 0x00
    RefObj_14104b2e0* ref;   // 0x08
    char value[8];           // 0x10
    void* used;              // 0x18
};

void BSTScatterTableKernel_NoOpFunctor(Entry_14104b2e0* entry, void* value) throw();

class Table_14104b2e0
{
public:
    void CombatInventoryItemDataMap_Clear();

    char pad0[0xc];
    uint32_t count;           // 0x0c
    uint32_t count2;          // 0x10
    uint32_t count3;          // 0x14
    char pad18[0x10];
    Entry_14104b2e0* entries; // 0x28
};

void Table_14104b2e0::CombatInventoryItemDataMap_Clear()
{
    Entry_14104b2e0* it = entries;
    if (it) {
        uint32_t n = count;
        while (n) {
            --n;
            if (it->used) {
                BSTScatterTableKernel_NoOpFunctor(it, it->value);
                it->used = 0;
                RefObj_14104b2e0* r = it->ref;
                if (r && _InterlockedDecrement(&r->refCount) == 0)
                    r->DeleteThis(1);
            }
            ++it;
        }
    } else {
        count = 0;
    }
    count2 = count;
    count3 = count;
}
}   // namespace f4m_14104b2e0

// @f4 0x14104b3d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:209
namespace f4m_14104b3e0 {
struct ValueRecord_14104b3e0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t value;
    uint32_t unk14;
    void* payload;
};

void BGSObjectInstance_ctor(ValueRecord_14104b3e0* record, void* key);

void BSTScatterTableKernel_ConstructEntry(ValueRecord_14104b3e0* record, void* payload, void* key, uint32_t* value)
{
    if (record == 0)
        return;
    BGSObjectInstance_ctor(record, key);
    record->value = *value;
    record->payload = payload;
}
}   // namespace f4m_14104b3e0

// @f4 0x14104b410
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:209
namespace f4m_14104b420 {
// The constructor run on the object.  src: traced callee
extern "C" void BGSObjectInstance_ctor(void* self, const void* pName);

// The object holding the constructed member and a pointer.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x10];
    void* m_pField10;   // +0x10
};

// Initialises the object when it is present.  src: reasoned name
void BSTScatterTableKernel_ConstructEntry_2(Object* self, void* pField10, const void* pName)
{
    if (self == NULL)
        return;

    BGSObjectInstance_ctor(self, pName);
    self->m_pField10 = pField10;
}
}   // namespace f4m_14104b420

// @f4 0x14104b440
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048> >::Deallocate   bstarray.h:847
namespace f4m_14104b450 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_14104b450

// @f4 0x14104b450
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14104b460 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14104b460

// @f4 0x14104b490
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_14104b4a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14104b4a0

// @f4 0x14104b4e0
// CombatInventoryItemDataMap::DecrementCount   combatinventory.h:98
namespace f4m_14104b4f0 {
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    bool operator==(const BGSObjectInstance& other) const
    {
        return object == other.object && instanceData == other.instanceData;
    }

private:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& result, const void* __restrict data, unsigned int size, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, &key, sizeof(Key), 0);
        return hash;
    }
};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
protected:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    struct NoOpPreviousValueFunctor {};

    static unsigned int HashKey(const Key& key) { return Traits::HashPolicy::Hash(key); }

    const Entry* FindEntry(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* result = 0;
        if (table) {
            const Entry* entry = table + ((size - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (key == entry->key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return result;
    }

public:
    template <class PreviousValueFunctor>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);

private:
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Entry Entry;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;

public:
    bool GetAt(const Key& key, Value& value) const
    {
        const unsigned int hash = this->HashKey(key);
        const Entry* entry = this->FindEntry(entries, hash, key);
        const bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

    void SetAt(const Key& key, const Value& value)
    {
        const unsigned int hash = this->HashKey(key);
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        while (!Kernel::SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();

    typename Traits::AllocatorType allocator;
    Entry* entries;
};

class CombatInventoryItemDataMap {
public:
    void DecrementCount(const BGSObjectInstance& item);

private:
    typedef BSTScatterTableEntry<BGSObjectInstance, unsigned int, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<BGSObjectInstance, unsigned int, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,
                                 BSTScatterTableHeapAllocator<Entry>, 8> Traits;

    void* inventoryOwner;
    BSTScatterTableBase<Traits> counts;
};

// src: PC_PDB_2019 0x14104b4f0
void CombatInventoryItemDataMap::DecrementCount(const BGSObjectInstance& item)
{
    unsigned int count;
    if (counts.GetAt(item, count))
        counts.SetAt(item, count - 1);
}
}   // namespace f4m_14104b4f0

// @f4 0x14104b690
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14104b6a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_14104b6a0

// @f4 0x14104b6e0
// BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14104b6f0 {
// BSTArray_DestructItems_2: destroys a run of entries of an array (from the given position, the given count): each entry's object
// pointer lets go of its reference. NiRefObject and NiPointer are private stand-ins with CommonLibF4's names
// (NiRefObject.h, NiSmartPointer.h); the array and its entries are in own words.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    T* _ptr;
};

struct ObjectEntry
{
    NiPointer<NiRefObject> object;
    uint8_t unknown008[0x8];
};

struct ObjectEntryArray
{
    void BSTArray_DestructItems_2(uint32_t index, uint32_t count);

    ObjectEntry* data;
};

void ObjectEntryArray::BSTArray_DestructItems_2(uint32_t index, uint32_t count)
{
    ObjectEntry* first = data + index;
    for (uint32_t i = 0; i < count; ++i)
        first[i].~ObjectEntry();
}
}   // namespace f4m_14104b6f0

// @f4 0x14104b7e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:301
namespace f4m_14104b7f0 {
struct PairKey {
    uint64_t first;   
    uint64_t second;  
};

struct PairEntry {
    uint64_t first;     
    uint64_t second;    
    PairEntry* next;    
};

struct PairTable {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    PairEntry* end;       
};

PairEntry* BSTScatterTableKernel_GetAt_2(PairTable* table, PairEntry* buckets, uint32_t hash, PairKey* key)
{
    PairEntry* found = 0;
    if (buckets != 0) {
        PairEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            do {
                if (key->first == entry->first) {
                    if (key->second == entry->second) {
                        found = entry;
                        break;
                    }
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_14104b7f0

// @f4 0x14104b850
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_14104b860 {
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Key_FUN_14104b860
{
    void* first;
    void* second;
};

struct Entry_FUN_14104b860
{
    Key_FUN_14104b860 key;
    unsigned int value;
    unsigned int padValue;
    Entry_FUN_14104b860* next;
};

struct Table_FUN_14104b860
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry_FUN_14104b860* sentinel;
    unsigned int pad18[2];
    Entry_FUN_14104b860* entries;
};

bool BSTScatterTableBase_GetAtImpl(Table_FUN_14104b860* table, const Key_FUN_14104b860* key, unsigned int* out)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, key, sizeof(*key), 0);
    Entry_FUN_14104b860* found = 0;
    if (table->entries) {
        Entry_FUN_14104b860* e = table->entries + (size_t(hash) & (table->capacity - 1));
        if (e && e->next) {
            do {
                if (key->first == e->key.first && key->second == e->key.second) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_14104b860

// @f4 0x14104b8f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1133
namespace f4m_14104b900 {
// Hash map lookup helper used by the event dispatching code below.
void BSTScatterTableKernel_GetAt(void* map, void* buckets, uint32_t hash, const void* key, void* arg);
// Table driven CRC32-style hash; writes the result through out.
void BSCRC32_GenerateCRC(uint32_t* out, const void* data, int length, uint32_t seed);

struct EventSource
{
    uint8_t  pad00[0x04];   // 0x00
    uint32_t numBuckets;    // 0x04
    uint8_t  pad08[0x18];   // 0x08
    void*    buckets;       // 0x20
};

// Looks up the listener registered for the given 16 byte event key and
// forwards the payload to it.
void BSTScatterTableBase_GetAtImpl_2(EventSource* self, const void* key, void* arg)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0x10, 0);
    BSTScatterTableKernel_GetAt(self, self->buckets, hash, key, arg);
}
}   // namespace f4m_14104b900

// @f4 0x14104b950
// CombatInventoryItemDataMap::GetCount   combatinventory.h:97
namespace f4m_14104b960 {
struct LookupKey
{
    uint64_t first;
    uint64_t second;

    bool Equals(const LookupKey& other) const
    {
        return first == other.first && second == other.second;
    }
};

struct LookupEntry
{
    LookupKey key;
    uint32_t index;
    const LookupEntry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* bytes, uint32_t length, uint32_t seed);

struct IndexTable
{
    void* allocator;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const LookupEntry* end;
    void* storage;
    LookupEntry* entries;

    const LookupEntry* Find(const LookupKey& key, uint32_t hash) const
    {
        const LookupEntry* result = 0;
        if (entries)
        {
            const LookupEntry* entry = entries + (static_cast<size_t>(capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (key.Equals(entry->key))
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        return result;
    }

    bool TryGetIndex(const LookupKey& key, uint32_t hash, uint32_t& index) const
    {
        const LookupEntry* entry = Find(key, hash);
        bool found = entry != 0;
        if (found)
            index = entry->index;
        return found;
    }

    uint32_t CombatInventoryItemDataMap_GetCount(const LookupKey& key) const;
};

uint32_t IndexTable::CombatInventoryItemDataMap_GetCount(const LookupKey& key) const
{
    uint32_t index = 0;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, &key, sizeof(key), 0);
    return TryGetIndex(key, hash, index) ? index : UINT32_MAX;
}
}   // namespace f4m_14104b960

// @f4 0x14104ba20
// BSTSetBase<BSTSetTraits<BGSObjectInstance,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_14104ba30 {
// src: PC_PDB_2019 0x14104ba30

class TESForm;
class TBO_InstanceData;

struct RefCountedBase {
    void** vtbl;                // 0x00
    volatile long refCount;     // 0x08
};

struct BSTSmartPointerIntrusiveRefCount {};

template<class T, class P> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&((RefCountedBase*)old)->refCount) == 0)
            ((void(*)(RefCountedBase*, int))((RefCountedBase*)old)->vtbl[0])((RefCountedBase*)old, 1);
    }
};

class BGSObjectInstance {
public:
    TESForm* pObject;                                                   // 0x00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;  // 0x08
    BGSObjectInstance(TESForm*, TBO_InstanceData*) throw();
    BGSObjectInstance& operator=(BGSObjectInstance const&) throw();
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& out, void const* __restrict data, unsigned int size, unsigned int seed) throw();
}

struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableHeapAllocator {};
template<class T, class H, class A> struct BSTSetTraits {};

struct ScatterEntry {
    BGSObjectInstance key;      // 0x00 (16 bytes)
    ScatterEntry* next;         // 0x10
};                              // 0x18 total

template<class Traits> class BSTSetBase {
    char pad00[0xc];            // 0x00 .. 0x0b
    unsigned int count;         // 0x0c
    char pad10[8];              // 0x10 .. 0x17
    void* terminator;           // 0x18
    char pad20[8];              // 0x20 .. 0x27
    ScatterEntry* entries;      // 0x28
public:
    bool GetIsElement(BGSObjectInstance const& arElem) const throw();
};

typedef BSTSetBase<BSTSetTraits<BGSObjectInstance, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > SetType;

bool SetType::GetIsElement(BGSObjectInstance const& arElem) const throw()
{
    BGSObjectInstance scratch(0, 0);
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, &arElem, sizeof(BGSObjectInstance), 0);

    ScatterEntry* found = 0;
    ScatterEntry* data = entries;
    if (data) {
        unsigned int idx = (count - 1) & hash;
        ScatterEntry* entry = data + idx;
        if (entry && entry->next) {
            do {
                if (arElem.pObject == entry->key.pObject &&
                    arElem.spInstanceData.ptr == entry->key.spInstanceData.ptr) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != terminator);
        }
    }

    bool result = found != 0;
    if (result)
        scratch = found->key;
    return result;
}
}   // namespace f4m_14104ba30

// @f4 0x14104bbd0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:236
namespace f4m_14104bbe0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_14104bbe0

// @f4 0x14104bc20
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:236
namespace f4m_14104bc30 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_2(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14104bc30

// @f4 0x14104bcf0
// BSTScatterTableDefaultHashPolicy<BGSObjectInstance>::Hash   bstscattertable.h:1634
namespace f4m_14104bd00 {
void BSCRC32_GenerateCRC(uint32_t* result, void* argument, uint32_t a, uint32_t b);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* self, void* argument)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, argument, 0x10, 0);
    return result;
}
}   // namespace f4m_14104bd00

// @f4 0x14104bdb0
// BSTArray<CombatInventoryItem *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14104bdc0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14104bdc0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14104bdc0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14104bdc0

// @f4 0x14104bdf0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14104be00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_14104be00

// @f4 0x14104be70
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048> >::Insert   bstarray.inl:745
namespace f4m_14104be80 {
// Storage for an array whose first N bytes of elements live inside the object that owns the
// array.  src: RTTI - the functor built here is BSTArrayAllocatorFunctor<class
// BSTSmallArrayHeapAllocator<2048> >, whose vtable and type descriptor are in the executable.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    // Marks the array as still running on its inline block; the low bits of capacity hold the
    // number of elements' worth of bytes that fit, in either mode.
    static const uint32_t kInlineStorage = 0x80000000;

    uint32_t capacity;
    union {
        void* allocated;
        unsigned char inlineStorage[N];
    } storage;
};

// A dynamic array that starts out stored inline (BSTSmallArray).
template <class T, unsigned int N>
class BSTSmallArray {
public:
    BSTSmallArrayHeapAllocator<N> allocator;
    BSTArrayBase base;
};

// One element of the array this function fills: an identifier and a pointer-sized payload.
struct ArrayEntry {
    uint32_t id;
    void* handle;
};

// Grows the array so that index is inside it, moving the elements to the heap when the inline
// block is too small.  Reports whether the array can hold the index afterwards.
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, void* items,
                          uint32_t capacity, uint32_t index, uint32_t itemSize);

// Copies source into the array at index, making room for it first.  BSTArray_Insert_2 is kept as the
// name (Q9): the only cross-references to this address are its .pdata entry and one call site, so
// there is no vtable, string or type-information evidence to name it from.
bool BSTArray_Insert_2(BSTSmallArray<ArrayEntry, 2048>* array, uint32_t index, const ArrayEntry* source)
{
    uint32_t capacity = array->allocator.capacity;
    capacity &= ~BSTSmallArrayHeapAllocator<2048>::kInlineStorage;

    void* items = (array->allocator.capacity & BSTSmallArrayHeapAllocator<2048>::kInlineStorage) != 0
        ? static_cast<void*>(array->allocator.storage.inlineStorage)
        : array->allocator.storage.allocated;

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2048> > functor(&array->allocator);

    bool stored = BSTArrayBase_InsertUninitialized(&array->base, functor, items, capacity, index, sizeof(ArrayEntry));

    if (stored) {
        // The elements may have moved while the array was made room for this one.
        void* storage = (array->allocator.capacity & BSTSmallArrayHeapAllocator<2048>::kInlineStorage) != 0
            ? static_cast<void*>(array->allocator.storage.inlineStorage)
            : array->allocator.storage.allocated;

        ArrayEntry* entry = static_cast<ArrayEntry*>(storage) + index;
        if (entry != 0) {
            entry->id = source->id;
            entry->handle = source->handle;
        }
    }

    return stored;
}
}   // namespace f4m_14104be80

// @f4 0x14104bf20
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_14104bf30 {
class CombatInventoryItem;  // src: PDB 1.10.155

// BSTTuple<float, CombatInventoryItem *>  // src: PDB 1.10.155
struct CombatItemTuple
{
    float First;
    CombatInventoryItem* Second;
};

// BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct CombatItemTupleArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapArrayAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InsertUninitialized  // src: PDB 1.10.155
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, ScrapArrayAllocatorFunctor* pFunctor, void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<BSTTuple<float, CombatInventoryItem *>, BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
bool BSTArray_Insert(CombatItemTupleArray* pArray, uint32_t uiIndex, const CombatItemTuple* pValue)
{
    uint32_t uiAllocSize = pArray->allocator.capacity;
    void* pBuffer = pArray->allocator.data;
    ScrapArrayAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &pArray->allocator;
    bool result = BSTArrayBase_InsertUninitialized(&pArray->base, &functor, pBuffer, uiAllocSize, uiIndex, 0x10u);
    if (result)
    {
        CombatItemTuple* pDest = &((CombatItemTuple*)pArray->allocator.data)[uiIndex];
        if (pDest != nullptr)
        {
            pDest->First = pValue->First;
            pDest->Second = pValue->Second;
        }
    }
    return result;
}
}   // namespace f4m_14104bf30

// @f4 0x14104bfa0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_14104bfb0 {
struct RefCountedObject
{
    const void* const* vtable;
    long refCount;
};

struct RefPointer
{
    RefCountedObject* object;

    RefPointer(const RefPointer& other) : object(other.object)
    {
        Attach(other.object);
    }

    void Attach(RefCountedObject* incoming)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        object = incoming;
    }
};

struct RefPointerArrayBase : BSTArrayBase
{
    bool BSTArrayBase_InsertUninitialized(IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

struct RefPointerArray : BSTArrayHeapAllocator, RefPointerArrayBase
{
    bool BSTArray_Insert_3(uint32_t index, const RefPointer& item);
};

bool RefPointerArray::BSTArray_Insert_3(uint32_t index, const RefPointer& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    bool inserted = BSTArrayBase_InsertUninitialized(functor, data, capacity, index, sizeof(RefPointer));
    if (inserted)
        new (static_cast<RefPointer*>(data) + index) RefPointer(item);
    return inserted;
}
}   // namespace f4m_14104bfb0

// @f4 0x14104c020
// CombatSortedInventoryItemArray::InsertItem   combatinventory.cpp:1144
namespace f4m_14104c030 {
// src: PC_PDB_2019 0x14104c030

class CombatInventoryItem;

// A key/value pair kept in order by the key.
template <class Key, class Value>
struct BSTTuple
{
    Key first;
    Value second;
};

int CompareSortedItems(const BSTTuple<float, CombatInventoryItem*>& arLeft,
                       const BSTTuple<float, CombatInventoryItem*>& arRight);

// BSTArray.h does not declare this one yet.
extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor,
                              void* apData, unsigned int auiCapacity, unsigned int auiIndex,
                              unsigned int auiItemSize);

class CombatInventoryItem
{
public:
    uint8_t unk000[0x38];
};

class CombatSortedInventoryItemArray
{
public:
    void InsertItem(CombatInventoryItem* apItem, unsigned int auiIndex, float afScore);

private:
    typedef BSTTuple<float, CombatInventoryItem*> Entry;

    Entry& At(unsigned int auiIndex) { return static_cast<Entry*>(allocator.data)[auiIndex]; }

    BSScrapArrayAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x18
};

// Keeps the array ordered by item score; auiIndex nudges the score so items that
// compare equal stay in the order they were added.
void CombatSortedInventoryItemArray::InsertItem(CombatInventoryItem* apItem, unsigned int auiIndex, float afScore)
{
    Entry item;
    item.first = afScore - auiIndex * 0.0001f;
    item.second = apItem;

    int index = -1;
    int low = 0;
    if (base.size == 0)
    {
        index = low;
    }
    else
    {
        int high = static_cast<int>(base.size) - 1;
        while (low <= high)
        {
            if (index != -1)
                break;

            int mid = low + ((high - low) >> 1);
            int result = CompareSortedItems(item, At(mid));
            if (result > 0)
                low = mid + 1;
            else if (result < 0)
                high = mid - 1;
            else
                index = mid;
        }
        if (index == -1)
            index = low;
        if (index == -1)
            return;
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (!BSTArrayBase_InsertUninitialized(&base, functor, allocator.data, allocator.capacity, static_cast<unsigned int>(index),
                       sizeof(Entry)))
        return;

    Entry* pSlot = &At(index);
    if (pSlot != 0)
    {
        pSlot->first = item.first;
        pSlot->second = item.second;
    }
}
}   // namespace f4m_14104c030

// @f4 0x14104c130
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSTSmallArrayHeapAllocator<2048> >::InsertUninitialized   bstarray.inl:1024
namespace f4m_14104c140 {
// src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacityAndFlags & 0x80000000) ? static_cast<void*>(local) : heap; }
    uint32_t GetCapacity() const { return capacityAndFlags & 0x7fffffff; }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[N];
    };
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct LargeSmallArray {
    void BSTArray_InsertUninitialized(uint32_t count);

    BSTSmallArrayHeapAllocator<0x800> allocator;
    BSTArrayBase base;
};

// Resizes the array to count 16-byte items.
void LargeSmallArray::BSTArray_InsertUninitialized(uint32_t count) {
    BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x800> >(&allocator), allocator.GetData(), allocator.GetCapacity(), count, 0x10);
}
}   // namespace f4m_14104c140

// @f4 0x14104c180
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_14104c190 {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_2(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_14104c190

// @f4 0x14104c1c0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_14104c1d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_3(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_14104c1d0

// @f4 0x14104c200
// CombatInventory::IsDefaultEquipment   combatinventory.h:231
namespace f4m_14104c210 {
// One key of the table: two 64-bit halves.
// src: reasoned name
struct Entry {
    uint64_t first;   // +0x00
    uint64_t second;  // +0x08
};

// The table: entry storage at +0x118 and the count at +0x128.
// src: reasoned name
struct LookupTable {
    char pad0[0x118];
    Entry* entries;  // +0x118
    char pad120[0x128 - 0x120];
    uint32_t count;  // +0x128
};

// Reports whether the key is present.
// src: reasoned name
bool HasEntry(LookupTable* self, const Entry* key)
{
    int32_t found = -1;
    for (uint32_t i = 0; i < self->count && found == -1; ++i) {
        if (key->first == self->entries[i].first && key->second == self->entries[i].second)
            found = static_cast<int32_t>(i);
    }
    return found != -1;
}
}   // namespace f4m_14104c210

// @f4 0x14104c270
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14104c280 {
struct NiPointerCombatInventoryItem;  // NiPointer<CombatInventoryItem>

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerCombatInventoryItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<CombatInventoryItem>) */);
}
}   // namespace f4m_14104c280

// @f4 0x14104c2a0
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14104c2b0 {
struct BGSObjectInstance;  // BGSObjectInstance

// BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>
struct BGSObjectInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSObjectInstanceArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSObjectInstance) */);
}
}   // namespace f4m_14104c2b0

// @f4 0x14104c2d0
// BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14104c2e0 {
struct CombatEquippedItem;  // CombatEquippedItem

// BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>
struct CombatEquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatEquippedItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(CombatEquippedItem) */);
}
}   // namespace f4m_14104c2e0

// @f4 0x14104c300
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:148
namespace f4m_14104c310 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14104c310

// @f4 0x14104c310
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:148
namespace f4m_14104c320 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14104c320

// @f4 0x14104c320
// CombatInventoryItemResource::QActorValue   combatinventoryitem.h:70
namespace f4m_14104c330 {
__int64 CombatInventoryItemResource_QActorValue(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14104c330

// @f4 0x14104c330
// BSTSmallArrayHeapAllocator<2048>::QAllocSize   bstsmallarray.inl:28
namespace f4m_14104c340 {
unsigned int BSTSmallArrayHeapAllocator_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_14104c340

// @f4 0x14104c340
// BSTSmallArrayHeapAllocator<2048>::QBuffer   bstsmallarray.inl:68
namespace f4m_14104c350 {
// A tagged 16-byte header: bit 31 of the tag selects inline storage at offset 8,
// otherwise offset 8 holds a pointer to the storage.
struct TaggedStorage {
    uint32_t tag;
    uint32_t reserved;
    void* storage;
};

void* BSTSmallArrayHeapAllocator_QBuffer(TaggedStorage* obj) {
    return (obj->tag & 0x80000000u) ? (void*)&obj->storage : obj->storage;
}
}   // namespace f4m_14104c350

// @f4 0x14104c360
// BSTSmallArrayHeapAllocator<2048>::QBuffer   bstsmallarray.inl:77
namespace f4m_14104c370 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
};

void* BSTSmallArrayHeapAllocator_QBuffer_2(TaggedPointer* object)
{
    if ((object->flags & 0x80000000u) != 0)
        return &object->value;
    return object->value;
}
}   // namespace f4m_14104c370

// @f4 0x14104c380
// CombatInventoryItem::QCategory   combatinventoryitem.h:93
namespace f4m_14104c390 {
struct UnkObject_14104c390 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

// Low nibble of the flags word at 0x24.
uint32_t CombatInventoryItem_QCategory(UnkObject_14104c390* obj)
{
    return obj->unk24 & 0xf;
}
}   // namespace f4m_14104c390

// @f4 0x14104c390
// CombatInventory::QCombatController   combatinventory.h:123
namespace f4m_14104c3a0 {
__int64 CombatInventory_QCombatController(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14104c3a0

// @f4 0x14104c3a0
// TESRace::QEquipSlotArray   tesrace.h:697
namespace f4m_14104c3b0 {
// TESRace_QEquipSlotArray: returns address 0x5d8 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* TESRace_QEquipSlotArray(void* self) { return (char*)self + 0x5d8; }
}   // namespace f4m_14104c3b0

// @f4 0x14104c3b0
// CombatEquippedItem::QEquipTime   combatinventory.h:81
namespace f4m_14104c3c0 {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
};

extern float AITimer_fTimer;

float CombatEquippedItem_QEquipTime(Object* apThis)
{

	return AITimer_fTimer - apThis->f8;
}
}   // namespace f4m_14104c3c0

// @f4 0x14104c3c0
// CombatEquipment::QEquipmentMaxRange   combatinventory.h:56
namespace f4m_14104c3d0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    unsigned char pad18;
    unsigned char pad19;
    unsigned char pad1a;
    unsigned char pad1b;
    float unk1c;
};

float CombatEquipment_QEquipmentMaxRange(C* self)
{
    return self->unk1c;
}
}   // namespace f4m_14104c3d0

// @f4 0x14104c3d0
// CombatEquipment::QEquipmentOptimalRange   combatinventory.h:57
namespace f4m_14104c3e0 {
struct Self14104c3e0 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float CombatEquipment_QEquipmentOptimalRange(Self14104c3e0* self)
{
    return self->value;
}
}   // namespace f4m_14104c3e0

// @f4 0x14104c3e0
// CombatEquipment::QEquipmentScore   combatinventory.h:55
namespace f4m_14104c3f0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    float unk18;
};

float CombatEquipment_QEquipmentScore(C* self)
{
    return self->unk18;
}
}   // namespace f4m_14104c3f0

// @f4 0x14104c3f0
// CombatInventory::QFlag   combatinventory.h:115
namespace f4m_14104c400 {
// src: REASONED tests whether any selected bits of the field are set.
bool WordAt1E8HasMaskBits(const uint16_t* fields, uint16_t mask) {
    return (fields[244] & mask) != 0;
}
}   // namespace f4m_14104c400

// @f4 0x14104c400
// CombatInventoryItem::QID   combatinventoryitem.h:97
namespace f4m_14104c410 {
extern "C" void BGSObjectInstance_ctor(void* out, void* src);

struct RefCounted_14104c410 {
    void* vtable;
    volatile long refCount;
};

struct Handle_14104c410 {
    void* ptr;
    RefCounted_14104c410* ref;
};

extern "C" uint64_t CombatInventoryItem_QID(void* self)
{
    Handle_14104c410 handle;
    BGSObjectInstance_ctor(&handle, reinterpret_cast<uint8_t*>(self) + 0x10);

    RefCounted_14104c410* ref = handle.ref;
    uint64_t result = static_cast<uint64_t>(*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(handle.ptr) + 0x14)) << 32;
    result ^= reinterpret_cast<uint64_t>(ref);

    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vtable = reinterpret_cast<void**>(ref->vtable);
            typedef void (*ReleaseFunc)(RefCounted_14104c410*, int);
            ReleaseFunc func = reinterpret_cast<ReleaseFunc>(vtable[0]);
            func(ref, 1);
        }
    }

    return result;
}
}   // namespace f4m_14104c410

// @f4 0x14104c5f0
// BSTSmallArrayHeapAllocator<2048>::Reallocate   bstsmallarray.inl:50
namespace f4m_14104c600 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<2048>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 2048);
}
}   // namespace f4m_14104c600

// @f4 0x14104c620
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:916
namespace f4m_14104c630 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_14104c630
{
    unsigned int key[4];
    void* value[1];
    Entry_FUN_14104c630* next;
};

struct Table_FUN_14104c630
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14104c630* entries;
};

void BSTScatterTableKernel_SetAt_3(Table_FUN_14104c630* table, Entry_FUN_14104c630* entries, unsigned int hash, Entry_FUN_14104c630* source);

void BSTScatterTableBase_Rehash(Table_FUN_14104c630* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14104c630* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14104c630* entries = (Entry_FUN_14104c630*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14104c630), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14104c630* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_3(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14104c630

// @f4 0x14104c740
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:916
namespace f4m_14104c750 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_14104c750
{
    unsigned int key[4];
    Entry_FUN_14104c750* next;
};

struct Table_FUN_14104c750
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14104c750* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_14104c750* table, Entry_FUN_14104c750* entries, unsigned int hash, Entry_FUN_14104c750* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_14104c750* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14104c750* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14104c750* entries = (Entry_FUN_14104c750*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14104c750), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14104c750* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14104c750

// @f4 0x14104c880
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14104c890 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class CombatInventoryItem : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x14104c890
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerCombatInventoryItemArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<CombatInventoryItem>* items = (NiPointer<CombatInventoryItem>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<CombatInventoryItem>();
            }
            size = 0;
        }
    } else {
        NiPointer<CombatInventoryItem>* items = (NiPointer<CombatInventoryItem>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatInventoryItem>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<CombatInventoryItem>));
        size -= count;
    }
}
}   // namespace f4m_14104c890

// @f4 0x14104c960
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14104c970 {
struct Ref_141352db0 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct Item_141352db0 {
    uint64_t unk00;
    Ref_141352db0* ptr;
};

struct Arr_141352db0 {
    Item_141352db0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x141352db0
void BSTArray_Remove_2(Arr_141352db0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Item_141352db0* it = arr->data;
        if (it) {
            if (size) {
                Ref_141352db0** pIt = &it->ptr;
                size_t i = size;
                do {
                    Ref_141352db0* p = *pIt;
                    if (p && _InterlockedDecrement(&p->refCount) == 0) {
                        p->Destroy(1);
                    }
                    pIt += 2;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item_141352db0* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            Ref_141352db0* p = it->ptr;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item_141352db0));
    arr->base.size -= count;
}
}   // namespace f4m_14104c970

// @f4 0x14104ca50
// BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14104ca60 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class CombatInventoryItem : public NiRefObject {};
class CombatEquippedItem {
    NiPointer<CombatInventoryItem> item;
    unsigned char state[8];
};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14104ca60
void BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef CombatEquippedItem Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_14104ca60

// @f4 0x14104cb40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:691
namespace f4m_14104cb50 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_14104cb50

// @f4 0x14104cb60
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14104cb70 {
class CombatInventoryItem;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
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
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14104cb70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<CombatInventoryItem> > BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<CombatInventoryItem> >);
}   // namespace f4m_14104cb70

// @f4 0x14104cbd0
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14104cbe0 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void BSTArray_Remove_2(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    BSTArray_Remove_2(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14104cbe0

// @f4 0x14104cc40
// BSTSetBase<BSTSetTraits<BGSObjectInstance,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_14104cc50 {
void BSCRC32_GenerateCRC(unsigned long long* id, const unsigned int* key, int flags, int mode);
void BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* list, unsigned int id, const unsigned int* key, unsigned int* entry);

struct Inner_14104cc50 {
    char unk00[0x20];                     
    void* list;                           
};

struct Outer_14104cc50 {
    char unk00[8];                        
    Inner_14104cc50 unk08;                
};

void BSTSetBase_RemoveElement(Outer_14104cc50* container, const unsigned int* key)
{
    Inner_14104cc50* inner = &container->unk08;
    unsigned int entry;
    unsigned long long id;
    BSCRC32_GenerateCRC(&id, key, 16, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(inner, inner->list, (unsigned int)id, key, &entry);
}
}   // namespace f4m_14104cc50

// @f4 0x14104cc90
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14104cca0 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr_14104cca0 {
    ~SmartPtr_14104cca0()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr_14104cca0* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr_14104cca0* ptr;
};

struct SmartPtrArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr_14104cca0* Data() { return static_cast<SmartPtr_14104cca0*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr_14104cca0();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr_14104cca0));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14104cca0

// @f4 0x14104cd50
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14104cd60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_14104cd60 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_14104cd60::BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_14104cd60

// @f4 0x14104cdf0
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1159
namespace f4m_14104ce00 {
struct CacheKey
{
    uint64_t id;
    const void* resource;
};

struct CacheEntry;
struct CacheAllocator;

struct ResourceCache
{
    uint32_t capacityLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    CacheEntry* chainEnd;
    CacheAllocator* allocator;
    CacheEntry* entries;

    bool BSTScatterTableBase_RemoveImpl(const CacheKey& key);
};

void BSCRC32_GenerateCRC(uint32_t* hash, const void* data, uint32_t length, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(ResourceCache* cache, CacheEntry* entries, uint32_t hash,
                   const CacheKey& key, bool* removed);

bool ResourceCache::BSTScatterTableBase_RemoveImpl(const CacheKey& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, &key, sizeof(key), 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(this, entries, hash, key, &removed);
}
}   // namespace f4m_14104ce00

// @f4 0x14104ce80
// BSTArray<BSTTuple<float,CombatInventoryItem *>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14104ce90 {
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
}   // namespace f4m_14104ce90

// @f4 0x14104ced0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:370
namespace f4m_14104cee0 {
struct HashEntry
{
    uint32_t key;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, const HashEntry* key, uint32_t size, uint32_t seed);

// Inserts an entry into a chained scatter table that uses a free-slot cursor.
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    if (entries) {
        uint32_t mask = table->capacity - 1;
        HashEntry* bucket = &entries[size_t(hash) & mask];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            return true;
        }
        HashEntry* freeEntry = 0;
        uint32_t count = table->freeCount;
        if (count) {
            do {
                table->freeCursor = (table->freeCursor - 1) & mask;
                HashEntry* candidate = &entries[table->freeCursor];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            table->freeCount = count - 1;
        }
        uint32_t residentHash;
        BSCRC32_GenerateCRC(&residentHash, bucket, 0x10, 0);
        HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
        if (bucket == home) {
            memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
            freeEntry->next = bucket->next;
            bucket->next = freeEntry;
        } else {
            while (home->next != bucket)
                home = home->next;
            memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
            home->next = freeEntry;
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14104cee0

// @f4 0x14104d070
// BSTScatterTableKernel<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:370
namespace f4m_14104d080 {
struct ScatterEntry_14104d080 {
    uint8_t payload[0x10];
    ScatterEntry_14104d080* next;
};

struct ScatterTable_14104d080;
extern ScatterEntry_14104d080* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_14104d080* table, ScatterEntry_14104d080* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_14104d080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14104d080* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_14104d080* entries, uint32_t hash, const ScatterEntry_14104d080* entry);
};

bool ScatterTable_14104d080::InsertEntry(ScatterEntry_14104d080* entries, uint32_t hash, const ScatterEntry_14104d080* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_14104d080* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_14104d080), entry, sizeof(ScatterEntry_14104d080));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_14104d080* freeSlot = BSTScatterTableKernel_GetNewEntry_2(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket, 0x10, 0);
            ScatterEntry_14104d080* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_14104d080), entry, sizeof(ScatterEntry_14104d080));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_14104d080), bucket, sizeof(ScatterEntry_14104d080));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_14104d080), entry, sizeof(ScatterEntry_14104d080));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14104d080

// @f4 0x14104d1d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_14104d1e0 {
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash(Owner* owner);
extern bool BSTScatterTableKernel_SetAt(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// The transform fills a local checksum; the discarded out-value is a byte.
bool BSTScatterTableBase_SetAtImpl_3(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, key, 16, 0);
    const uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash(owner);
        done = BSTScatterTableKernel_SetAt(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_14104d1e0

// @f4 0x14104d260
// BSTScatterTableBase<BSTScatterTableTraits<BGSObjectInstance,BGSObjectInstance,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1077
namespace f4m_14104d270 {
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash_2(Owner* owner);
extern bool BSTScatterTableKernel_SetAt_2(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// The transform fills a local checksum; the discarded out-value is a byte.
bool BSTScatterTableBase_SetAtImpl_4(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, key, 16, 0);
    const uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt_2(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash_2(owner);
        done = BSTScatterTableKernel_SetAt_2(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_14104d270

// @f4 0x14104d300
// CombatInventoryItemDataMap::SetCount   combatinventory.h:96
namespace f4m_14104d310 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char BSTScatterTableKernel_SetAt(Object2*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(Object2*);
void BSCRC32_GenerateCRC(void*, void*, int, int);

void CombatInventoryItemDataMap_SetCount(Object* apArg1, void* apArg2, int apArg3)
{
    int tmp;
    char tmp2;
    Object2* sub = (Object2*)&apArg1->m8;
    BSCRC32_GenerateCRC(&tmp, apArg2, 0 + 0x10, 0);
    int value2 = tmp;
    if ((BSTScatterTableKernel_SetAt(sub, sub->m20, tmp, apArg2, &apArg3, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(sub);
        } while ((BSTScatterTableKernel_SetAt(sub, sub->m20, value2, apArg2, &apArg3, &tmp2)) == 0);
    }
}
}   // namespace f4m_14104d310

// @f4 0x14104d3c0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14104d3d0 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatInventoryItem : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x14104d3d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatInventoryItem> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_14104d3d0

// @f4 0x14104d4f0
// BSTArray<CombatEquippedItem,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14104d500 {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class CombatInventoryItem : public NiRefObject {
};

// src: PC_PDB_2019 (class name).  Reasoned fields: the item and its cached rating (unset = lowest float).
class CombatEquippedItem {
public:
    CombatEquippedItem() : fRating(-3.402823466e+38f) {}

    NiPointer<CombatInventoryItem> spItem;
    float fRating;
};

// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x14104d500
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bResult) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult) {
        size = aiNewSize;
    }
    return bResult;
}

template bool BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_14104d500

// @f4 0x142ab9000
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab9010 {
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
}   // namespace f4m_142ab9010

// @f4 0x142ab9030
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab9040 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab9040

// @f4 0x142ab9040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab9050 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab9050

// @f4 0x142ab9050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab9060 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab9060

// @f4 0x142ab9060
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab9070 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab9070

// @f4 0x142ab9070
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab9080 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab9080

// @f4 0x142ab9080
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab9090 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab9090

// @f4 0x142ab90a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab90b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab90b0

// @f4 0x142ab90c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab90d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab90d0

// @f4 0x142ab90d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab90e0 {
extern const float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC(void)
{
	fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_142ab90e0

// @f4 0x142ab90f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab9100 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab9100

// @f4 0x142ab9110
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab9120 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab9120

// @f4 0x142ab9130
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab9140 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab9140

// @f4 0x142ab9150
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab9160 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab9160

// @f4 0x142ab9170
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab9180 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad7774;
extern float DAT_145ad7778;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad7774 = fBS2HkScaleSC_f;
	DAT_145ad7778 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab9180

// @f4 0x142ab91a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab91b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad7764;
extern float DAT_145ad7768;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad7764 = fHk2BSScaleSC;
	DAT_145ad7768 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab91b0

// @f4 0x142bea500
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bea510 {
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
}   // namespace f4m_142bea510

// @f4 0x142bea560
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bea570 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bea570

// @f4 0x142bea570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bea580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bea580

// @f4 0x142bea580
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bea590 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bea590

// @f4 0x142bea590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bea5a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bea5a0
