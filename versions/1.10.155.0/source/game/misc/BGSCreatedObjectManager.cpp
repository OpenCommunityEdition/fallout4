#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x140d139a0
// BGSCreatedObjectManager::BGSCreatedObjectManager   bgscreatedobjectmanager.cpp:146
namespace f4m_140d139b0 {
// src: PC_PDB_2019 0x140d139b0
void BSTArrayHeapAllocator_ctor(void* allocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* base);      // BSTArrayBase::BSTArrayBase

class BGSCreatedObjectManager;
extern BGSCreatedObjectManager* DAT_1458d0788; // BSTSingletonSDM<BGSCreatedObjectManager>::pinstanceS
extern unsigned int DAT_14378a7a0; // scatter table sentinel (0xdeadbeef)
extern unsigned int DAT_14378a7a4; // scatter table sentinel (0xdeadbeef)

struct ScatterTable_140d139b0
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable_140d139b0(void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}
};

struct Array_140d139b0
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array_140d139b0()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&uiSize);
    }
};

template <class T> class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_1458d0788 = (T*)this; }
    char pad[8];
};

struct SpinLock_140d139b0 : BSSpinLock
{
    SpinLock_140d139b0() { owningThread = 0; lockCount = 0; }
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager>
{
public:
    BGSCreatedObjectManager();
    Array_140d139b0 kArrayA;          // +0x08
    Array_140d139b0 kArrayB;          // +0x20
    ScatterTable_140d139b0 kTableA;   // +0x38
    ScatterTable_140d139b0 kTableB;   // +0x68
    ScatterTable_140d139b0 kTableC;   // +0x98
    SpinLock_140d139b0 kLock;         // +0xc8
};

BGSCreatedObjectManager::BGSCreatedObjectManager()
    : kTableA(&DAT_14378a7a4), kTableB(&DAT_14378a7a4), kTableC(&DAT_14378a7a0)
{
}
}   // namespace f4m_140d139b0

// @f4 0x140d13a50
// BGSCreatedObjectManager::~BGSCreatedObjectManager   bgscreatedobjectmanager.cpp:151
namespace f4m_140d13a60 {
class BGSCreatedObjectManager;
extern BGSCreatedObjectManager* DAT_1458d0788;

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class MagicItemDataArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~MagicItemDataArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct BSTScatterTableBase_FUN_140d174c0 { ~BSTScatterTableBase_FUN_140d174c0() throw(); };
struct BSTScatterTableBase_FUN_140d17580 { ~BSTScatterTableBase_FUN_140d17580() throw(); };

struct MagicItemDataMap
{
    char pad00[8];
    BSTScatterTableBase_FUN_140d174c0 table;
    char pad08[0x30 - 8 - 1];
};

struct MagicItemSet
{
    char pad00[8];
    BSTScatterTableBase_FUN_140d17580 table;
    char pad08[0x30 - 8 - 1];
};

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM() throw() { DAT_1458d0788 = 0; }
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager>
{
public:
    ~BGSCreatedObjectManager() throw();
    void ClearAllData() throw();

    char pad00[8];
    MagicItemDataArray WeaponEnchantmentsA;     // 0x08
    MagicItemDataArray ArmorEnchantmentsA;      // 0x20
    MagicItemDataMap Potions;                   // 0x38
    MagicItemDataMap Poisons;                   // 0x68
    MagicItemSet QueuedDeleteMagicItems;        // 0x98
    char pad[8];
};

// src: PC_PDB_2019 0x140d13a60
BGSCreatedObjectManager::~BGSCreatedObjectManager() throw()
{
    ClearAllData();
}
}   // namespace f4m_140d13a60

// @f4 0x140d13af0
// BGSCreatedObjectManager::ClearAllData   bgscreatedobjectmanager.cpp:157
namespace f4m_140d13b00 {
class MagicItem : public TESForm {};
class TESDataHandler {
public:
  void ReleaseForm(TESForm *);
};
extern TESDataHandler *DAT_1458cf080;
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void FreeFunc_RunOn(void *, void *);
extern void BSTScatterTableBase_ForEachImpl(void *, void *);

class BGSCreatedObjectManager {
  struct CreatedMagicItemData {
    MagicItem *pCreatedItem;
    unsigned uiCount;
  };
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    CreatedMagicItemData *begin() const {
      return empty() ? 0 : static_cast<CreatedMagicItemData *>(data);
    }
    CreatedMagicItemData *end() const {
      return empty() ? 0 : static_cast<CreatedMagicItemData *>(data) + size;
    }
  };
  struct FreeFunc {
    void operator()(CreatedMagicItemData &item) {
      MagicItem *form = item.pCreatedItem;
      DAT_1458cf080->ReleaseForm(form);
      delete form;
      item.pCreatedItem = 0;
    }
  };
  struct MapEntry {
    unsigned key;
    CreatedMagicItemData value;
    MapEntry *next;
  };
  struct ScatterKernel {
    char kernelState[4];
    unsigned uiSize, uiFree, uiLastFree;
    MapEntry *pTerminator;
  };
  struct HeapAllocator {};
  struct ScatterTable : ScatterKernel, HeapAllocator {
    char allocatorState[8];
    MapEntry *pTable;
    void clear(FreeFunc &freefunc, bool releaseMemory) {
      BSTScatterTableBase_ForEachImpl(this, &freefunc);
      if (pTable) {
        MapEntry *slot = pTable;
        for (unsigned i = uiSize; i; ++slot) {
          --i;
          if (slot->next) {
            extern void BSTScatterTableKernel_NoOpFunctor(unsigned const &,
                                      CreatedMagicItemData const &);
            BSTScatterTableKernel_NoOpFunctor(slot->key, slot->value);
            slot->next = 0;
          }
        }
        if (releaseMemory) {
          void *buffer = pTable;
          if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
          MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                        buffer, false);
          pTable = 0;
          uiSize = 0;
        }
      } else {
        uiSize = 0;
      }
      uiFree = uiLastFree = uiSize;
    }
  };
  struct MapBase {
    char mapState[8];
  };
  struct ItemMap : MapBase, ScatterTable {};
  char singleton;
  ItemArray WeaponEnchantmentsA, ArmorEnchantmentsA;
  ItemMap Potions, Poisons;
  char QueuedDeleteMagicItems[48];
  BSSpinLock DataLock;

public:
  void ClearAllData();
};

// src: PC_PDB_2019 0x140d13b00
void BGSCreatedObjectManager::ClearAllData() {
  FreeFunc freefunc;
  FreeFunc_RunOn(&freefunc, QueuedDeleteMagicItems);
  for (auto &item : WeaponEnchantmentsA)
    freefunc(item);
  if (WeaponEnchantmentsA.data) {
    WeaponEnchantmentsA.Deallocate();
    WeaponEnchantmentsA.size = 0;
  }
  for (auto &item : ArmorEnchantmentsA)
    freefunc(item);
  if (ArmorEnchantmentsA.data) {
    ArmorEnchantmentsA.Deallocate();
    ArmorEnchantmentsA.size = 0;
  }
  Potions.clear(freefunc, true);
  Poisons.clear(freefunc, true);
}
}   // namespace f4m_140d13b00

// @f4 0x140d13d20
// BGSCreatedObjectManager::SaveGame   bgscreatedobjectmanager.cpp:359
namespace f4m_140d13d30 {
// src: PC_PDB_2019 0x140d13d30

class BGSCreatedObjectManager;
class BGSSaveGameBuffer;
class EffectItem;

class MagicItem : public TESForm {
public:
    uint8_t pad20[0x78];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> EffectListA;
};

class EffectItem {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

class BGSSaveLoadBuffer {
public:
    char* pBuffer;
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveVariableSizedValue(uint32_t auiValue);

protected:
    void ExpandBuffer(uint32_t auiMinSize);

public:
    template <class T>
    void SaveBufferValue(T aValue) {
        uint32_t uiNewPos = iBufferPosition + static_cast<uint32_t>(sizeof(T));
        if (uiNewPos > iBufferSize) {
            ExpandBuffer(uiNewPos);
        }
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPos;
    }

    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

template <class T, template <class, class> class Allocator>
class BSTSingletonSDMBase {};

template <class T>
class BSTSingletonSDMOpStaticBuffer {};

template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
class BSTSingletonSDM {
public:
    uint8_t pad00[1];
};

template <class Key, class Value>
struct BSTDefaultScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    struct ConstIterator {
        const Entry* cur;
        const Entry* end;

        ConstIterator(const Entry* aCur, const Entry* aEnd) : cur(aCur), end(aEnd) {}

        ConstIterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        bool operator!=(const ConstIterator& aOther) const {
            return cur != aOther.cur;
        }

        bool GetValue(Value& aOut) const {
            if (!cur) {
                return false;
            }
            const uint64_t* pSrc = reinterpret_cast<const uint64_t*>(&cur->value);
            uint64_t uiLo = pSrc[0];
            uint64_t uiHi = pSrc[1];
            uint64_t* pDst = reinterpret_cast<uint64_t*>(&aOut);
            pDst[0] = uiLo;
            pDst[1] = uiHi;
            return true;
        }
    };

    uint8_t pad00[0x08];
    uint32_t uiUnknown08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFreeIndex;
    void* pSentinel;
    void* pUnknown20;
    Entry* pEntries;

    uint32_t size() const {
        return uiSize - uiFreeCount;
    }

    ConstIterator begin() const {
        const Entry* cur = 0;
        const Entry* endPtr = 0;
        if (pEntries) {
            endPtr = pEntries + uiSize;
            cur = pEntries;
            while ((cur < endPtr) ? !cur->next : false) {
                ++cur;
            }
        }
        return ConstIterator(cur, endPtr);
    }

    ConstIterator end() const {
        const Entry* endPtr = pEntries ? pEntries + uiSize : 0;
        return ConstIterator(endPtr, endPtr);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public Table<Key, Value> {
};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet {
public:
    uint8_t pad00[0x30];
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct CreatedMagicItemData {
        MagicItem* pItem;
        uint32_t uiRefCount;
    };

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTArray<CreatedMagicItemData, BSTArrayHeapAllocator> WeaponEnchantmentsA;
    BSTArray<CreatedMagicItemData, BSTArrayHeapAllocator> ArmorEnchantmentsA;
    BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable> Potions;
    BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable> Poisons;
    BSTSet<MagicItem*, BSTScatterTableDefaultHashPolicy> QueuedDeleteMagicItems;
    BSSpinLock DataLock;
};

namespace MagicItemCreationHelpers {
    void SaveCreatedItem(BGSSaveGameBuffer* apSaveGameBuffer, const BGSCreatedObjectManager::CreatedMagicItemData& aData);
}

static __forceinline void SaveCreatedItemInline(BGSSaveGameBuffer* apSaveGameBuffer, const BGSCreatedObjectManager::CreatedMagicItemData& aData) {
    if (aData.pItem) {
        apSaveGameBuffer->SaveFormID(aData.pItem, 0);
        apSaveGameBuffer->SaveBufferValue<uint32_t>(aData.uiRefCount);
        uint32_t uiEffectCount = aData.pItem->EffectListA.size;
        apSaveGameBuffer->SaveVariableSizedValue(uiEffectCount);
        for (uint32_t i = 0; i < uiEffectCount; ++i) {
            if (i < aData.pItem->EffectListA.size) {
                EffectItem* pEffect = static_cast<EffectItem* const*>(aData.pItem->EffectListA.data)[i];
                if (pEffect) {
                    pEffect->SaveGame(apSaveGameBuffer);
                }
            }
        }
    }
}

void BGSCreatedObjectManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    uint32_t uiWeaponCount = WeaponEnchantmentsA.size;
    apSaveGameBuffer->SaveVariableSizedValue(uiWeaponCount);
    for (uint32_t i = 0; i < uiWeaponCount; ++i) {
        MagicItemCreationHelpers::SaveCreatedItem(
            apSaveGameBuffer,
            static_cast<const CreatedMagicItemData*>(WeaponEnchantmentsA.data)[i]);
    }

    uint32_t uiArmorCount = ArmorEnchantmentsA.size;
    apSaveGameBuffer->SaveVariableSizedValue(uiArmorCount);
    for (uint32_t i = 0; i < uiArmorCount; ++i) {
        MagicItemCreationHelpers::SaveCreatedItem(
            apSaveGameBuffer,
            static_cast<const CreatedMagicItemData*>(ArmorEnchantmentsA.data)[i]);
    }

    CreatedMagicItemData createdData;
    CreatedMagicItemData* apData[1] = { &createdData };
    apSaveGameBuffer->SaveVariableSizedValue(Potions.size());
    for (BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable>::ConstIterator it = Potions.begin();
         it != Potions.end();
         ++it) {
        if (it.GetValue(*apData[0])) {
            SaveCreatedItemInline(apSaveGameBuffer, *apData[0]);
        }
    }

    apSaveGameBuffer->SaveVariableSizedValue(Poisons.size());
    for (BSTHashMap<unsigned int, CreatedMagicItemData, BSTDefaultScatterTable>::ConstIterator it = Poisons.begin();
         it != Poisons.end();
         ++it) {
        if (it.GetValue(*apData[0])) {
            SaveCreatedItemInline(apSaveGameBuffer, *apData[0]);
        }
    }
}
}   // namespace f4m_140d13d30

// @f4 0x140d14020
// BGSCreatedObjectManager::LoadGame   bgscreatedobjectmanager.cpp:538
namespace f4m_140d14030 {
class BGSLoadGameBuffer {
public:
  unsigned int LoadVariableSizedValue();
};
class MagicItem;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

struct SetEntry {
  MagicItem *key;
  SetEntry *next;
  SetEntry(MagicItem *const &item, SetEntry *link) {
    key = item;
    next = link;
  }
};
struct NoOpPreviousValueFunctor {};
struct SetKernel;
// Array insertion passes the same item address for the set key and value.
extern bool BSTScatterTableKernel_SetAt(SetKernel *self, SetEntry *apTable, unsigned int auiHashValue, MagicItem *const &aKey, MagicItem *const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
// Rehash takes the kernel immediately following the set policy.
extern void BSTScatterTableBase_Rehash(SetKernel *self);
struct Availability {
  unsigned int freeCount, freeIndex;
};
static __forceinline unsigned Hash(MagicItem *item) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, (unsigned __int64)item, 0);
  return crc;
}
struct SetKernel {
  __forceinline void Add(MagicItem *const &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key, 0);
    unsigned hashValue = crc;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt(this, entries, hashValue, key, key, handler))
      BSTScatterTableBase_Rehash(this);
  }
  unsigned int flags, capacity;
  Availability availability;
  SetEntry *sentinel;
  void *allocator;
  SetEntry *entries;
  __forceinline SetEntry *FreeSlot(SetEntry *table, unsigned mask) {
    SetEntry *slot = 0;
    unsigned int free = availability.freeCount;
    if (!free)
      return 0;
    do {
      const unsigned previous = --availability.freeIndex;
      availability.freeIndex = previous & mask;
      SetEntry *candidate = table + availability.freeIndex;
      if (!candidate->next)
        slot = candidate;
    } while (!slot);
    availability.freeCount = free - 1;
    return slot;
  }
  // Q14: The two map walks use different widths for the initial bucket mask.
  template<class Index>
  __forceinline bool SetAt(SetEntry *table, unsigned int hashValue, MagicItem *const &key) {
    if (!table)
      return false;
    const Index &mask = capacity - 1;
    SetEntry *entry = table + (hashValue & mask);
    if (!entry->next) {
      new (entry) SetEntry(key, sentinel);
      --availability.freeCount;
      return true;
    }
    SetEntry *item = entry;
    do {
      if (item->key == key)
        return true;
      item = item->next;
    } while (item != sentinel);
    SetEntry *slot = FreeSlot(table, capacity - 1);
    if (!slot) return false;
    const unsigned &home = Hash(entry->key);
    unsigned homeMask = capacity - 1;
    const size_t &index = home & homeMask;
    SetEntry *homeEntry = table + index;
    if (entry == homeEntry) {
      new (slot) SetEntry(key, entry->next);
      entry->next = slot;
    } else {
      while (homeEntry->next != entry)
        homeEntry = homeEntry->next;
      memcpy_s(slot, sizeof(SetEntry), entry, sizeof(SetEntry));
      homeEntry->next = slot;
      new (entry) SetEntry(key, sentinel);
    }
    return true;
  }
  template<class Index>
  __forceinline void Insert(MagicItem *const &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key, 0);
    unsigned hashValue = crc;
    while (!SetAt<Index>(entries, hashValue, key))
      BSTScatterTableBase_Rehash(this);
  }
};
struct MagicItemSet {
  void *policy;
  SetKernel kernel;
};

struct CreatedMagicItemData {
  MagicItem *pCreatedItem;
  unsigned uiCount;
};
struct MapEntry {
  unsigned int key;
  CreatedMagicItemData value;
  MapEntry *next;
};
struct MapKernel {
  unsigned int flags, capacity;
  unsigned __int64 availability;  // Free count and search index clear together.
  void *sentinel;
  void *allocator;
  MapEntry *entries;
  struct Iterator {
    bool IsEmpty() const { return entry < last && !entry->next; }
    MapEntry *entry, *last;
    __forceinline void Next() {
      do {
        ++entry;
      } while (IsEmpty());
    }
  };
  __forceinline Iterator Begin() {
    Iterator it = {0, 0};
    if (entries) {
      it.entry = entries;
      it.last = entries + capacity;
      while (it.IsEmpty())
        ++it.entry;
    }
    return it;
  }
  __forceinline MapEntry *End() { return entries ? entries + capacity : 0; }
};
// The map visitor passes the key and mapped record to this shared no-op.
extern void BSTScatterTableKernel_NoOpFunctor(const unsigned int &key, const CreatedMagicItemData &value);

struct CreatedMapTable {
  void *policy;
  MapKernel kernel;
};

struct MagicArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

class BGSCreatedObjectManager : public BSTSingletonSDM<BGSCreatedObjectManager, BSTSingletonSDMOpStaticBuffer> {
public:
  MagicArray WeaponEnchantmentsA;
  MagicArray ArmorEnchantmentsA;
  CreatedMapTable Potions;
  CreatedMapTable Poisons;
  MagicItemSet QueuedDeleteMagicItems;
  BSSpinLock DataLock;

protected:
  void LoadEnchantment(BGSLoadGameBuffer *apLoadGameBuffer, bool abWeapon);
  void LoadPotion(BGSLoadGameBuffer *apLoadGameBuffer, bool abPoison);
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140d14030
void BGSCreatedObjectManager::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  unsigned int weaponCount = WeaponEnchantmentsA.size;
  for (unsigned int i = 0; i < weaponCount; ++i) {
    CreatedMagicItemData *data = (CreatedMagicItemData *)WeaponEnchantmentsA.data + i;
    QueuedDeleteMagicItems.kernel.Add(data->pCreatedItem);
  }
  WeaponEnchantmentsA.Clear();
  unsigned int armorCount = ArmorEnchantmentsA.size;
  for (unsigned int i = 0; i < armorCount; ++i) {
    CreatedMagicItemData *data = (CreatedMagicItemData *)ArmorEnchantmentsA.data + i;
    QueuedDeleteMagicItems.kernel.Add(data->pCreatedItem);
  }
  ArmorEnchantmentsA.Clear();
  {
    for (MapKernel::Iterator it = Potions.kernel.Begin(); it.entry != Potions.kernel.End(); it.Next()) {
      CreatedMagicItemData createdData = {0, 0};
      if (it.entry)
        createdData = it.entry->value;
      QueuedDeleteMagicItems.kernel.Insert<unsigned>(createdData.pCreatedItem);
    }
    MapEntry *entry = Potions.kernel.entries;
    if (entry) {
      for (unsigned int remaining = Potions.kernel.capacity; remaining--; ++entry) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
          entry->next = 0;
        }
      }
      MapEntry *table = Potions.kernel.entries;
      MemoryManager::Instance().Deallocate(table, false);
      Potions.kernel.entries = 0;
    }
    Potions.kernel.capacity = 0;
    Potions.kernel.availability = 0;
  }

  {
    for (MapKernel::Iterator it = Poisons.kernel.Begin(); it.entry != Poisons.kernel.End(); it.Next()) {
      CreatedMagicItemData createdData = {0, 0};
      if (it.entry)
        createdData = it.entry->value;
      QueuedDeleteMagicItems.kernel.Insert<size_t>(createdData.pCreatedItem);
    }
    MapEntry *entry = Poisons.kernel.entries;
    if (entry) {
      for (unsigned int remaining = Poisons.kernel.capacity; remaining--; ++entry) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
          entry->next = 0;
        }
      }
      MapEntry *table = Poisons.kernel.entries;
      MemoryManager::Instance().Deallocate(table, false);
      Poisons.kernel.entries = 0;
    }
    Poisons.kernel.capacity = 0;
    Poisons.kernel.availability = 0;
  }
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadEnchantment(apLoadGameBuffer, true);
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadEnchantment(apLoadGameBuffer, false);
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadPotion(apLoadGameBuffer, false);
  for (unsigned i = 0, count = apLoadGameBuffer->LoadVariableSizedValue(); i < count; ++i)
    LoadPotion(apLoadGameBuffer, true);
}
}   // namespace f4m_140d14030

// @f4 0x140d14730
// BGSCreatedObjectManager::PerformQueuedDeletes   bgscreatedobjectmanager.cpp:596
namespace f4m_140d14740 {
void FreeFunc_RunOn(uint64_t*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSCreatedObjectManager_PerformQueuedDeletes(char* arg0)
{
    uint64_t out1;
    FreeFunc_RunOn(&out1, (arg0 + 0x98));
}
}   // namespace f4m_140d14740

// @f4 0x140d14750
// BGSCreatedObjectManager::AddWeaponEnchantment   bgscreatedobjectmanager.cpp:605
namespace f4m_140d14760 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140d14760 {
    uint8_t unk00[8];
    uint8_t sub8[0xc0];
    BSSpinLock lock;
};

extern "C" {
void MagicItemCreationHelpers_CreateNewEnchantment();
void* MagicItemCreationHelpers_AddCreatedItem(void* sub8, void* arg, void (*cb)(), uint8_t flag);
}

void* BGSCreatedObjectManager_AddWeaponEnchantment(Obj_140d14760* self, void* arg) {
    LockGuard guard(&self->lock);
    return MagicItemCreationHelpers_AddCreatedItem(self->sub8, arg, MagicItemCreationHelpers_CreateNewEnchantment, 1);
}
}   // namespace f4m_140d14760

// @f4 0x140d147e0
// BGSCreatedObjectManager::AddArmorEnchantment   bgscreatedobjectmanager.cpp:614
namespace f4m_140d147f0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140d147f0 {
    uint8_t unk00[0x20];
    uint8_t sub20[0xa8];
    BSSpinLock lock;
};

extern "C" {
void MagicItemCreationHelpers_CreateNewEnchantment();
void* MagicItemCreationHelpers_AddCreatedItem(void* sub20, void* arg, void (*cb)(), uint8_t flag);
}

void* BGSCreatedObjectManager_AddArmorEnchantment(Obj_140d147f0* self, void* arg) {
    LockGuard guard(&self->lock);
    return MagicItemCreationHelpers_AddCreatedItem(self->sub20, arg, MagicItemCreationHelpers_CreateNewEnchantment, 0);
}
}   // namespace f4m_140d147f0

// @f4 0x140d14870
// BGSCreatedObjectManager::AddPotion   bgscreatedobjectmanager.cpp:623
namespace f4m_140d14880 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140d14880 {
    uint8_t unk00[0x38];
    uint8_t sub38[0x90];
    BSSpinLock lock;
};

extern "C" {
void MagicItemCreationHelpers_CreateNewPotion();
void MagicItemCreationHelpers_AddCreatedItem_2(void* arg1, void* sub38, void* arg2, void (*cb)(), bool flag);
}

void BGSCreatedObjectManager_AddPotion(Obj_140d14880* self, void* arg1, void* arg2) {
    LockGuard guard(&self->lock);
    MagicItemCreationHelpers_AddCreatedItem_2(arg1, self->sub38, arg2, MagicItemCreationHelpers_CreateNewPotion, false);
}
}   // namespace f4m_140d14880

// @f4 0x140d14900
// BGSCreatedObjectManager::AddPoison   bgscreatedobjectmanager.cpp:632
namespace f4m_140d14910 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140d14910 {
    uint8_t unk00[0x68];
    uint8_t sub68[0x60];
    BSSpinLock lock;
};

extern "C" {
void MagicItemCreationHelpers_CreateNewPotion();
void MagicItemCreationHelpers_AddCreatedItem_2(void* arg1, void* sub68, void* arg2, void (*cb)(), bool flag);
}

void BGSCreatedObjectManager_AddPoison(Obj_140d14910* self, void* arg1, void* arg2) {
    LockGuard guard(&self->lock);
    MagicItemCreationHelpers_AddCreatedItem_2(arg1, self->sub68, arg2, MagicItemCreationHelpers_CreateNewPotion, true);
}
}   // namespace f4m_140d14910

// @f4 0x140d14990
// BGSCreatedObjectManager::DestroyEnchantment   bgscreatedobjectmanager.cpp:641
namespace f4m_140d149a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140d149a0
{
    explicit BSAutoLock_140d149a0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140d149a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Entry_140d149a0
{
    void* a;
    void* b;
};

struct EntryArray_140d149a0
{
    Entry_140d149a0* data;      // 0x0
    uint32_t capacity;          // 0x8
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

bool CreatedEnchantmentFinder_f(Entry_140d149a0* entry, void* key) throw();
void MagicItemCreationHelpers_DestroyCreatedItem(EntryArray_140d149a0* array, uint32_t index) throw();

struct Owner_140d149a0
{
    char pad00[8];
    EntryArray_140d149a0 first;     // 0x08
    EntryArray_140d149a0 second;    // 0x20
    char pad38[0xc8 - 0x38];
    BSSpinLock lock;                // 0xc8

    void BGSCreatedObjectManager_DestroyEnchantment(void* key, bool useFirst);
};

void Owner_140d149a0::BGSCreatedObjectManager_DestroyEnchantment(void* key, bool useFirst)
{
    if (!key)
        return;
    BSAutoLock_140d149a0 guard(&lock);
    EntryArray_140d149a0* array = useFirst ? &first : &second;
    uint32_t count = array->size;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < count && found == 0xffffffff; ++i)
    {
        if (CreatedEnchantmentFinder_f(&array->data[i], key))
            found = i;
    }
    MagicItemCreationHelpers_DestroyCreatedItem(array, found);
}
}   // namespace f4m_140d149a0

// @f4 0x140d14e90
// BGSCreatedObjectManager::InitEnchantment   bgscreatedobjectmanager.cpp:715
namespace f4m_140d14ea0 {
// Thread-local tag applied while a localized string is interned.
extern "C" __declspec(thread) int etMemContextS;

extern "C" void* BSTSingletonImplicit_QInstance();  // BGSDefaultObjectManager::QInstance  // src: PDB 1.10.155

struct EffectItem;

// BSTArray<EffectItem *, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {};

extern "C" void BGSCreatedObjectManager_SetEffectItemData(const EffectItemArray* arEffectDataA, void* arEnchantment);  // BGSCreatedObjectManager::SetEffectItemData  // src: PDB 1.10.155
extern "C" void BGSLocalizedString_SetString(void* arString, const char* apText);                        // BGSLocalizedString::SetString  // src: PDB 1.10.155

// The default-object table of BGSDefaultObjectManager.  // src: PDB 1.10.155
struct BGSDefaultObjectManager {
    uint8_t pad00[0x20];        // TESForm
    void* pObjectArray[394];    // 0x20
};

// An effect's effect setting.  // src: PDB 1.10.155
struct EffectSetting {
    uint8_t pad00[0x20];
    void* fullNameVftable;          // 0x20  TESFullName
};

// An enchantment's effect entry.  // src: PDB 1.10.155
struct EffectItem {
    uint8_t pad00[0x10];
    EffectSetting* pEffectSetting;  // 0x10
};

// The enchantment being initialized; only the fields used here.  // src: PDB 1.10.155
struct EnchantmentItem {
    void* vftable;                  // 0x00
    uint8_t pad08[0x60];
    void* fullNameVftable;          // 0x68  TESFullName
    uint8_t strFullName[0x28];      // 0x70  BGSLocalizedString
    EffectItemArray listOfEffects;  // 0x98
    int iHostileCount;              // 0xb0
};

typedef void (*CopyFormFn)(void* self, void* apForm);
typedef void (*SetCastingFn)(void* self, int aeValue);
typedef unsigned int (*GetNameLengthFn)(void* self);
typedef const char* (*GetNameFn)(void* self);

// BGSCreatedObjectManager::InitEnchantment  // src: PDB 1.10.155
void BGSCreatedObjectManager_InitEnchantment(EnchantmentItem* arEnchantment, const EffectItemArray* arEffectDataA, bool abWeapon)
{
    void* pDefaultObjects = BSTSingletonImplicit_QInstance();
    void* pCastingForm = ((BGSDefaultObjectManager*)pDefaultObjects)->pObjectArray[240 + (abWeapon ? -1 : 0)];

    void** vtable = *(void***)arEnchantment;
    if (pCastingForm != nullptr) {
        ((CopyFormFn)vtable[54])(arEnchantment, pCastingForm);
    } else {
        int weapon = abWeapon != 0;
        ((SetCastingFn)vtable[104])(arEnchantment, weapon);
        ((SetCastingFn)(*(void***)arEnchantment)[106])(arEnchantment, weapon);
    }

    if (arEffectDataA->size != 0) {
        BGSCreatedObjectManager_SetEffectItemData(arEffectDataA, arEnchantment);
    }

    void** fullNameVtable = *(void***)&arEnchantment->fullNameVftable;
    unsigned int nameLength = ((GetNameLengthFn)fullNameVtable[7])(&arEnchantment->fullNameVftable);
    if (nameLength != 0) {
        return;
    }
    if (arEnchantment->listOfEffects.size <= nameLength) {
        return;
    }

    EffectItem* pFirstEffect = *(EffectItem**)arEnchantment->listOfEffects.data;
    if (pFirstEffect == nullptr) {
        return;
    }

    EffectSetting* pEffectSetting = pFirstEffect->pEffectSetting;
    void** effectNameVtable = *(void***)&pEffectSetting->fullNameVftable;
    const char* pName = ((GetNameFn)effectNameVtable[8])(&pEffectSetting->fullNameVftable);

    int savedTag = etMemContextS;
    etMemContextS = 98;
    BGSLocalizedString_SetString(arEnchantment->strFullName, pName);
    etMemContextS = savedTag;
}
}   // namespace f4m_140d14ea0

// @f4 0x140d14f90
// BGSCreatedObjectManager::SetEffectItemData   bgscreatedobjectmanager.cpp:742
namespace f4m_140d14fa0 {
struct Element_140d14fa0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
};

struct Source_140d14fa0
{
    Element_140d14fa0* elements; 
    uint64_t unk08;              
    uint32_t count;              
};

struct Destination_140d14fa0
{
    uint8_t unk00[0x98]; 
    void** items;        
    uint64_t unkA0;      
    uint32_t count;      
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
}

extern "C" {
void MemoryManager_UpdateInitState(void* allocator, void* state);
void EffectItem_Copy(void* item, Element_140d14fa0* element);
void* EffectItem_ctor(void* storage, Element_140d14fa0* element);
void EffectItem_SetConditions(void* item, int flags);
void MagicItem_AddEffect(Destination_140d14fa0* destination, void* item);
void MagicItem_RemoveEffect(Destination_140d14fa0* destination, void* item);
}

void BGSCreatedObjectManager_SetEffectItemData(Source_140d14fa0* source, Destination_140d14fa0* destination)
{
    uint32_t index = 0;

    for (; index < source->count; ++index)
    {
        if (index < destination->count)
        {
            void* existing = destination->items[index];
            if (existing != 0)
            {
                EffectItem_Copy(existing, &source->elements[index]);
                continue;
            }
        }

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        void* storage = DAT_1438cc980.Allocate(0x28, 0, false);
        void* item;
        if (storage != 0)
        {
            Element_140d14fa0* base = source->elements;
            item = EffectItem_ctor(storage, &base[index]);
        }
        else
        {
            item = 0;
        }

        EffectItem_SetConditions(item, 0);
        MagicItem_AddEffect(destination, item);
    }

    for (; index < destination->count; ++index)
        MagicItem_RemoveEffect(destination, destination->items[index]);
}
}   // namespace f4m_140d14fa0

// @f4 0x140d158d0
// `anonymous namespace'::MatchesHelper   bgscreatedobjectmanager.cpp:75
namespace f4m_140d158e0 {
// addr: 0x140d158e0
// src: public PC_PDB_2019 0x140d158e0
struct EffectItemBase140d158e0 {};
class EffectItem : public EffectItemBase140d158e0 {
public:
    char pad[0x28];
    bool Compare(const EffectItem* apOther) const;
};
struct EffectArray140d158e0 {
    EffectItem* data;
    unsigned int pad8;
    unsigned int pad12;
    unsigned int count;
};
struct ItemObj140d158e0 {
    char pad[0x98];
    EffectItem** data;
    unsigned int pad_a0;
    unsigned int pad_a4;
    unsigned int count;
};
bool MatchesHelper_f(ItemObj140d158e0* apItem, EffectArray140d158e0* arEffectDataA) {
    if (apItem && arEffectDataA->count == apItem->count) {
        bool ok = true;
        for (unsigned int i = 0; i < arEffectDataA->count && ok; ++i) {
            EffectItem* o = i < apItem->count ? apItem->data[i] : 0;
            EffectItem* d = arEffectDataA->data;
            ok = !d[i].Compare(o);
        }
        return ok;
    }
    return false;
}
}   // namespace f4m_140d158e0

// @f4 0x140d15960
// `anonymous namespace'::CreatedEnchantmentFinder   bgscreatedobjectmanager.cpp:133
namespace f4m_140d15970 {
// CreatedEnchantmentFinder_f: whether the pointer held at +0x00 is the given one.
// src: reasoned (name unknown)
struct Object_140d15970 {
    void* target;  // 00

    bool CreatedEnchantmentFinder_f(const void* a_target);
};

bool Object_140d15970::CreatedEnchantmentFinder_f(const void* a_target)
{
    return target == a_target;
}
}   // namespace f4m_140d15970

// @f4 0x140d15970
// `anonymous namespace'::CreatedAlchemyItemFinder   bgscreatedobjectmanager.cpp:139
namespace f4m_140d15980 {
bool CreatedAlchemyItemFinder_f(const unsigned __int64* value, unsigned __int64 expected)
{
    return *value == expected;
}
}   // namespace f4m_140d15980

// @f4 0x140d15980
// MagicItemCreationHelpers::SaveCreatedItem   bgscreatedobjectmanager.cpp:177
namespace f4m_140d15990 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0;
    uint32_t m8;
};

struct Object2
{
    void* m0;
    void* m8;
    uint32_t m10;
    uint32_t m14;
};

struct Object3
{
    void* m0[19];
    void** m98;
    void* ma0;
    uint32_t ma8;
};

void EffectItem_SaveGame(void*, void*);
void BGSSaveGameBuffer_SaveFormID(void*, void*, uint32_t);
void BGSSaveGameBuffer_SaveVariableSizedValue(void*, uint32_t);
void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

void MagicItemCreationHelpers_SaveCreatedItem(Object2* apArg1, const Object& apArg2)
{
    if (apArg2.m0 != 0)
    {
        BGSSaveGameBuffer_SaveFormID(apArg1, apArg2.m0, 0);
        uint32_t value5 = apArg1->m14 + 4;
        uint32_t value6 = apArg2.m8;
        if (value5 > apArg1->m10)
        {
            BGSSaveGameBuffer_ExpandBuffer(apArg1, value5);
        }
        (*(uint32_t*)((uint8_t*)apArg1->m8 + apArg1->m14)) = value6;
        apArg1->m14 = value5;
        uint32_t count = apArg2.m0->ma8;
        BGSSaveGameBuffer_SaveVariableSizedValue(apArg1, count);
        for (uint32_t i = 0; i < count; ++i)
        {
            Object3* obj = apArg2.m0;
            void* item = (i < obj->ma8) ? obj->m98[i] : 0;
            if (item != 0)
            {
                EffectItem_SaveGame(item, apArg1);
            }
        }
    }
}
}   // namespace f4m_140d15990

// @f4 0x140d15a50
// MagicItemCreationHelpers::CreateNewEnchantment   bgscreatedobjectmanager.cpp:203
namespace f4m_140d15a60 {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458cf080;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 EnchantmentItem_ctor(unsigned __int64);
void BGSCreatedObjectManager_InitEnchantment(unsigned __int64, unsigned __int64, unsigned int);
void TESDataHandler_AddFormToDataHandler(unsigned __int64, unsigned __int64);

unsigned __int64 MagicItemCreationHelpers_CreateNewEnchantment(unsigned __int64 auiArg0, unsigned char auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x100, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = EnchantmentItem_ctor(r1);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	BGSCreatedObjectManager_InitEnchantment(v0, auiArg0, (unsigned char)((unsigned char)auiArg1));
	TESDataHandler_AddFormToDataHandler(DAT_1458cf080, v0);
	return v0;
}
}   // namespace f4m_140d15a60

// @f4 0x140d15af0
// MagicItemCreationHelpers::CreateNewPotion   bgscreatedobjectmanager.cpp:219
namespace f4m_140d15b00 {
class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstance, unsigned int *apuiInitFence) throw();

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *GetData() const { return static_cast<T *>(this->data); }
};

extern SettingT<GameSettingCollection> sCreatedPotionNamePrefix;
extern SettingT<GameSettingCollection> sCreatedPoisonNamePrefix;

extern int FormatTextBuffer(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();

class TESForm {
public:
  void **vtbl;
  void Copy(TESForm *apCopy) { ((void (*)(TESForm *, TESForm *))vtbl[0x1b0 / 8])(this, apCopy); }
};

class TESBoundObject : public TESForm {
public:
  void CopyBoundData(TESBoundObject *apCopy) throw();
};

class BGSLocalizedString {
public:
  void SetString(const char *apData) throw();
  void *data;
};

class BaseFormComponent {
public:
  virtual ~BaseFormComponent();
  virtual unsigned int GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void CopyComponent(BaseFormComponent *apCopy, TESForm *apOwner);
  virtual void CopyComponent(BaseFormComponent *apCopy);
};
class TESFullName : public BaseFormComponent {
public:
  virtual unsigned int GetFullNameLength() const;
  virtual const char *GetFullName() const;
  BGSLocalizedString strFullName;
};

class EffectSetting;
class EffectItem {
public:
  char pad[0x10];
  EffectSetting *pEffectSetting;
};

class EffectSetting {
public:
  char form[0x20];
  TESFullName fullName;
};

class MagicItem : public TESBoundObject {
public:
  char pad[0x60];
  TESFullName fullName;
  char keywords[0x20];
  BSTArray<EffectItem *> listOfEffects;
  void SetCastingType(int aeType) { ((void (*)(MagicItem *, int))vtbl[0x340 / 8])(this, aeType); }
  void SetDelivery(int aeDelivery) { ((void (*)(MagicItem *, int))vtbl[0x350 / 8])(this, aeDelivery); }
  EffectItem *GetEffect(unsigned int i) const { return i < listOfEffects.size ? listOfEffects.GetData()[i] : 0; }
};

class AlchemyItem : public MagicItem {
public:
  AlchemyItem() throw();
  char rest[0x1e0 - 0xb0];
  static void *operator new(size_t n) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(n, 0, false);
  }
};

class BGSDefaultObjectManager {
public:
  TESForm *objectArray[400];
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

class TESDataHandler {
public:
  bool AddFormToDataHandler(TESForm *pNew) throw();
};
extern TESDataHandler *DAT_1458cf080;

class BGSCreatedObjectManager {
public:
  static void SetEffectItemData(const BSTArray<EffectItem> &arEffectDataA, MagicItem &arCreatedItem) throw();
};

struct MemoryContext {
  unsigned int previous;
  MemoryContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContext() { etMemContextS = previous; }
};

namespace MagicItemCreationHelpers {
// src: PC_PDB_2019 0x140d15b00
AlchemyItem *CreateNewPotion(const BSTArray<EffectItem> &arEffectDataA, bool abPoison) {
  AlchemyItem *ptemp = new AlchemyItem;
  TESForm *pDefault = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objectArray[abPoison ? 246 : 245];
  if (pDefault) {
    ptemp->Copy(pDefault);
    ptemp->CopyBoundData((TESBoundObject *)pDefault);
  } else {
    ptemp->SetCastingType(1);
    ptemp->SetDelivery(abPoison ? 1 : 0);
  }
  if (arEffectDataA.size)
    BGSCreatedObjectManager::SetEffectItemData(arEffectDataA, *ptemp);
  if (EffectItem *pEffect = ptemp->GetEffect(0)) {
    char buffer[260];
    FormatTextBuffer(buffer, 260, "%s%s", abPoison ? sCreatedPoisonNamePrefix.uValue.str : sCreatedPotionNamePrefix.uValue.str,
                     pEffect->pEffectSetting->fullName.GetFullName());
    MemoryContext context(98);
    ptemp->fullName.strFullName.SetString(buffer);
  }
  DAT_1458cf080->AddFormToDataHandler(ptemp);
  return ptemp;
}
}
}   // namespace f4m_140d15b00

// @f4 0x140d15cd0
// MagicItemCreationHelpers::DestroyCreatedItem   bgscreatedobjectmanager.cpp:270
namespace f4m_140d15ce0 {
class Object_140d15ce0
{
public:
    virtual ~Object_140d15ce0();
};

struct Entry_140d15ce0
{
    Object_140d15ce0* object;
    int32_t refCount;
    int32_t pad0C;
};

extern void* DAT_1458cf080;
void TESDataHandler_ReleaseForm(void* registry, Object_140d15ce0* object);

template <class T>
struct Array_140d15ce0 : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
    void RemoveAt(uint32_t index)
    {
        uint32_t count = size - index - 1 < 1 ? size - index - 1 : 1;
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
    }
};

struct Owner_140d15ce0
{
    Array_140d15ce0<Entry_140d15ce0> entries;

    void MagicItemCreationHelpers_DestroyCreatedItem(uint32_t index);
};

void Owner_140d15ce0::MagicItemCreationHelpers_DestroyCreatedItem(uint32_t index)
{
    if (index < entries.size)
    {
        --entries[index].refCount;
        if (entries[index].refCount == 0)
        {
            TESDataHandler_ReleaseForm(DAT_1458cf080, entries[index].object);
            delete entries[index].object;
            entries[index].object = 0;
            entries.RemoveAt(index);
        }
    }
}
}   // namespace f4m_140d15ce0

// @f4 0x140d16010
// <lambda_e468f44f8f72f4ca43206bcf201e4451>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d16020 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e468f44f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d16020

// @f4 0x140d16090
// <lambda_71d0c5a919abbb577f55a74d37aaefeb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d160a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_71d0c5a9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d160a0

// @f4 0x140d16120
// <lambda_8ddc2b6546d1484badc2f33c6dcc633c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d16130 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8ddc2b65_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d16130

// @f4 0x140d16140
// <lambda_8ddc2b6546d1484badc2f33c6dcc633c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d16150 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8ddc2b65(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d16150

// @f4 0x140d16170
// <lambda_892cd1998014fd5ab6552d7fd132d059>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d16180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_892cd199_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d16180

// @f4 0x140d161c0
// <lambda_892cd1998014fd5ab6552d7fd132d059>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d161d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_892cd199(ManagedObject* const& object)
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
}   // namespace f4m_140d161d0

// @f4 0x140d16220
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::Add<EnchantmentItem *,int>   bstarray.inl:641
namespace f4m_140d16230 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add(ArrayWrapper* array, void* a, uint32_t b)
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
}   // namespace f4m_140d16230

// @f4 0x140d16290
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::Add<EnchantmentItem *,unsigned int>   bstarray.inl:641
namespace f4m_140d162a0 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_2(ArrayWrapper* array, void* a, uint32_t b)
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
}   // namespace f4m_140d162a0

// @f4 0x140d16300
// MagicItemCreationHelpers::AddCreatedItem<EnchantmentItem>   bgscreatedobjectmanager.cpp:296
namespace f4m_140d16310 {
// Adds a created magic item to the created-object list, or bumps the count of a matching item already listed.

// src: RTTI
class MagicItem {
public:
    virtual ~MagicItem();
};

// src: RTTI
class EnchantmentItem : public MagicItem {
};

// src: RTTI
class EffectItem;

// src: PC_PDB_2019 (class key)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    uint32_t Add(A1 arg1, A2 arg2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(arg1, arg2);
        }
        return index;
    }
};

class BGSCreatedObjectManager {
public:
    // src: PC_PDB_2019
    struct CreatedMagicItemData {
        CreatedMagicItemData(MagicItem* item, uint32_t refCount) : item(item), refCount(refCount) {}

        MagicItem* item;
        uint32_t refCount;
    };
};

uint32_t IndexForMatch_f(const BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>& items, const BSTArray<EffectItem, BSTArrayHeapAllocator>& effects);

namespace MagicItemCreationHelpers {

template <class T>
T* AddCreatedItem(BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>& items, const BSTArray<EffectItem, BSTArrayHeapAllocator>& effects, T* (*create)(const BSTArray<EffectItem, BSTArrayHeapAllocator>&, bool), bool flag)
{
    uint32_t index = IndexForMatch_f(items, effects);
    T* result;
    if (index < items.size && (result = dynamic_cast<T*>(static_cast<BGSCreatedObjectManager::CreatedMagicItemData*>(items.data)[index].item)) != 0) {
        ++static_cast<BGSCreatedObjectManager::CreatedMagicItemData*>(items.data)[index].refCount;
    } else {
        result = create(effects, flag);
        items.Add(result, 1u);
    }
    return result;
}

// src: PC_PDB_2019 0x140d16310
template EnchantmentItem* AddCreatedItem<EnchantmentItem>(BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>&, const BSTArray<EffectItem, BSTArrayHeapAllocator>&, EnchantmentItem* (*)(const BSTArray<EffectItem, BSTArrayHeapAllocator>&, bool), bool);

}
}   // namespace f4m_140d16310

// @f4 0x140d163e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:606
namespace f4m_140d163f0 {
struct Pair16_140d163f0 { uint64_t a; uint64_t b; };

struct ScatterEntry_140d163f0 {
    uint32_t key;
    Pair16_140d163f0 val;
    ScatterEntry_140d163f0* next;
};

struct OutFunctor_140d163f0 {
    Pair16_140d163f0* outVal;
};

struct ScatterTable_140d163f0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry_140d163f0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140d163f0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140d163f0& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140d163f0
bool ScatterTable_140d163f0::ConditionalRemoveAt(ScatterEntry_140d163f0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140d163f0& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140d163f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry_140d163f0* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *out.outVal = cur->val;
                    ScatterEntry_140d163f0* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry_140d163f0), next, sizeof(ScatterEntry_140d163f0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140d163f0

// @f4 0x140d164c0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:606
namespace f4m_140d164d0 {
struct ScatterTableEntry140d164d0
{
    uint64_t key;
    ScatterTableEntry140d164d0* next;
};

struct ScatterTable140d164d0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140d164d0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_140d164d0(ScatterTable140d164d0* table, ScatterTableEntry140d164d0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140d164d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140d164d0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140d164d0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140d164d0

// @f4 0x140d165e0
// Find<BGSCreatedObjectManager::CreatedMagicItemData,bool __cdecl(BGSCreatedObjectManager::CreatedMagicItemData const &,EnchantmentItem *),BSTArrayHeapAllocator,EnchantmentItem *>   bstarrayalg.h:197
namespace f4m_140d165f0 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t Find_f(Object* object, void** source, uint32_t start, bool (*predicate)(Entry*, void*))
{
    uint32_t count = object->count;
    uint32_t result = -1;
    for (uint32_t index = start; index < count && result == -1; ++index)
    {
        if (predicate(&object->entries[index], *source))
            result = index;
    }
    return result;
}
}   // namespace f4m_140d165f0

// @f4 0x140d16650
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::FreeFunc>   bstarray.h:676
namespace f4m_140d16660 {
struct Obj {
    virtual void* Destroy(int flags);
};

struct Item {
    Obj* obj;
    uint64_t other;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item* begin() const { return empty() ? 0 : static_cast<Item*>(data); }
    Item* end() const { return empty() ? 0 : static_cast<Item*>(data) + size; }
};

extern void* DAT_1458cf080;
void TESDataHandler_ReleaseForm(void* a, void* b);

int BSTArray_ForEach(ItemArray* arr)
{
    for (Item& it : *arr) {
        Obj* o = it.obj;
        TESDataHandler_ReleaseForm(DAT_1458cf080, o);
        if (o) {
            o->Destroy(1);
        }
        it.obj = nullptr;
    }
    return 1;
}
}   // namespace f4m_140d16660

// @f4 0x140d166e0
// BSTSetBase<BSTSetTraits<MagicItem *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<`anonymous namespace'::FreeFunc>   bstset.h:95
namespace f4m_140d166f0 {
void BSTScatterTableBase_ForEachImpl_2(void* self, void** value);

void BSTSetBase_ForEach(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_2((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140d166f0

// @f4 0x140d16700
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1520
namespace f4m_140d16710 {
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

// A spell, enchantment or other magic item.  src: RTTI
class MagicItem : public TESForm {
};

// The data handler.  src: RTTI
class TESDataHandler {
public:
    // TESDataHandler::ReleaseForm  // src: modding community (Buffout 4 PDB)
    void TESDataHandler_ReleaseForm(TESForm* form);
};

// The TESDataHandler singleton.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// The data of a magic item the game made.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSCreatedObjectManager {
public:
    struct CreatedMagicItemData {
        MagicItem* item;
        uint32_t refCount;
    };
};

// A hash table: ids to the magic items the game made.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CreatedItemTable {
public:
    struct Entry {
        uint32_t key;
        BGSCreatedObjectManager::CreatedMagicItemData value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::FreeFunc>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Releases and deletes each magic item the game made.  src: modding community (Buffout 4 PDB, name)
struct FreeFunc {
    void operator()(MagicItem* item)
    {
        DAT_1458cf080->TESDataHandler_ReleaseForm(item);
        delete item;
    }

    BSContainer::ForEachResult operator()(uint32_t& id, BGSCreatedObjectManager::CreatedMagicItemData& data)
    {
        MagicItem* item = data.item;
        DAT_1458cf080->TESDataHandler_ReleaseForm(item);
        delete item;
        return BSContainer::kContinue;
    }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void CreatedItemTable::BSTScatterTableBase_ForEachImpl<FreeFunc>(FreeFunc& functor)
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
}   // namespace f4m_140d16710

// @f4 0x140d167b0
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:1520
namespace f4m_140d167c0 {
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

// A spell, enchantment or other magic item.  src: RTTI
class MagicItem : public TESForm {
};

// The data handler.  src: RTTI
class TESDataHandler {
public:
    // TESDataHandler::ReleaseForm  // src: modding community (Buffout 4 PDB)
    void TESDataHandler_ReleaseForm(TESForm* form);
};

// The TESDataHandler singleton.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// The data of a magic item the game made.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSCreatedObjectManager {
public:
    struct CreatedMagicItemData {
        MagicItem* item;
        uint32_t refCount;
    };
};

// A hash table: a set of magic items.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class MagicItemSet {
public:
    struct Entry {
        MagicItem* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<MagicItem*,BSTScatterTableDefaultHashPolicy,BSTScatter  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Releases and deletes each magic item the game made.  src: modding community (Buffout 4 PDB, name)
struct FreeFunc {
    void operator()(MagicItem* item)
    {
        DAT_1458cf080->TESDataHandler_ReleaseForm(item);
        delete item;
    }

    BSContainer::ForEachResult operator()(uint32_t& id, BGSCreatedObjectManager::CreatedMagicItemData& data)
    {
        MagicItem* item = data.item;
        DAT_1458cf080->TESDataHandler_ReleaseForm(item);
        delete item;
        return BSContainer::kContinue;
    }
};
}

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(MagicItem*& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void MagicItemSet::BSTScatterTableBase_ForEachImpl_2<SetForEachShimFunctor<FreeFunc>>(SetForEachShimFunctor<FreeFunc>& functor)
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
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140d167c0

// @f4 0x140d168c0
// `anonymous namespace'::IndexForMatch<BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>,<lambda_814b8cb003299154c862c5558bfd5200> >   bgscreatedobjectmanager.cpp:99
namespace f4m_140d168d0 {
struct EffectItemData
{
    float fMagnitude;               // 0x00
    int32_t iArea;                  // 0x04
    int32_t iDuration;              // 0x08
};

struct EffectItem
{
    EffectItemData Data;            // 0x00
    void* pEffectSetting;           // 0x10
    float fRawCost;                 // 0x18
    uint32_t uiPadding1C;           // 0x1C
    void* pConditionsHead;          // 0x20
};

extern "C" bool EffectItem_Compare(const EffectItem* apLeft, const EffectItem* apRight);

struct MagicItem
{
    uint8_t cBaseData[0x98];        // 0x00
    BSTArray<EffectItem*, BSTArrayHeapAllocator> EffectsA;  // 0x98

    const EffectItem* GetEffect(uint32_t auiIndex) const
    {
        return (auiIndex < EffectsA.size) ? static_cast<EffectItem* const*>(EffectsA.data)[auiIndex] : 0;
    }
};

namespace BGSCreatedObjectManager
{
    struct CreatedMagicItemData
    {
        MagicItem* pItem;           // 0x00
        void* pExtra;               // 0x08
    };
}

// Functor comparing a created magic item's effect list against the target effect array.
struct MatchEffectsLambda
{
    const BSTArray<EffectItem, BSTArrayHeapAllocator>& rEffects;

    bool operator()(const BGSCreatedObjectManager::CreatedMagicItemData& arData) const
    {
        MagicItem* pItem = arData.pItem;
        const BSTArray<EffectItem, BSTArrayHeapAllocator>& arEffects = rEffects;
        if (!pItem || arEffects.size != pItem->EffectsA.size)
            return false;
        bool bMatch = true;
        for (uint32_t i = 0; i < arEffects.size && bMatch; ++i)
        {
            const EffectItem* pOther = pItem->GetEffect(i);
            const EffectItem* pBase = static_cast<const EffectItem*>(arEffects.data);
            bMatch = !EffectItem_Compare(&pBase[i], pOther);
        }
        return bMatch;
    }
};

// src: PC_PDB_2019 0x140d168d0
unsigned int IndexForMatch(
    const BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>& arArray,
    MatchEffectsLambda aFunc)
{
    uint32_t uiResult = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < arArray.size; ++i)
    {
        if (aFunc(static_cast<const BGSCreatedObjectManager::CreatedMagicItemData*>(arArray.data)[i]))
        {
            uiResult = i;
            break;
        }
    }
    return uiResult;
}
}   // namespace f4m_140d168d0

// @f4 0x140d16990
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:962
namespace f4m_140d169a0 {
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

void BSTScatterTableBase_KillTable(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140d169a0

// @f4 0x140d16a50
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:962
namespace f4m_140d16a60 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_2(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140d16a60

// @f4 0x140d16b10
// `anonymous namespace'::FreeFunc::RunOn<BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator> >   bgscreatedobjectmanager.cpp:64
namespace f4m_140d16b20 {
struct TemporaryArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void BSTArray_ForEach(TemporaryArrayStorage* array, void* owner);

// src: reasoned name; processes a temporary array and releases any remaining allocation.
void ProcessAndReleaseTemporaryArray(void* owner, TemporaryArrayStorage* array)
{
    BSTArray_ForEach(array, owner);
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace f4m_140d16b20

// @f4 0x140d16b40
// `anonymous namespace'::FreeFunc::RunOn<BSTHashMap<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTDefaultScatterTable> >   bgscreatedobjectmanager.cpp:64
#pragma push_macro("MemoryManager_140d16b50")
namespace f4m_140d16b50 {
// addr: 0x140d16b50
// src: reasoned from PC_PDB_2019 0x140d16b50

#define MemoryManager_140d16b50 MemoryManager

class MemoryManager_140d16b50;
extern unsigned int DAT_1438cce00;
extern MemoryManager_140d16b50 DAT_1438cc980;

class MemoryManager_140d16b50
{
public:
    static MemoryManager_140d16b50& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }
    void Deallocate(void* apMemory, bool abAligned);


protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void Free(void* apMemory)
{
    MemoryManager_140d16b50::GetSingleton().Deallocate(apMemory, false);
}

struct CreatedMagicItemData_140d16b50
{
    uint8_t unk00[0x10];
};

struct Entry_140d16b50
{
    uint32_t uiKey;
    uint32_t pad04;
    CreatedMagicItemData_140d16b50 value;
    Entry_140d16b50* pNext;

    void BSTScatterTableKernel_NoOpFunctor(CreatedMagicItemData_140d16b50* apValue);
};

struct FreeFunc_140d16b50;

struct ScatterTable_140d16b50
{
    void BSTScatterTableBase_ForEachImpl(FreeFunc_140d16b50* apFunc);

    uint32_t pad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x20 - 0x10];
    Entry_140d16b50* pEntries;
};

struct HashMap_140d16b50
{
    uint8_t unk00[8];
    ScatterTable_140d16b50 table;
};

struct FreeFunc_140d16b50
{
    void FreeFunc_RunOn_2(HashMap_140d16b50& arContainer);
};

void FreeFunc_140d16b50::FreeFunc_RunOn_2(HashMap_140d16b50& arContainer)
{
    ScatterTable_140d16b50& t = arContainer.table;
    t.BSTScatterTableBase_ForEachImpl(this);
    if (t.pEntries)
    {
        uint32_t i = t.uiCapacity;
        Entry_140d16b50* p = t.pEntries;
        while (i)
        {
            --i;
            if (p->pNext)
            {
                p->BSTScatterTableKernel_NoOpFunctor(&p->value);
                p->pNext = 0;
            }
            ++p;
        }
        Free(t.pEntries);
        t.pEntries = 0;
        t.uiCapacity = 0;
    }
    else
    {
        t.uiCapacity = 0;
    }
    t.uiFree = 0;
    t.uiLastFree = 0;
}
}   // namespace f4m_140d16b50
#pragma pop_macro("MemoryManager_140d16b50")

// @f4 0x140d16bf0
// `anonymous namespace'::FreeFunc::RunOn<BSTSet<MagicItem *,BSTScatterTableDefaultHashPolicy> >   bgscreatedobjectmanager.cpp:64
namespace f4m_140d16c00 {
extern "C" void BSTScatterTableBase_ForEachImpl_2(void* self, void* value);
extern "C" void BSTScatterTableKernel_NoOpFunctor_2(void* self, void* value);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140d16c00 {
    uint8_t unk00[4];
    uint32_t unk04;
    uint8_t unk08[4];
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

extern "C" void FreeFunc_RunOn(Cls_140d16c00* self, void* value)
{
    uint8_t* rbp = reinterpret_cast<uint8_t*>(value) + 8;
    void* local = self;
    BSTScatterTableBase_ForEachImpl_2(rbp, &local);
    void* rbx = *reinterpret_cast<void**>(rbp + 0x20);
    if (rbx != nullptr) {
        uint32_t edi = *reinterpret_cast<uint32_t*>(rbp + 4);
        if (edi != 0) {
            do {
                --edi;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_2(rbx, rbx);
                    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
        rbx = *reinterpret_cast<void**>(rbp + 0x20);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        *reinterpret_cast<void**>(rbp + 0x20) = nullptr;
    }
    *reinterpret_cast<uint64_t*>(rbp + 4) = 0;
    *reinterpret_cast<uint32_t*>(rbp + 0xc) = 0;
}
}   // namespace f4m_140d16c00

// @f4 0x140d16cb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:438
namespace f4m_140d16cc0 {
typedef uint32_t _Key_140d16cc0;
struct _Val_140d16cc0 { uint64_t a; uint64_t b; };
struct _Entry_140d16cc0 { _Key_140d16cc0 key; uint32_t pad04; _Val_140d16cc0 val; _Entry_140d16cc0* next; };

extern "C" {
    _Entry_140d16cc0* BSTScatterTableKernel_GetNewEntry(void* table, _Entry_140d16cc0* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, _Key_140d16cc0 key, uint32_t seed);
}

static inline void FillEntry_140d16cc0(_Entry_140d16cc0* dst, _Key_140d16cc0 key, const _Val_140d16cc0& val, _Entry_140d16cc0* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_140d16cc0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_140d16cc0* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert_140d16cc0(_Entry_140d16cc0* entries, uint32_t hash, const _Key_140d16cc0& key, const _Val_140d16cc0& val);
};

bool _Table_140d16cc0::Insert_140d16cc0(_Entry_140d16cc0* entries, uint32_t hash, const _Key_140d16cc0& key, const _Val_140d16cc0& val) {
    bool inserted = false;
    if (entries) {
        _Entry_140d16cc0* slot = &entries[(capacity - 1) & hash];
        _Key_140d16cc0 k = key;
        if (!slot->next) {
            FillEntry_140d16cc0(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_140d16cc0* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                _Entry_140d16cc0* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, slot->key, 0);
                    _Entry_140d16cc0* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry_140d16cc0(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_140d16cc0* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_140d16cc0), slot, sizeof(_Entry_140d16cc0));
                        prev->next = spare;
                        FillEntry_140d16cc0(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140d16cc0

// @f4 0x140d16e50
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:438
namespace f4m_140d16e60 {
struct ScatterEntry_140d16e60 {
    uint64_t key;
    ScatterEntry_140d16e60* next;

    ScatterEntry_140d16e60(const uint64_t& newKey, ScatterEntry_140d16e60* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140d16e60;
extern ScatterEntry_140d16e60* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140d16e60* table, ScatterEntry_140d16e60* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140d16e60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d16e60* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140d16e60* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140d16e60::InsertEntry(ScatterEntry_140d16e60* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d16e60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140d16e60(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140d16e60* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140d16e60* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140d16e60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140d16e60(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140d16e60), entry, sizeof(ScatterEntry_140d16e60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140d16e60(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d16e60

// @f4 0x140d16f80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1058
namespace f4m_140d16f90 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140d16f90

// @f4 0x140d17010
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:1058
namespace f4m_140d17020 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140d17020

// @f4 0x140d170a0
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d170b0 {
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
}   // namespace f4m_140d170b0

// @f4 0x140d170c0
// BSTArray<EffectItem,BSTArrayHeapAllocator>::BSTArray<EffectItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d170d0 {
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
}   // namespace f4m_140d170d0

// @f4 0x140d17390
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::~BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d173a0 {
struct BGSCreatedObjectManager_CreatedMagicItemData;  // BGSCreatedObjectManager::CreatedMagicItemData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>
struct BGSCreatedObjectManager_CreatedMagicItemDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCreatedObjectManager_CreatedMagicItemDataArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d173a0

// @f4 0x140d173d0
// BSTArray<EffectItem,BSTArrayHeapAllocator>::~BSTArray<EffectItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d173e0 {
extern void EffectItem_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_2(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                EffectItem_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140d173e0

// @f4 0x140d174b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1024
namespace f4m_140d174c0 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140d174c0

// @f4 0x140d17570
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:1024
namespace f4m_140d17580 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_2(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140d17580

// @f4 0x140d17720
// BSTSmartPointer<AlchemyItem,BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>::operator=   bstsmartpointer.h:175
namespace f4m_140d17730 {
uint8_t TESForm_IsCreated(char*);
void BGSCreatedObjectManager_IncrementRef(char*, char*);
void BGSCreatedObjectManager_DecrementRef(char*, char*);
extern char* DAT_1458d0788;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_op_assign(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != value1) {
        if (arg1 != 0) {
            uint8_t result2 = TESForm_IsCreated(arg1);
            if (result2 != 0) {
                uint8_t value3 = *reinterpret_cast<uint8_t*>((arg1 + 0x1A));
                if (value3 == 0x30) {
                    char* value4 = DAT_1458d0788;
                    BGSCreatedObjectManager_IncrementRef(value4, arg1);
                }
            }
        }
        *reinterpret_cast<char**>(arg0) = arg1;
        if (value1 != 0) {
            uint8_t result8 = TESForm_IsCreated(value1);
            if (result8 != 0) {
                uint8_t value9 = *reinterpret_cast<uint8_t*>((value1 + 0x1A));
                if (value9 == 0x30) {
                    char* value10 = DAT_1458d0788;
                    BGSCreatedObjectManager_DecrementRef(value10, value1);
                }
            }
        }
    }
    return arg0;
}
}   // namespace f4m_140d17730

// @f4 0x140d178b0
// BSTSetBase<BSTSetTraits<MagicItem *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachShimFunctor<`anonymous namespace'::FreeFunc>::operator()   bstset.h:136
namespace f4m_140d178c0 {
extern "C" void* DAT_1458cf080;
extern "C" void TESDataHandler_ReleaseForm(void* self, void* ptr);

extern "C" int32_t BSTSetBase_SetForEachShimFunctor_op_call(void* self, void** ptr)
{
    void* obj = *ptr;
    TESDataHandler_ReleaseForm(DAT_1458cf080, obj);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*ReleaseFunc)(void*, int);
        ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0]);
        release(obj, 1);
    }
    return 1;
}
}   // namespace f4m_140d178c0

// @f4 0x140d17920
// `anonymous namespace'::FreeFunc::operator()   bgscreatedobjectmanager.cpp:45
namespace f4m_140d17930 {
extern "C" void* DAT_1458cf080;
extern "C" void TESDataHandler_ReleaseForm(void* self, void* ptr);

struct Cls_140d17930 {
    void* unk00;
};

extern "C" int FreeFunc_op_call(Cls_140d17930* self, void** slot)
{
    void* obj = *slot;
    void** saved = slot;
    TESDataHandler_ReleaseForm(DAT_1458cf080, obj);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vtable[0])(obj, 1);
    }
    *saved = nullptr;
    return 1;
}
}   // namespace f4m_140d17930

// @f4 0x140d17970
// `anonymous namespace'::FreeFunc::operator()   bgscreatedobjectmanager.cpp:53
namespace f4m_140d17980 {
extern "C" void* DAT_1458cf080;
extern "C" void TESDataHandler_ReleaseForm(void* a, void* b);

struct Cls_140d17980 {
    void* vtable;
};

extern "C" int FreeFunc_op_call_2(void* a, void* b, Cls_140d17980** c)
{
    Cls_140d17980* obj = *c;
    TESDataHandler_ReleaseForm(DAT_1458cf080, obj);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vtbl[0])(obj, 1);
    }
    return 1;
}
}   // namespace f4m_140d17980

// @f4 0x140d179b0
// `anonymous namespace'::FreeFunc::operator()   bgscreatedobjectmanager.cpp:36
namespace f4m_140d179c0 {
extern "C" void* DAT_1458cf080;
extern "C" void TESDataHandler_ReleaseForm(void* self);

struct Vtbl_140d179c0 {
    void (*fn00)(void* self, int flag);
};

struct Obj_140d179c0 {
    Vtbl_140d179c0* vtable;
};

extern "C" int FreeFunc_op_call_3(void* a, Obj_140d179c0* obj)
{
    TESDataHandler_ReleaseForm(DAT_1458cf080);
    if (obj != nullptr) {
        Vtbl_140d179c0* vt = obj->vtable;
        vt->fn00(obj, 1);
    }
    return 1;
}
}   // namespace f4m_140d179c0

// @f4 0x140d17a00
// BSTScatterTableEntry<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140d17a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_destructor(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_140d17a10

// @f4 0x140d17a50
// BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_140d17a60 {
struct MemoryManager;

struct EventSink
{
    const void* dispatch;
    void* listener;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

EventSink* BSTScatterTableEntry_scalar_deleting_destructor_2(EventSink* sink, uint32_t deleteFlags)
{
    sink->listener = 0;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140d17a60

// @f4 0x140d17aa0
// BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy<AlchemyItem>::Acquire   bgscreatedobjectmanager.h:48
namespace f4m_140d17ab0 {
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void BGSCreatedObjectManager_IncrementRef(void* self, void* arg);
extern "C" void* DAT_1458d0788;

extern "C" void* BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Acquire(void* self)
{
    if (self != nullptr) {
        if (TESForm_IsCreated(self)) {
            if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x1A) == 0x30) {
                BGSCreatedObjectManager_IncrementRef(DAT_1458d0788, self);
            }
        }
    }
    return self;
}
}   // namespace f4m_140d17ab0

// @f4 0x140d17af0
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140d17b00 {
struct BGSCreatedObjectManager_CreatedMagicItemData;  // BGSCreatedObjectManager::CreatedMagicItemData

// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>
struct BGSCreatedObjectManager_CreatedMagicItemDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCreatedObjectManager_CreatedMagicItemDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSCreatedObjectManager::CreatedMagicItemData) */);
}
}   // namespace f4m_140d17b00

// @f4 0x140d17b30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140d17b40 {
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
}   // namespace f4m_140d17b40

// @f4 0x140d17b80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_140d17b90 {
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

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d17b90

// @f4 0x140d17d10
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d17d20 {
struct BGSCreatedObjectManager_CreatedMagicItemData;  // BGSCreatedObjectManager::CreatedMagicItemData

// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>
struct BGSCreatedObjectManager_CreatedMagicItemDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCreatedObjectManager_CreatedMagicItemDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d17d20

// @f4 0x140d17d40
// BSTArray<EffectItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140d17d50 {
extern "C" void EffectItem_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                EffectItem_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140d17d50

// @f4 0x140d17e10
// BSTArray<EffectItem,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140d17e20 {
// EffectItem (40 bytes)
struct EffectItem {
    // EffectItem::EffectItem  // src: modding community (Buffout 4 PDB)
    void EffectItem_ctor_2();

    uint8_t bytes[40];
};

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void EffectItemArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    EffectItem* item = &static_cast<EffectItem*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->EffectItem_ctor_2();
        }
        ++item;
    }
}
}   // namespace f4m_140d17e20

// @f4 0x140d17ea0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140d17eb0 {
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
}   // namespace f4m_140d17eb0

// @f4 0x140d17ee0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140d17ef0 {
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
}   // namespace f4m_140d17ef0

// @f4 0x140d17f50
// BSTArray<EffectItem,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140d17f60 {
// EffectItem (40 bytes)
struct EffectItem {
    // EffectItem::~EffectItem  // src: modding community (Buffout 4 PDB)
    void EffectItem_dtor();

    uint8_t bytes[40];
};

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void EffectItemArray::DestructItems(uint32_t start, uint32_t count)
{
    EffectItem* item = &static_cast<EffectItem*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->EffectItem_dtor();
        ++item;
    }
}
}   // namespace f4m_140d17f60

// @f4 0x140d18140
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1133
namespace f4m_140d18150 {
// Computes the hash of a 32-bit key into an out parameter.
extern void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t unk18;      // +0x18
    uint32_t unk1C;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct HashValue {
    void* first;
    void* second;
};

bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t& key, HashValue* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        out->first = found->first;
        out->second = found->second;
    }
    return ok;
}
}   // namespace f4m_140d18150

// @f4 0x140d181e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:236
namespace f4m_140d181f0 {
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
}   // namespace f4m_140d181f0

// @f4 0x140d18230
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:236
namespace f4m_140d18240 {
struct HashEntry_140d18240
{
    uint64_t value;     // 00
    HashEntry_140d18240* next;    // 08
};

struct HashTable_140d18240
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140d18240* BSTScatterTableKernel_GetNewEntry_2(HashTable_140d18240* table, HashEntry_140d18240* entries)
{
    HashEntry_140d18240* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140d18240* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140d18240

// @f4 0x140d18280
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:171
namespace f4m_140d18290 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140d18290 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140d18290(const Entry_140d18290* a_it, const Entry_140d18290* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140d18290* BSTScatterTableKernel_GetOccupied(Entry_140d18290* a_begin, Entry_140d18290* a_end)
{
    while (IsEmpty_140d18290(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140d18290

// @f4 0x140d182a0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:171
namespace f4m_140d182b0 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140d182b0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140d182b0(const Entry_140d182b0* a_it, const Entry_140d182b0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140d182b0* BSTScatterTableKernel_GetOccupied_2(Entry_140d182b0* a_begin, Entry_140d182b0* a_end)
{
    while (IsEmpty_140d182b0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140d182b0

// @f4 0x140d182c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:217
namespace f4m_140d182d0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140d182d0

// @f4 0x140d182e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:215
namespace f4m_140d182f0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_140d182f0

// @f4 0x140d18300
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:217
namespace f4m_140d18310 {
void *BSTScatterTableKernel_HashToEntry_3(const void *object, void *base, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t index = (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
  return static_cast<char *>(base) + index * 16;
}
}   // namespace f4m_140d18310

// @f4 0x140d18320
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:213
namespace f4m_140d18330 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140d18330

// @f4 0x140d18330
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:213
namespace f4m_140d18340 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140d18340

// @f4 0x140d18340
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:701
namespace f4m_140d18350 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_140d18350

// @f4 0x140d18360
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:701
namespace f4m_140d18370 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_140d18370(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_140d18370

// @f4 0x140d18380
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d18390 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10_140d18390(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_140d18390

// @f4 0x140d183b0
// BSTArray<EffectItem,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140d183c0 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem, BSTArrayHeapAllocator>
struct EffectItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(EffectItem) */);
}
}   // namespace f4m_140d183c0

// @f4 0x140d183e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:148
namespace f4m_140d183f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140d183f0

// @f4 0x140d183f0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:148
namespace f4m_140d18400 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140d18400

// @f4 0x140d18400
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData>::QKey   bstscattertable.h:1615
namespace f4m_140d18410 {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140d18410

// @f4 0x140d18410
// BSTScatterTableEntry<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140d18420 {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140d18420

// @f4 0x140d18420
// BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_140d18430 {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableEntry_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_140d18430

// @f4 0x140d18430
// BSTSetKeyValuePolicy<MagicItem *,MagicItem *>::QKey   bstset.h:32
namespace f4m_140d18440 {
// Returns its argument unchanged; the identity accessor.
void* BSTSetKeyValuePolicy_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140d18440

// @f4 0x140d18440
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTDefaultScatterTable<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData> > >::QSize   bsthashmap.h:309
namespace f4m_140d18450 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140d18450

// @f4 0x140d18450
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1243
namespace f4m_140d18460 {
struct Record_140d18460
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_140d18460* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140d18460

// @f4 0x140d18460
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:163
namespace f4m_140d18470 {
extern char DAT_14378a7a4;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14378a7a4;
}
}   // namespace f4m_140d18470

// @f4 0x140d18470
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:163
namespace f4m_140d18480 {
extern char DAT_14378a7a0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_14378a7a0;
}
}   // namespace f4m_140d18480

// @f4 0x140d18480
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData>::QValue   bstscattertable.h:1616
namespace f4m_140d18490 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d18490

// @f4 0x140d18490
// BSTScatterTableEntry<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140d184a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d184a0

// @f4 0x140d184a0
// BSTScatterTableEntry<MagicItem *,MagicItem *,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_140d184b0 {
// Returns its argument unchanged; the identity accessor.
void* BSTScatterTableEntry_QValue_2(void* object)
{
    return object;
}
}   // namespace f4m_140d184b0

// @f4 0x140d184b0
// BSTSetKeyValuePolicy<MagicItem *,MagicItem *>::QValue   bstset.h:33
namespace f4m_140d184c0 {
void* BSTSetKeyValuePolicy_QValue(void* value)
{
    return value;
}
}   // namespace f4m_140d184c0

// @f4 0x140d184c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:916
namespace f4m_140d184d0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140d184d0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_FUN_140d184d0* next;
};

struct Table_FUN_140d184d0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d184d0* entries;
};

void BSTScatterTableKernel_SetAt_3(Table_FUN_140d184d0* table, Entry_FUN_140d184d0* entries, unsigned int hash, Entry_FUN_140d184d0* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_140d184d0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d184d0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d184d0* entries = (Entry_FUN_140d184d0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d184d0), 0, false);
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
        Entry_FUN_140d184d0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_3(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d184d0

// @f4 0x140d185d0
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:916
namespace f4m_140d185e0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140d185e0
{
    unsigned __int64 key;
    Entry_FUN_140d185e0* next;
};

struct Table_FUN_140d185e0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140d185e0* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_140d185e0* table, Entry_FUN_140d185e0* entries, unsigned int hash, Entry_FUN_140d185e0* source);

void BSTScatterTableBase_Rehash(Table_FUN_140d185e0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140d185e0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140d185e0* entries = (Entry_FUN_140d185e0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140d185e0), 0, false);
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
        Entry_FUN_140d185e0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140d185e0

// @f4 0x140d186e0
// BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy<AlchemyItem>::Release   bgscreatedobjectmanager.h:60
namespace f4m_140d186f0 {
struct FormRegistry;

extern FormRegistry* DAT_1458d0788;

bool TESForm_IsCreated(TESForm* form);
void BGSCreatedObjectManager_DecrementRef(FormRegistry* registry, TESForm* form);

// Hands a form of type 0x30 that passes the check to the registry.
void BGSCreatedObjectManager_BSTCreatedObjectSmartPointerPolicy_Release(TESForm* form)
{
    if (form && TESForm_IsCreated(form) && form->cFormType == 0x30)
        BGSCreatedObjectManager_DecrementRef(DAT_1458d0788, form);
}
}   // namespace f4m_140d186f0

// @f4 0x140d18720
// BSTArray<EffectItem,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140d18730 {
// BSTArray_Remove: removes `count` elements starting at `index` from an array of
// DualBufferContext.  This unit only needs the element size, not its fields.

struct DualBufferContext {
    uint8_t bytes[0x28];
};

void DestroyDualBufferContext(DualBufferContext* context);

struct DualBufferContextArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void BSTArray_Remove(DualBufferContextArray* array, uint32_t index, uint32_t count)
{
    if (count == array->size) {
        if (array->data) {
            DualBufferContext* item = static_cast<DualBufferContext*>(array->data);
            uint32_t n = array->size;
            for (uint32_t i = 0; i < n; ++i) {
                DestroyDualBufferContext(&item[i]);
            }
            array->size = 0;
        }
    } else {
        DualBufferContext* item = static_cast<DualBufferContext*>(array->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            DestroyDualBufferContext(&item[i]);
        }
        array->MoveItems(array->data, index, index + count, array->size - index - count,
                         sizeof(DualBufferContext));
        array->size -= count;
    }
}
}   // namespace f4m_140d18730

// @f4 0x140d187e0
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:691
namespace f4m_140d187f0 {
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
}   // namespace f4m_140d187f0

// @f4 0x140d18800
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTDefaultScatterTable<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140d18810 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140d18810
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140d18810
{
	void*           vtbl;   // 00
	Table_140d18810 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140d18810::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140d18810* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d18810

// @f4 0x140d18860
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:681
namespace f4m_140d18870 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_140d18870

// @f4 0x140d18890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1150
namespace f4m_140d188a0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140d188a0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140d188a0::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140d188a0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_2(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d188a0

// @f4 0x140d188f0
// BSTSetBase<BSTSetTraits<MagicItem *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_140d18900 {
struct UnkTable_140d18900
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140d18900
{
    uint64_t unk00;
    UnkTable_140d18900 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140d18900* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement(UnkOwner_140d18900* owner, uint64_t* key)
{
    UnkTable_140d18900* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140d18900

// @f4 0x140d18940
// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140d18950 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}
}   // namespace f4m_140d18950

// @f4 0x140d189a0
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:1159
namespace f4m_140d189b0 {
struct HashMap_140d189b0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_140d189b0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_140d189b0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140d189b0

// @f4 0x140d18a00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:370
namespace f4m_140d18a10 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140d18a10

// @f4 0x140d18b90
// BSTScatterTableKernel<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Mag   bstscattertable.h:370
namespace f4m_140d18ba0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_4(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140d18ba0

// @f4 0x140d18d30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCreatedObjectManager::CreatedMagicItemData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1077
namespace f4m_140d18d40 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140d18d40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140d18d40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_140d18d40* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140d18d40* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_140d18d40

// @f4 0x140d18dc0
// BSTScatterTableBase<BSTScatterTableTraits<MagicItem *,MagicItem *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<MagicItem *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<MagicItem *,Magic   bstscattertable.h:1077
namespace f4m_140d18dd0 {
struct HashMap_140d18dd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140d18dd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140d18dd0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140d18dd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140d18dd0

// @f4 0x140d18e50
// BSTArray<EffectItem,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140d18e60 {
// src: PC_PDB_2019 0x140d18e60

class EffectItem
{
public:
    uint8_t aucData[0x28];
};

void EffectItem_dtor(EffectItem* apItem);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount, uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

template <class T, class Allocator>
class BSTArray;

void BSTArray_ConstructDefaultItems(BSTArray<EffectItem, BSTArrayHeapAllocator>* apArray, uint32_t auiStart, uint32_t auiCount);
void BSTArray_DestructItems(BSTArray<EffectItem, BSTArrayHeapAllocator>* apArray, uint32_t auiStart, uint32_t auiCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);
};

template <>
bool BSTArray<EffectItem, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        EffectItem* items = static_cast<EffectItem*>(data);
        if (items)
        {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                EffectItem_dtor(&items[i]);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(EffectItem));
        else
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(EffectItem));
        if (bResult)
            BSTArray_ConstructDefaultItems(this, size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        BSTArray_DestructItems(this, aiNewSize, size - aiNewSize);
    }
    else
    {
        BSTArray_ConstructDefaultItems(this, size, aiNewSize - size);
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140d18e60

// @f4 0x142a9e450
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9e460 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9e460

// @f4 0x142a9e460
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9e470 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9e470

// @f4 0x142bd8e10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8e20

// @f4 0x142bd8e20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd8e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8e30
