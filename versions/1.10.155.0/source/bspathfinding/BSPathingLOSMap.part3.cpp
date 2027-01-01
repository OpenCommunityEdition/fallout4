#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stdarg.h>
#include "NiPoint3.h"

// @f4 0x14251f730
// BSPathingLOSMap::BSPathingLOSMap   bspathinglosmap.cpp:37
namespace f4m_14251f740 {
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

extern char DAT_1436cdad4[4];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct LOSMapHash_14251f740 {
    LOSMapHash_14251f740() : unk0c(0), unk10(0), unk14(0), sentinel(DAT_1436cdad4), unk28(0), unk30(0) {}
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    char* sentinel;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct LOSArray_14251f740 {
    LOSArray_14251f740() { BSTArrayHeapAllocator_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk4c;
};

class BSPathingLOSMap {
public:
    BSPathingLOSMap(NiPoint3 aCenter, float afRadius);

    LOSMapHash_14251f740 map;
    LOSArray_14251f740 navMeshes;
    uint64_t unk50;
    uint32_t unk58;
    uint16_t unk5c;
    NiPoint3 center;
    float radius;
    uint32_t unk70;
};

// src: PC_PDB_2019 0x14251f740
BSPathingLOSMap::BSPathingLOSMap(NiPoint3 aCenter, float afRadius)
    : unk50(0), unk58(0), unk5c(0), center(aCenter), radius(afRadius), unk70(0)
{
}
}   // namespace f4m_14251f740

// @f4 0x14251f7d0
// BSPathingLOSMap::~BSPathingLOSMap   bspathinglosmap.cpp:43
namespace f4m_14251f7e0 {
struct Object;

struct Member8_Object
{
	char data[0x28];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u30;
	Member38_Object k38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_dtor(void*);
void BSTScatterTableBase_dtor(void*);

void BSPathingLOSMap_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u30;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	BSTArray_dtor(&apThis->k38);
	BSTScatterTableBase_dtor(&apThis->k8);
}
}   // namespace f4m_14251f7e0

// @f4 0x14251f840
// BSPathingLOSMap::Setup   bspathinglosmap.cpp:52
namespace f4m_14251f850 {
class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
extern void BSCRC32_GenerateCRC(unsigned &, unsigned, unsigned);
extern bool BSTScatterTableKernel_SetAt(void *, void *, unsigned, const unsigned &,
                          const unsigned &, void *);
extern void BSTScatterTableBase_Rehash(void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

class BSNavmesh {
public:
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  long refCount;
  struct MeshDataArray : BSTArrayHeapAllocator, BSTArrayBase {};
  MeshDataArray Vertices;
  MeshDataArray Triangles;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshPtr;
struct BSTObjectArenaScrapAlloc {};
template <class T, class Alloc, int N> class BSTObjectArena {
public:
  struct Page {
    T elements[N];
    Page *next;
  };
  struct Iterator {
    T *entry;
    Page *page;
    Iterator(T *item, Page *block) : entry(item), page(block) {}
    void advance() {
      if (++entry >= page->elements + N) {
        page = page->next;
        if (page)
          entry = page->elements;
      }
    }
  };
  void *allocator;
  Page *first;
  Page **tailLink;
  Page *last;
  Page *freeBlocks;
  T *endPos;
  T *beginPos;
  Iterator end() const {
    T *limit = endPos;
    if (last && limit >= last->elements + N && last->next)
      limit = last->next->elements;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(first ? beginPos : 0, first);
  }
};
typedef BSTObjectArena<MeshPtr, BSTObjectArenaScrapAlloc, 32> MeshArena;
struct MeshOffsets {
  void *allocator;
  struct Kernel {
    struct NoOpPreviousValueFunctor {};
    size_t metadata[4];
    void *entries;
  } kernel;
};
struct MeshAllocatorCall {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
struct MeshArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Append(BSNavmesh *mesh) {
    MeshAllocatorCall functor = {DAT_142c4a948, this};
    unsigned index = this->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        this->capacity, sizeof(MeshPtr));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u) {
      MeshPtr *slot = static_cast<MeshPtr *>(this->data) + index;
      if (slot) {
        slot->ptr = mesh;
        _InterlockedIncrement(&mesh->refCount);
      }
    }
  }
};
class BSPathingLOSMap {
public:
  MeshOffsets NavMeshToOffsetMap;
  char *pTriangleScores;
  MeshArray NavMeshes;
  unsigned iTotalTriangleCount;
  bool Setup(const MeshArena &);
};
inline MemoryManager *ScoreAllocator() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

// src: PC_PDB_2019 0x14251f850
bool BSPathingLOSMap::Setup(const MeshArena &aNavMeshes) {
  iTotalTriangleCount = 0;
  MeshArena::Iterator cursor = aNavMeshes.begin();
  MeshArena::Iterator end = aNavMeshes.end();
  for (; cursor.entry != end.entry; cursor.advance()) {
    BSNavmesh *mesh = cursor.entry->ptr;
    if (mesh)
      _InterlockedIncrement(&mesh->refCount);
    unsigned id = mesh->QNavmeshID(), hash;
    BSCRC32_GenerateCRC(hash, id, 0);
    MeshOffsets::Kernel::NoOpPreviousValueFunctor previousValueHandler;
    MeshOffsets::Kernel &kernel = NavMeshToOffsetMap.kernel;
    const unsigned savedHash = hash;
    while (!BSTScatterTableKernel_SetAt(&kernel, kernel.entries, savedHash, id,
                          iTotalTriangleCount, &previousValueHandler))
      BSTScatterTableBase_Rehash(&kernel);
    iTotalTriangleCount += mesh->Triangles.size;
    NavMeshes.Append(mesh);
    if (_InterlockedDecrement(&mesh->refCount) == 0)
      delete mesh;
  }
  char *previous = pTriangleScores;
  if (previous)
    MemoryManager_Deallocate(ScoreAllocator(), previous, false);
  size_t count = iTotalTriangleCount;
  pTriangleScores =
      static_cast<char *>(MemoryManager_Allocate(ScoreAllocator(), count, 0, false));
  for (unsigned i = 0; i < iTotalTriangleCount; ++i)
    pTriangleScores[i] = 127;
  return true;
}
}   // namespace f4m_14251f850

// @f4 0x14251fb20
// BSPathingLOSMap::GetNavMeshAndTriangleForIndex   bspathinglosmap.cpp:111
namespace f4m_14251fb30 {
extern "C" long _InterlockedIncrement(long volatile* Addend);
extern "C" long _InterlockedDecrement(long volatile* Addend);

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, uint32_t auiVal, uint32_t auiInit);
}

class BSIntrusiveRefCounted {
public:
    volatile long m_uiRefCount;
    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&m_uiRefCount); }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* m_pPtr;

    BSTSmartPointer& operator=(T* p) {
        if (p != m_pPtr) {
            T* old = m_pPtr;
            if (p) {
                p->IncRef();
            }
            m_pPtr = p;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }
};

struct BSTScatterTableEntry {
    uint32_t key;
    uint32_t value;
    BSTScatterTableEntry* next;
};

class OffsetTable {
public:
    uint8_t unk00[0x0c];
    uint32_t m_uiSize;
    uint8_t unk10[0x18 - 0x10];
    BSTScatterTableEntry* m_pSentinel;
    uint8_t unk20[0x28 - 0x20];
    BSTScatterTableEntry* m_pEntries;
    uint8_t unk30[0x38 - 0x30];

    bool GetAt(uint32_t key, uint32_t& outVal) const {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        BSTScatterTableEntry* entry = nullptr;
        if (m_pEntries) {
            BSTScatterTableEntry* cur = &m_pEntries[crc & (m_uiSize - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        entry = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != m_pSentinel);
            }
        }
        bool found = (entry != nullptr);
        if (found) {
            outVal = entry->value;
        }
        return found;
    }
};

class BSPathingLOSMap {
public:
    OffsetTable m_offsets;
    BSNavmesh** m_pNavmeshes;
    uint64_t unk40;
    uint32_t m_uiNumNavmeshes;

    bool GetNavMeshAndTriangleForIndex(uint32_t uiIndex, BSTSmartPointer<BSNavmesh>& spNavmesh, uint16_t& rusTri) const;
};

bool BSPathingLOSMap::GetNavMeshAndTriangleForIndex(uint32_t uiIndex, BSTSmartPointer<BSNavmesh>& spNavmesh, uint16_t& rusTri) const {
    if (m_uiNumNavmeshes == 0) {
        return false;
    }
    uint32_t prevOffset = 0;
    uint32_t i = 0;
    for (; i < m_uiNumNavmeshes; ++i) {
        uint32_t navId = m_pNavmeshes[i]->GetNavmeshID();
        uint32_t startOffset = 0;
        if (!m_offsets.GetAt(navId, startOffset)) {
            return false;
        }
        if (startOffset > uiIndex) {
            break;
        }
        prevOffset = startOffset;
    }
    rusTri = static_cast<uint16_t>(uiIndex - prevOffset);
    spNavmesh = m_pNavmeshes[i - 1];
    return true;
}
}   // namespace f4m_14251fb30

// @f4 0x14251fc50
// BSPathingLOSMap::GetUnseenNavMeshAndTriangle   bspathinglosmap.cpp:149
namespace f4m_14251fc60 {
namespace BSCRC32 {
void GenerateCRC(unsigned& result, unsigned value, unsigned seed);
}

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value> class BSTScatterTableKernel :
    BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
protected:
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize, uiFree, uiLastFree;
    Entry* pTerminator;
    const Entry* FindEntry(const Entry* table, unsigned hash, const Key& key) const {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class Key, class Value> struct BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
};
template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    bool GetAt(const Key& key, Value& value) const {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const Entry* entry = FindEntry(entries, crc, key);
        bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
private:
    long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual unsigned GetNavmeshID() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* next = other.pointer;
        T* previous = pointer;
        if (next != previous) {
            if (next)
                next->IncRef();
            pointer = next;
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }
private:
    T* pointer;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

class BSPathingLOSMap {
public:
    bool GetUnseenNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& navmesh, unsigned short& triangle) const;

private:
    BSTHashMap<unsigned, unsigned> offsets;
    bool GetNavMeshAndTriangle(unsigned index, BSTSmartPointer<BSNavmesh>& navmesh,
                              unsigned short& triangle) const {
        if (!navmeshes.size)
            return false;
        unsigned previousOffset = 0;
        unsigned meshIndex = 0;
        for (; meshIndex < navmeshes.size; ++meshIndex) {
            unsigned offset;
            if (!offsets.GetAt(navmeshes[meshIndex]->GetNavmeshID(), offset))
                return false;
            if (offset > index)
                break;
            previousOffset = offset;
        }
        triangle = static_cast<unsigned short>(index - previousOffset);
        navmesh = navmeshes[meshIndex - 1];
        return true;
    }
    signed char* visibility;
    BSTArray<BSTSmartPointer<BSNavmesh> > navmeshes;
    unsigned visibilityCount;
};

// src: PC_PDB_2019 0x14251fc60
bool BSPathingLOSMap::GetUnseenNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& navmesh,
                                                unsigned short& triangle) const {
    if (!navmeshes.size)
        return false;

    for (unsigned index = 0; index < visibilityCount; ++index) {
        if (visibility[index] <= 0 && GetNavMeshAndTriangle(index, navmesh, triangle))
            return true;
    }
    return false;
}
}   // namespace f4m_14251fc60

// @f4 0x14251fdd0
// BSPathingLOSMap::GetArrayForNavMesh   bspathinglosmap.cpp:83
namespace f4m_14251fde0 {
struct HashEntry_14251fde0
{
    uint32_t key;                     // 0x00
    uint32_t offset;                  // 0x04
    HashEntry_14251fde0* next;        // 0x08: null when the slot is empty
};

struct Table_14251fde0
{
    char pad00[0xc];
    uint32_t capacity;                // 0x0c: power of two
    char pad10[8];
    HashEntry_14251fde0* sentinel;    // 0x18
    char pad20[8];
    HashEntry_14251fde0* entries;     // 0x28
    char* base;                       // 0x30

    char* BSPathingLOSMap_GetArrayForNavMesh(uint32_t key);
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

inline HashEntry_14251fde0* Find_14251fde0(Table_14251fde0* table, HashEntry_14251fde0* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_14251fde0* result = 0;
    if (entries)
    {
        HashEntry_14251fde0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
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


char* Table_14251fde0::BSPathingLOSMap_GetArrayForNavMesh(uint32_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    HashEntry_14251fde0* found = Find_14251fde0(this, entries, hash, &key);
    uint32_t offset = 0;
    bool ok = found != 0;
    if (ok)
        offset = found->offset;
    return ok ? base + offset : 0;
}
}   // namespace f4m_14251fde0

// @f4 0x14251fe60
// BSPathingLOSMap::GetOffsetForNavMesh   bspathinglosmap.cpp:100
namespace f4m_14251fe70 {
namespace BSCRC32 {
void GenerateCRC(unsigned& result, unsigned value, unsigned seed);
}

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value> class BSTScatterTableKernel :
    BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
protected:
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize, uiFree, uiLastFree;
    Entry* pTerminator;
    const Entry* FindEntry(const Entry* table, unsigned hash, const Key& key) const {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class Key, class Value> struct BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
};
template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    bool GetAt(const Key& key, Value& value) const {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const Entry* entry = FindEntry(entries, crc, key);
        bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }
};

class BSPathingLOSMap {
    BSTHashMap<unsigned, unsigned> offsets;
public:
    bool GetOffsetForNavMesh(unsigned meshID, unsigned& offset);
};

// src: PC_PDB_2019 0x14251fe70
bool BSPathingLOSMap::GetOffsetForNavMesh(unsigned meshID, unsigned& offset) {
    return offsets.GetAt(meshID, offset);
}
}   // namespace f4m_14251fe70

// @f4 0x14251fef0
// BSPathingLOSMap::ClearUnseenTriangles   bspathinglosmap.cpp:237
namespace f4m_14251ff00 {
// Raises every non-positive entry of the signed byte table at +0x30 (count at +0x50) to 127.
void BSPathingLOSMap_ClearUnseenTriangles(char* object)
{
    for (uint32_t i = 0; i < *reinterpret_cast<uint32_t*>(object + 0x50); ++i) {
        if ((*reinterpret_cast<signed char**>(object + 0x30))[i] <= 0) {
            (*reinterpret_cast<signed char**>(object + 0x30))[i] = 127;
        }
    }
}
}   // namespace f4m_14251ff00

// @f4 0x142520340
// BSPathingLOSMap::IsNavMeshInMap   bspathinglosmap.cpp:248
namespace f4m_142520350 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_142520350 { uint32_t key; Entry_142520350* next; };

struct Table_142520350 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_142520350* sentinel;
    uint8_t pad18[0x8];
    Entry_142520350* entries;

    __forceinline Entry_142520350* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_142520350* result = 0;
        if (entries) {
            Entry_142520350* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_142520350 {
    uint8_t pad0[0x8];
    Table_142520350 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_142520350(Owner_142520350* table, uint32_t key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_142520350
