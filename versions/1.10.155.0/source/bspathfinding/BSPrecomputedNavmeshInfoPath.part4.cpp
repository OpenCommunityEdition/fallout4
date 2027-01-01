#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x142515080
// BSPrecomputedNavmeshInfoPathMap::BSPrecomputedNavmeshInfoPathMap   bsprecomputednavmeshinfopath.cpp:34
namespace f4m_142515090 {
extern void* DAT_146593d78;  // the current instance
extern char DAT_1438a6670;   // the default settings

void BSTArrayHeapAllocator_ctor(void* array);  // the array base's constructor
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Registers the object as the current instance and initialises it: two arrays, the settings pointer and cleared
// counters; returns the object.
char* BSPrecomputedNavmeshInfoPathMap_ctor(char* object)
{
    DAT_146593d78 = object;
    BSTArrayHeapAllocator_ctor(object);
    BSTArrayBase_ctor(object + 0x10);
    *reinterpret_cast<uint32_t*>(object + 0x24) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x28) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x2C) = 0;
    *reinterpret_cast<char**>(object + 0x30) = &DAT_1438a6670;
    *reinterpret_cast<void**>(object + 0x40) = 0;
    return object;
}
}   // namespace f4m_142515090

// @f4 0x1425150d0
// BSPrecomputedNavmeshInfoPathMap::~BSPrecomputedNavmeshInfoPathMap   bsprecomputednavmeshinfopath.cpp:40
namespace f4m_1425150e0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct Member20
{
    void BSTScatterTableBase_dtor();
};

struct Manager;
extern Manager* DAT_146593d78;

// Singleton teardown: clears its contents, destroys the members in reverse order, then drops the instance pointer.
struct Manager
{
    ItemArray items;
    uint64_t unk18;
    Member20 unk20;

    void BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths();
    void BSPrecomputedNavmeshInfoPathMap_dtor();
};

void Manager::BSPrecomputedNavmeshInfoPathMap_dtor()
{
    BSPrecomputedNavmeshInfoPathMap_ClearPrecomputedPaths();
    unk20.BSTScatterTableBase_dtor();
    items.Destroy();
    DAT_146593d78 = 0;
}
}   // namespace f4m_1425150e0

// @f4 0x142515560
// BSPrecomputedNavmeshInfoPathMap::ClearPrecomputedPaths   bsprecomputednavmeshinfopath.cpp:144
namespace f4m_142515570 {
namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// src: PC_PDB_2019 (BSContainer::ArrayElementDeleter<T>)
template <class T>
struct ArrayElementDeleter
{
};
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor);

    // Frees the storage; the items are plain pointers.
    void ClearAndFree()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BSNavmeshInfo;
struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    __forceinline void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableEntry<const BSNavmeshInfo*, unsigned int, BSTScatterTableDefaultKVStorage> NavmeshInfoIndexEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<const BSNavmeshInfo*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo*>,
                                                    BSTScatterTableHeapAllocator<NavmeshInfoIndexEntry>, 8> >
    NavmeshInfoIndexMap;

typedef BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoPath;

// src: PC_PDB_2019 (BSPrecomputedNavmeshInfoPathMap)
class BSPrecomputedNavmeshInfoPathMap
{
public:
    void ClearPrecomputedPaths();

    BSTArray<NavmeshInfoPath*, BSTArrayHeapAllocator> AllPaths;   // 00
    NavmeshInfoIndexMap InfoToIndexMap;                          // 18
};

// src: PC_PDB_2019 0x142515570
void BSPrecomputedNavmeshInfoPathMap::ClearPrecomputedPaths()
{
    BSContainer::ArrayElementDeleter<NavmeshInfoPath> deleter;
    AllPaths.ForEach(deleter);
    AllPaths.ClearAndFree();
    InfoToIndexMap.Clear();
}
}   // namespace f4m_142515570

// @f4 0x1425155f0
// BSPrecomputedNavmeshInfoPathMap::GetPrecomputedPath   bsprecomputednavmeshinfopath.cpp:158
namespace f4m_142515600 {
class BSNavmeshInfo;
typedef BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator> BSNavmeshInfoPath;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);   // 0x141b10830
}

// One slot of the navmesh index map (BSTScatterTable entry).  (reasoned layout)
struct NavmeshIndexEntry {
    const BSNavmeshInfo* pKey;            // 0x00
    unsigned int uiIndex;                 // 0x08
    NavmeshIndexEntry* pNext;             // 0x10 (null: the slot is empty)
};

// The navmesh-to-index map (a BSTHashMap<const BSNavmeshInfo*, unsigned int>).  (reasoned layout)
struct NavmeshIndexMap {
    unsigned int uiPad00;
    unsigned int uiCapacity;              // 0x04
    unsigned int uiFree;                  // 0x08
    unsigned int uiPad0C;
    NavmeshIndexEntry* pSentinel;         // 0x10
    unsigned __int64 uiPad18;
    NavmeshIndexEntry* pEntries;          // 0x20

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Q14: the caller's hash variable is passed in, so both lookups share one stack slot as in the original
    bool Get(const BSNavmeshInfo* apKey, unsigned int& aruiIndex, unsigned int& aruiHash) const
    {
        BSCRC32::GenerateCRC(aruiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        const NavmeshIndexEntry* pFound = 0;
        if (pEntries) {
            const NavmeshIndexEntry* pEntry = &pEntries[aruiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->pKey == apKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            aruiIndex = pFound->uiIndex;
        return bFound;
    }
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSPrecomputedNavmeshInfoPathMap {
public:
    const BSNavmeshInfoPath* GetPrecomputedPath(const BSNavmeshInfo* apStart, const BSNavmeshInfo* apGoal) const;

    const BSNavmeshInfoPath** ppPaths;    // 0x00: row-major, one per (start, goal) pair
    unsigned __int64 uiPad08;
    unsigned int uiPathCount;             // 0x10
    unsigned int uiPad14;
    unsigned __int64 uiPad18;
    NavmeshIndexMap kIndexMap;            // 0x20
};

// The precomputed path from one navmesh to another, if there is one.  src: PC_PDB_2019 0x142515600
const BSNavmeshInfoPath* BSPrecomputedNavmeshInfoPathMap::GetPrecomputedPath(const BSNavmeshInfo* apStart, const BSNavmeshInfo* apGoal) const
{
    unsigned int uiStart = 0, uiGoal = 0;
    unsigned int uiHash;
    const BSNavmeshInfoPath* pPath = 0;
    if (kIndexMap.Get(apStart, uiStart, uiHash) && kIndexMap.Get(apGoal, uiGoal, uiHash)) {
        unsigned int uiPath = kIndexMap.QSize() * uiStart + uiGoal;
        if (uiPath < uiPathCount)
            pPath = ppPaths[uiPath];
    }
    return pPath;
}
}   // namespace f4m_142515600

// @f4 0x142515740
// BSPrecomputedNavmeshInfoPathMap::Write   bsprecomputednavmeshinfopath.cpp:298
namespace f4m_142515750 {
struct ReferenceCollectionStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned __int64 metadata;
};

struct ReferenceCollectionWriter
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void WriteCount(unsigned int count);
};

extern void BSPathingStream_Trait_Write(ReferenceCollectionWriter* writer, void* entry);
extern void BSPathingStream_Trait_Write_2(ReferenceCollectionWriter* writer, unsigned __int64* metadata);

// src: reasoned name; serializes the collection count, reference entries and metadata.
void SerializeReferenceCollection(ReferenceCollectionStorage* collection,
                                  ReferenceCollectionWriter* writer)
{
    unsigned int count = collection->base.size;
    writer->WriteCount(count);
    if (count) {
        unsigned __int64 offset = 0;
        unsigned __int64 remaining = count;
        do {
            BSPathingStream_Trait_Write(writer, static_cast<char*>(collection->allocator.data) + offset);
            offset += 8;
        } while (--remaining);
    }
    BSPathingStream_Trait_Write_2(writer, &collection->metadata);
}
}   // namespace f4m_142515750

// @f4 0x1425157b0
// BSPrecomputedNavmeshInfoPathMap::Read   bsprecomputednavmeshinfopath.cpp:307
namespace f4m_1425157c0 {
// BSPrecomputedNavmeshInfoPathMap::Read  // src: PDB 1.10.155

class BSNavmeshInfo;

// Stream used to deserialize pathing data.  src: PDB 1.10.155
struct BSPathingStreamRead;
struct BSPathingStreamReadVtbl {
    bool (__fastcall *DoRead)(BSPathingStreamRead*, void*);
    bool (__fastcall *DoRead_2)(BSPathingStreamRead*, float*);
    bool (__fastcall *DoRead_3)(BSPathingStreamRead*, unsigned __int64*);
    bool (__fastcall *DoRead_4)(BSPathingStreamRead*, __int64*);
    bool (__fastcall *DoRead_5)(BSPathingStreamRead*, unsigned int*);
};
struct BSPathingStreamRead {
    BSPathingStreamReadVtbl* vtable;
};

// BSContainer::ArrayElementDeleter<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>>
// deletes every element it is handed; the object itself is empty.  src: PDB 1.10.155
struct ArrayElementDeleter;

// BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>: the paths of one info.  src: PDB 1.10.155
struct NavmeshInfoPathArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTArray<BSTArray<BSNavmeshInfo const*>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct NavmeshInfoPathList : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>: the info to path index
// map that follows the path list.  Only its address is needed here.  src: PDB 1.10.155
struct NavmeshInfoIndexMap {
    unsigned char abStorage[0x30];
};

// BSPrecomputedNavmeshInfoPathMap  src: PDB 1.10.155
struct BSPrecomputedNavmeshInfoPathMap {
    NavmeshInfoPathList AllPaths;        // 0x00
    NavmeshInfoIndexMap InfoToIndexMap;  // 0x18
};

// BSTArrayHeapAllocator::Deallocate  src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* apAllocator);
// BSTArray<T, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<T>>  src: PDB 1.10.155
extern "C" void BSTArray_ForEach(NavmeshInfoPathList* apArray, ArrayElementDeleter* apDeleter);
// BSTArray<T, BSTArrayHeapAllocator>::SetSize  src: PDB 1.10.155
extern "C" void BSTArray_SetSize(NavmeshInfoPathList* apArray, unsigned int auiSize);
// BSPathingStream::Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*>::Read  src: PDB 1.10.155
extern "C" void BSPathingStream_Trait_Read(BSPathingStreamRead* apStream, NavmeshInfoPathArray** apPath);
// BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>>::Read  src: PDB 1.10.155
extern "C" bool BSPathingStream_Trait_Read_2(BSPathingStreamRead* apStream, NavmeshInfoIndexMap* apMap);

bool BSPrecomputedNavmeshInfoPathMap_Read(BSPrecomputedNavmeshInfoPathMap* self, BSPathingStreamRead* arStream)
{
    {
        unsigned int uiCount;

        BSTArray_ForEach(&self->AllPaths, (ArrayElementDeleter*)&uiCount);

        unsigned int uiIndex = 0;
        if (self->AllPaths.data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(&self->AllPaths);
            self->AllPaths.size = 0;
        }

        arStream->vtable->DoRead_5(arStream, &uiCount);
        BSTArray_SetSize(&self->AllPaths, uiCount);

        for (uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
            BSPathingStream_Trait_Read(arStream, (NavmeshInfoPathArray**)self->AllPaths.data + uiIndex);
        }
    }

    return BSPathingStream_Trait_Read_2(arStream, &self->InfoToIndexMap);
}
}   // namespace f4m_1425157c0

// @f4 0x142515e80
// BSPrecomputedNavmeshInfoPathUtils::MergePaths   bsprecomputednavmeshinfopath.cpp:425
namespace f4m_142515e90 {
class BSNavmeshInfo;
class Door {
public:
    virtual ~Door();
    long refs;
};
struct DoorPtr {
    Door* ptr;
    DoorPtr() : ptr(0) {}
    DoorPtr(const DoorPtr& other) : ptr(other.ptr) {
        if (other.ptr) _InterlockedIncrement(&other.ptr->refs);
    }
    ~DoorPtr() throw() { Door* door = ptr; if (door && !_InterlockedDecrement(&door->refs)) delete door; }
};
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    unsigned capacity;
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern const void *DAT_142c49db8[], *DAT_142c496c8[];
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase*, ScrapFunctor&, unsigned, unsigned) throw();
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }
    const T& operator[](unsigned i) const { return Data()[i]; }
    __forceinline unsigned Grow() {
        unsigned cap = this->capacity;
        ScrapFunctor f = {DAT_142c49db8, this};
        unsigned i = BSTArrayBase_AddUninitialized(this, f, cap, sizeof(T));
        f.vtable = DAT_142c496c8;
        return i;
    }
    __forceinline void Add(const T& value) {
        unsigned i = Grow();
        if (i != ~0u) new (Data() + i) T(value);
    }
    __forceinline void Add() {
        unsigned i = Grow();
        new (Data() + i) T();
    }
    __forceinline ~BSTArray() throw() {
        T* p = Data();
        if (p) {
            for (unsigned i = 0, n = size; i < n; ++i, ++p) p->~T();
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
struct BSScrapNavmeshInfoPath {
    BSTArray<const BSNavmeshInfo*, BSScrapArrayAllocator> meshes;
    BSTArray<DoorPtr, BSScrapArrayAllocator> doors;
    BSScrapNavmeshInfoPath() throw();
};
extern bool BSPrecomputedNavmeshInfoPathUtils_ReversePath(const BSScrapNavmeshInfoPath&, BSScrapNavmeshInfoPath&) throw();
namespace BSPrecomputedNavmeshInfoPathUtils {
// src: PC_PDB_2019 0x142515e90
bool MergePaths(const BSScrapNavmeshInfoPath& arPathToStart,
                const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>& arPrecomputedPath,
                const BSScrapNavmeshInfoPath& arPathToGoal,
                BSScrapNavmeshInfoPath& arOutPath) {
    BSScrapNavmeshInfoPath pathFromGoal;
    bool success = BSPrecomputedNavmeshInfoPathUtils_ReversePath(arPathToGoal, pathFromGoal);
    if (success) {
        unsigned startEnd = arPathToStart.meshes.size;
        unsigned middleBegin = 0, middleEnd = arPrecomputedPath.size;
        unsigned goalBegin = 0, goalEnd = pathFromGoal.meshes.size;
        while (middleBegin < middleEnd && startEnd && arPrecomputedPath[middleBegin] == arPathToStart.meshes[startEnd - 1]) {
            ++middleBegin;
            --startEnd;
        }
        --middleBegin;
        while (middleEnd > middleBegin && goalBegin < goalEnd && arPrecomputedPath[middleEnd - 1] == pathFromGoal.meshes[goalBegin]) {
            ++goalBegin;
            --middleEnd;
        }
        --goalBegin;
        for (unsigned i = 0; i < startEnd; ++i) {
            arOutPath.meshes.Add(arPathToStart.meshes[i]);
            arOutPath.doors.Add(arPathToStart.doors[i]);
        }
        for (unsigned i = middleBegin; i < middleEnd; ++i) {
            arOutPath.meshes.Add(arPrecomputedPath[i]);
            arOutPath.doors.Add();
        }
        for (unsigned i = goalBegin; i < goalEnd - 1; ++i) {
            arOutPath.meshes.Add(pathFromGoal.meshes[i]);
            arOutPath.doors.Add(pathFromGoal.doors[i]);
        }
        arOutPath.meshes.Add(pathFromGoal.meshes[goalEnd - 1]);
    }
    return success;
}
}
}   // namespace f4m_142515e90

// @f4 0x142516890
// BSPathingStreamRead::Read<BSTArray<BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator> >   bspathingstream.h:122
namespace f4m_1425168a0 {
// BSPathingStreamRead_Read: ask the target for a count through its fifth virtual slot, set the
// list up for that many entries, then hand every entry to BSPathingStream_Trait_Read.

struct VirtualTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void GetCount(uint32_t* count);
};

struct ElementList {
    void** items;
    uint32_t count;
};

extern void BSTArray_SetSize(void* list, uint32_t count);
extern void BSPathingStream_Trait_Read(void* target, void* item);

bool BSPathingStreamRead_Read(VirtualTarget* target, ElementList* list) {
    uint32_t count;
    target->GetCount(&count);
    BSTArray_SetSize(list, count);
    for (uint32_t i = 0; i < count; ++i) {
        BSPathingStream_Trait_Read(target, &list->items[i]);
    }
    return true;
}
}   // namespace f4m_1425168a0

// @f4 0x142516920
// BSTScatterTableKernel<BSTScatterTableTraits<BSNavmeshInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:438
namespace f4m_142516930 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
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
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_142516930

// @f4 0x142516a90
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_142516aa0 {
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
}   // namespace f4m_142516aa0

// @f4 0x142516b20
// BSPathingStreamWrite::Write<BSTArray<BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_142516b30 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSPathingStream_Trait_Write(Object* object, void* entry);

bool BSPathingStreamWrite_Write(Object* object, ItemList* list)
{
    uint32_t count = list->count;
    object->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingStream_Trait_Write(object, &list->entries[i]);
    return true;
}
}   // namespace f4m_142516b30

// @f4 0x142516b80
// BSPathingStreamWrite::Write<BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_142516b90 {
struct Cls_142516b90 {
    void** vtable;
};

struct Cls_142516b90_arg {
    uint8_t unk00[0x10];
    uint32_t count;
};

extern "C" bool BSPathingStreamWrite_Write_2(Cls_142516b90* self, Cls_142516b90_arg* arg)
{
    uint32_t count = arg->count;
    void** vtbl = self->vtable;
    reinterpret_cast<void(*)(Cls_142516b90*, uint32_t)>(vtbl[4])(self, count);
    if (count != 0) {
        uint64_t offset = 0;
        uint64_t rsi = count;
        do {
            void** data = *reinterpret_cast<void***>(arg);
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + offset);
            uint32_t value = 0;
            if (item != nullptr) {
                value = *reinterpret_cast<uint32_t*>(item);
            }
            void** selfVtbl = self->vtable;
            reinterpret_cast<void(*)(Cls_142516b90*, uint32_t)>(selfVtbl[11])(self, value);
            offset += 8;
            --rsi;
        } while (rsi != 0);
    }
    return true;
}
}   // namespace f4m_142516b90

// @f4 0x1425171c0
// BSPrecomputedNavmeshInfoPathMap::INavmeshInfoVisitor::`scalar deleting destructor'
namespace f4m_1425171d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143030e08[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSPrecomputedNavmeshInfoPathMap_INavmeshInfoVisitor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_143030e08;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425171d0

// @f4 0x1425176b0
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1133
namespace f4m_1425176c0 {
struct BSNavmeshInfo;  // src: PDB 1.10.155

struct BSTScatterTableEntry  // src: PDB 1.10.155
{
    const BSNavmeshInfo* Key;      // +0x00
    unsigned int Value;            // +0x08
    BSTScatterTableEntry* pNext;   // +0x10
};

struct BSTScatterTable  // src: PDB 1.10.155
{
    unsigned int pad00;                     // +0x00
    unsigned int uiSize;                    // +0x04
    unsigned __int64 pad08;                 // +0x08
    BSTScatterTableEntry* pTerminator;      // +0x10
    unsigned __int64 pad18;                 // +0x18
    BSTScatterTableEntry* pTable;           // +0x20
};

void BSCRC32_GenerateCRC(unsigned int* outHash, unsigned __int64 key, unsigned int seed);

bool BSTScatterTableBase_GetAtImpl(BSTScatterTable* table, const BSNavmeshInfo* const* aKey, unsigned int* aValue)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, (unsigned __int64)*aKey, 0);

    BSTScatterTableEntry* pTable = table->pTable;
    BSTScatterTableEntry* found = nullptr;
    if (pTable != nullptr)
    {
        BSTScatterTableEntry* entry = &pTable[hash & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            for (;;)
            {
                if (entry->Key == *aKey)
                    break;
                entry = entry->pNext;
                if (entry != nullptr && entry != table->pTerminator)
                    continue;
                goto done;
            }
            found = entry;
        }
    }
done:
    bool result = found != nullptr;
    if (result)
        *aValue = found->Value;
    return result;
}
}   // namespace f4m_1425176c0

// @f4 0x142517a10
// BSPathingStream::Trait<BSTArray<BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_142517a20 {
// A source object whose vtable supplies the number of items to collect.  src: vtable slot +0x20
struct ItemCollector {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void GetItemCount(uint32_t* count) = 0;
};

// A pointer array whose elements are handed to the collector one by one.
struct ItemArray {
    void** items;
};

void BSPathingStream_Trait_Read(ItemCollector* self, void** item);
void BSTArray_SetSize(ItemArray* array, uint32_t count);

// src: reasoned from the call graph -- gathers item pointers from a source into an array.
bool CollectItemPointers(ItemCollector* self, ItemArray* array)
{
    uint32_t count;
    self->GetItemCount(&count);
    BSTArray_SetSize(array, count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingStream_Trait_Read(self, &array->items[i]);
    return true;
}
}   // namespace f4m_142517a20

// @f4 0x142517b20
// BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const *,unsigned int,BSTDefaultScatterTable> >::Read   bspathingstreamhelper.h:289
namespace f4m_142517b30 {
class BSNavmeshInfo;
extern void BSCRC32_GenerateCRC(unsigned *, const BSNavmeshInfo *, unsigned);
template <class T> struct NavInfoTable {
  struct Entry {
    const BSNavmeshInfo *key;
    T value;
    Entry *next;
    Entry(const BSNavmeshInfo *source, const T &data, Entry *link)
        : key(source), value(data), next(link) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSNavmeshInfo *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadByte();
  virtual void ReadShort();
  virtual void ReadInt();
  virtual void ReadUnsigned(unsigned &);
  virtual void ReadFloat();
  virtual void ReadVector();
  virtual void ReadString();
  virtual void ReadValue8();
  virtual void ReadValue9();
  virtual void ReadValue10();
  virtual void ReadValue11();
  virtual void ReadFormID(unsigned &);
};
class NavmeshInfoMap {
public:
  virtual ~NavmeshInfoMap();
  virtual void Clear();
  virtual const BSNavmeshInfo *Get(unsigned id);
};
extern NavmeshInfoMap *DAT_145a05f90;
struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  NavInfoTable<V> table;
};
class BSPathingStream {
public:
  template <class T> class Trait;
};
typedef BSTHashMap<const BSNavmeshInfo *, unsigned, BSTDefaultScatterTable>
    NavInfoMap;
template <> class BSPathingStream::Trait<NavInfoMap> {
public:
  static bool Read(BSPathingStreamRead &arStream, NavInfoMap &arRetVal);
};
extern void BSTScatterTableKernel_NoOpFunctor(const BSNavmeshInfo *const &, const unsigned &);
extern void BSTScatterTableBase_Rehash(NavInfoTable<unsigned> *);

// src: PC_PDB_2019 0x142517b30
bool BSPathingStream::Trait<NavInfoMap>::Read(BSPathingStreamRead &arStream,
                                              NavInfoMap &arRetVal) {
  NavInfoTable<unsigned> &map = arRetVal.table;
  typedef NavInfoTable<unsigned>::Entry Entry;
  Entry *entry = map.entries;
  if (entry) {
    for (unsigned remaining = map.capacity; remaining--; ++entry) {
      if (entry->next) {
        BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
        entry->next = 0;
      }
    }
  } else {
    map.capacity = 0;
  }
  map.freeIndex = map.freeCount = map.capacity;
  unsigned isize;
  arStream.ReadUnsigned(isize);
  for (unsigned i = 0; i < isize; ++i) {
    unsigned id = 0;
    arStream.ReadFormID(id);
    const BSNavmeshInfo *key = id ? DAT_145a05f90->Get(id) : 0;
    unsigned val;
    arStream.ReadUnsigned(val);
    unsigned firstHash;
    BSCRC32_GenerateCRC(&firstHash, key, 0);
    const unsigned hash = firstHash;

    for (;;) {
      Entry *cells = map.entries;
      if (cells) {
        const unsigned mask = map.capacity - 1;
        Entry *entry = cells + (size_t(hash) & mask);
        if (!entry->next) {
          new (entry) Entry(key, val, map.sentinel);
          --map.freeCount;
          break;
        }
        if (map.updateExisting(entry, key, val))
          break;
        Entry *slot = map.getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC(&homeHash, entry->key, 0);
          Entry *home = cells + (size_t(homeHash) & (map.capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, val, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, val, map.sentinel);
          }

          break;
        }
      }
      BSTScatterTableBase_Rehash(&map);
    }
  }
  return true;
}
}   // namespace f4m_142517b30

// @f4 0x142518080
// BSTScatterTableBase<BSTScatterTableTraits<BSNavmeshInfo const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSNavmeshInfo const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_142518090 {
struct HashMap_142518090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_142518090* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_142518090* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_142518090* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_142518090

// @f4 0x142518260
// BSPathingStream::Trait<BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator> *>::Write   bsprecomputednavmeshinfopath.cpp:240
namespace f4m_142518270 {
struct Array_142518270 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(void* allocator) throw();
void BSTArrayBase_ctor(void* base) throw();
void BSTArrayBase_dtor(void* base) throw();
void BSTArrayHeapAllocator_dtor(void* allocator) throw();

struct Item_142518270
{
    uint32_t id;
};

class Target_142518270
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Reserve(uint32_t count);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void Add(uint32_t id);
};

void BSPathingStreamWrite_Write_2(Target_142518270* self, void* source) throw();

bool BSPathingStream_Trait_Write(Target_142518270* self, void** source)
{
    void* src = *source;
    bool result = src != 0;
    if (result) {
        BSPathingStreamWrite_Write_2(self, src);
        return result;
    }
    result = src != 0;
    Array_142518270 items;
    BSTArrayHeapAllocator_ctor(&items);
    BSTArrayBase_ctor(&items.base);
    uint32_t count = items.base.size;
    self->Reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        Item_142518270* item = ((Item_142518270**)items.data)[i];
        uint32_t id = 0;
        if (item)
            id = item->id;
        self->Add(id);
    }
    if (items.data) {
        items.Deallocate();
        items.base.size = 0;
    }
    BSTArrayBase_dtor(&items.base);
    BSTArrayHeapAllocator_dtor(&items);
    return result;
}
}   // namespace f4m_142518270

// @f4 0x142518340
// BSPathingStream::Trait<BSTArray<BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_142518350 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSPathingStream_Trait_Write(Object* object, void* entry);

bool BSPathingStream_Trait_Write_3(Object* object, ItemList* list)
{
    uint32_t count = list->count;
    object->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingStream_Trait_Write(object, &list->entries[i]);
    return true;
}
}   // namespace f4m_142518350

// @f4 0x1425183a0
// BSPathingStream::Trait<BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_1425183b0 {
// An object identified by the number in its first field.
struct IdentifiedItem {
    uint32_t id;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    IdentifiedItem* operator[](uint32_t index) const { return static_cast<IdentifiedItem**>(data)[index]; }
};

class Writer {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void WriteCount(uint32_t count);
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void WriteId(uint32_t id);

    bool BSPathingStream_Trait_Write_4(const ItemArray& items);
};

// Writes the array: its count, then the id of every item (0 for a missing one). Always returns true.
bool Writer::BSPathingStream_Trait_Write_4(const ItemArray& items)
{
    uint32_t count = items.size;
    WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        IdentifiedItem* item = items[i];
        uint32_t id = 0;
        if (item) {
            id = item->id;
        }
        WriteId(id);
    }
    return true;
}
}   // namespace f4m_1425183b0

// @f4 0x142518410
// BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const *,unsigned int,BSTDefaultScatterTable> >::Write   bspathingstreamhelper.h:272
namespace f4m_142518420 {
struct BSNavmeshInfo
{
    unsigned int NavMeshID; // +0
};

struct BSTDefaultScatterTable
{
};

struct BSTScatterTableEntry
{
    const BSNavmeshInfo* Key;
    unsigned int Value;
    BSTScatterTableEntry* pNext;
};

template <typename Key, typename Value, typename Scatter>
struct BSTHashMap
{
    char pad0[0xc];                  // +0
    unsigned int uiSize;             // +0xc
    unsigned int uiFree;             // +0x10
    char pad14[0x14];                // +0x14
    BSTScatterTableEntry* pTable;    // +0x28
};

struct BSPathingStreamWrite
{
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual void DoWrite_5(unsigned int a) = 0; // slot 4, +0x20
    virtual void f5() = 0;
    virtual void f6() = 0;
    virtual void f7() = 0;
    virtual void f8() = 0;
    virtual void f9() = 0;
    virtual void f10() = 0;
    virtual void DoWriteNumericID(unsigned int a) = 0; // slot 11, +0x58
};

struct BSPathingStream
{
    template <typename T>
    struct Trait
    {
        static bool Write(BSPathingStreamWrite& arStream, const T& arVal);
    };
};

static inline bool IsEmpty(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// src: PC_PDB_2019 0x142518420
bool BSPathingStream::Trait<BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable> >::Write(
    BSPathingStreamWrite& arStream,
    const BSTHashMap<BSNavmeshInfo const*, unsigned int, BSTDefaultScatterTable>& arVal)
{
    arStream.DoWrite_5(arVal.uiSize - arVal.uiFree);

    BSTScatterTableEntry* v5 = nullptr;
    BSTScatterTableEntry* v6 = nullptr;
    if (arVal.pTable != nullptr)
    {
        v5 = arVal.pTable;
        v6 = &arVal.pTable[arVal.uiSize];
        while (IsEmpty(v5, v6))
            ++v5;
    }

    while (v5 != (arVal.pTable != nullptr ? &arVal.pTable[arVal.uiSize] : nullptr))
    {
        const BSNavmeshInfo* Key = nullptr;
        unsigned int Value = 0;
        if (v5 != nullptr)
        {
            Key = v5->Key;
            Value = v5->Value;
        }
        unsigned int NavMeshID = 0;
        if (Key != nullptr)
            NavMeshID = Key->NavMeshID;
        arStream.DoWriteNumericID(NavMeshID);
        arStream.DoWrite_5(Value);
        do
            ++v5;
        while (v5 < v6 && v5->pNext == nullptr);
    }
    return true;
}
}   // namespace f4m_142518420
