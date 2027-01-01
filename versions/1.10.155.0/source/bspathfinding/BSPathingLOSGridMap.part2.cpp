#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"

// @f4 0x14251b6c0
// BSPathingLOSGridMap::SetLOSMapFromSeenTriangles   bspathinglosgridmap.cpp:529
namespace f4m_14251b6d0 {
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long references;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &r) : ptr(r.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~BSTSmartPointer() {
    T *mesh = ptr;
    if (mesh && !_InterlockedDecrement(&mesh->references))
      delete mesh;
  }
};
class BSPathingLOSMap;
class BSNavmeshInfo;
class BSReadWriteLock {
  unsigned writer, state;
};
class BSTObjectArenaScrapAlloc {
public:
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  BSTObjectArenaScrapAlloc() { BSTObjectArenaScrapAllocBase_ctor(); }
};
extern void *BSTObjectArenaScrapAlloc_Allocate(const BSTObjectArenaScrapAlloc *, unsigned);
typedef BSTSmartPointer<BSNavmesh> MeshPointer;
struct MeshArena : BSTObjectArenaScrapAlloc {
  struct Page {
    MeshPointer meshes[32];
    Page *next;
  };
  Page *head, **appendLink, *tail, *freePages;
  MeshPointer *back, *front;
  unsigned count;
  MeshArena()
      : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0),
        count(0) {}
  void Add(const MeshPointer &mesh) {
    if (!tail || back == tail->meshes + 32) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = static_cast<Page *>(BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page)));
      if (page) {
        page->next = 0;
        *appendLink = page;
        appendLink = &page->next;
        tail = page;
      } else
        tail = 0;
      back = reinterpret_cast<MeshPointer *>(tail);
      front = front ? front : back;
    }
    ++count;
    MeshPointer *slot = back++;
    if (slot)
      new (slot) MeshPointer(mesh);
  }
  void BSTObjectArena_dtor();
};
class BSPathingLOSGrid {
public:
  char cells[0x20];
  BSNavmeshInfo *pNavMeshInfo;
};
struct GridTable {
  struct Entry {
    unsigned key;
    BSPathingLOSGrid *grid;
    Entry *next;
  };
  void *policy;
  unsigned hashPolicy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *End() const { return entries ? entries + capacity : 0; }
  static bool Empty(Entry *p, Entry *end) { return p < end && !p->next; }
  struct Iterator {
    Entry *p, *end;
    Iterator(const GridTable &table) : p(0), end(0) {
      if (table.entries) {
        end = table.entries + table.capacity;
        p = table.entries;
        while (Empty(p, end))
          ++p;
      }
    }
    Iterator() : p(0), end(0) {}
  };
};
class BSPathingLOSGridMap {
public:
  void *methods;
  GridTable NavMeshToLOSGridMap;
  float fPercentSeen;
  char centerAndRadii[0x3c];
  BSReadWriteLock Lock;
  bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap> &);
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern bool BSNavmeshInfo_GetNavMesh(const BSNavmeshInfo *, MeshPointer &);
extern bool BSPathingLOSMap_Setup(BSPathingLOSMap *, const MeshArena &);
extern bool BSPathingLOSGrid_SetLOSMapFromSeenTriangles(BSPathingLOSGrid *,
                          BSTSmartPointer<BSPathingLOSMap> &);
// src: PC_PDB_2019 0x14251b6d0
bool BSPathingLOSGridMap::SetLOSMapFromSeenTriangles(
    BSTSmartPointer<BSPathingLOSMap> &aspLOSMap) {
  BSReadWriteLock_LockForRead(&Lock);
  MeshArena loadedNavMeshes;
  GridTable::Iterator it;
  {
    GridTable::Iterator first(NavMeshToLOSGridMap);
    it.p = first.p;
    it.end = first.end;
    GridTable::Entry *bound = it.end;
    GridTable::Entry *&pos = it.p;
    while (it.p != NavMeshToLOSGridMap.End()) {
      BSPathingLOSGrid *grid = 0;
      if (it.p)
        grid = it.p->grid;
      MeshPointer spmesh;
      if (grid->pNavMeshInfo && BSNavmeshInfo_GetNavMesh(grid->pNavMeshInfo, spmesh))
        loadedNavMeshes.Add(spmesh);
      do {
        ++pos;
      } while (it.p < bound && !it.p->next);
    }
  }
  BSPathingLOSMap_Setup(aspLOSMap.ptr, loadedNavMeshes);
  GridTable::Iterator first(NavMeshToLOSGridMap);
  it.p = first.p;
  it.end = first.end;
  GridTable::Entry *bound = it.end;
  GridTable::Entry *&pos = it.p;
  while (it.p != NavMeshToLOSGridMap.End()) {
    BSPathingLOSGrid *grid = 0;
    if (it.p)
      grid = it.p->grid;
    MeshPointer spmesh;
    if (grid->pNavMeshInfo && BSNavmeshInfo_GetNavMesh(grid->pNavMeshInfo, spmesh))
      BSPathingLOSGrid_SetLOSMapFromSeenTriangles(grid, aspLOSMap);
    do {
      ++pos;
    } while (it.p < bound && !it.p->next);
  }
  BSReadWriteLock_UnlockRead(&Lock);
  loadedNavMeshes.BSTObjectArena_dtor();
  return true;
}
}   // namespace f4m_14251b6d0

// @f4 0x14251b990
// BSPathingLOSGridMap::SetSeenTrianglesFromLOSMap   bspathinglosgridmap.cpp:585
namespace f4m_14251b9a0 {
class MemoryManager {
public:
    void* Allocate(uint64_t aSize, uint32_t aAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSNavmeshInfo;

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID();

    BSNavmeshInfo* BSNavmesh_QNavmeshInfo();

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    uint32_t uiRefCount;
};

template <class T>
struct NavmeshArray {
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

class BSPathingLOSMap {
public:
    char pad00[0x38];
    NavmeshArray<BSNavmesh*> Navmeshes;
    uint32_t pad50;
    uint32_t uiSeen;
    uint32_t uiUnseen;
};

class BSPathingLOSGrid {
public:
    BSPathingLOSGrid(BSNavmeshInfo* apInfo);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap);

    char pad[0x28];
};

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
};

template <class Key, class Value, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Hash hash_policy;
};

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::entry_type entry_type;

    void BSTScatterTableBase_Rehash();

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pTerminator;
    uint64_t unk18;
    entry_type* pTable;
};

template <class Traits>
struct BSTScatterTableKernel : BSTScatterTableBase<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int aHashValue, const key_type& aKey) const
    {
        const entry_type* result = 0;
        if (apTable) {
            const entry_type* entry = &apTable[aHashValue & (this->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != this->pTerminator);
            }
        }
        return result;
    }
    entry_type* BSTScatterTableKernel_GetNewEntry(entry_type* apTable);
    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int aHashValue, const key_type& aKey, const mapped_type& aValue, Functor& arFunctor)
    {
        if (!apTable)
            return false;
        entry_type* entry = &apTable[aHashValue & (this->uiSize - 1)];
        if (!entry->pNext) {
            entry->key = aKey;
            entry->value = aValue;
            entry->pNext = this->pTerminator;
            --this->uiFree;
            return true;
        }
        entry_type* p = entry;
        do {
            if (p->key == aKey) {
                p->value = aValue;
                return true;
            }
            p = p->pNext;
        } while (p != this->pTerminator);
        entry_type* fresh = BSTScatterTableKernel_GetNewEntry(apTable);
        if (!fresh)
            return false;
        unsigned int hash = Traits::hash_policy::CalculateHash(entry->key);
        entry_type* home = &apTable[hash & (this->uiSize - 1)];
        if (entry == home) {
            fresh->key = aKey;
            fresh->value = aValue;
            fresh->pNext = entry->pNext;
            entry->pNext = fresh;
        } else {
            while (home->pNext != entry)
                home = home->pNext;
            memcpy_s(fresh, sizeof(entry_type), entry, sizeof(entry_type));
            home->pNext = fresh;
            entry->key = aKey;
            entry->value = aValue;
            entry->pNext = this->pTerminator;
        }
        return true;
    }
};

template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Kernel;

    bool GetAt(Key aKey, Value& arValue) const
    {
        unsigned int hash = BSTScatterTableDefaultHashPolicy<Key>::CalculateHash(aKey);
        const typename Kernel::entry_type* entry = Kernel::GetAt(this->pTable, hash, aKey);
        bool found = entry != 0;
        if (found)
            arValue = entry->value;
        return found;
    }
    __forceinline void SetAt(Key aKey, const Value& aValue)
    {
        unsigned int hash = BSTScatterTableDefaultHashPolicy<Key>::CalculateHash(aKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->pTable, hash, aKey, aValue, functor))
            this->BSTScatterTableBase_Rehash();
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

class BSPathingLOSGridMap {
public:
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap);

    uint64_t unk00;
    BSTHashMap<unsigned int, BSPathingLOSGrid*> NavMeshToLOSGridMap;
    float fPercentSeen;
    uint64_t Center[6];
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    uint32_t iRefCount;
};

// src: PC_PDB_2019 0x14251b9a0
bool BSPathingLOSGridMap::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap)
{
    Lock.LockForWrite();
    for (uint32_t i = 0; i < aspLOSMap->Navmeshes.uiSize; ++i) {
        BSNavmesh* pnavmesh = aspLOSMap->Navmeshes.pData[i];
        if (pnavmesh)
            pnavmesh->IncRef();
        BSPathingLOSGrid* pgrid;
        if (!NavMeshToLOSGridMap.GetAt(pnavmesh->GetID(), pgrid)) {
            pgrid = new BSPathingLOSGrid(pnavmesh->BSNavmesh_QNavmeshInfo());
            NavMeshToLOSGridMap.SetAt(pnavmesh->GetID(), pgrid);
        }
        pgrid->SetSeenTrianglesFromLOSMap(aspLOSMap);
        pnavmesh->DecRef();
    }
    uint32_t total = aspLOSMap->uiUnseen + aspLOSMap->uiSeen;
    fPercentSeen = total ? (float)aspLOSMap->uiSeen / (float)total : 1.0f;
    Lock.UnlockWrite();
    return true;
}
}   // namespace f4m_14251b9a0

// @f4 0x14251c3f0
// BSPathingLOSGrid::SetLOSMapFromSeenTriangles   bspathinglosgridmap.cpp:304
namespace f4m_14251c400 {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer) { T::Release(pointer); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(pointer); }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    static void Release(BSNavmesh* navmesh)
    {
        if (navmesh && _InterlockedDecrement(&navmesh->refCount) == 0)
            delete navmesh;
    }
    const BSTArray<unsigned short>* GetTrianglesForGridCell(unsigned gridIndex) const;

private:
    volatile long refCount;
};

class BSNavmeshInfo {
public:
    unsigned navmeshID;
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;
};

struct BSPathingLOSGridCell {
    virtual ~BSPathingLOSGridCell();
    bool allSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    unsigned gridIndex;
};

class BSPathingLOSMap {
public:
    char* GetArrayForNavMesh(unsigned navmeshID);
};

class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& map);

private:
    BSTArray<BSPathingLOSGridCell*> cells;
};

// src: PC_PDB_2019 0x14251c400
bool BSPathingLOSGrid::SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& map)
{
    for (unsigned i = 0; i < cells.size; ++i) {
        const BSPathingLOSGridCell* cell = cells[i];
        char* visibility = map->GetArrayForNavMesh(cell->navmeshInfo->navmeshID);
        if (!visibility)
            continue;

        const BSNavmeshInfo* info = cell->navmeshInfo;
        BSTSmartPointer<BSNavmesh> navmesh;
        if (!info->GetNavMesh(navmesh))
            continue;

        const BSTArray<unsigned short>* triangles = navmesh->GetTrianglesForGridCell(cell->gridIndex);
        if (!triangles)
            continue;

        const unsigned seenCount = cell->seenTriangles.size;
        if (seenCount != 0) {
            const unsigned triangleCount = triangles->size;
            const unsigned count = seenCount < triangleCount ? seenCount : triangleCount;
            for (unsigned j = 0; j < count; ++j)
                visibility[(*triangles)[j]] = cell->seenTriangles[j];
        } else if (cell->allSeen) {
            for (unsigned j = 0; j < triangles->size; ++j)
                visibility[(*triangles)[j]] = 3;
        } else {
            for (unsigned j = 0; j < triangles->size; ++j) {
                const unsigned short triangle = (*triangles)[j];
                if (visibility[triangle] == 0x7f)
                    visibility[triangle] = 0;
            }
        }
    }
    return true;
}
}   // namespace f4m_14251c400

// @f4 0x14251c570
// BSPathingLOSGrid::SetSeenTrianglesFromLOSMap   bspathinglosgridmap.cpp:316
namespace f4m_14251c580 {
// Reference count of an intrusively counted object.  src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* object;
};

// A dynamic array.  src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x14251f360 (for T = char)
    bool SetSize(uint32_t newSize);

    void Clear(bool freeMemory)
    {
        if (this->data) {
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// A navigation mesh.  src: RTTI
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(uint32_t flags);

    // src: PC_PDB_2019 0x1424b6fb0
    const BSTArray<uint16_t>* GetTrianglesForGridCell(uint32_t cellIndex) const;
};

// Identifies a navigation mesh.  src: PC_PDB_2019
class BSNavmeshInfo {
public:
    // src: PC_PDB_2019 0x14250edb0
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;

    uint32_t navmeshID;
};

// Line-of-sight values per navmesh triangle.  src: PC_PDB_2019
class BSPathingLOSMap {
public:
    // src: PC_PDB_2019 0x14251fde0
    char* GetArrayForNavMesh(uint32_t navmeshID);
};

// One cell of a line-of-sight grid.  src: RTTI
class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();

    // src: PC_PDB_2019 0x14251cbc0
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
    {
        char* losValues = losMap.object->GetArrayForNavMesh(navmeshInfo->navmeshID);
        if (!losValues) {
            return false;
        }
        BSTSmartPointer<BSNavmesh> navmesh;
        if (!navmeshInfo->GetNavMesh(navmesh)) {
            return false;
        }
        const BSTArray<uint16_t>* triangles = navmesh.object->GetTrianglesForGridCell(gridCellIndex);
        if (!triangles) {
            return false;
        }
        seenTriangles.Clear(false);
        seenTriangles.SetSize(triangles->size);
        allSeen = true;
        for (uint32_t i = 0; i < triangles->size; ++i) {
            seenTriangles[i] = losValues[(*triangles)[i]];
            if (seenTriangles[i] <= 0 || seenTriangles[i] >= 0x7F) {
                allSeen = false;
            }
        }
        if (allSeen) {
            seenTriangles.Clear(true);
        }
        return true;
    }

    bool allSeen;                  // 08
    BSTArray<char> seenTriangles;  // 10
    BSNavmeshInfo* navmeshInfo;    // 28
    uint32_t gridCellIndex;        // 30
};

// A grid of line-of-sight cells.  src: RTTI
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();

    // src: PC_PDB_2019 0x14251c580
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap);

    BSTArray<BSPathingLOSGridCell*> cells;  // 08
};

// src: PC_PDB_2019 0x14251c580
bool BSPathingLOSGrid::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
{
    for (uint32_t i = 0; i < cells.size; ++i) {
        cells[i]->SetSeenTrianglesFromLOSMap(losMap);
    }
    return true;
}
}   // namespace f4m_14251c580

// @f4 0x14251dff0
// BSPathingLOSGrid::~BSPathingLOSGrid   bspathinglosgridmap.h:266
namespace f4m_14251e000 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class BSPathingLOSGridCell
{
public:
    virtual ~BSPathingLOSGridCell();
};

class CellArray_14251e000 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~CellArray_14251e000() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSNavmeshInfo;

// src: PC_PDB_2019 0x14251e000
class BSPathingLOSGrid
{
public:
    virtual ~BSPathingLOSGrid();

    CellArray_14251e000 LOSGridCells;   // 0x08
    BSNavmeshInfo* pNavMeshInfo;        // 0x20
};

BSPathingLOSGrid::~BSPathingLOSGrid()
{
    for (uint32_t i = 0; i < LOSGridCells.size; i++)
    {
        BSPathingLOSGridCell* cell = ((BSPathingLOSGridCell**)LOSGridCells.data)[i];
        if (cell)
            delete cell;
    }
}
}   // namespace f4m_14251e000
