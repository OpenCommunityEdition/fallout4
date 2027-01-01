#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x142515130
// BSPrecomputedNavmeshInfoPathMap::PrecomputePaths   bsprecomputednavmeshinfopath.cpp:47
namespace f4m_142515140 {
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
};
class BSPathingLockData;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
struct HeapArrayFunctor {
  const void **table;
  BSTArrayHeapAllocator *allocator;
};
template <class T>
class PathArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  PathArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  void *operator new(size_t bytes) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 0, false);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  __forceinline void Resize(unsigned n) {

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (BSTArrayBase_SetAllocSize(this, &functor, capacity, size + n, sizeof(T))) {
      T *dst = static_cast<T *>(data) + size;
      for (unsigned i = 0; i < n; ++i, ++dst)
        new (dst) T();
      size += n;
    }
  }
  __forceinline void Add(T value) {
    unsigned cap = capacity;
    HeapArrayFunctor f = {DAT_142c4a948, this};
    unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                      cap, sizeof(T));
    f.table = DAT_142c496c8;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class BSScrapArrayAllocator {
public:
  void *heap;
  void *storage;
  unsigned capacity;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  T *Data() const { return static_cast<T *>(storage); }
  BSTArrayBase base;
  T const &operator[](unsigned i) const { return Data()[i]; }
};
class Door {
public:
  virtual ~Door();
  long refs;
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct BSScrapNavmeshInfoPath {
  BSScrapArray<const BSNavmeshInfo *> meshes;
  BSScrapArray<Door *> doors;
  BSScrapNavmeshInfoPath();
  __forceinline ~BSScrapNavmeshInfoPath() {
    if (doors.Data()) {
      Door **p = doors.Data();
      unsigned count = doors.base.size;
      if (count) {
        size_t remaining = count;
        do {
          Door *door = *p;
          if (door && !_InterlockedDecrement(&door->refs))
            delete door;
          ++p;
        } while (--remaining);
      }
      BSScrapArrayAllocator_Deallocate(&doors);
      doors.base.size = 0;
    }
    BSTArrayBase_dtor(&doors.base);
    if (meshes.Data()) {
      BSScrapArrayAllocator_Deallocate(&meshes);
      meshes.base.size = 0;
    }
    BSTArrayBase_dtor(&meshes.base);
  }
};
class BSNavmeshInfoSearch {
  unsigned __int64 searchState[71];

public:
  BSNavmeshInfoSearch();
  virtual ~BSNavmeshInfoSearch();
};
extern bool BSNavmeshInfoSearch_Pathfind(BSNavmeshInfoSearch *, BSPathingLockData *,
                          const NiPoint3 &, const BSNavmeshInfo *,
                          const NiPoint3 &, const BSNavmeshInfo *,
                          BSScrapNavmeshInfoPath &, int, bool);
extern bool BSTArray_CopyTo(void *, void *);
extern void BSTScatterTableKernel_NoOpFunctor(const BSNavmeshInfo *const &, const unsigned &);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt(void *, void *, unsigned,
                          const BSNavmeshInfo *const &, const unsigned &,
                          void *);
extern void BSTScatterTableBase_Rehash(void *);
struct IndexAllocator {
  void *allocator;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocatorState;
  struct Entry {
    const BSNavmeshInfo *key;
    unsigned value;
    Entry *next;
  } *entries;

  __forceinline void Clear() {
    Kernel::Entry *entry = entries;
    if (entry) {
      unsigned count = capacity;
      while (count--) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
          entry->next = 0;
        }
        ++entry;
      }
    } else
      capacity = 0;
    freeCount = capacity;
    lastFree = capacity;
  }
  __forceinline void SetAt(const BSNavmeshInfo *const &key,
                           const unsigned &value) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    unsigned slotHash = hash;
    struct NoOpPreviousValueFunctor {
    } previous;
    while (!BSTScatterTableKernel_SetAt(this, entries, slotHash, key, value, &previous))
      BSTScatterTableBase_Rehash(this);
  }
  unsigned Count() const { return capacity - freeCount; }
};
struct InfoIndex : IndexAllocator, Kernel {};
class BSPrecomputedNavmeshInfoPathMap {
public:
  typedef PathArray<const BSNavmeshInfo *> Path;
  PathArray<Path *> AllPaths;
  InfoIndex InfoToIndexMap;
  void PrecomputePaths(const BSScrapArray<const BSNavmeshInfo *> &);
};
// src: PC_PDB_2019 0x142515140
void BSPrecomputedNavmeshInfoPathMap::PrecomputePaths(
    const BSScrapArray<const BSNavmeshInfo *> &arInfos) {
  if (AllPaths.data)
    AllPaths.size = 0;
  AllPaths.Resize(arInfos.base.size * arInfos.base.size);
  InfoToIndexMap.Clear();
  for (unsigned iinfo = 0; iinfo < arInfos.base.size;) {
    unsigned index = iinfo;
    InfoToIndexMap.SetAt(arInfos[index], iinfo);
    iinfo = index + 1;
  }
  for (unsigned i = 0; i < arInfos.base.size; ++i) {
    const BSNavmeshInfo *start = arInfos[i];
    if (!start)
      continue;
    const NiPoint3 &startLocation = start->ApproxLocation;
    for (unsigned j = 0; j < arInfos.base.size; ++j) {
      const BSNavmeshInfo *goal = arInfos[j];
      if (!goal)
        continue;
      if (i == j) {
        Path *path = new Path();
        path->Add(start);
        AllPaths[i * InfoToIndexMap.Count() + j] = path;
      } else {
        BSNavmeshInfoSearch search;
        BSScrapNavmeshInfoPath tempPath;
        if (BSNavmeshInfoSearch_Pathfind(&search, 0, startLocation, start,
                          goal->ApproxLocation, goal, tempPath, 0, false)) {
          Path *path = new Path();
          BSTArray_CopyTo(&tempPath.meshes, path);
          AllPaths[i * InfoToIndexMap.Count() + j] = path;
        }
      }
    }
  }
}
}   // namespace f4m_142515140

// @f4 0x1425178f0
// BSPathingStream::Trait<BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator> *>::Read   bsprecomputednavmeshinfopath.cpp:263
namespace f4m_142517900 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x142517900 (function name, parameter names)
// src: PDB 1.10.155 (class, member and layout of the stand-in types)

class BSNavmeshInfo;
class BSPathingStreamRead;

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, operator[] and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPathingStream
{
    // src: PDB 1.10.155 (struct Trait, the inner array type's Read)
    template <class T>
    struct Trait;

    // src: PDB 1.10.155 (the inner array type's Trait: its Read)
    template <>
    struct Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator> >
    {
        static bool Read(BSPathingStreamRead& arStream, BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>& arVal);
    };

    // src: PC_PDB_2019 0x142517900
    template <>
    struct Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*>
    {
        static bool Read(BSPathingStreamRead& arStream, BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*& arVal);
    };
}

// src: PC_PDB_2019 0x142517900 (function name, parameter names)
bool BSPathingStream::Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*>::Read(
    BSPathingStreamRead& arStream, BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>*& arVal)
{
    arVal = new BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>;
    BSPathingStream::Trait<BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator> >::Read(arStream, *arVal);

    if (arVal->size == 0)
    {
        delete arVal;
        arVal = 0;
    }
    else
    {
        bool bValid = true;  // Q14: the valid flag in the loop's exit test, kept for the bytes (the PDB lists no such local; a break in the loop, or the index tested after it, makes the target DIFFER)
        for (unsigned int uiIndex = 0; bValid && uiIndex < arVal->size; ++uiIndex)
            bValid = (*arVal)[uiIndex] != 0;

        if (!bValid)
        {
            delete arVal;
            arVal = 0;
        }
    }
    return true;
}
}   // namespace f4m_142517900
