#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <type_traits>
#include <utility>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140cdaf50
// BGSSaveLoadFormIDMap::BGSSaveLoadFormIDMap   bgssaveloadformidmap.cpp:17
namespace f4m_140cdaf60 {
extern uint8_t DAT_1436cdad4[];

#pragma pack(push, 4)
// A 0x30-byte slot (the same layout as the single-slot objects of this family).
struct Slot_140cdaf60
{
    void Init()
    {
        unk0C = 0;
        unk14 = 0;
        unk28 = 0;
        unk18 = DAT_1436cdad4;
    }

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x0c
    uint32_t unk14; // 0x14
    void*    unk18; // 0x18
    uint8_t  unk20[8];
    uint64_t unk28; // 0x28
};
#pragma pack(pop)

struct Object_140cdaf60;
void BGSSaveLoadFormIDMap_AddFormID(Object_140cdaf60* object, int flags);

struct Object_140cdaf60
{
    Object_140cdaf60* BGSSaveLoadFormIDMap_ctor(); // constructor

    Slot_140cdaf60 slots[2]; // 0x00
    uint32_t       unk60;    // 0x60
};

Object_140cdaf60* Object_140cdaf60::BGSSaveLoadFormIDMap_ctor()
{
    slots[0].Init();
    slots[1].Init();
    unk60 = 0;
    BGSSaveLoadFormIDMap_AddFormID(this, 0);
    return this;
}
}   // namespace f4m_140cdaf60

// @f4 0x140cdafa0
// BGSSaveLoadFormIDMap::~BGSSaveLoadFormIDMap   bgssaveloadformidmap.cpp:22
namespace f4m_140cdafb0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x38.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x2f];
    Second second;

    void BGSSaveLoadFormIDMap_dtor();
};

void BSTScatterTableBase_dtor(Second* second);
void BSTScatterTableBase_dtor(First* first);

// Tears the members down, last first.
void Owner::BGSSaveLoadFormIDMap_dtor()
{
    BSTScatterTableBase_dtor(&second);
    BSTScatterTableBase_dtor(&first);
}
}   // namespace f4m_140cdafb0

// @f4 0x140cdafd0
// BGSSaveLoadFormIDMap::Clear   bgssaveloadformidmap.cpp:36
namespace f4m_140cdafe0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* initState);
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::Entry Entry;

    typedef void (*ClearVisitor)(const typename Traits::KeyType&, const typename Traits::ValueType&);

    void Clear(ClearVisitor visit, bool release)
    {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining--) {
                if (entry->next) {
                    visit(entry->key, entry->value);
                    entry->next = nullptr;
                }
                ++entry;
            }
            if (release) {
                Entry* releasedEntries = entries;
                MemoryManager::GetSingleton().Deallocate(releasedEntries, false);
                capacity = 0;
                entries = nullptr;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        nextFree = capacity;
    }

private:
    unsigned int precedingCapacity;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const Entry* endOfChain;
    unsigned char allocatorState[8];
    Entry* entries;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<
    unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >,
    8> > FormIDTable;

class BGSSaveLoadFormIDMap {
public:
    void Clear();
    unsigned int AddFormID(unsigned int formID);

private:
    char precedingFormIDToIndex[8];
    FormIDTable formIDToIndex;
    char precedingIndexToFormID[8];
    FormIDTable indexToFormID;
    unsigned int nextIndex;
};

// src: PC_PDB_2019 0x140cdafe0
void BGSSaveLoadFormIDMap::Clear()
{
    formIDToIndex.Clear(FormIDTable::NoOpFunctor, true);
    indexToFormID.Clear(FormIDTable::NoOpFunctor, true);
    nextIndex = 0;
    AddFormID(0);
}
}   // namespace f4m_140cdafe0

// @f4 0x140cdb100
// BGSSaveLoadFormIDMap::ClearMaps   bgssaveloadformidmap.cpp:31
namespace f4m_140cdb110 {
extern "C" void BSTScatterTableBase_KillTable(void* self, void* fn, uint8_t flag);
extern "C" void BSTScatterTableKernel_NoOpFunctor(void);

extern "C" void BGSSaveLoadFormIDMap_ClearMaps(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_KillTable(p + 8, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor), flag);
    BSTScatterTableBase_KillTable(p + 0x38, reinterpret_cast<void*>(&BSTScatterTableKernel_NoOpFunctor), flag);
}
}   // namespace f4m_140cdb110

// @f4 0x140cdb150
// BGSSaveLoadFormIDMap::AddFormID   bgssaveloadformidmap.cpp:46
namespace f4m_140cdb160 {
class TESDataHandler;
extern TESDataHandler *DAT_1458cf080;
extern bool TESDataHandler_IsFormIDCreated(TESDataHandler *self, unsigned aiFormID);
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
extern void BSTScatterTableBase_Rehash(void *self);
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class Storage> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef H HashPolicy;
  typedef A Allocator;
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
extern void *BSTScatterTableKernel_GetNewEntry(void *self, void *apTable);
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Key Key;
  typedef typename Traits::Value Value;
  unsigned uiSize, uiFree, uiLastFree;
  Entry *pTerminator;

  struct NoOpPreviousValueFunctor {
    void operator()(const Value &) const {}
  };
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const Key &key, const Value &value,
             Previous &previous) {
    if (!table)
      return false;
    Entry *bucket = table + (hash & (uiSize - 1));
    if (!bucket->next) {
      bucket->key = key;
      bucket->value = value;
      bucket->next = pTerminator;
      --uiFree;
      return true;
    }
    Entry *it = bucket;
    do {
      if (it->key == key) {
        previous(it->value);
        it->value = value;
        return true;
      }
      it = it->next;
    } while (it != pTerminator);
    Entry *free = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry(this, table));
    if (!free)
      return false;
    unsigned residentHash;
    BSCRC32_GenerateCRC(residentHash, bucket->key, 0);
    Entry *parent = table + (residentHash & (uiSize - 1));
    if (parent == bucket) {
      free->key = key;
      free->value = value;
      free->next = bucket->next;
      bucket->next = free;
    } else {
      while (parent->next != bucket)
        parent = parent->next;
      memcpy_s(free, sizeof(Entry), bucket, sizeof(Entry));
      parent->next = free;
      bucket->key = key;
      bucket->value = value;
      bucket->next = pTerminator;
    }
    return true;
  }
  const Entry *GetAt(const Entry *table, unsigned hash, const Key &key) const {
    const Entry *found = 0;
    if (table) {
      const Entry *entry = table + (hash & (this->uiSize - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != this->pTerminator);
      }
    }
    return found;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            public Traits::Allocator {
  typedef typename Traits::Entry Entry;

public:
  Entry *pTable;
  bool GetAtImpl(const typename Traits::Key &key,
                 typename Traits::Value &value) const {
    unsigned raw;
    BSCRC32_GenerateCRC(raw, key, 0);
    const typename Traits::Entry *found = this->GetAt(this->pTable, raw, key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
class BSTHashMap {
public:
  typedef BSTScatterTableEntry<unsigned, unsigned,
                               BSTScatterTableDefaultKVStorage>
      Entry;
  typedef BSTScatterTableTraits<unsigned, unsigned,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<unsigned>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  typedef BSTScatterTableBase<Traits> Kernel;
  void *policy;
  Kernel kernel;
  typedef Kernel::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

  bool GetAt(const unsigned &key, unsigned &value) const {
    return kernel.GetAtImpl(key, value);
  }
};
class BGSSaveLoadFormIDMap {
  BSTHashMap FormIDToIndexMap, IndexToFormIDMap;
  unsigned iCurrentIndex;

public:
  unsigned AddFormID(unsigned aiFormID);
};

// src: PC_PDB_2019 0x140cdb160
unsigned BGSSaveLoadFormIDMap::AddFormID(unsigned aiFormID) {
  if (TESDataHandler_IsFormIDCreated(DAT_1458cf080, aiFormID))
    return aiFormID;
  unsigned iindex;
  if (!FormIDToIndexMap.GetAt(aiFormID, iindex)) {
    iindex = iCurrentIndex++;
    {
      BSTHashMap::NoOpPreviousValueFunctor previous;
      unsigned crc;
      BSCRC32_GenerateCRC(crc, aiFormID, 0);
      unsigned hash = crc;
      BSTHashMap::Kernel *map = &FormIDToIndexMap.kernel;
      while (!map->SetAt(map->pTable, hash, aiFormID, iindex, previous))
        BSTScatterTableBase_Rehash(map);
    }
    {
      BSTHashMap::NoOpPreviousValueFunctor previous;
      unsigned crc;
      BSCRC32_GenerateCRC(crc, iindex, 0);
      unsigned hash = crc;
      BSTHashMap::Kernel *map = &IndexToFormIDMap.kernel;
      while (!map->SetAt(map->pTable, hash, iindex, aiFormID, previous))
        BSTScatterTableBase_Rehash(map);
    }
  }
  return iindex;
}
}   // namespace f4m_140cdb160

// @f4 0x140cdb300
// BGSSaveLoadFormIDMap::GetFormID   bgssaveloadformidmap.cpp:67
namespace f4m_140cdb310 {
struct Object;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x30];
	HashTable0 k30;
};

extern unsigned __int64 DAT_1458cf080;
unsigned char TESDataHandler_IsFormIDCreated(unsigned __int64);

unsigned int BGSSaveLoadFormIDMap_GetFormID(Object* apThis, unsigned int auiArg1)
{
	unsigned char r0 = TESDataHandler_IsFormIDCreated(DAT_1458cf080);
	if ((unsigned char)r0)
	{
	return (unsigned int)auiArg1;
	}
	unsigned int hv0;
	bool r1 = Get(apThis->k30, (unsigned int)auiArg1, hv0);
	if (r1)
	{
	return hv0;
	}
	return 0;
}
}   // namespace f4m_140cdb310

// @f4 0x140cdb3d0
// BGSSaveLoadFormIDMap::Save   bgssaveloadformidmap.cpp:96
namespace f4m_140cdb3e0 {
struct DataHandler;
struct SaveWriter;

extern DataHandler* DAT_1458cf080;
bool TESDataHandler_IsFormIDCreated(DataHandler* handler, uint32_t formId);
void SaveGameDataToFileFunction(SaveWriter* writer, const void* data, uint32_t bytes);
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct FormIdEntry
{
    uint32_t id;
    uint32_t mappedId;
    FormIdEntry* next;
};

struct FormIdMap
{
    std::aligned_storage<0x38, 8>::type saveState;
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormIdEntry* chainEnd;
    void* allocator;
    FormIdEntry* buckets;
    uint32_t nextId;

    void FindEntry(FormIdEntry*& found, uint32_t id, uint32_t hash) const
    {
        found = 0;
        if (buckets)
        {
            FormIdEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->id == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
    }

    bool FindMappedId(uint32_t id, uint32_t& output) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, id, 0);
        FormIdEntry* found;
        FindEntry(found, id, hash);
        const bool exists = found != 0;
        if (exists)
            output = found->mappedId;
        return exists;
    }

    void BGSSaveLoadFormIDMap_Save(SaveWriter* writer) const;
};

inline void WriteId(SaveWriter* writer, uint32_t id)
{
    SaveGameDataToFileFunction(writer, &id, sizeof(id));
}

void FormIdMap::BGSSaveLoadFormIDMap_Save(SaveWriter* writer) const
{
    const uint32_t count = nextId - 1;
    SaveGameDataToFileFunction(writer, &count, sizeof(count));
    for (uint32_t id = 1; id < nextId; ++id)
    {
        uint32_t mappedId;
        if (TESDataHandler_IsFormIDCreated(DAT_1458cf080, id))
            mappedId = id;
        else
        {
            if (!FindMappedId(id, mappedId))
                mappedId = 0;
        }
        WriteId(writer, mappedId);
    }
}
}   // namespace f4m_140cdb3e0

// @f4 0x140cdb4c0
// BGSSaveLoadFormIDMap::Load   bgssaveloadformidmap.cpp:111
namespace f4m_140cdb4d0 {
struct Stream_140cdb4d0;

struct Table_140cdb4d0;
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(Table_140cdb4d0* table, void* entries, uint32_t hash, const uint32_t& key,
                   const uint32_t& value, void* result);
void BSTScatterTableBase_Rehash(Table_140cdb4d0* table);

struct Table_140cdb4d0
{
    char pad00[0x20];
    void* entries;

    void Insert(const uint32_t& key, const uint32_t& value, bool& result)
    {
        uint32_t hashValue;
        BSCRC32_GenerateCRC(&hashValue, key, 0);
        uint32_t hash = hashValue;
        while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, value, &result))
            BSTScatterTableBase_Rehash(this);
    }
};

struct Map_140cdb4d0
{
    char pad00[8];
    Table_140cdb4d0 idToIndex;
    char pad30[8];
    Table_140cdb4d0 indexToId;
    uint32_t nextIndex;
};

extern void* pSaveLoadGame;

void BGSSaveLoadFormIDMap_Clear(Map_140cdb4d0* self);
void LoadGameDataFromFileFunction(Stream_140cdb4d0* stream, void* buffer, uint32_t size);
uint32_t BGSSaveLoadGame_GetConvertedFormID(void* manager, uint32_t formID);
inline uint32_t ResolveID(uint32_t formID)
{
    if ((uint8_t)(formID >> 24) != 0xff)
        formID = BGSSaveLoadGame_GetConvertedFormID(pSaveLoadGame, formID);
    return formID;
}

void BGSSaveLoadFormIDMap_Load(Map_140cdb4d0* self, Stream_140cdb4d0* stream)
{
    BGSSaveLoadFormIDMap_Clear(self);
    uint32_t count = 0;
    LoadGameDataFromFileFunction(stream, &count, 4);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t formID = 0;
        LoadGameDataFromFileFunction(stream, &formID, 4);
        uint32_t id = ResolveID(formID);
        bool inserted;
        if (id)
            self->idToIndex.Insert(id, self->nextIndex, inserted);
        self->indexToId.Insert(self->nextIndex, id, inserted);
        ++self->nextIndex;
    }
}
}   // namespace f4m_140cdb4d0

// @f4 0x140cdb6a0
// BGSSaveLoadFormIDMap::Swap   bgssaveloadformidmap.cpp:142
namespace f4m_140cdb6b0 {
// src: PC_PDB_2019 0x140cdb6b0

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* sentinel;
    uint64_t pad18;
    void* entries;

    void Swap(BSTScatterTableBase* other) {
        std::swap(other->capacity, capacity);
        std::swap(other->freeCount, freeCount);
        std::swap(other->freeOffset, freeOffset);
        std::swap(other->sentinel, sentinel);
        std::swap(other->entries, entries);
    }
};

struct BSTScatterTableKernel {
    uint64_t pad00;
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableKernel, public BSTScatterTableBase {
public:
    void Swap(BSTHashMap& other) {
        BSTScatterTableBase::Swap(&other);
    }
};

class BGSSaveLoadFormIDMap {
public:
    BSTHashMap<unsigned int, unsigned int> FormIDToIndexMap;
    BSTHashMap<unsigned int, unsigned int> IndexToFormIDMap;
    unsigned int iCurrentIndex;

    void Swap(BGSSaveLoadFormIDMap& arRhs);
};

void BGSSaveLoadFormIDMap::Swap(BGSSaveLoadFormIDMap& arRhs) {
    FormIDToIndexMap.Swap(arRhs.FormIDToIndexMap);
    IndexToFormIDMap.Swap(arRhs.IndexToFormIDMap);
    std::swap(arRhs.iCurrentIndex, iCurrentIndex);
}
}   // namespace f4m_140cdb6b0

// @f4 0x140cdb780
// <lambda_7b450ed6947b7055003b9774f110ae45>::<lambda_7b450ed6947b7055003b9774f110ae45>   bsqueuedresourcecollection.h:216
namespace f4m_140cdb790 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_7b450ed6_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140cdb790

// @f4 0x140cdb790
// <lambda_7b450ed6947b7055003b9774f110ae45>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cdb7a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7b450ed6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cdb7a0

// @f4 0x140cdb820
// <lambda_06bb739e2a9275eff5392b50f0cfecbc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cdb830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_06bb739e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cdb830

// @f4 0x140cdb840
// <lambda_06bb739e2a9275eff5392b50f0cfecbc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cdb850 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_06bb739e(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cdb850

// @f4 0x142a9c340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9c350 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9c350

// @f4 0x142bd7ef0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7f00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7f00
