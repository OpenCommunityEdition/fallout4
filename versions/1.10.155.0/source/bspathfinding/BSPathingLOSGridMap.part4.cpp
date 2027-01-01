#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <atomic>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x14251b2e0
// BSPathingLOSGridMap::BSPathingLOSGridMap   bspathinglosgridmap.cpp:415
namespace f4m_14251b2f0 {
extern const unsigned int DAT_1438a6b44;

class BSPathingLocation {
public:
    void* pad[6];
    BSPathingLocation();
};

class BSReadWriteLock {
public:
    unsigned int uiThreadID;
    volatile unsigned int uiLock;
    BSReadWriteLock();
};

struct BSTHashMapStub {
    char pad0[0x0c];
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiFreeOffset;
    const void* pSentinel;
    void* pad1;
    void* pEntries;

    BSTHashMapStub()
        : uiSize(0)
        , uiFreeCount(0)
        , uiFreeOffset(0)
        , pSentinel(&DAT_1438a6b44)
        , pEntries(0)
    {
    }
};

class BSPathingLOSGridMap {
public:
    virtual ~BSPathingLOSGridMap();
    BSTHashMapStub NavMeshToLOSGridMap;
    float fPercentSeen;
    BSPathingLocation Center;
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    unsigned int iRefCount;

    BSPathingLOSGridMap();
};

// src: PC_PDB_2019 0x14251b2f0
BSPathingLOSGridMap::BSPathingLOSGridMap()
    : fPercentSeen(0.0f)
    , fRadius(0.0f)
    , fSightRadius(0.0f)
    , iRefCount(0)
{
}
}   // namespace f4m_14251b2f0

// @f4 0x14251b350
// BSPathingLOSGridMap::~BSPathingLOSGridMap   bspathinglosgridmap.cpp:421
namespace f4m_14251b360 {
struct Object;

struct Member10_Object
{
	char data[0x30];
};

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Member40_Object k40;
};

extern void* DAT_1430311c0[];
void BSPathingLOSGridMap_Clear();
void BSPathingLocation_dtor(void*);
void BSTScatterTableBase_dtor(void*);

void BSPathingLOSGridMap_dtor(Object* apThis)
{
	apThis->pVtable = DAT_1430311c0;
	BSPathingLOSGridMap_Clear();
	BSPathingLocation_dtor(&apThis->k40);
	BSTScatterTableBase_dtor(&apThis->k10);
}
}   // namespace f4m_14251b360

// @f4 0x14251b390
// BSPathingLOSGridMap::Initialize   bspathinglosgridmap.cpp:429
namespace f4m_14251b3a0 {
extern "C" void BSReadWriteLock_LockForWrite(void* self);
extern "C" void BSPathingLocation_op_assign(void* self, void* arg);
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern "C" void BSPathingLOSGridMap_Setup(void* self, void* arg);
extern "C" void BSReadWriteLock_UnlockWrite(void* self);
extern "C" void BSTObjectArena_dtor(void* self);
extern "C" void* DAT_145a060e0;

struct Cls_14251b3a0 {
    uint8_t unk00[0x40];
    uint8_t unk40[0x30];
    float unk70;
    uint8_t unk74[4];
    uint8_t unk78[8];
};

struct Stack_14251b3a0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t unk20[0x18];
    uint32_t unk38;
};

extern "C" void BSPathingLOSGridMap_Initialize(Cls_14251b3a0* self, void* arg, float f)
{
    BSReadWriteLock_LockForWrite(&self->unk78);
    BSPathingLocation_op_assign(&self->unk40, arg);
    self->unk70 = f;

    Stack_14251b3a0 stk;
    BSTObjectArenaScrapAllocBase_ctor(&stk);

    void* table = DAT_145a060e0;
    __m128 zero = _mm_setzero_ps();
    stk.unk08 = nullptr;
    stk.unk10 = &stk.unk08;
    stk.unk18 = nullptr;
    *reinterpret_cast<__m128i*>(reinterpret_cast<uint8_t*>(&stk) + 0x20) = _mm_castps_si128(zero);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(&stk) + 0x30) = nullptr;
    stk.unk38 = 0;

    void** vtbl = *reinterpret_cast<void***>(table);
    reinterpret_cast<void(*)(void*, void*, float, void*)>(vtbl[7])(table, &self->unk40, f, &stk);

    if (stk.unk38 != 0) {
        BSPathingLOSGridMap_Setup(self, &stk);
    } else {
        self->unk70 = 0.0f;
    }

    BSReadWriteLock_UnlockWrite(&self->unk78);
    BSTObjectArena_dtor(&stk);
}
}   // namespace f4m_14251b3a0

// @f4 0x14251b470
// BSPathingLOSGridMap::Clear   bspathinglosgridmap.cpp:452
namespace f4m_14251b480 {
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int lockState[2];
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        Value operator*() const { return current ? current->value : 0; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() {
        return iterator(entries, capacity);
    }

    iterator end() {
        Entry* last = entries ? entries + capacity : 0;
        return iterator(last);
    }

    static void NoOpFunctor(const Key&, const Value&);

    void clear() {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining) {
                --remaining;
                if (entry->next) {
                    NoOpFunctor(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeIndex = capacity;
    }

private:
    unsigned char tableState[0xC];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned char allocatorState[0x10];
    Entry* entries;
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableKernel<BSTScatterTableTraits<
    Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class BSPathingLOSGridMap {
public:
    virtual ~BSPathingLOSGridMap();
    void Clear();

private:
    BSTHashMap<unsigned int, BSPathingLOSGrid*> NavMeshToLOSGridMap;
    float fPercentSeen;
    uint64_t Center[6];
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    unsigned int iRefCount;
};

// src: PC_PDB_2019 0x14251b480
void BSPathingLOSGridMap::Clear() {
    Lock.LockForWrite();
    for (auto it = NavMeshToLOSGridMap.begin(); it != NavMeshToLOSGridMap.end(); ++it)
        delete *it;
    NavMeshToLOSGridMap.clear();
    Lock.UnlockWrite();
}
}   // namespace f4m_14251b480

// @f4 0x14251b580
// BSPathingLOSGridMap::ClearSeen   bspathinglosgridmap.cpp:472
namespace f4m_14251b590 {
void BSPathingLOSGridMap_Clear(void* object);
void BSPathingLOSGridMap_Initialize(void* object, void* member, float value);

// Resets the 32-bit value at +0x38, runs BSPathingLOSGridMap_Clear, then BSPathingLOSGridMap_Initialize with the member at +0x40 and the float at +0x70.
void BSPathingLOSGridMap_ClearSeen(char* object)
{
    *reinterpret_cast<uint32_t*>(object + 0x38) = 0;
    BSPathingLOSGridMap_Clear(object);
    BSPathingLOSGridMap_Initialize(object, object + 0x40, *reinterpret_cast<float*>(object + 0x70));
}
}   // namespace f4m_14251b590

// @f4 0x14251b5c0
// BSPathingLOSGridMap::CopyTo   bspathinglosgridmap.cpp:509
namespace f4m_14251b5d0 {
struct Entry
{
	uint32_t key;
	uint32_t unk04;
	void* value;
	void* next;
};

struct Block40
{
	uint32_t unk00;
	uint32_t unk04;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
};

struct Source;

struct SourceRef
{
	Source* target;
};

struct Source
{
	void* unk00;
	void* unk08;
	uint32_t unk10;
	uint32_t count;
	void* unk18;
	void* unk20;
	void* unk28;
	Entry* entries;
	uint32_t unk38;
	uint32_t unk3C;
	Block40 block;
	uint32_t unk70;
	uint32_t unk74;
	BSSpinLock lock;

	void BSPathingLOSGridMap_CopyTo(Source* dst);
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
int lambda_21c00a25_op_call(SourceRef* ref, uint32_t key, void* value);
void BSPathingLocation_op_assign(Block40* dst, Block40* src);

struct LockGuard_FUN_14251b5d0
{
	explicit LockGuard_FUN_14251b5d0(BSSpinLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
	void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
	BSSpinLock* lock;
};

struct EntryRange
{
	EntryRange(Entry* data, uint32_t count) : cur(0), end(0)
	{
		if (data) {
			cur = data;
			end = data + count;
		}
	}
	Entry* cur;
	Entry* end;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
	return cur < end && cur->next == 0;
}

void Source::BSPathingLOSGridMap_CopyTo(Source* dst)
{
	LockGuard_FUN_14251b5d0 guard(&lock);
	Entry* data = entries;
	SourceRef ref;
	ref.target = dst;
	Entry* last = 0;
	EntryRange range(data, count);
	if (data) {
		while (IsEmpty(range.cur, range.end))
			++range.cur;
	}
	if (entries)
		last = entries + count;
	int result = 1;
	while (range.cur != last && result == 1) {
		result = lambda_21c00a25_op_call(&ref, range.cur->key, range.cur->value);
		++range.cur;
		while (IsEmpty(range.cur, range.end))
			++range.cur;
	}
	dst->unk38 = unk38;
	BSPathingLocation_op_assign(&dst->block, &block);
	dst->unk70 = unk70;
	dst->unk74 = unk74;
	guard.Release();
}
}   // namespace f4m_14251b5d0

// @f4 0x14251bc10
// BSPathingLOSGridMap::IsLocationSeen   bspathinglosgridmap.cpp:614
namespace f4m_14251bc20 {
struct Request_14251bc20
{
    char pad00[0x10];
    uint32_t* key;                      // 0x10
    char pad18[0x10];
    uint16_t slot;                      // 0x28: 0xffff when unassigned
};

struct Handler_14251bc20;

struct HashEntry_14251bc20
{
    uint32_t key;                       // 0x00
    Handler_14251bc20* value;           // 0x08
    HashEntry_14251bc20* next;          // 0x10: null when the slot is empty
};

struct HashTable_14251bc20
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04: power of two
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    HashEntry_14251bc20* sentinel;      // 0x10: end of a chain
    uint64_t pad18;
    HashEntry_14251bc20* entries;       // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSPathingLOSGrid_IsLocationSeen(Handler_14251bc20* handler, Request_14251bc20* request);

inline HashEntry_14251bc20* Find_14251bc20(HashTable_14251bc20* table, HashEntry_14251bc20* entries, uint32_t hash, uint32_t key)
{
    HashEntry_14251bc20* result = 0;
    if (entries)
    {
        HashEntry_14251bc20* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Owner_14251bc20
{
    char pad00[0x10];
    HashTable_14251bc20 table;          // 0x10

    bool BSPathingLOSGridMap_IsLocationSeen(Request_14251bc20* request);
};

bool Owner_14251bc20::BSPathingLOSGridMap_IsLocationSeen(Request_14251bc20* request)
{
    if (!request->key || request->slot == 0xffff)
        return false;
    uint32_t key = *request->key;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry_14251bc20* found = Find_14251bc20(&table, table.entries, hash, key);
    bool ok = found != 0;
    Handler_14251bc20* handler = 0;
    if (ok)
        handler = found->value;
    if (!ok)
        return false;
    return BSPathingLOSGrid_IsLocationSeen(handler, request);
}
}   // namespace f4m_14251bc20

// @f4 0x14251bce0
// BSPathingLOSGridMap::SetLocationSeen   bspathinglosgridmap.cpp:631
namespace f4m_14251bcf0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

class BSPathingLocation;

class BSPathingLOSGrid
{
public:
    bool SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen);
};

struct BSPathingCellKey
{
    unsigned int uiCellID;
};

class BSPathingLocation
{
public:
    unsigned char pad00[0x10];
    BSPathingCellKey* pCell;
    unsigned char pad18[0x10];
    unsigned short usTriangle;
};

struct GridMapEntry
{
    unsigned int uiKey;
    BSPathingLOSGrid* pValue;
    GridMapEntry* pNext;
};

struct GridMap
{
    bool GetAt(unsigned int auiKey, BSPathingLOSGrid*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        GridMapEntry* pFound = 0;
        if (pEntries) {
            GridMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->uiKey == auiKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->pValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    GridMapEntry* pSentinel;
    void* pAllocatorPad;
    GridMapEntry* pEntries;
};

class BSPathingLOSGridMap
{
public:
    bool SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen);

    unsigned char pad00[0x10];
    GridMap kGrids;
};

// src: PC_PDB_2019 0x14251bcf0
bool BSPathingLOSGridMap::SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen)
{
    if (arLocation.pCell && arLocation.usTriangle != 0xffff) {
        BSPathingLOSGrid* pGrid;
        if (kGrids.GetAt(arLocation.pCell->uiCellID, pGrid))
            return pGrid->SetLocationSeen(arLocation, abSeen);
    }
    return false;
}
}   // namespace f4m_14251bcf0

// @f4 0x14251bdc0
// BSPathingLOSGridMap::Read   bspathinglosgridmap.cpp:666
namespace f4m_14251bdd0 {
extern "C" void BSPathingStream_Trait_Read(void* self, void* ptr);
extern "C" void BSPathingLocation_Read(void* self, void* ptr);

struct Cls_14251bdd0 {
    uint8_t unk00[0x38];
    uint8_t unk38[0x38];
    uint8_t unk70[4];
    uint8_t unk74[4];
};

extern "C" void BSPathingLOSGridMap_Read(Cls_14251bdd0* self, void* obj)
{
    BSPathingStream_Trait_Read(obj, self->unk00 + 8);
    void** vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vt[1])(obj, self->unk38);
    BSPathingLocation_Read(self->unk70 - 0x30, obj);
    vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vt[1])(obj, self->unk70);
    vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vt[1])(obj, self->unk74);
}
}   // namespace f4m_14251bdd0

// @f4 0x14251be20
// BSPathingLOSGridMap::Write   bspathinglosgridmap.cpp:677
namespace f4m_14251be30 {
extern "C" void BSPathingStream_Trait_Write(void* self, void* ptr);
extern "C" void BSPathingLocation_Write(void* self, void* ptr);

struct Cls_14251be30 {
    uint8_t unk00[0x38];
    float f38;
    uint8_t unk3c[0x4];
    uint8_t unk40[0x30];
    float f70;
    float f74;
};

struct Vtbl_14251be30 {
    uint8_t unk00[0x8];
    void (*fn08)(void* self, float value);
};

extern "C" void BSPathingLOSGridMap_Write(Cls_14251be30* self, void* obj)
{
    BSPathingStream_Trait_Write(obj, reinterpret_cast<uint8_t*>(self) + 8);
    Vtbl_14251be30* vtbl = *reinterpret_cast<Vtbl_14251be30**>(obj);
    vtbl->fn08(obj, self->f38);
    BSPathingLocation_Write(reinterpret_cast<uint8_t*>(self) + 0x40, obj);
    vtbl = *reinterpret_cast<Vtbl_14251be30**>(obj);
    vtbl->fn08(obj, self->f70);
    vtbl = *reinterpret_cast<Vtbl_14251be30**>(obj);
    vtbl->fn08(obj, self->f74);
}
}   // namespace f4m_14251be30

// @f4 0x14251c140
// BSPathingLOSGrid::Setup   bspathinglosgridmap.cpp:250
namespace f4m_14251c150 {
uint64_t BSNavmeshInfo_GetNavMesh(uint64_t, uint64_t);
uint64_t BSPathingLOSGrid_Setup(uint64_t, uint64_t);
class DispatchInterface14251c150_59 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSPathingLOSGrid_Setup_2(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t result;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    outputValue1 = 0;
    const uint64_t callResult331 = BSNavmeshInfo_GetNavMesh(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(static_cast<uint8_t>(callResult331) != 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
        const uint64_t value651 = outputValue1;
        if (!(value651 == 0)) {
            const uint32_t atomicValue751 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value651 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue751 != 0)) {
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value651);
                const uint64_t callResult891 = reinterpret_cast<DispatchInterface14251c150_59*>(value651)->Invoke(1);
                result = callResult891;
            } else {
                result = callResult331;
            }
        } else {
            result = callResult331;
        }
    } else {
        const uint64_t callResult601 = BSPathingLOSGrid_Setup(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value651 = outputValue1;
        if (!(value651 == 0)) {
            const uint32_t atomicValue751 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value651 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue751 != 0)) {
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value651);
                const uint64_t callResult891 = reinterpret_cast<DispatchInterface14251c150_59*>(value651)->Invoke(1);
                result = callResult891;
            } else {
                result = callResult601;
            }
        } else {
            result = callResult601;
        }
    }
    return result;
}
}   // namespace f4m_14251c150

// @f4 0x14251c360
// BSPathingLOSGrid::CopyTo   bspathinglosgridmap.cpp:289
namespace f4m_14251c370 {
// src: reasoned name. Copies this collection into another: every item goes through the add-to-target functor
// (lambda_cf1976af_op_call) until it asks to stop, then the field at +0x20 is copied over.

struct Item;
struct PointerCollection;

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct AddToCollectionFunctor
{
    ForEachResult lambda_cf1976af_op_call(Item* item);

    PointerCollection* target;
};

struct PointerCollection
{
    void CopyTo(PointerCollection* target);

    Item** begin() { Item** p = 0; if (size) p = items; return p; }
    Item** end() { Item** p = 0; if (size) p = items + size; return p; }

    void* unk00;          // 00
    Item** items;         // 08
    uint32_t capacity;    // 10
    uint32_t unk14;       // 14
    uint32_t size;        // 18
    uint32_t unk1c;       // 1c
    void* unk20;          // 20
};

void PointerCollection::CopyTo(PointerCollection* target)
{
    AddToCollectionFunctor add = { target };
    for (Item** it = begin(), **last = end(); it != last; ++it) {
        if (add.lambda_cf1976af_op_call(*it) != kContinue)
            break;
    }
    target->unk20 = unk20;
}
}   // namespace f4m_14251c370

// @f4 0x14251c6d0
// BSPathingLOSGrid::IsLocationSeen   bspathinglosgridmap.cpp:328
namespace f4m_14251c6e0 {
extern "C" bool BSPathingLocation_GetNavMesh(void* self, void** out);
extern "C" uint32_t BSNavmesh_GetGridIndex(void* a, void* b);
extern "C" bool BSPathingLOSGridCell_IsLocationSeen(void* a, void* b);

struct Cls_14251c6e0 {
    uint8_t unk00[8];
    void** unk08;
    uint8_t unk10[8];
    uint32_t unk18;
};

struct RefCounted_14251c6e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool BSPathingLOSGrid_IsLocationSeen(Cls_14251c6e0* self, void* arg)
{
    void* result = nullptr;
    bool b;
    if (BSPathingLocation_GetNavMesh(arg, &result)) {
        uint32_t idx = BSNavmesh_GetGridIndex(result, arg);
        if (idx < self->unk18) {
            void** arr = self->unk08;
            b = BSPathingLOSGridCell_IsLocationSeen(arr[idx], arg);
        } else {
            b = false;
        }
    } else {
        b = false;
    }
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted_14251c6e0* rc = reinterpret_cast<RefCounted_14251c6e0*>(ptr);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        if (old - 1 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return b;
}
}   // namespace f4m_14251c6e0

// @f4 0x14251c8b0
// BSPathingLOSGrid::Read   bspathinglosgridmap.cpp:392
namespace f4m_14251c8c0 {
// One converted entry: a single pointer-sized value.
struct Entry {
    void* value;
};

// The object the entries are read from. Only the two count readers are used.
struct EntrySource {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void GetEntryCount(uint32_t* outCount);
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void GetSelectedCount(uint32_t* outCount);
};

// The resolver singleton the final value comes from.
struct EntryResolver {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void* Resolve(uint32_t count);
};

// The list the entries are collected into.
struct EntryList {
    BSTArrayBase base;
    BSTArrayHeapAllocator allocator;
    void* field18;
    void* result;
};

extern EntryResolver* DAT_145a05f90;

void BSTArray_SetSize(BSTArrayHeapAllocator* allocator, uint32_t count);
void BSPathingStream_Trait_Read_2(EntrySource* source, Entry* entry);

void BSPathingLOSGrid_Read(EntryList* list, EntrySource* source)
{
    uint32_t count;
    source->GetEntryCount(&count);
    BSTArray_SetSize(&list->allocator, count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingStream_Trait_Read_2(source, static_cast<Entry*>(list->allocator.data) + i);
    count = 0;
    source->GetSelectedCount(&count);
    if (count != 0)
        list->result = DAT_145a05f90->Resolve(count);
    else
        list->result = 0;
}
}   // namespace f4m_14251c8c0

// @f4 0x14251c960
// BSPathingLOSGrid::Write   bspathinglosgridmap.cpp:401
namespace f4m_14251c970 {
// src: reasoned. The pathing save stream; vtable slot 4 writes a count and slot 11 writes an id.
class PathingSaveStream {
public:
    virtual ~PathingSaveStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void WriteID(uint32_t id);
};

// src: reasoned. One line-of-sight grid cell; vtable slot 2 saves it.
class PathingLOSCell {
public:
    virtual ~PathingLOSCell();
    virtual void Unk01();
    virtual void Save(PathingSaveStream& stream);
};

// src: reasoned layout. The object the grid belongs to (its id first).
struct PathingLOSOwner {
    uint32_t id;  // 00
};

// src: RTTI (.?AVBSPathingLOSGrid@@); fields from this function
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();

    PathingLOSCell** cells;   // 08 (array storage)
    void* unk10;
    uint32_t cellCount;       // 18
    uint32_t unk1C;
    PathingLOSOwner* owner;   // 20
};

// src: RTTI (slot 2 of BSPathingLOSGrid's vtable) and a reasoned name. Writes the cell count, every cell, and the
// owner's id (0 without one).
void Save(BSPathingLOSGrid* grid, PathingSaveStream& stream)
{
    uint32_t count = grid->cellCount;
    stream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        grid->cells[i]->Save(stream);
    }
    stream.WriteID(grid->owner ? grid->owner->id : 0);
}
}   // namespace f4m_14251c970

// @f4 0x14251ca20
// BSPathingLOSGridCell::CopyTo   bspathinglosgridmap.cpp:42
namespace f4m_14251ca30 {
void BSTArray_CopyTo(const void* source, void* target);

// Copies the object into the target: the part at +0x10 with BSTArray_CopyTo, the byte at +0x8, the pointer at +0x28 and
// the 32-bit value at +0x30.
void BSPathingLOSGridCell_CopyTo(const char* object, char* target)
{
    BSTArray_CopyTo(object + 0x10, target + 0x10);
    target[8] = object[8];
    *reinterpret_cast<void**>(target + 0x28) = *reinterpret_cast<void* const*>(object + 0x28);
    *reinterpret_cast<uint32_t*>(target + 0x30) = *reinterpret_cast<const uint32_t*>(object + 0x30);
}
}   // namespace f4m_14251ca30

// @f4 0x14251cce0
// BSPathingLOSGridCell::IsLocationSeen   bspathinglosgridmap.cpp:147
namespace f4m_14251ccf0 {
class HeldObject {
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;
};

struct IdTable {
    uint16_t* ids;
    void* unk08;
    uint32_t count;
};

struct Source;
struct Key {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t id;
};

struct Checker {
    void* unk00;
    uint8_t done;
    int8_t* flags;
    void* unk18;
    uint32_t count;
    Source* source;
    uint32_t index;
};

bool BSNavmeshInfo_GetNavMesh(Source* source, HeldObject** out);
IdTable* BSNavmesh_GetTrianglesForGridCell(HeldObject* held, uint32_t index);

static void ReleaseHeld(HeldObject* held)
{
    if (held) {
        if (_InterlockedDecrement((long*)&held->refCount) == 0)
            held->Destroy(1);
    }
}

static bool Lookup(Checker* self, HeldObject* held, Key* key)
{
    IdTable* table = BSNavmesh_GetTrianglesForGridCell(held, self->index);
    uint32_t n = table->count;
    if (n != self->count)
        return false;
    for (uint32_t i = 0; i < n; ++i) {
        if (table->ids[i] == key->id)
            return self->flags[i] > 0;
    }
    return false;
}

bool BSPathingLOSGridCell_IsLocationSeen(Checker* self, Key* key)
{
    if (self->done)
        return true;
    HeldObject* held = 0;
    bool result;
    if (!BSNavmeshInfo_GetNavMesh(self->source, &held))
        result = false;
    else
        result = Lookup(self, held, key);
    ReleaseHeld(held);
    return result;
}
}   // namespace f4m_14251ccf0

// @f4 0x14251ced0
// BSPathingLOSGridCell::Read   bspathinglosgridmap.cpp:225
namespace f4m_14251cee0 {
class BSNavmeshInfo;

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& value);
    virtual bool ReadDouble(double& value);
    virtual bool ReadInt64(__int64& value);
    virtual void ReadUInt(unsigned int& value);
    virtual bool ReadInt(int& value);
    virtual bool ReadUShort(unsigned short& value);
    virtual bool ReadShort(short& value);
    virtual bool ReadByte(unsigned char& value);
    virtual bool ReadChar(char& value);
    virtual bool ReadBool(bool& value);
    virtual bool DoReadNumericID(unsigned int& value, bool& resolved);
    virtual bool ReadNumericID(unsigned int& value);
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int formID);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int formID);
};

extern "C" BSNavmeshInfoMap* DAT_145a05f90;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t count);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BSPathingLOSGridCell {
public:
    virtual void Read(BSPathingStreamRead& stream);

private:
    bool allTrianglesSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmesh;
    unsigned int cellID;
};

// src: PC_PDB_2019 0x14251cee0
void BSPathingLOSGridCell::Read(BSPathingStreamRead& stream)
{
    stream.ReadBool(allTrianglesSeen);
    {
        unsigned int count;
        stream.ReadUInt(count);
        seenTriangles.SetSize(count);
        for (unsigned int index = 0; index < count; ++index)
            stream.ReadChar(seenTriangles[index]);
    }

    {
        unsigned int formID = 0;
        stream.ReadNumericID(formID);
        if (formID)
            navmesh = DAT_145a05f90->GetNavMeshInfo(formID);
        else
            navmesh = 0;
    }
    stream.ReadUInt(cellID);
}
}   // namespace f4m_14251cee0

// @f4 0x14251cfa0
// BSPathingLOSGridCell::Write   bspathinglosgridmap.cpp:236
namespace f4m_14251cfb0 {
struct Writer_14251cfb0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t value);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(uint8_t value);
    virtual void unk50(uint8_t value);
    virtual void unk58(uint32_t value);
};

struct Source_14251cfb0
{
    uint64_t unk00;
    uint8_t flag08;              
    uint8_t unk09[0x7];
    uint8_t* data10;             
    uint64_t unk18;
    uint32_t count20;            
    uint32_t unk24;
    uint32_t* ptr28;             
    uint32_t value30;            
};

void BSPathingLOSGridCell_Write(Source_14251cfb0* source, Writer_14251cfb0* writer)
{
    writer->unk50(source->flag08);

    uint32_t count = source->count20;
    writer->unk20(count);

    for (uint32_t i = 0; i < count; ++i)
        writer->unk48(source->data10[i]);

    uint32_t extra = 0;
    if (source->ptr28 != 0)
        extra = *source->ptr28;
    writer->unk58(extra);

    writer->unk20(source->value30);
}
}   // namespace f4m_14251cfb0

// @f4 0x14251d190
// <lambda_21c00a250857f47d813d28b3271bf949>::operator()   bspathinglosgridmap.cpp:513
namespace f4m_14251d1a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_14251d1a0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_14251d1a0() throw() {}
};

// src: RTTI (??_7BSPathingLOSGrid@@6B@)
class BSPathingLOSGrid
{
public:
    BSPathingLOSGrid() throw() : extra(0) {}
    virtual ~BSPathingLOSGrid();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(size, 0, false);
    }

    BSTArray_14251d1a0<uint32_t> cells;     // 0x08
    void* extra;                            // 0x20
};

class GridSource_14251c370;
void BSPathingLOSGrid_CopyTo(GridSource_14251c370* source, BSPathingLOSGrid* grid);

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct GridEntry_14251d1a0;

struct GridMap_14251d1a0 {
    char pad00[0x20];
    GridEntry_14251d1a0* entries;   // 0x20

    bool BSTScatterTableKernel_SetAt(GridEntry_14251d1a0* table, uint32_t hash, const uint32_t* key, BSPathingLOSGrid** value,
                       bool* inserted);
    void BSTScatterTableBase_Rehash();          // grow
};

struct GridCache_14251d1a0 {
    char pad00[0x10];
    GridMap_14251d1a0 grids;        // 0x10
};

struct GridOwner_14251d1a0 {
    int lambda_21c00a25_op_call(uint32_t key, GridSource_14251c370* source);

    GridCache_14251d1a0* cache;
};

int GridOwner_14251d1a0::lambda_21c00a25_op_call(uint32_t key, GridSource_14251c370* source)
{
    uint32_t id = key;
    BSPathingLOSGrid* grid = new BSPathingLOSGrid();
    BSPathingLOSGrid_CopyTo(source, grid);
    GridMap_14251d1a0* grids = &cache->grids;
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, id, 0);
    uint32_t hash = hashValue;
    bool inserted;
    while (!grids->BSTScatterTableKernel_SetAt(grids->entries, hash, &key, &grid, &inserted))
        grids->BSTScatterTableBase_Rehash();
    return 1;
}
}   // namespace f4m_14251d1a0

// @f4 0x14251d490
// BSTArray<BSPathingLOSGridCell *,BSTArrayHeapAllocator>::ForEach<<lambda_cf1976af0a108beda30b533115e8739a> >   bstarray.h:712
namespace f4m_14251d4a0 {
struct Item;
struct Context;

uint32_t lambda_cf1976af_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_cf1976af_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14251d4a0

// @f4 0x14251d500
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPathingLOSGrid *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1505
namespace f4m_14251d510 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_21c00a25_op_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_21c00a25_op_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_14251d510

// @f4 0x14251d740
// BSPathingStreamRead::Read<BSTArray<BSPathingLOSGridCell *,BSTArrayHeapAllocator> >   bspathingstream.h:122
namespace f4m_14251d750 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);
extern "C" void BSPathingStream_Trait_Read_2(void* self, void* item);

struct Cls_14251d750 {
    void** vtable;
};

struct Cls_14251d750_arg {
    void** data;
};

extern "C" bool BSPathingStreamRead_Read_2(Cls_14251d750* self, Cls_14251d750_arg* arg)
{
    uint32_t count;
    void** vtbl = self->vtable;
    reinterpret_cast<void(*)(Cls_14251d750*, uint32_t*)>(vtbl[4])(self, &count);
    BSTArray_SetSize(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arg->data;
            BSPathingStream_Trait_Read_2(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14251d750

// @f4 0x14251d7c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPathingLOSGrid *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:438
namespace f4m_14251d7d0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14251d7d0

// @f4 0x14251d930
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPathingLOSGrid *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1058
namespace f4m_14251d940 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_14251d940

// @f4 0x14251da30
// BSPathingStreamWrite::Write<BSTArray<BSPathingLOSGridCell *,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_14251da40 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class BSPathingStreamRead;
class BSPathingStreamWrite;

// One cell of a line-of-sight grid.
class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void Write(BSPathingStreamWrite& arStream) const;
};

// The output side of the pathing serializer.
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual bool DoWriteBytes(const void* apData, uint32_t auiSize);
    virtual bool DoWriteString(const char* apString);
    virtual bool DoWriteNumericID(uint32_t auiID);
    virtual bool DoWriteCount(uint32_t auiCount);

    template <class T>
    bool Write(const T& akValue);
};

// Writes the cell count, then every cell.
// src: PC_PDB_2019 0x14251da40
template <>
bool BSPathingStreamWrite::Write<BSTArray<BSPathingLOSGridCell*> >(const BSTArray<BSPathingLOSGridCell*>& akValue) {
    uint32_t uiCount = akValue.GetSize();
    DoWriteCount(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        akValue[i]->Write(*this);
    }
    return true;
}
}   // namespace f4m_14251da40

// @f4 0x14251dc20
// BSPathingLOSGrid::BSPathingLOSGrid   bspathinglosgridmap.h:258
namespace f4m_14251dc30 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A counted pointer.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTSmartPointer {
    void* object;
};

// A grid of line-of-sight cells over a navmesh.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSPathingLOSGrid {
public:
    BSPathingLOSGrid(BSTSmartPointer& navmesh);

    virtual ~BSPathingLOSGrid();
    BSTArray cells;
    void* navmesh;
    // BSPathingLOSGrid::Setup  // src: modding community (Buffout 4 PDB)
    void BSPathingLOSGrid_Setup(BSTSmartPointer& navmesh);
};

// src: modding community (Buffout 4 PDB)
BSPathingLOSGrid::BSPathingLOSGrid(BSTSmartPointer& navmesh) : navmesh(0)
{
    BSPathingLOSGrid_Setup(navmesh);
}
}   // namespace f4m_14251dc30

// @f4 0x14251dd10
// BSPathingLOSGrid::BSPathingLOSGrid   bspathinglosgridmap.h:243
namespace f4m_14251dd20 {
extern "C" uint8_t DAT_1430311e0[];  // src: RTTI - BSPathingLOSGrid vtable
extern "C" void* BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void* BSTArrayBase_ctor(void* arrayBase);

// One engine array of the grid: the allocator block and the element base.
// src: reasoned name
struct LOSGridArray
{
    uint8_t m_auAllocator[0x10];  // 0x00
    uint8_t m_auBase[0x08];       // 0x10

    LOSGridArray()
    {
        BSTArrayHeapAllocator_ctor(m_auAllocator);
        BSTArrayBase_ctor(m_auBase);
    }
};

// The grid: vtable, one array and a trailing field.
// src: RTTI (??_7BSPathingLOSGrid@@6B@)
struct BSPathingLOSGrid
{
    void* m_pVtable;              // 0x00
    LOSGridArray m_kArray;        // 0x08
    uint64_t m_uField20;          // 0x20

    BSPathingLOSGrid();
};

// Constructs the grid in member order.  src: RTTI (??_7BSPathingLOSGrid@@6B@)
BSPathingLOSGrid::BSPathingLOSGrid()
    : m_pVtable(DAT_1430311e0)
    , m_kArray()
    , m_uField20(0)
{
}
}   // namespace f4m_14251dd20

// @f4 0x14251dd50
// BSPathingLOSGridCell::BSPathingLOSGridCell   bspathinglosgridmap.h:219
namespace f4m_14251dd60 {
// The navmesh-info type is only used as a pointer: declare it by name.
class BSNavmeshInfo;

// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_array);

// The class's vtable. src: RTTI (??_7BSPathingLOSGridCell@@6B@)
extern const void* DAT_143031200;

// The heap block and the array state, each built by its own constructor.
struct Array_14251dd60
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	Array_14251dd60* Init()
	{
		BSTArrayHeapAllocator_ctor(&m_allocator);
		BSTArrayBase_ctor(&m_base);
		return this;
	}
};

// BSPathingLOSGridCell's layout: vtable, seen flag, the array, the mesh pointer and the grid index.
struct BSPathingLOSGridCell_14251dd60
{
	const void*       m_vtable;            // 00
	bool              bAllSeen;            // 08
	Array_14251dd60   SeenTriangleList;    // 10
	BSNavmeshInfo*    pNavMeshInfo;        // 28
	unsigned int      iNavMeshGridCellIndex; // 30

	BSPathingLOSGridCell_14251dd60(BSNavmeshInfo* apNavMeshInfo, unsigned int aiGridIndex);
};

// src: PC_PDB_2019 0x14251dd60
BSPathingLOSGridCell_14251dd60::BSPathingLOSGridCell_14251dd60(BSNavmeshInfo* apNavMeshInfo, unsigned int aiGridIndex)
{
	m_vtable = &DAT_143031200;
	SeenTriangleList.Init();
	bAllSeen = false;
	pNavMeshInfo = apNavMeshInfo;
	iNavMeshGridCellIndex = aiGridIndex;
}
}   // namespace f4m_14251dd60

// @f4 0x14251ddb0
// BSPathingLOSGridCell::BSPathingLOSGridCell   bspathinglosgridmap.h:210
namespace f4m_14251ddc0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One cell of a pathing line-of-sight grid.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSPathingLOSGridCell {
public:
    BSPathingLOSGridCell();

    virtual ~BSPathingLOSGridCell();
    bool loaded;
    BSTArray navmeshes;
    void* cover;
    int32_t index;
};

// src: modding community (Buffout 4 PDB)
BSPathingLOSGridCell::BSPathingLOSGridCell()
{
    loaded = false;
    cover = 0;
    index = -1;
}
}   // namespace f4m_14251ddc0

// @f4 0x14251e070
// BSPathingLOSGridCell::~BSPathingLOSGridCell   bspathinglosgridmap.h:226
namespace f4m_14251e080 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// src: RTTI BSPathingLOSGridCell
extern void* DAT_143031200[];

// src: RTTI BSPathingLOSGridCell
struct BSPathingLOSGridCell {
    void** vtable;
    char unknown008[0x8];
    HeapArray array;

    void BSPathingLOSGridCell_dtor();
};

// The destructor body: back to its own vtable, then the array is torn down.
void BSPathingLOSGridCell::BSPathingLOSGridCell_dtor()
{
    vtable = DAT_143031200;
    array.Destroy();
}
}   // namespace f4m_14251e080

// @f4 0x14251e240
// BSPathingLOSGrid::`scalar deleting destructor'
namespace f4m_14251e250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLOSGrid_dtor(void*, int);

void* BSPathingLOSGrid_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathingLOSGrid_dtor(apArg1, apArg2);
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
}   // namespace f4m_14251e250

// @f4 0x14251e2a0
// BSPathingLOSGridCell::`scalar deleting destructor'
namespace f4m_14251e2b0 {
// One cell of the pathing line-of-sight grid. The class name and the vtable slot this
// function sits in come from the executable's RTTI; the array member is the engine's
// dynamic array of cell pointers, which is not in include/ yet, so the cell, its array and
// the memory manager are modelled here with only the members this code touches (Q5).
// src: RTTI

// The cell's own vtable, which the teardown writes back over the object's pointer to it.
struct BSPathingLOSGridCellVtable;
extern BSPathingLOSGridCellVtable DAT_143031200;

// BSTArray.h leaves the array's element count and heap block without constructors or
// destructors, because declaring them changes the code of every class built on them; until
// the BSTArray template lands they are reached by their addresses.
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self);

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* self, unsigned int* state);

// The cell's array of grid cell pointers, released by handing its block back and dropping the
// count, then tearing down the count and the heap block themselves.
class BSPathingLOSGridCellPtrArray
{
public:
    ~BSPathingLOSGridCellPtrArray()
    {
        if (allocator.data != 0) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator; // +0x00: the heap block and its capacity
    BSTArrayBase base;               // +0x10: the element count
};

class BSPathingLOSGridCell
{
public:
    // Tears the cell down and, when the delete flag is set in the caller's flags, gives the
    // cell's own block back to the memory manager. Taking the flags and returning the object
    // is the shape of the class's destructor-and-free slot.  src: RTTI
    void* Destroy(unsigned int flags);

    BSPathingLOSGridCellVtable* vtable; // +0x00
    void* unknown08;                    // +0x08
    BSPathingLOSGridCellPtrArray cells; // +0x10
};

void* BSPathingLOSGridCell::Destroy(unsigned int flags)
{
    vtable = &DAT_143031200;

    cells.~BSPathingLOSGridCellPtrArray();

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }

    return this;
}
}   // namespace f4m_14251e2b0

// @f4 0x14251e330
// BSPathingLOSGridMap::`scalar deleting destructor'
namespace f4m_14251e340 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x30];
};

struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	Member40 k40;
};
extern void* DAT_1430311c0[];
void BSPathingLOSGridMap_Clear(Object* apThis);
void BSPathingLocation_dtor(void* apThis);
void BSTScatterTableBase_dtor(void* apThis);

Object* BSPathingLOSGridMap_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_1430311c0;
	BSPathingLOSGridMap_Clear(apThis);
	BSPathingLocation_dtor(&apThis->k40);
	BSTScatterTableBase_dtor(&apThis->k10);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14251e340

// @f4 0x14251e950
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPathingLOSGrid *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1133
namespace f4m_14251e960 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_14251e960

// @f4 0x14251eda0
// BSPathingStream::Trait<BSTArray<BSPathingLOSGridCell *,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_14251edb0 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);
extern "C" void BSPathingStream_Trait_Read_2(void* self, void* item);

struct Cls_14251d750 {
    void** vtable;
};

struct Cls_14251d750_arg {
    void** data;
};

extern "C" bool BSPathingStream_Trait_Read_5(Cls_14251d750* self, Cls_14251d750_arg* arg)
{
    uint32_t count;
    void** vtbl = self->vtable;
    reinterpret_cast<void(*)(Cls_14251d750*, uint32_t*)>(vtbl[4])(self, &count);
    BSTArray_SetSize(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arg->data;
            BSPathingStream_Trait_Read_2(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14251edb0

// @f4 0x14251f2c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPathingLOSGrid *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:1077
namespace f4m_14251f2d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14251f2d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14251f2d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14251f2d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_14251f2d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14251f2d0

// @f4 0x14251f4b0
// BSPathingStream::Trait<BSPathingLOSGrid *>::Write   bspathinglosgridmap.cpp:649
namespace f4m_14251f4c0 {
struct Visitor_14251f4c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 2) and answers true.
bool BSPathingStream_Trait_Write_2(void* object, Visitor_14251f4c0* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace f4m_14251f4c0

// @f4 0x14251f4d0
// BSPathingStream::Trait<BSPathingLOSGridCell *>::Write   bspathinglosgridmap.cpp:376
namespace f4m_14251f4e0 {
struct Visitor_14251f4e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 2) and answers true.
bool BSPathingStream_Trait_Write_3(void* object, Visitor_14251f4e0* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace f4m_14251f4e0

// @f4 0x14251f560
// BSPathingStream::Trait<BSTArray<BSPathingLOSGridCell *,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_14251f570 {
class ItemVisitor;

// src: reasoned name for an element that accepts a visitor
class VisitableItem {
public:
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Accept(ItemVisitor* visitor) = 0;
};

// src: reasoned name for the array of elements to visit
struct VisitableItemArray : BSTArrayHeapAllocator, BSTArrayBase {};

// src: reasoned name for the object notified before each batch of visits
class ItemVisitor {
public:
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void BeginVisit(uint32_t count) = 0;

    bool VisitItems(const VisitableItemArray& items);
};

// src: reasoned name from the batch notification and per-item visits
bool ItemVisitor::VisitItems(const VisitableItemArray& items)
{
    const uint32_t count = items.size;
    BeginVisit(count);
    for (uint32_t index = 0; index < count; ++index) {
        static_cast<VisitableItem**>(items.data)[index]->Accept(this);
    }
    return true;
}
}   // namespace f4m_14251f570

// @f4 0x14251f5d0
// BSPathingStream::Trait<BSTHashMap<unsigned int,BSPathingLOSGrid *,BSTDefaultScatterTable> >::Write   bspathingstreamhelper.h:272
namespace f4m_14251f5e0 {
struct Writer_14251f5e0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void WriteU32(uint32_t v) = 0;
};

struct Obj_14251f5e0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void Write(Writer_14251f5e0* w) = 0;
};

struct Entry_14251f5e0 {
    uint32_t key;
    uint32_t pad04;
    Obj_14251f5e0* val;
    Entry_14251f5e0* next;
};

struct Map_14251f5e0 {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint8_t pad14[0x14];
    Entry_14251f5e0* entries;
};

// Serializes the entry count and each key-value pair of the hash map to the writer.
// src: PC_PDB_2019 0x14251f5e0
bool Write_14251f5e0(Writer_14251f5e0* w, const Map_14251f5e0& m) {
    w->WriteU32(m.capacity - m.freeCount);
    Entry_14251f5e0* cur = 0;
    Entry_14251f5e0* end = 0;
    if (m.entries) {
        cur = m.entries;
        end = m.entries + m.capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    while (cur != (m.entries ? m.entries + m.capacity : static_cast<Entry_14251f5e0*>(0))) {
        uint32_t k = 0;
        Obj_14251f5e0* v = 0;
        if (cur) {
            k = cur->key;
            v = cur->val;
        }
        w->WriteU32(k);
        v->Write(w);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
    return true;
}
}   // namespace f4m_14251f5e0
