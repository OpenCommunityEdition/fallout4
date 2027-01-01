#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140834e10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140834e20 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140834e20

// @f4 0x140834e60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140834e70 {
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
}   // namespace f4m_140834e70

// @f4 0x140834eb0
// AttractionObjectLOSManager::AttractionObjectLOSManager   attractionobjectlos.cpp:70
namespace f4m_140834ec0 {
class AttractionObjectLOSManager;
extern AttractionObjectLOSManager* DAT_145a59110;
extern unsigned char DAT_14374d014;
struct AttractionCacheEntry;
struct AttractionCacheMap
{
    unsigned char mapTraits[8];
    unsigned char tableTraits[4];
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    unsigned char allocator[8];
    AttractionCacheEntry* pTable;
    AttractionCacheMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_14374d014), pTable(0) {}
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct AttractionCacheArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock { ConstructedSpinLock() { owningThread=0;lockCount=0; } };
struct AttractionSingleton
{
    unsigned char storage;
    AttractionSingleton() { DAT_145a59110 = reinterpret_cast<AttractionObjectLOSManager*>(this); }
};
class AttractionObjectLOSManager : public AttractionSingleton
{
    AttractionCacheMap CachedAttractionObjectLOSMap;
    AttractionCacheArray QueuedCachedAttractionObjectLOSArray;
    ConstructedSpinLock AttractionObjectLOSQueueLock;
public:
    AttractionObjectLOSManager();
    void Clear();
};
// src: PC_PDB_2019 0x140834ec0
AttractionObjectLOSManager::AttractionObjectLOSManager() : AttractionObjectLOSQueueLock(ConstructedSpinLock()) { Clear(); }
}   // namespace f4m_140834ec0

// @f4 0x140834f20
// AttractionObjectLOSManager::~AttractionObjectLOSManager   attractionobjectlos.cpp:76
namespace f4m_140834f30 {
struct Object;

struct Member10_Object
{
	char data[0x28];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member38_Object k38;
};

extern unsigned __int64 DAT_145a59110;
void AttractionObjectLOSManager_Clear();
unsigned __int64 BSTArray_dtor(void*);
unsigned __int64 BSTScatterTableBase_dtor(void*);

void AttractionObjectLOSManager_dtor(Object* apThis)
{
	AttractionObjectLOSManager_Clear();
	unsigned __int64 r1 = BSTArray_dtor(&apThis->k38);
	unsigned __int64 v0 = r1;
	unsigned __int64 r2 = BSTScatterTableBase_dtor(&apThis->k10);
	unsigned __int64 v1 = r2;
	DAT_145a59110 = 0;
}
}   // namespace f4m_140834f30

// @f4 0x140834f60
// AttractionObjectLOSManager::Clear   attractionobjectlos.cpp:82
namespace f4m_140834f70 {
extern "C" {
    extern uint32_t DAT_145a590e0;
    extern uint32_t DAT_145a590e4;
}

struct RefObject_140834f70
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;                       
};

struct TargetEntry_140834f70
{
    uint64_t unk00;                      
    RefObject_140834f70* ref;            
    uint64_t handle;                     
};

// src: PC_PDB_2019 0x140834f70
class AttractionObjectLOSManager
{
public:
    void Clear();

    uint8_t unk00[0x14];
    uint32_t count;
    uint32_t count18;
    uint32_t count1c;
    uint8_t unk20[0x10];
    TargetEntry_140834f70* entries;
    BSTArrayHeapAllocator items;
    uint32_t itemCount;
    uint32_t unk4c;
    BSSpinLock lock;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor(TargetEntry_140834f70* entry, RefObject_140834f70** ref);

static inline void ReleaseRef_140834f70(RefObject_140834f70* ref)
{
    if (ref) {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&ref->refCount);
        if (newRefCount == 0)
            ref->unk08();
    }
}

void AttractionObjectLOSManager::Clear()
{
    this->lock.Lock();

    RefObject_140834f70** items = static_cast<RefObject_140834f70**>(this->items.data);
    if (items)
    {
        uint32_t count = this->itemCount;
        if (count)
        {
            for (uint64_t index = count; index != 0; --index)
            {
                ReleaseRef_140834f70(*items);
                ++items;
            }
        }
        this->items.Deallocate();
        this->itemCount = 0;
    }
    this->lock.Unlock();

    uint32_t threadId = GetCurrentThreadId();
    if (DAT_145a590e0 == threadId)
    {
        _InterlockedIncrement((long*)&DAT_145a590e4);
    }
    else
    {
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange((long*)&DAT_145a590e4, 1, 0) != 0)
        {
            if (spinCount < 10000)
            {
                ++spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        DAT_145a590e0 = threadId;
        _mm_mfence();
    }

    TargetEntry_140834f70* entry = this->entries;
    if (entry)
    {
        uint32_t count = this->count;
        while (count)
        {
            --count;
            if (entry->handle)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->ref);
                RefObject_140834f70* ref = entry->ref;
                entry->handle = 0;
                ReleaseRef_140834f70(ref);
            }
            ++entry;
        }
    }
    else
    {
        this->count = 0;
    }
    this->count18 = this->count;
    this->count1c = this->count;

    uint32_t lockCount = DAT_145a590e4;
    uint32_t remaining = lockCount - 1;
    if (remaining == 0)
    {
        DAT_145a590e0 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a590e4, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a590e4);
    }
}
}   // namespace f4m_140834f70

// @f4 0x140835ae0
// <lambda_81dd6ffd22bdc50bf40637b114233cf7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140835af0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_81dd6ffd_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140835af0

// @f4 0x140835b60
// <lambda_248191deaf3a471fd041eee00d3cbc6e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140835b70 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_248191de_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140835b70

// @f4 0x140835bf0
// <lambda_9182a2a1da1cb3969a362b237394e70d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140835c00 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_9182a2a1_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140835c00

// @f4 0x140835c10
// <lambda_9182a2a1da1cb3969a362b237394e70d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140835c20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_9182a2a1(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140835c20

// @f4 0x140835c60
// <lambda_21799a7cbfcd95b93cd8715b9a4e418c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140835c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21799a7c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140835c70

// @f4 0x140835cb0
// <lambda_21799a7cbfcd95b93cd8715b9a4e418c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140835cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21799a7c(ManagedObject* const& object)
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
}   // namespace f4m_140835cc0

// @f4 0x140835d50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:606
namespace f4m_140835d60 {
struct RefObj_140835d60 {
    virtual ~RefObj_140835d60();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140835d60 {
    RefObj_140835d60* ptr;

    __forceinline ~NiPtr_140835d60() {
        RefObj_140835d60* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_140835d60 {
    uint64_t key;
    NiPtr_140835d60 value;
    ScatterEntry_140835d60* next;

    __forceinline ~ScatterEntry_140835d60() {
        next = 0;
    }
};

struct AlwaysMatch_140835d60 {};

struct ScatterTable_140835d60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140835d60* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140835d60* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140835d60* pred);
};

// src: PC_PDB_2019 0x140835d60
bool ScatterTable_140835d60::ConditionalRemoveAt(ScatterEntry_140835d60* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140835d60* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140835d60* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140835d60* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_140835d60* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140835d60();
                    } else {
                        cur->~ScatterEntry_140835d60();
                        memcpy_s(cur, sizeof(ScatterEntry_140835d60), next, sizeof(ScatterEntry_140835d60));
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
}   // namespace f4m_140835d60

// @f4 0x140835eb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:342
namespace f4m_140835ec0 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_140835ec0
{
    NiRefObject* object;

    RefPtr_140835ec0& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140835ec0& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140835ec0& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_140835ec0

// @f4 0x140835f50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatter   bstscattertable.h:962
namespace f4m_140835f60 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_140835f60()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_140835f60
{
public:
	virtual ~RefObject_140835f60();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_140835f60
{
	RefObject_140835f60* m_object;

	~RefPointer_140835f60()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_140835f60
{
	void* m_key;                        // 00
	RefPointer_140835f60 m_value;       // 08
	HashMapEntry_140835f60* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_140835f60
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_140835f60* m_entries;  // 20

	void BSTScatterTableBase_KillTable(void (*a_visit)(HashMapEntry_140835f60*, RefPointer_140835f60*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_140835f60::BSTScatterTableBase_KillTable(void (*a_visit)(HashMapEntry_140835f60*, RefPointer_140835f60*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_140835f60* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_140835f60* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_140835f60* entries = m_entries;
			GetMemoryManager_140835f60().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_140835f60

// @f4 0x140836020
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:438
namespace f4m_140836030 {
struct NiRefObj_140836030 {
    virtual ~NiRefObj_140836030();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140836030 {
    NiRefObj_140836030* ptr;

    __forceinline NiPtr_140836030& operator=(const NiPtr_140836030& other) {
        NiRefObj_140836030* old = ptr;
        NiRefObj_140836030* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_140836030(const NiPtr_140836030& other) : ptr(other.ptr) {
        NiRefObj_140836030* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140836030 {
    uint64_t key;
    NiPtr_140836030 value;
    ScatterEntry_140836030* next;

    ScatterEntry_140836030(const uint64_t& newKey, const NiPtr_140836030& newValue, ScatterEntry_140836030* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140836030;
extern ScatterEntry_140836030* BSTScatterTableKernel_GetNewEntry(ScatterTable_140836030* table, ScatterEntry_140836030* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140836030 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140836030* sentinel;

    bool SetAt(ScatterEntry_140836030* entries, uint32_t hash, const uint64_t* key, const NiPtr_140836030* value);
};

// src: PC_PDB_2019 0x140836030
bool ScatterTable_140836030::SetAt(ScatterEntry_140836030* entries, uint32_t hash, const uint64_t* key, const NiPtr_140836030* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140836030* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140836030(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140836030* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140836030* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140836030* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140836030(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140836030), entry, sizeof(ScatterEntry_140836030));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140836030(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140836030

// @f4 0x1408361f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatter   bstscattertable.h:1058
namespace f4m_140836200 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140836200

// @f4 0x140836280
// BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>::BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140836290 {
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
}   // namespace f4m_140836290

// @f4 0x140836570
// BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140836580 {
struct RefBase_140836580 {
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

struct Elem_140836580 { RefBase_140836580* obj; };

struct ScrapArr_140836580 {
    Elem_140836580* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140836580::BSTArray_dtor() {
    Elem_140836580* p = data;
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
}   // namespace f4m_140836580

// @f4 0x140836620
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatter   bstscattertable.h:1024
namespace f4m_140836630 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class RefCounted_140836630
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

struct Entry_140836630
{
    void* unk00;
    RefCounted_140836630* ref;   // 0x08
    void* handle;                // 0x10

    void BSTScatterTableKernel_NoOpFunctor(RefCounted_140836630** ref) throw();
};

struct Table_140836630
{
    uint32_t unk00;
    uint32_t count;              // 0x04
    uint32_t unk08;              // 0x08
    uint32_t unk0c;              // 0x0c
    char pad10[0x10];
    Entry_140836630* entries;    // 0x20

    void BSTScatterTableBase_dtor() throw();
};

void Table_140836630::BSTScatterTableBase_dtor() throw()
{
    Entry_140836630* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = count; remaining; )
        {
            --remaining;
            if (entry->handle)
            {
                entry->BSTScatterTableKernel_NoOpFunctor(&entry->ref);
                RefCounted_140836630* ref = entry->ref;
                entry->handle = 0;
                if (ref && AtomicDecrement(&ref->refCount) == 0)
                    ref->DeleteThis();
            }
            ++entry;
        }
        void* block = entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        count = 0;
        unk08 = 0;
        entries = 0;
        unk0c = 0;
    }
    else
    {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_140836630

// @f4 0x1408367c0
// NiPointer<AttractionObjectLOSUtils::CacheEntry>::operator=   nismartpointer.h:143
namespace f4m_1408367d0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1408367d0

// @f4 0x140836800
// NiPointer<AttractionObjectLOSUtils::CacheEntry>::operator=   nismartpointer.h:155
namespace f4m_140836810 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign_2(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140836810

// @f4 0x140836890
// BSTScatterTableEntry<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1408368a0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1408368a0

// @f4 0x140836900
// NiPointer<AttractionObjectLOSUtils::CacheEntry>::`scalar deleting destructor'
namespace f4m_140836910 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* NiPointer_scalar_deleting_destructor(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140836910

// @f4 0x140836970
// AttractionObjectLOSUtils::CacheEntry::`scalar deleting destructor'
namespace f4m_140836980 {
extern char DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140836980 {
public:
    void* vtbl;         // +0x00

    Cls140836980* AttractionObjectLOSUtils_CacheEntry_scalar_deleting_destructor(int flags);
};

Cls140836980* Cls140836980::AttractionObjectLOSUtils_CacheEntry_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140836980

// @f4 0x1408369e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1408369f0 {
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

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1408369f0

// @f4 0x140836a30
// BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140836a40 {
struct RefBase_140836a40 {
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

struct Elem8_140836a40 {
    RefBase_140836a40* obj;
};
struct Elem16_140836a40 {
    RefBase_140836a40* obj;
    uint64_t unk08;
};

struct ScrapArr_140836a40 {
    Elem8_140836a40* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140836a40::BSTArray_Clear(bool freeMem) {
    Elem8_140836a40* p = data;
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
}   // namespace f4m_140836a40

// @f4 0x140836b10
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140836b20 {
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
}   // namespace f4m_140836b20

// @f4 0x140836b70
// BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140836b80 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void BSTArray_DestructItems(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140836b80

// @f4 0x140836bc0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTDefaultScatterTable<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry> > > >::GetAt   bsthashmap.h:211
namespace f4m_140836bd0 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140836bd0

// @f4 0x140836c20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:301
namespace f4m_140836c30 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140836c30

// @f4 0x140836c80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatter   bstscattertable.h:1133
namespace f4m_140836c90 {
// BSTScatterTableBase_GetAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140836c90
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value);
};

void Table_140836c90::BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value)
{
	Table_140836c90* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140836c90

// @f4 0x140836cf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:236
namespace f4m_140836d00 {
// BSTScatterTableEntry<unsigned___int64, NiPointer<AttractionObjectLOSUtils::CacheEntry>>: one slot of the hash table.
struct UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry {
    uint64_t key;
    void* value;
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values NiPointer<AttractionObjectLOSUtils::CacheEntry>: the counts of a hash table.
struct UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* GetNewEntry(UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntryKernel::GetNewEntry(UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entries)
{
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entry = nullptr;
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
}   // namespace f4m_140836d00

// @f4 0x140836dc0
// BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140836dd0 {
// addr: 0x140836dd0
// src: PC_PDB_2019 0x140836dd0
// src: reasoned layouts from the disassembly

struct CacheEntry_140836dd0
{
	virtual ~CacheEntry_140836dd0();
	long refCount;
};
struct CachePtr_140836dd0
{
	CacheEntry_140836dd0* ptr;
	CachePtr_140836dd0(const CachePtr_140836dd0& a_rhs) : ptr(a_rhs.ptr)  // copies, then takes a reference
	{
		CacheEntry_140836dd0* p = a_rhs.ptr;
		if (p)
			_InterlockedIncrement(&p->refCount);
		ptr = p;
	}
};
class CacheArray_140836dd0 : public BSTArrayHeapAllocator
{
public:
	BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert(CacheArray_140836dd0* array, uint32_t aiIndex, const CachePtr_140836dd0& aValue)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
	bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, array->data, array->capacity, aiIndex, 8);
	if (inserted)
	{
		new (static_cast<CachePtr_140836dd0*>(array->data) + aiIndex) CachePtr_140836dd0(aValue);
	}
	return inserted;
}
}   // namespace f4m_140836dd0

// @f4 0x140836e40
// BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140836e50 {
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
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140836e50

// @f4 0x140836e80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:148
namespace f4m_140836e90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140836e90

// @f4 0x140836e90
// BSTSingletonSDMBase<BSTSDMTraits<AttractionObjectLOSManager,BSTSingletonSDMOpStaticBuffer<AttractionObjectLOSManager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140836ea0 {
struct StaticObject;

extern StaticObject DAT_145a59110;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMBase_QInstancePtr()
{
    return &DAT_145a59110;
}
}   // namespace f4m_140836ea0

// @f4 0x140836ea0
// BSTScatterTableDefaultKVStorage<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry> >::QKey   bstscattertable.h:1615
namespace f4m_140836eb0 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140836eb0;

UnkObject_140836eb0* BSTScatterTableDefaultKVStorage_QKey(UnkObject_140836eb0* self)
{
    return self;
}
}   // namespace f4m_140836eb0

// @f4 0x140836eb0
// BSTScatterTableEntry<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140836ec0 {
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140836ec0

// @f4 0x140836ec0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:163
namespace f4m_140836ed0 {
struct StaticObject;

extern StaticObject DAT_14374d014;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_14374d014;
}
}   // namespace f4m_140836ed0

// @f4 0x140836ed0
// BSTScatterTableDefaultKVStorage<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry> >::QValue   bstscattertable.h:1616
namespace f4m_140836ee0 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTScatterTableDefaultKVStorage_QValue(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_140836ee0

// @f4 0x140836ee0
// BSTScatterTableEntry<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140836ef0 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTScatterTableEntry_QValue(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_140836ef0

// @f4 0x140836ef0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatter   bstscattertable.h:916
namespace f4m_140836f00 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140836f00

// @f4 0x140837020
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTDefaultScatterTable<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry> > > >::Remove   bsthashmap.h:238
namespace f4m_140837030 {
struct UnkTable_140837030
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140837030
{
    uint64_t unk00;
    UnkTable_140837030 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140837030* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140837030* owner, uint64_t* key)
{
    UnkTable_140837030* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140837030

// @f4 0x140837070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:691
namespace f4m_140837080 {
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
}   // namespace f4m_140837080

// @f4 0x140837090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatter   bstscattertable.h:1159
namespace f4m_1408370a0 {
struct HashMap_1408370a0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_1408370a0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_1408370a0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1408370a0

// @f4 0x1408370e0
// BSTArray<NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_1408370f0 {
class Ref_1428dcc80 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Stack_1428dcc80 {
    Ref_1428dcc80** items;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Pops the top reference, releasing it.
void BSTArray_RemoveLast(Stack_1428dcc80* stack)
{
    Ref_1428dcc80* top = stack->items[stack->count - 1];
    if (top && _InterlockedDecrement(&top->refCount) == 0) {
        top->DeleteThis();
    }
    --stack->count;
}
}   // namespace f4m_1408370f0

// @f4 0x140837120
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatt   bstscattertable.h:370
namespace f4m_140837130 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140837130

// @f4 0x140837270
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<AttractionObjectLOSUtils::CacheEntry>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatter   bstscattertable.h:1077
namespace f4m_140837280 {
struct HashMap_140837280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140837280* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140837280* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140837280* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140837280

// @f4 0x140837300
// bhkPickData::SetStartEnd   bhkworld.h:772
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140837310 {
// hkMath::hkSse_floatTwo is the game's (2, 2, 2, 2) reciprocal constant; here it
// is bound under its address in the executable.
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hknpCollisionFilter;

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
}; // src: PDB 1.10.155

class hknpRayCastQuery
{
public:
	hknpCollisionFilter* m_filter;
	unsigned int m_materialId;
	unsigned int m_collisionFilterInfo;
	unsigned __int64 m_userData;
	unsigned char m_levelOfDetail;
	unsigned char m_headerPad[7];
	hkcdRay m_ray;
}; // src: PDB 1.10.155

class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd);
}; // src: PDB 1.10.155

// Sets the pick ray's origin and direction and the per-component reciprocal of
// the direction; the low 24 bits of the reciprocal's w lane carry the sign mask
// of the direction's components.
// src: PC_PDB_2019 0x140837310
void bhkPickData::SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd)
{
	hkVector4f dir;
	dir.setSub(arEnd, arStart);
	dir.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>()); // the (1, 1, 1, 1) constant
	dir.zeroIfTrue(dir.equalZero());

	hkVector4f invDir;
	invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);

	const int signBits = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
	invDir.setInt24W(signBits);

	npCastQuery.m_ray.m_direction = dir;
	npCastQuery.m_ray.m_invDirection = invDir;
	npCastQuery.m_ray.m_origin = arStart;
}
}   // namespace f4m_140837310
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142a6e490
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6e4a0 {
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
}   // namespace f4m_142a6e4a0

// @f4 0x142a6e4c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6e4d0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6e4d0

// @f4 0x142a6e4d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6e4e0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a6e4e0

// @f4 0x142a6e4e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a6e4f0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6e4f0

// @f4 0x142a6e4f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6e500 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6e500

// @f4 0x142a6e500
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a6e510 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a6e510

// @f4 0x142a6e510
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6e520 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a6e520

// @f4 0x142a6e520
// `anonymous namespace'::`dynamic initializer for 'AttractMapLock''   attractionobjectlos.cpp:65
namespace f4m_142a6e530 {
extern uint32_t DAT_145a590e4;

void init_AttractMapLock()
{
    DAT_145a590e4 = 0;
}
}   // namespace f4m_142a6e530

// @f4 0x142a6e530
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6e540 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6e540

// @f4 0x142a6e550
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6e560 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6e560

// @f4 0x142a6e570
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142a6e580 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142a6e580

// @f4 0x142a6e590
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6e5a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6e5a0

// @f4 0x142a6e5a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6e5b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6e5b0

// @f4 0x142a6e5c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6e5d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6e5d0

// @f4 0x142a6e5e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6e5f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6e5f0

// @f4 0x142a6e600
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6e610 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6e610

// @f4 0x142a6e620
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6e630 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a59104;
extern float DAT_145a59108;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a59104 = fBS2HkScaleSC_f;
    DAT_145a59108 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6e630

// @f4 0x142a6e650
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6e660 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a590f4;
extern float DAT_145a590f8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a590f4 = fHk2BSScaleSC;
    DAT_145a590f8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6e660

// @f4 0x142bc3690
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc36a0 {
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
void DestroyNiPtrArray_142bc36a0() {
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
}   // namespace f4m_142bc36a0

// @f4 0x142bc36f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc3700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bc3700

// @f4 0x142bc3700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc3710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc3710

// @f4 0x142bc3710
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc3720 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc3720

// @f4 0x142bc3720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc3730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc3730

// @f4 0x142bc3730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc3740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc3740
