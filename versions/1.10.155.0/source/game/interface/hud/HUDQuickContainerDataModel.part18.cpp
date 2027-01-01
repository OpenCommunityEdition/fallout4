#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <type_traits>
#include <xmmintrin.h>
#include "NiRefObject.h"
#include "BSExtraData.h"
#include <atomic>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x140a92d50
// HUDQuickContainerDataModel::TransferBestPowerArmorBattery   hudquickcontainerdatamodel.cpp:1176
namespace f4m_140a92d60 {
class TESObject;
class TESBoundObject;
class TESObjectREFR;
class BSTSmallArrayHeapAllocatorCore;
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore*);

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
  public:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        unsigned *heap;
        unsigned buffer[Bytes / sizeof(unsigned)];
    };
    void Deallocate() { BSTSmallArrayHeapAllocatorCore_Deallocate(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    SmallArray() {
        alloc.capacity = 0;
        alloc.local = 1;
        BSTArrayBase_ctor(&base);
    }
    void Clear() {
        if (alloc.local || alloc.heap) {
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    void push(unsigned value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&alloc);
        unsigned index = base.AddUninitialized(functor, alloc.capacity, 4);
        if (index != 0xFFFFFFFF) {
            unsigned *p = (alloc.local ? alloc.buffer : alloc.heap) + index;
            if (p)
                *p = value;
        }
    }
};
struct RemoveItemData {
    SmallArray stackData;
    TESBoundObject *object;
    int count;
    int reason;
    TESObjectREFR *otherContainer;
    void *dropLoc;
    void *rotate;
    RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther)
        : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

enum REMOVE_TYPE {};
extern const char DAT_142d18c50[];
class ExtraDataList {
public:
  mutable long uiRefCount;
  ~ExtraDataList();
  float GetHealthPerc() const throw();
};
class TESObject {
public:
  struct VTable {
    void* precedingMethods[98];
    void (*HandleRemoveItemFromContainer)(TESBoundObject*, TESObjectREFR*);
  };
  VTable* methods;
};
class TESBoundObject : public TESObject {};
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BGSInventoryItem {
public:
  struct Stack {
    char stackData[0x10];
    Stack* spNextStack;
    ExtraDataList* spExtra;
  };
  static BGSInventoryItem& GetScratchItem();
  template<class Visitor> BSContainer::ForEachResult ForEachStack(Visitor& visit) const {
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (Stack* stack = spStackData; result == BSContainer::Continue && stack; stack = stack->spNextStack)
      result = visit(*stack);
    return result;
  }
  TESBoundObject* pObject;
  Stack* spStackData;
};
class BSReadWriteLock { public: void LockForRead(); void UnlockRead(); };
class ReadLock {
public:
  BSReadWriteLock* lock;
  ReadLock(BSReadWriteLock& l) : lock(&l) { lock->LockForRead(); }
  ~ReadLock() { if (lock) lock->UnlockRead(); }
};
class BGSInventoryList {
public:
  char eventSource[0x58];
  struct Items : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
      BGSInventoryItem* p;
      Iterator(BGSInventoryItem* pos) : p(pos) {}
      BGSInventoryItem& operator*() const { return *p; }
      Iterator& operator++() { ++p; return *this; }
      bool operator!=(const Iterator& rhs) const { return p != rhs.p; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    Iterator end() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
class TESContainer;
class ObjectRefHandle {
public:
  unsigned value;
  ObjectRefHandle() {}
  ObjectRefHandle(const ObjectRefHandle& h) : value(h.value) {}
};
class TESObjectREFR {
public:
  TESContainer* GetContainer() const;
  template<class Visitor> void ForEachInventoryItem(Visitor&, bool) const;
  struct VTable {
    void* precedingMethods[109];
    ObjectRefHandle* (*RemoveItem)(TESObjectREFR*, ObjectRefHandle*, RemoveItemData&);
  };
  VTable* methods;
  char referenceState[0xf8 - 8];
  BGSInventoryList* pInventoryList;
  void DisableInputForPlayer(const char*, unsigned);
};
class PlayerCharacter : public TESObjectREFR {
public:
  class ScopedInventoryChangeMessageContext {
  public:
    bool state[2];
  };
  void AddPlayerRemoveItemEvent(TESObject*, TESObjectREFR*, TESObjectREFR*, REMOVE_TYPE);
};
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(PlayerCharacter::ScopedInventoryChangeMessageContext*, bool, bool);
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(PlayerCharacter::ScopedInventoryChangeMessageContext*);
extern PlayerCharacter* pPlayer;
extern float DAT_14372a848;
namespace PowerArmor { bool IsPowerArmorBattery(const TESBoundObject*) throw(); }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
public:
  T* pObject;
  BSTSmartPointer() : pObject(0) {}
  BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
    if (pObject) _InterlockedIncrement(&pObject->uiRefCount);
  }
  ~BSTSmartPointer() { if (pObject && !_InterlockedDecrement(&pObject->uiRefCount)) delete pObject; }
};
namespace PowerArmor {
  void HandleItemTransfer(TESObjectREFR&, TESBoundObject&, bool, BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>) throw(); // Q14: the transfer consumes its temporary without unwind cleanup.
}
class HUDQuickContainerDataModel {
  void TransferBestPowerArmorBattery(TESObjectREFR& arContainer);
};
struct HealthiestBatteryCollector {
  TESBoundObject* battery;
  unsigned bestIndex;
  const BGSInventoryItem* current;
  float health;
  unsigned stackIndex;
  HealthiestBatteryCollector() : battery(0), bestIndex(0), current(0), health(0.0f), stackIndex(0) {}
  BSContainer::ForEachResult operator()(const BGSInventoryItem& item) {
    current = &item;
    stackIndex = 0;
    item.ForEachStack(*this);
    if (health >= DAT_14372a848) return BSContainer::Stop;
    return BSContainer::Continue;
  }
  BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) {
    TESBoundObject* object = current->pObject;
    if (PowerArmor::IsPowerArmorBattery(object)) {
      float charge = stack.spExtra->GetHealthPerc();
      if (!(charge >= 0.0f))
        charge = DAT_14372a848;
      if (charge > health) {
        battery = current->pObject;
        bestIndex = stackIndex;
        health = charge;
      }
    }
    ++stackIndex;
    if (DAT_14372a848 > health) return BSContainer::Continue;
    return BSContainer::Stop;
  }
};
template<class Visitor> __forceinline void VisitInventory(BGSInventoryList& inventory, Visitor& collectBatteries) {
    ReadLock guard(inventory.RWLock);
    for (auto first = inventory.DataA.begin(), end = inventory.DataA.end(); first != end; ++first) {
      if (collectBatteries(*first) != BSContainer::Continue) break;
    }
}
struct ContainerBatteryVisitor {
  BGSInventoryItem& scratch;
  HealthiestBatteryCollector& visitor;
};
class TESContainer {
public:
  template<class Visitor> BSContainer::ForEachResult ForEachContainerObject(Visitor&);
};
template<class Visitor> __forceinline void TESObjectREFR::ForEachInventoryItem(Visitor& visitor, bool skipOriginal) const {
  if (pInventoryList) {
    VisitInventory(*pInventoryList, visitor);
  } else if (!skipOriginal) {
    TESContainer* container = GetContainer();
    if (container) {
      ContainerBatteryVisitor apply = { BGSInventoryItem::GetScratchItem(), visitor };
      container->ForEachContainerObject(apply);
    }
  }
}
// src: PC_PDB_2019 0x140a92d60
void HUDQuickContainerDataModel::TransferBestPowerArmorBattery(TESObjectREFR& arContainer) {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext;
  PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scopedMessageContext, true, false);
  HealthiestBatteryCollector collectBatteries;
  pPlayer->ForEachInventoryItem(collectBatteries, true);
  if (collectBatteries.battery) {
    PlayerCharacter* player = pPlayer;
    player->AddPlayerRemoveItemEvent(collectBatteries.battery, player, &arContainer, static_cast<REMOVE_TYPE>(6));
    unsigned index = collectBatteries.bestIndex;
    RemoveItemData data(collectBatteries.battery, 1, 4, &arContainer);
    if (index != ~0u) data.stackData.push(index);
    {
      ObjectRefHandle handle;
      player = pPlayer;
      player->methods->RemoveItem(player, &handle, data);
    }
    collectBatteries.battery->methods->HandleRemoveItemFromContainer(collectBatteries.battery, pPlayer);
    PowerArmor::HandleItemTransfer(arContainer, *collectBatteries.battery, false, BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>());
    pPlayer->DisableInputForPlayer(DAT_142d18c50, 0x924);
    data.stackData.Clear();
  }
  PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
}
}   // namespace f4m_140a92d60

// @f4 0x140a95990
// <lambda_c4ac2de4f7b30c1b0afc96df90aed784>::operator()   hudquickcontainerdatamodel.cpp:1101
namespace f4m_140a959a0 {
// Collector callback: adds the reported item's amount (+0x20) to the captured total and appends the reported
// 32-bit value to the captured BSTSmallArray (16 bytes inline); keeps going (returns 1). Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class ValueSmallArray140a959a0 : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
public:
    void push_back(uint32_t value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
        uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (index != 0xFFFFFFFF) {
            uint32_t* items = (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap;
            new (&items[index]) uint32_t(value);
        }
    }
};

struct Item140a959a0
{
    char unk00[0x20];
    int32_t amount;   // 20
};

struct Collector140a959a0
{
    int operator()(const Item140a959a0& item, uint32_t value) const;

    int32_t* total;                       // 00
    ValueSmallArray140a959a0* values;     // 08
};

int Collector140a959a0::operator()(const Item140a959a0& item, uint32_t value) const
{
    *total += item.amount;
    values->push_back(value);
    return 1;
}
}   // namespace f4m_140a959a0

// @f4 0x140a95a40
// <lambda_b0f377e19c8651595a730af915aa861f>::operator()   hudquickcontainerdatamodel.cpp:1133
namespace f4m_140a95a50 {
// Collector callback: appends each reported 32-bit value to the captured BSTSmallArray (16 bytes inline) and
// keeps going (returns 1). Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class ValueSmallArray140a95a50 : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
public:
    void push_back(uint32_t value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
        uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (index != 0xFFFFFFFF) {
            uint32_t* items = (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap;
            new (&items[index]) uint32_t(value);
        }
    }
};

struct Collector140a95a50
{
    int operator()(void* source, uint32_t value) const;

    ValueSmallArray140a95a50* values;
};

int Collector140a95a50::operator()(void* source, uint32_t value) const
{
    values->push_back(value);
    return 1;
}
}   // namespace f4m_140a95a50

// @f4 0x140a96040
// <lambda_9e6bff8b1a74fabc665ec2088b6c2eac>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140a96050 {
// A small array of 16-bit indices that keeps up to four of them inline.  src: reasoned name
struct SmallIndexArray {
    const uint16_t* Data() const {
        return (capacity & 0x80000000) ? inlineData : heapData;
    }

    uint32_t capacity;
    union {
        uint16_t* heapData;
        uint16_t inlineData[4];
    };
    uint32_t size;
};

// The owner of the index list.  src: reasoned name
struct IndexListOwner {
    void* vtable;
    SmallIndexArray indices;
};

int lambda_c4ac2de4_op_call(void* context, void* item, uint32_t position);

// Visits every item, forwarding only those whose position is in the owner's index list.  src: reasoned name
struct IndexedItemVisitor {
    int operator()(void* item);

    IndexListOwner* owner;
    uint32_t* nextIndex;
    uint32_t* position;
    void* context;
};

int IndexedItemVisitor::operator()(void* item)
{
    int result = 1;
    if (owner->indices.Data()[*nextIndex] == *position) {
        result = lambda_c4ac2de4_op_call(context, item, *position);
        ++*nextIndex;
        if (result == 1 && *nextIndex == owner->indices.size) {
            result = 0;
        }
    }
    ++*position;
    return result;
}
}   // namespace f4m_140a96050

// @f4 0x140a960e0
// <lambda_49a499eaaacc6a9ffc017933e91c6e65>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140a960f0 {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t lambda_b0f377e1_op_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t lambda_49a499ea_op_call(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = lambda_b0f377e1_op_call(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace f4m_140a960f0

// @f4 0x140a96180
// <lambda_c6d5208141a8f8e131c7d218662d2f99>::operator()   tesobjectrefr.h:1015
namespace f4m_140a96190 {
// Per-item callback: 1 for no item. Otherwise points the first captured object at the item's data (and gives its
// child the item's count, at least 1), hands it to the second captured object (+0x10, with its +0x1c reset) for
// BGSInventoryItem_ForEachStack, and returns whether the threshold DAT_14372a848 is above the result (+0x18). Real names unknown.

extern const float DAT_14372a848;

struct Item140a96190
{
    uint32_t count;   // 00
    void* data;       // 08
};

struct Child140a96190
{
    char unk00[0x20];
    uint32_t count;   // 20
};

struct First140a96190
{
    void Set(void* newData, uint32_t count)
    {
        data = newData;
        if (child)
            child->count = count < 1 ? 1 : count;
    }

    void* data;              // 00
    Child140a96190* child;   // 08
};

struct Second140a96190;
void BGSInventoryItem_ForEachStack(First140a96190* first, Second140a96190* second);

struct Second140a96190
{
    bool Evaluate(First140a96190* newFirst)
    {
        first = newFirst;
        unk1c = 0;
        BGSInventoryItem_ForEachStack(newFirst, this);
        return DAT_14372a848 > result;
    }

    char unk00[0x10];
    First140a96190* first;   // 10
    float result;            // 18
    uint32_t unk1c;          // 1c
};


struct Callback140a96190
{
    uint32_t operator()(const Item140a96190* item) const;

    First140a96190* first;     // 00
    Second140a96190* second;   // 08
};

uint32_t Callback140a96190::operator()(const Item140a96190* item) const
{
    uint32_t result = 1;
    if (item) {
        first->Set(item->data, item->count);
        result = second->Evaluate(first);
    }
    return result;
}
}   // namespace f4m_140a96190

// @f4 0x140a97470
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::CopyTo<unsigned short,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:166
namespace f4m_140a97480 {
template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> > : public BSTSmallArrayHeapAllocator<8>, public BSTArrayBase
{
    typedef uint16_t T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a97480
template <>
bool BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> >::CopyTo<uint16_t, BSTSmallArrayHeapAllocator<8> >(BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140a97480

// @f4 0x140a975f0
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::CopyTo<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >   bstarray.inl:166
namespace f4m_140a97600 {
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

private:
    const char* pData;
};

class InventoryItemDisplayData
{
public:
    BSFixedStringCS itemName;  // 0x00
    uint32_t uiItemCount;      // 0x08
    uint32_t uiEquipState;     // 0x0C
    uint32_t uiFilterFlag;     // 0x10
    bool bLegendary;           // 0x14
    bool bFavorite;            // 0x15
    bool bTaggedForSearch;     // 0x16
    bool bBetterThanEquipped;  // 0x17
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t QCapacity() const { return uiCapacity; }

    const void* QBuffer() const
    {
        return bLocal ? static_cast<const void*>(localBuffer) : pHeapBuffer;
    }

    void* QBuffer()
    {
        return bLocal ? static_cast<void*>(localBuffer) : pHeapBuffer;
    }

private:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pHeapBuffer;
        char localBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()) + size);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a97600
template <>
template <>
bool BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >::CopyTo<
    InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >(
        BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >(&arDestArray),
                                      uiCapacity, size, sizeof(InventoryItemDisplayData))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140a97600

// @f4 0x140a98240
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::HealthiestBatteryCollector>   bstarray.h:688
namespace f4m_140a98250 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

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
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    void* pStackData;
};

namespace
{
    // Finds the power armor battery stack with the most charge.  src: PC_PDB_2019 (HealthiestBatteryCollector; layout
    // from its use: the current item at 0x10, the best charge at 0x18, the stack index at 0x1c)
    class HealthiestBatteryCollector
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        const BGSInventoryItem* pBestItem;
        unsigned int uiBestStackID;
        unsigned int uiPad0C;
        const BGSInventoryItem* pCurrItem;
        float fBestHealth;
        unsigned int uiStackID;
    };
}

extern const float DAT_14372a848;   // the full battery charge (100)

BSContainer::ForEachResult BGSInventoryItem_ForEachStack(const BGSInventoryItem& arItem, HealthiestBatteryCollector& arFunctor);   // BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>

// Visits the item's stacks; stops once a full battery was found.
inline BSContainer::ForEachResult HealthiestBatteryCollector::operator()(const BGSInventoryItem& arItem)
{
    pCurrItem = &arItem;
    uiStackID = 0;
    BGSInventoryItem_ForEachStack(arItem, *this);
    if (fBestHealth < DAT_14372a848)
        return BSContainer::Continue;
    return BSContainer::Stop;
}

// BSTArray<BGSInventoryItem>::ForEach<HealthiestBatteryCollector>: visits the items until the functor stops.
// src: PC_PDB_2019 0x140a98250
BSContainer::ForEachResult BSTArray_ForEach_2(const BSTArray<BGSInventoryItem>& arItems, HealthiestBatteryCollector& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140a98250

// @f4 0x140a983a0
// TESContainer::ForEachContainerObject<<lambda_c6d5208141a8f8e131c7d218662d2f99> >   tescontainer.h:183
namespace f4m_140a983b0 {
namespace BSContainer {enum ForEachResult{kStop,kContinue};}
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class TESBoundObject;
class ExtraDataList;
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;};
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
namespace {
class HealthiestBatteryCollector {
public:TESBoundObject* pBestObj;unsigned int uiBestStackID;const BGSInventoryItem* pCurrItem;float fBestHealth;unsigned int uiStackID;
};
}
// BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>, whose name is not yet bound.
BSContainer::ForEachResult BGSInventoryItem_ForEachStack(const BGSInventoryItem*,HealthiestBatteryCollector&);
extern float DAT_14372a848;
struct ItemBatteryVisitor {
 mutable HealthiestBatteryCollector collector;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  collector.pCurrItem=&item;collector.uiStackID=0;
  BGSInventoryItem_ForEachStack(&item,collector);
  return static_cast<BSContainer::ForEachResult>(DAT_14372a848>collector.fBestHealth);
 }
};
struct ContainerBatteryVisitor {
 BGSInventoryItem& item;ItemBatteryVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140a983b0
// src: reasoned name for the container battery visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerBatteryVisitor>(const ContainerBatteryVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_140a983b0

// @f4 0x140a98460
// ExtraDataList::ForEachDroppedItem<<lambda_bba0e22ebf88619a891ea9a12638ea7e> >   extradatalist.h:1110
namespace f4m_140a98470 {
// ExtraDataList_ForEachDroppedItem: ExtraDataList::ForEachDroppedItem<lambda>  // src: PC_PDB_2019 0x140a98470

struct TESObjectREFR;

struct DropItemHandle
{
    unsigned int iBits;
};

typedef BSSimpleList<DropItemHandle> DroppedItemList;

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

struct DropItemFunc
{
    void* arContainer;
    bool* addedTempItem;
};

// BSHandleRefObject subobject of TESObjectREFR. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

// Layout of TESObjectREFR for the fields this walk touches. // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad0[0x10];
    unsigned int iFormFlags; // +0x10
    char pad1[0x0c];
    BSHandleRefObject handleRefObject; // +0x20
    char pad2[0xb0];
    void* dataObjectReference; // +0xe0
    char pad3[0x18];
    void* extraListPtr; // +0x100
};

struct BGSInventoryItem
{
    char itemData[0x10];
};

extern "C" {
DroppedItemList* ExtraDataList_GetDroppedItemList(void* extraDataList);
__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned int* handle, BSPointerHandleSmartPointer* out);
bool ExtraDataList_GetIsPlayableDroppedWeapon(TESObjectREFR* object);
void BGSInventoryItem_ctor(void* item, void* form, void* extraList, unsigned int count);
void TESObjectREFR_AddTemporaryInventoryItem(void* container, void* item);
void BGSInventoryItem_dtor(void* item);
void BSSimpleList_RemoveAll(void* list, void* unused1, void* unused2);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool useTempAllocator);
}

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void ExtraDataList_ForEachDroppedItem(void* thisPtr, const DropItemFunc* arFunc)
{
    DroppedItemList* dropped = ExtraDataList_GetDroppedItemList(thisPtr);
    if (dropped != nullptr)
    {
        DropItemHandle href;
        BSPointerHandleSmartPointer spref;
        while (dropped != nullptr)
        {
            if (dropped->m_item.iBits == 0)
                break;

            href.iBits = dropped->m_item.iBits;
            spref.m_pObject = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_2(&href.iBits, &spref);
            TESObjectREFR* object = spref.m_pObject;
            if (object != nullptr)
            {
                if (ExtraDataList_GetIsPlayableDroppedWeapon(object))
                {
                    unsigned int formFlags = object->iFormFlags;
                    unsigned char batteryFlag = (unsigned char)((formFlags >> 11) & 1);
                    unsigned char questFlag = (unsigned char)((formFlags >> 5) & 1);
                    if (batteryFlag == 0 && questFlag == 0)
                    {
                        BGSInventoryItem item;
                        BGSInventoryItem_ctor(&item, object->dataObjectReference, object->extraListPtr, 1);
                        TESObjectREFR_AddTemporaryInventoryItem(arFunc->arContainer, &item);
                        *arFunc->addedTempItem = true;
                        BGSInventoryItem_dtor(&item);
                    }
                }

                dropped = dropped->m_pkNext;
                BSHandleRefObject* refObject = &object->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
                    refObject->DeleteThis();
            }
            else
            {
                DroppedItemList* next = dropped->m_pkNext;
                if (next != nullptr)
                {
                    dropped->m_pkNext = next->m_pkNext;
                    dropped->m_item.iBits = next->m_item.iBits;
                    next->m_pkNext = nullptr;
                    BSSimpleList_RemoveAll(next, nullptr, nullptr);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, next, false);
                }
                else
                {
                    dropped->m_item.iBits = 0;
                }
            }
        }
    }
}
}   // namespace f4m_140a98470

// @f4 0x140a98680
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_b0f377e19c8651595a730af915aa861f> >   inventoryuseruiinterface.h:95
namespace f4m_140a98690 {
struct InventoryInterfaceHandle
{
    uint64_t value;
};

struct BGSInventoryItem;
struct BGSInventoryInterface;

extern BGSInventoryInterface* DAT_1458d4980;

const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface* interface, const InventoryInterfaceHandle& handle);

struct lambda_9e6bff8b1a74fabc665ec2088b6c2eac
{
    const InventoryInterfaceHandle* handle;
    uint32_t* itemStackID;
    uint32_t* ourStackID;
    const void* functor;
};

void BGSInventoryItem_ForEachStack_2(const BGSInventoryItem* item, const lambda_9e6bff8b1a74fabc665ec2088b6c2eac& functor);

struct InventoryUserUIInterfaceEntry
{
    InventoryInterfaceHandle hInvHandle;
    uint8_t usStackIndexA[24];

};

void InventoryUserUIInterfaceEntry_ForEachEntryStack(const InventoryUserUIInterfaceEntry* self, const void* arFunctor)
{
    const BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, self->hInvHandle);
    if (item) {
        uint32_t uiitemStackID = 0;
        uint32_t uiourStackID = 0;
        lambda_9e6bff8b1a74fabc665ec2088b6c2eac functor;
        functor.handle = &self->hInvHandle;
        functor.itemStackID = &uiitemStackID;
        functor.ourStackID = &uiourStackID;
        functor.functor = arFunctor;
        BGSInventoryItem_ForEachStack_2(item, functor);
    }
}
}   // namespace f4m_140a98690

// @f4 0x140a986f0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_c4ac2de4f7b30c1b0afc96df90aed784> >   inventoryuseruiinterface.h:95
namespace f4m_140a98700 {
struct InventoryInterfaceHandle
{
    uint64_t value;
};

struct BGSInventoryItem;
struct BGSInventoryInterface;

extern BGSInventoryInterface* DAT_1458d4980;

const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface* interface, const InventoryInterfaceHandle& handle);

struct lambda_9e6bff8b1a74fabc665ec2088b6c2eac
{
    const InventoryInterfaceHandle* handle;
    uint32_t* itemStackID;
    uint32_t* ourStackID;
    const void* functor;
};

void BGSInventoryItem_ForEachStack_3(const BGSInventoryItem* item, const lambda_9e6bff8b1a74fabc665ec2088b6c2eac& functor);

struct InventoryUserUIInterfaceEntry
{
    InventoryInterfaceHandle hInvHandle;
    uint8_t usStackIndexA[24];

    void ForEachEntryStack(const void* arFunctor) const;
};

// src: PC_PDB_2019 0x140a98700
void InventoryUserUIInterfaceEntry::ForEachEntryStack(const void* arFunctor) const
{
    const BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, hInvHandle);
    if (item) {
        uint32_t uiitemStackID = 0;
        uint32_t uiourStackID = 0;
        lambda_9e6bff8b1a74fabc665ec2088b6c2eac functor;
        functor.handle = &hInvHandle;
        functor.itemStackID = &uiitemStackID;
        functor.ourStackID = &uiourStackID;
        functor.functor = arFunctor;
        BGSInventoryItem_ForEachStack_3(item, functor);
    }
}
}   // namespace f4m_140a98700

// @f4 0x140a98ae0
// BGSInventoryItem::ForEachStack<<lambda_49a499eaaacc6a9ffc017933e91c6e65> >   bgsinventoryitem.h:265
namespace f4m_140a98af0 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 lambda_b0f377e1_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 BGSInventoryItem_ForEachStack_2(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = lambda_b0f377e1_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140a98af0

// @f4 0x140a98b90
// BGSInventoryItem::ForEachStack<<lambda_9e6bff8b1a74fabc665ec2088b6c2eac> >   bgsinventoryitem.h:265
namespace f4m_140a98ba0 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 lambda_c4ac2de4_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 BGSInventoryItem_ForEachStack_3(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = lambda_c4ac2de4_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140a98ba0

// @f4 0x140a9f100
// BSTCachedCalculation<<lambda_ceaaa464ce59300213030e2cc19335c0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f110 {
class CachedByteKey;

uint8_t lambda_7523a3a4_op_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_op_call_39(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, lambda_7523a3a4_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9f110

// @f4 0x140a9f370
// BSTCachedCalculation<<lambda_ed4f5924dfd3ea63ec9e8a79992ab3f4> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f380 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_46();
};

uint8_t lambda_ed4f5924_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_46()
{
    if (!ready) {
        value = lambda_ed4f5924_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f380

// @f4 0x140a9f490
// BSTCachedCalculation<<lambda_f37007fb35cded416410319f8be137b6> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f4a0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_48();
};

uint8_t lambda_f37007fb_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_48()
{
    if (!ready) {
        value = lambda_f37007fb_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f4a0

// @f4 0x140a9f5e0
// BSTCachedCalculation<<lambda_fe182d9de1d09ef0bc25aeb21a9db7b0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f5f0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_52();
};

uint8_t lambda_fe182d9d_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_52()
{
    if (!ready) {
        value = lambda_fe182d9d_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f5f0

// @f4 0x140a9f680
// `anonymous namespace'::HealthiestBatteryCollector::operator()   hudquickcontainerdatamodel.cpp:322
namespace f4m_140a9f690 {
extern "C" void BGSInventoryItem_ForEachStack(void* a, void* b);

struct Cls_140a9f690 {
    uint8_t unk00[0x10];
    void* unk10;
    float unk18;
    uint32_t unk1c;
};

extern "C" uint32_t HealthiestBatteryCollector_op_call(Cls_140a9f690* self, void* arg)
{
    self->unk10 = arg;
    self->unk1c = 0;
    BGSInventoryItem_ForEachStack(arg, self);
    return 100.0f > self->unk18;
}
}   // namespace f4m_140a9f690

// @f4 0x140a9f6c0
// `anonymous namespace'::HealthiestBatteryCollector::operator()   hudquickcontainerdatamodel.cpp:333
namespace f4m_140a9f6d0 {
uint64_t PowerArmor_IsPowerArmorBattery(uint64_t);
float ExtraDataList_GetHealthPerc(uint64_t);

extern float DAT_14372a848;

uint64_t HealthiestBatteryCollector_op_call_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    const uint64_t callResult231 = PowerArmor_IsPowerArmorBattery(value201);
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        const float callResult361 = ExtraDataList_GetHealthPerc(value321);
        if (callResult361 >= _mm_cvtss_f32(_mm_setzero_ps())) {
            const float value571 = *reinterpret_cast<const float*>(arg1 + 0x18);
            if (!(!(callResult361 > value571))) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value631);
                const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
                *reinterpret_cast<float*>(arg1 + 0x18) = callResult361;
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value701;
                *reinterpret_cast<uint64_t*>(arg1) = value671;
            }
        } else {
            const float value491 = DAT_14372a848;
            const float value571 = *reinterpret_cast<const float*>(arg1 + 0x18);
            if (!(!(value491 > value571))) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value631);
                const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
                *reinterpret_cast<float*>(arg1 + 0x18) = value491;
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value701;
                *reinterpret_cast<uint64_t*>(arg1) = value671;
            }
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x1c) + 1);
    const float value871 = DAT_14372a848;
    const float value971 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return static_cast<uint8_t>(value871 > value971);
}
}   // namespace f4m_140a9f6d0

// @f4 0x142a80ab0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a80ac0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a80ac0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a80ac0

// @f4 0x142a80b50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a80b60 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a80b60

// @f4 0x142a80bb0
// `anonymous namespace'::`dynamic initializer for 'craft_SC''   hudquickcontainerdatamodel.cpp:209
namespace f4m_142a80bc0 {
struct BSFixedString;
extern BSFixedString craft_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_craft_SC();
int atexit_f(void (*function)());

// Builds the global "$CRAFT" string and schedules its release.  src: STRING "$CRAFT"
int init_craft_SC()
{
    BSFixedStringCS_ctor_3(&craft_SC_f, "$CRAFT");
    return atexit_f(destroy_craft_SC);
}
}   // namespace f4m_142a80bc0

// @f4 0x142a80be0
// `anonymous namespace'::`dynamic initializer for 'enter_SC''   hudquickcontainerdatamodel.cpp:206
namespace f4m_142a80bf0 {
struct BSFixedString;
extern BSFixedString enter_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_enter_SC();
int atexit_f(void (*function)());

// Builds the global "$ENTER" string and schedules its release.  src: STRING "$ENTER"
int init_enter_SC()
{
    BSFixedStringCS_ctor_3(&enter_SC_f, "$ENTER");
    return atexit_f(destroy_enter_SC);
}
}   // namespace f4m_142a80bf0

// @f4 0x142a80c90
// `anonymous namespace'::`dynamic initializer for 'steal_SC''   hudquickcontainerdatamodel.cpp:210
namespace f4m_142a80ca0 {
struct BSFixedString;
extern BSFixedString steal_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_steal_SC();
int atexit_f(void (*function)());

// Builds the global "$STEAL" string and schedules its release.  src: STRING "$STEAL"
int init_steal_SC()
{
    BSFixedStringCS_ctor_3(&steal_SC_f, "$STEAL");
    return atexit_f(destroy_steal_SC);
}
}   // namespace f4m_142a80ca0

// @f4 0x142a80cc0
// `anonymous namespace'::`dynamic initializer for 'take_SC''   hudquickcontainerdatamodel.cpp:205
namespace f4m_142a80cd0 {
struct BSFixedString;
extern BSFixedString take_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_take_SC();
int atexit_f(void (*function)());

// Builds the global "$TAKE" string and schedules its release.  src: STRING "$TAKE"
int init_take_SC()
{
    BSFixedStringCS_ctor_3(&take_SC_f, "$TAKE");
    return atexit_f(destroy_take_SC);
}
}   // namespace f4m_142a80cd0

// @f4 0x142a80cf0
// `anonymous namespace'::`dynamic initializer for 'talk_SC''   hudquickcontainerdatamodel.cpp:207
namespace f4m_142a80d00 {
struct BSFixedString;
extern BSFixedString talk_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_talk_SC();
int atexit_f(void (*function)());

// Builds the global "$TALK" string and schedules its release.  src: STRING "$TALK"
int init_talk_SC()
{
    BSFixedStringCS_ctor_3(&talk_SC_f, "$TALK");
    return atexit_f(destroy_talk_SC);
}
}   // namespace f4m_142a80d00

// @f4 0x142a80de0
// `anonymous namespace'::`dynamic initializer for 'workshop_SC''   hudquickcontainerdatamodel.cpp:208
namespace f4m_142a80df0 {
struct BSFixedString;
extern BSFixedString workshop_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_workshop_SC();
int atexit_f(void (*function)());

// Builds the global "$WORKSHOP" string and schedules its release.  src: STRING "$WORKSHOP"
int init_workshop_SC()
{
    BSFixedStringCS_ctor_3(&workshop_SC_f, "$WORKSHOP");
    return atexit_f(destroy_workshop_SC);
}
}   // namespace f4m_142a80df0

// @f4 0x142bcab30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcab40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bcab40

// @f4 0x142bcab90
// `anonymous namespace'::`dynamic atexit destructor for 'craft_SC''
namespace f4m_142bcaba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char craft_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_craft_SC() { BSFixedStringCS_dtor(&craft_SC_f); }
}   // namespace f4m_142bcaba0

// @f4 0x142bcaba0
// `anonymous namespace'::`dynamic atexit destructor for 'enter_SC''
namespace f4m_142bcabb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char enter_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_enter_SC() { BSFixedStringCS_dtor(&enter_SC_f); }
}   // namespace f4m_142bcabb0

// @f4 0x142bcabb0
// `anonymous namespace'::`dynamic atexit destructor for 'steal_SC''
namespace f4m_142bcabc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char steal_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_steal_SC() { BSFixedStringCS_dtor(&steal_SC_f); }
}   // namespace f4m_142bcabc0

// @f4 0x142bcabc0
// `anonymous namespace'::`dynamic atexit destructor for 'take_SC''
namespace f4m_142bcabd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char take_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_take_SC() { BSFixedStringCS_dtor(&take_SC_f); }
}   // namespace f4m_142bcabd0

// @f4 0x142bcabd0
// `anonymous namespace'::`dynamic atexit destructor for 'talk_SC''
namespace f4m_142bcabe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char talk_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_talk_SC() { BSFixedStringCS_dtor(&talk_SC_f); }
}   // namespace f4m_142bcabe0

// @f4 0x142bcac20
// `anonymous namespace'::`dynamic atexit destructor for 'workshop_SC''
namespace f4m_142bcac30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char workshop_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_workshop_SC() { BSFixedStringCS_dtor(&workshop_SC_f); }
}   // namespace f4m_142bcac30
