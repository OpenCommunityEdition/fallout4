#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstring>
#include "BSTArray.h"
#include <emmintrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include <cstdint>

// @f4 0x142809150
// BSPreCulledObjects::UpdateIDto3DMap   bspreculledobjects.cpp:184
namespace f4m_142809160 {
class NiAVObject
{
public:
    virtual void Dtor();
    virtual void DeleteThis();

    long m_uiRefCount; // 0x8
};

struct AlwaysMatchFunctor
{
    uint8_t unused;
};

extern unsigned char DAT_1438c7890;
extern unsigned char DAT_1438c78a8[];
extern void* DAT_1438c78c8;
extern unsigned char BSPreCulledObjects_MaxIDMapFileIndex;
extern BSSpinLock BSPreCulledObjects_IDMapLock;

void BSCRC32_GenerateCRC(uint32_t* crc, uint32_t data, uint32_t seed);
void BSTScatterTableBase_Rehash(void* table);
bool BSTScatterTableKernel_SetAt(void* table, void* pTable, uint32_t hash, uint32_t* key, NiAVObject** value, NiAVObject** prev);
bool BSTScatterTableKernel_ConditionalRemoveAt(void* table, void* pTable, uint32_t hash, uint32_t* key, AlwaysMatchFunctor* functor);
void BSPreCulledObjects_RemoveVisibilityCallBackForID(uint32_t id);

namespace BSPreCulledObjects
{
    // src: PC_PDB_2019 0x142809160
    void UpdateIDto3DMap(uint32_t auiID, NiAVObject* ap3D)
    {
        uint32_t id = auiID;

        if (DAT_1438c7890)
        {
            BSPreCulledObjects_IDMapLock.Lock();

            if (ap3D)
            {
                NiAVObject* spprev = 0;
                NiAVObject* aValue = ap3D;
                {
                    long incCount = _InterlockedIncrement(&ap3D->m_uiRefCount);
                    (void)incCount;

                    uint32_t auiHashValue;
                    BSCRC32_GenerateCRC(&auiHashValue, auiID, 0);
                    id = auiHashValue;
                    while (!BSTScatterTableKernel_SetAt(DAT_1438c78a8, DAT_1438c78c8, id, &auiID, &aValue, &spprev))
                    {
                        BSTScatterTableBase_Rehash(DAT_1438c78a8);
                    }

                    long decCount = _InterlockedDecrement(&ap3D->m_uiRefCount);
                    if (decCount == 0)
                    {
                        ap3D->DeleteThis();
                    }
                }

                uint8_t highByte = static_cast<uint8_t>(auiID >> 24);
                if (highByte != 0xFD)
                {
                    uint8_t current = BSPreCulledObjects_MaxIDMapFileIndex;
                    if (highByte > current)
                    {
                        current = highByte;
                    }
                    BSPreCulledObjects_MaxIDMapFileIndex = current;
                }

                if (spprev)
                {
                    long prevCount = _InterlockedDecrement(&spprev->m_uiRefCount);
                    if (prevCount == 0)
                    {
                        spprev->DeleteThis();
                    }
                }
            }
            else
            {
                uint32_t auiHashValue;
                BSCRC32_GenerateCRC(&auiHashValue, id, 0);
                AlwaysMatchFunctor arFunctor;
                BSTScatterTableKernel_ConditionalRemoveAt(DAT_1438c78a8, DAT_1438c78c8, auiHashValue, &auiID, &arFunctor);
                BSPreCulledObjects_RemoveVisibilityCallBackForID(id);
            }

            BSPreCulledObjects_IDMapLock.Unlock();
        }
    }
}
}   // namespace f4m_142809160

// @f4 0x142809300
// BSPreCulledObjects::AddVisibilityCallBackForID   bspreculledobjects.cpp:225
namespace f4m_142809310 {
// 16-byte value stored in the table (copied as two qwords by the insert).
struct Value_142809310
{
    void* object;
    void* extra;
};

extern bool DAT_1438c7890;          // table initialized
extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;    // table lock
extern char DAT_1438c78d8;          // scatter table
extern void* DAT_1438c78f8;         // scatter table entries

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed) throw();  // hash
// Tries to insert (key, value); false means the table must grow first. The last argument is not used by it.
bool BSTScatterTableKernel_SetAt_2(void* table, void* entries, uint32_t hash, const uint32_t* key,
                   const Value_142809310* value, bool* inserted) throw();
void BSTScatterTableBase_Rehash_2(void* table) throw();                              // grow

// Holds the spin lock for its scope.
struct BSAutoLock_142809310
{
    explicit BSAutoLock_142809310(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_142809310() throw()
    {
        uint32_t expected = lock->lockCount;
        uint32_t count = expected - 1;
        if (count == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    BSSpinLock* lock;
};

void BSPreCulledObjects_AddVisibilityCallBackForID(uint32_t id, const Value_142809310* value)
{
    uint32_t key = id;
    if (DAT_1438c7890) {
        BSAutoLock_142809310 guard(&BSPreCulledObjects_CallbackMapsLock);
        if (value->object) {
            uint32_t hashValue;
            BSCRC32_GenerateCRC(&hashValue, key, 0);
            uint32_t hash = hashValue;
            bool inserted;
            bool done = BSTScatterTableKernel_SetAt_2(&DAT_1438c78d8, DAT_1438c78f8, hash, &id, value, &inserted);
            while (!done) {
                BSTScatterTableBase_Rehash_2(&DAT_1438c78d8);
                done = BSTScatterTableKernel_SetAt_2(&DAT_1438c78d8, DAT_1438c78f8, hash, &id, value, &inserted);
            }
        }
    }
}
}   // namespace f4m_142809310

// @f4 0x142809400
// BSPreCulledObjects::ChangeVisibilityCallBackID   bspreculledobjects.cpp:238
namespace f4m_142809410 {
struct VisibilityCallback {
  void (*function)(void *, bool);
  void *context;
  VisibilityCallback &operator=(const VisibilityCallback &rhs) {
    if (&rhs != this) {
      function = rhs.function;
      context = rhs.context;
    }
    return *this;
  }
};
struct CallbackEntry {
  unsigned key;
  VisibilityCallback value;
  CallbackEntry *next;
};
struct NoOpPreviousValueFunctor {};
extern void BSCRC32_GenerateCRC(unsigned &crc, unsigned key, unsigned initial);
inline unsigned HashID(const unsigned &key) {
  unsigned crc;
  BSCRC32_GenerateCRC(crc, key, 0);
  return crc;
}
struct CallbackTable {
  unsigned metadata;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIndex;
  CallbackEntry *sentinel;
  void *allocator;
  CallbackEntry *entries;

  bool BSTScatterTableKernel_SetAt_2(CallbackEntry *, unsigned, const unsigned &,
                     const VisibilityCallback &, NoOpPreviousValueFunctor &);
  void BSTScatterTableBase_Rehash_2();
  CallbackEntry *Find(const unsigned &key) const {
    unsigned hash = HashID(key);
    CallbackEntry *found = 0;
    if (entries) {
      CallbackEntry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool Get(const unsigned &key, VisibilityCallback &value) const {
    CallbackEntry *entry = Find(key);
    bool found = entry != 0;
    if (found)
      value = entry->value;
    return found;
  }
  void Set(const unsigned &key, const VisibilityCallback &value,
           unsigned hash) {
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_2(entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash_2();
  }
};
extern bool DAT_1438c7890;
extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;
extern CallbackTable DAT_1438c78d8;

namespace BSPreCulledObjects {
// src: PC_PDB_2019 0x142809410
void ChangeVisibilityCallBackID(unsigned auiOldID, unsigned auiNewID) {
  unsigned storedID = auiNewID;
  if (DAT_1438c7890) {
    BSPreCulledObjects_CallbackMapsLock.Lock();
    VisibilityCallback callback;
    if (DAT_1438c78d8.Get(auiOldID, callback)) {
      {
        unsigned hash = HashID(auiOldID);
        if (DAT_1438c78d8.entries) {
          CallbackEntry *entry =
              DAT_1438c78d8.entries + (hash & (DAT_1438c78d8.capacity - 1));
          if (entry->next) {
            CallbackEntry *prev = 0;
            do {
              if (entry->key == auiOldID) {
                CallbackEntry *next = entry->next;
                if (next == DAT_1438c78d8.sentinel) {
                  if (prev)
                    prev->next = DAT_1438c78d8.sentinel;
                  entry->next = 0;
                } else {
                  entry->next = 0;
                  memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                  next->next = 0;
                }
                ++DAT_1438c78d8.freeCount;
                break;
              }
              prev = entry;
              entry = entry->next;
            } while (entry != DAT_1438c78d8.sentinel);
          }
        }
      }
      DAT_1438c78d8.Set(auiNewID, callback, HashID(storedID));
    }
    BSPreCulledObjects_CallbackMapsLock.Unlock();
  }
}
} // namespace BSPreCulledObjects
}   // namespace f4m_142809410

// @f4 0x142809620
// BSPreCulledObjects::RemoveVisibilityCallBackForID   bspreculledobjects.cpp:210
namespace f4m_142809630 {
struct RendererValue {
    void* descriptor;
    void* resource;
};
struct ScatterEntry {
    unsigned key;
    RendererValue value;
    ScatterEntry* next;
};

extern unsigned BSPreCulledObjects_CallbackMapsLock;
extern unsigned DAT_1467222f4;
extern unsigned DAT_1438c78dc, DAT_1438c78e0;
extern ScatterEntry* DAT_1438c78e8;
extern ScatterEntry* DAT_1438c78f8;

void BSSpinLock_Lock(void*, const char*) throw();
void BSCRC32_GenerateCRC(unsigned*, unsigned, unsigned) throw();

void BSPreCulledObjects_RemoveVisibilityCallBackForID(unsigned key)
{
    BSSpinLock_Lock(&BSPreCulledObjects_CallbackMapsLock, 0);
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    ScatterEntry* storage = DAT_1438c78f8;
    if (storage) {
        ScatterEntry* entry = storage + ((DAT_1438c78dc - 1) & hash);
        if (entry->next) {
            ScatterEntry* previous = 0;
            do {
                if (entry->key == key) {
                    ScatterEntry* following = entry->next;
                    if (following == DAT_1438c78e8) {
                        if (previous)
                            previous->next = DAT_1438c78e8;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
                        following->next = 0;
                    }
                    ++DAT_1438c78e0;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != DAT_1438c78e8);
        }
    }
    unsigned expected = DAT_1467222f4;
    unsigned count = expected - 1;
    if (count == 0) {
        BSPreCulledObjects_CallbackMapsLock = count;
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(&DAT_1467222f4), count, expected);
    } else {
        _InterlockedDecrement(reinterpret_cast<long*>(&DAT_1467222f4));
    }
}
}   // namespace f4m_142809630

// @f4 0x142809810
// BSPreCulledObjects::RemoveVisibilityCallBackForObj   bspreculledobjects.cpp:216
namespace f4m_142809820 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);

struct Entry142809820 {
    void* key;
    uint8_t unk8[0x10];
    Entry142809820* next;
};

extern BSSpinLock BSPreCulledObjects_CallbackMapsLock;
extern uint32_t DAT_1438c790c;
extern uint32_t DAT_1438c7910;
extern Entry142809820* DAT_1438c7918;
extern Entry142809820* DAT_1438c7928;

extern void BSCRC32_GenerateCRC_2(uint32_t* out, void* key, uint32_t seed);

void BSPreCulledObjects_RemoveVisibilityCallBackForObj(void* key) {
    BSPreCulledObjects_CallbackMapsLock.Lock();
    uint32_t h;
    BSCRC32_GenerateCRC_2(&h, key, 0);
    Entry142809820* table = DAT_1438c7928;
    if (table) {
        Entry142809820* e = &table[h & (DAT_1438c790c - 1)];
        if (e->next) {
            Entry142809820* sent = DAT_1438c7918;
            Entry142809820* prev = 0;
            do {
                if (e->key == key) {
                    Entry142809820* nxt = e->next;
                    if (nxt == sent) {
                        if (prev) {
                            prev->next = sent;
                        }
                        e->next = 0;
                    } else {
                        e->next = 0;
                        memcpy_s(e, 0x20, nxt, 0x20);
                        nxt->next = 0;
                    }
                    ++DAT_1438c7910;
                    break;
                }
                prev = e;
                e = e->next;
            } while (e != sent);
        }
    }
    BSPreCulledObjects_CallbackMapsLock.Unlock();
}
}   // namespace f4m_142809820

// @f4 0x142809900
// BSPreCulledObjects::BeginFrame   bspreculledobjects.cpp:266
namespace f4m_142809910 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_142809910;
struct Object2_142809910;
struct Object3_142809910;
struct Object4_142809910;

struct Object_142809910
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2_142809910
{
    void* m0; // +0x0
};

struct Object3_142809910
{
    void* m0; // +0x0
};

struct Object4_142809910
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
extern void* BSPreCulledObjects_pPreCulledDynamicObjectsA;
extern void* BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
Object_142809910* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTObjectArenaScrapAllocBase_ctor(Object_142809910*);

namespace BSPreCulledObjects
{
// src: PC_PDB_2019 0x142809910
void BeginFrame()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object_142809910* result2 = (Object_142809910*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x40, 0, 0));
    if (result2 != 0)
    {
        BSTObjectArenaScrapAllocBase_ctor(result2);
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        Object2_142809910* sub = (Object2_142809910*)&result2->m8;
        sub->m0 = 0;
        result2->m10 = sub;
        result2->m30 = 0;
        result2->m38 = 0;
        BSPreCulledObjects_pPreCulledDynamicObjectsA = result2;
    }
    else
    {
        BSPreCulledObjects_pPreCulledDynamicObjectsA = 0;
    }
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object_142809910* result5 = (Object_142809910*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x40, 0, 0));
    if (result5 != 0)
    {
        BSTObjectArenaScrapAllocBase_ctor(result5);
        result5->m18 = 0;
        result5->m10 = &result5->m8;
        result5->m20 = 0;
        result5->m28 = 0;
        Object3_142809910* sub2 = (Object3_142809910*)&result5->m8;
        sub2->m0 = 0;
        result5->m30 = 0;
        result5->m38 = 0;
        BSPreCulledObjects_pPreCulledDynamicShadowObjectsA = result5;
    }
    else
    {
        BSPreCulledObjects_pPreCulledDynamicShadowObjectsA = 0;
    }
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object_142809910* result8 = (Object_142809910*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x40, 0, 0));
    if (result8 != 0)
    {
        BSTObjectArenaScrapAllocBase_ctor(result8);
        result8->m18 = 0;
        result8->m10 = &result8->m8;
        result8->m20 = 0;
        result8->m28 = 0;
        Object4_142809910* sub3 = (Object4_142809910*)&result8->m8;
        sub3->m0 = 0;
        result8->m30 = 0;
        result8->m38 = 0;
        BSPreCulledObjects_pPreCulledDynamicRainObjectsA = result8;
        return;
    }
    BSPreCulledObjects_pPreCulledDynamicRainObjectsA = 0;
}
}
}   // namespace f4m_142809910

// @f4 0x142809a80
// BSPreCulledObjects::EndFrame   bspreculledobjects.cpp:274
namespace f4m_142809a90 {
void BSPreCulledObjects_ClearPreCulledData(int);

void BSPreCulledObjects_EndFrame()
{
    BSPreCulledObjects_ClearPreCulledData(0);
}
}   // namespace f4m_142809a90

// @f4 0x142809a90
// BSPreCulledObjects::AddPreCulledID   bspreculledobjects.cpp:298
namespace f4m_142809aa0 {
extern void* DAT_142c4a948;
extern uint8_t DAT_1438c7890;
extern uint32_t* BSPreCulledObjects_PreCulledIDA;
extern uint32_t DAT_1467222b0;
extern uint8_t DAT_1467222b8;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor_142809aa0 {
    void* m_o0;
    void* m_o8;
};

void __fastcall BSPreCulledObjects_AddPreCulledID(uint32_t val) {
    if (DAT_1438c7890 != 0) {
        Functor_142809aa0 functor;
        functor.m_o0 = &DAT_142c4a948;
        functor.m_o8 = &BSPreCulledObjects_PreCulledIDA;
        uint32_t idx = BSTArrayBase_AddUninitialized(&DAT_1467222b8, &functor, DAT_1467222b0, 4);
        if (idx != 0xFFFFFFFF) {
            uint32_t* pDst = BSPreCulledObjects_PreCulledIDA + idx;
            if (pDst) {
                *pDst = val;
            }
        }
    }
}
}   // namespace f4m_142809aa0

// @f4 0x142809b00
// BSPreCulledObjects::ClearPreCulledData   bspreculledobjects.cpp:281
namespace f4m_142809b10 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint64_t BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
extern uint64_t BSPreCulledObjects_pPreCulledDynamicObjectsA;
extern uint64_t BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
extern uint64_t BSPreCulledObjects_PreCulledIDA;
extern uint32_t DAT_1467222b8;
extern uint64_t BSPreCulledObjects_PreCulledShadowIDA;
extern uint32_t DAT_1467222d0;
extern uint64_t BSPreCulledObjects_PreCulledRainIDA;
extern uint32_t DAT_1467222e8;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTObjectArena_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSPreCulledObjects_ClearPreCulledData(char argument1)

{
  int64_t value1;
  
  if (BSPreCulledObjects_PreCulledIDA != 0) {
    if (argument1 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(&BSPreCulledObjects_PreCulledIDA)));
    }
    DAT_1467222b8 = 0;
  }
  value1 = BSPreCulledObjects_pPreCulledDynamicObjectsA;
  if (BSPreCulledObjects_pPreCulledDynamicObjectsA != 0) {
    BSTObjectArena_dtor((uint64_t)(BSPreCulledObjects_pPreCulledDynamicObjectsA));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  BSPreCulledObjects_pPreCulledDynamicObjectsA = 0;
  if (BSPreCulledObjects_PreCulledShadowIDA != 0) {
    if (argument1 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(&BSPreCulledObjects_PreCulledShadowIDA)));
    }
    DAT_1467222d0 = 0;
  }
  value1 = BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
  if (BSPreCulledObjects_pPreCulledDynamicShadowObjectsA != 0) {
    BSTObjectArena_dtor((uint64_t)(BSPreCulledObjects_pPreCulledDynamicShadowObjectsA));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  BSPreCulledObjects_pPreCulledDynamicShadowObjectsA = 0;
  if (BSPreCulledObjects_PreCulledRainIDA != 0) {
    if (argument1 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(&BSPreCulledObjects_PreCulledRainIDA)));
    }
    DAT_1467222e8 = 0;
  }
  value1 = BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
  if (BSPreCulledObjects_pPreCulledDynamicRainObjectsA != 0) {
    BSTObjectArena_dtor((uint64_t)(BSPreCulledObjects_pPreCulledDynamicRainObjectsA));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  BSPreCulledObjects_pPreCulledDynamicRainObjectsA = 0;
  return;
}
}   // namespace f4m_142809b10

// @f4 0x142809c70
// BSPreCulledObjects::QPreCulledIDs   bspreculledobjects.cpp:309
namespace f4m_142809c80 {
extern char BSPreCulledObjects_PreCulledIDA;

class BGSProcedureRangeExecState
{
public:
    const void* BSPreCulledObjects_QPreCulledIDs() const;
};

const void* BGSProcedureRangeExecState::BSPreCulledObjects_QPreCulledIDs() const
{
    return &BSPreCulledObjects_PreCulledIDA;
}
}   // namespace f4m_142809c80

// @f4 0x142809c80
// BSPreCulledObjects::QPreCulledObjects   bspreculledobjects.cpp:316
namespace f4m_142809c90 {
// A global singleton pointer.
extern void* BSPreCulledObjects_pPreCulledDynamicObjectsA;

// Returns the singleton stored at BSPreCulledObjects_pPreCulledDynamicObjectsA.
void* BSPreCulledObjects_QPreCulledObjects()
{
    return BSPreCulledObjects_pPreCulledDynamicObjectsA;
}
}   // namespace f4m_142809c90

// @f4 0x142809c90
// BSPreCulledObjects::QPreCulledShadowIDs   bspreculledobjects.cpp:323
namespace f4m_142809ca0 {
extern char BSPreCulledObjects_PreCulledShadowIDA;

class BGSProcedureRangeExecState
{
public:
    const void* BSPreCulledObjects_QPreCulledShadowIDs() const;
};

const void* BGSProcedureRangeExecState::BSPreCulledObjects_QPreCulledShadowIDs() const
{
    return &BSPreCulledObjects_PreCulledShadowIDA;
}
}   // namespace f4m_142809ca0

// @f4 0x142809ca0
// BSPreCulledObjects::QPreCulledShadowObjects   bspreculledobjects.cpp:330
namespace f4m_142809cb0 {
extern void* BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;

void* BSPreCulledObjects_QPreCulledShadowObjects()
{
    return BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
}
}   // namespace f4m_142809cb0

// @f4 0x142809cb0
// BSPreCulledObjects::QPreCulledRainIDs   bspreculledobjects.cpp:337
namespace f4m_142809cc0 {
extern char BSPreCulledObjects_PreCulledRainIDA;

class BGSProcedureRangeExecState
{
public:
    const void* BSPreCulledObjects_QPreCulledRainIDs() const;
};

const void* BGSProcedureRangeExecState::BSPreCulledObjects_QPreCulledRainIDs() const
{
    return &BSPreCulledObjects_PreCulledRainIDA;
}
}   // namespace f4m_142809cc0

// @f4 0x142809cc0
// BSPreCulledObjects::QPreCulledRainObjects   bspreculledobjects.cpp:344
namespace f4m_142809cd0 {
extern void* BSPreCulledObjects_pPreCulledDynamicRainObjectsA;

void* BSPreCulledObjects_QPreCulledRainObjects()
{
    return BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
}
}   // namespace f4m_142809cd0

// @f4 0x142809cd0
// BSPreCulledObjects::TrackVisibility   bspreculledobjects.cpp:87
namespace f4m_142809ce0 {
extern unsigned char DAT_1438c790c[];
extern unsigned char DAT_1438c7918[];
extern unsigned char DAT_1438c7928[];
extern unsigned char DAT_1438c7968[];
extern unsigned char DAT_1438c7988[];
extern unsigned char BSPreCulledObjects_CallbackMapsLock[];
extern unsigned char DAT_1467222f4[];
void BSSpinLock_Lock(__int64, int);
void BSCRC32_GenerateCRC_2(__int64, __int64, int);
unsigned char BSTScatterTableKernel_SetAt_3(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_3(__int64);

void BSPreCulledObjects_TrackVisibility(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    unsigned int v1004;
    __int64 v1018;
    unsigned int v1019;
    __int64 v1020;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    int v_lh2;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1043;
    __int64 v1044;
    unsigned int v1058;
    int v_lh3;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    unsigned int v1064;
    unsigned char v1069;
    __int64 v1078;
    __int64 v1092;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1097;
    unsigned char v1102;
    unsigned int v1111;
    unsigned int v1112;
    char v_lh1;
    __int64 t31;
    int v_w_rax;
    __int64 t35;
    int t37;
    v1002 = (__int64)((__int64)(a0));
    v1003 = (__int64)((__int64)BSPreCulledObjects_CallbackMapsLock);
    v1004 = (unsigned int)((unsigned int)0);
    BSSpinLock_Lock((__int64)(v1003), (int)((int)(v1004)));
    v1018 = (__int64)((__int64)&v_lh2);
    v1019 = (unsigned int)((unsigned int)0);
    v1020 = (__int64)(v1002);
    BSCRC32_GenerateCRC_2((__int64)(v1018), (__int64)(v1020), (int)((int)(v1019)));
    v1034 = (__int64)((__int64)(*(__int64*)DAT_1438c7928));
    if (v1034 != (__int64)0) {
        v1035 = (unsigned int)((int)(*(int*)DAT_1438c790c));
        v1036 = (unsigned int)(v_lh2);
        v1037 = (unsigned int)(v1035 - (unsigned int)1);
        v1038 = (__int64)(v1037 & v1036);
        v1039 = (__int64)(v1038 << (unsigned char)5);
        v1040 = (__int64)(v1039 + v1034);
        if (v1040 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1040) + 24) != (__int64)0) {
                v1041 = (__int64)((__int64)(*(__int64*)DAT_1438c7918));
                L142809d50:;
                if ((__int64)*(__int64*)((char*)(v1040)) != v1002) {
                    v1040 = (__int64)(*(__int64*)((char*)(v1040) + 24));
                    if (v1040 == (__int64)0) goto L142809df2;
                    if (v1040 != v1041) goto L142809d50;
                    goto L142809df2;
                }
                v1042 = (__int64)((__int64)&v_lh3);
                v1043 = (unsigned int)((unsigned int)0);
                v1044 = (__int64)(v1002);
                BSCRC32_GenerateCRC_2((__int64)(v1042), (__int64)(v1044), (int)((int)(v1043)));
                v1058 = (unsigned int)(v_lh3);
                v1059 = (__int64)((__int64)(*(__int64*)DAT_1438c7988));
                v1060 = (__int64)((__int64)&v_lh1);
                v1061 = (__int64)((__int64)&a0);
                v1062 = (__int64)((__int64)DAT_1438c7968);
                v1063 = (__int64)((__int64)&a0);
                v1064 = (unsigned int)(v1058);
                v1069 = (unsigned char)BSTScatterTableKernel_SetAt_3((__int64)(v1062), (__int64)(v1059), (int)((int)(v1064)), (__int64)(v1061), (__int64)(v1063), (__int64)(v1060));
                if (v1069 == (unsigned char)0) {
                    do {
                        v1078 = (__int64)((__int64)DAT_1438c7968);
                        BSTScatterTableBase_Rehash_3((__int64)(v1078));
                        v1092 = (__int64)((__int64)(*(__int64*)DAT_1438c7988));
                        v1093 = (__int64)((__int64)&v_lh1);
                        v1094 = (__int64)((__int64)&a0);
                        v1095 = (__int64)((__int64)&a0);
                        v1096 = (__int64)((__int64)DAT_1438c7968);
                        v1097 = (unsigned int)(v1058);
                        v1102 = (unsigned char)BSTScatterTableKernel_SetAt_3((__int64)(v1096), (__int64)(v1092), (int)((int)(v1097)), (__int64)(v1095), (__int64)(v1094), (__int64)(v1093));
                    } while (v1102 == (unsigned char)0);
                }
            }
        }
    }
    L142809df2:;
    v1111 = (unsigned int)((int)(*(int*)DAT_1467222f4));
    v1112 = (unsigned int)(v1111 + (unsigned int)(-1));
    if (v1112 == (unsigned int)0) {
        *(int*)BSPreCulledObjects_CallbackMapsLock = (int)(v1112);
        _mm_mfence();
        t31 = (__int64)((__int64)DAT_1467222f4);
        v_w_rax = (int)_InterlockedCompareExchange((long*)(t31), (long)((int)(v1112)), (long)((int)(v1111)));
        (int)((int)(v1111)); return;
    }
    t35 = (__int64)((__int64)DAT_1467222f4);
    t37 = (int)_InterlockedDecrement((long*)(t35));
    (int)((int)(v1111));
}
}   // namespace f4m_142809ce0

// @f4 0x142809e20
// BSPreCulledObjects::QEnabled   bspreculledobjects.cpp:143
namespace f4m_142809e30 {
extern uint8_t DAT_1438c7890;
extern uint8_t BSPreCulledObjects_bWantEnabled;
extern uint8_t BSPreCulledObjects_bTempDisabled;

bool BSPreCulledObjects_QEnabled()
{
    if (BSPreCulledObjects_bWantEnabled != 0) {
        if (DAT_1438c7890 != 0) {
            if (BSPreCulledObjects_bTempDisabled == 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_142809e30

// @f4 0x142809e50
// BSPreCulledObjects::QWantEnabled   bspreculledobjects.cpp:150
namespace f4m_142809e60 {
extern uint8_t BSPreCulledObjects_bWantEnabled;

uint32_t BSPreCulledObjects_QWantEnabled()
{
    return BSPreCulledObjects_bWantEnabled;
}
}   // namespace f4m_142809e60

// @f4 0x142809e60
// BSPreCulledObjects::SetWantEnabled   bspreculledobjects.cpp:157
namespace f4m_142809e70 {
extern bool BSPreCulledObjects_bWantEnabled;
extern bool DAT_1438c7890;
extern bool BSPreCulledObjects_bTempDisabled;
void BSPreCulledObjects_TriggerAllVisibilityCallbacks();

void BSPreCulledObjects_SetWantEnabled(bool enabled)
{
    BSPreCulledObjects_bWantEnabled = enabled;
    if (!enabled || !DAT_1438c7890 || BSPreCulledObjects_bTempDisabled)
    {
        BSPreCulledObjects_TriggerAllVisibilityCallbacks();
    }
}
}   // namespace f4m_142809e70

// @f4 0x142809e90
// BSPreCulledObjects::QTempDisabled   bspreculledobjects.cpp:166
namespace f4m_142809ea0 {
extern uint8_t BSPreCulledObjects_bTempDisabled;

uint32_t BSPreCulledObjects_QTempDisabled()
{
    return BSPreCulledObjects_bTempDisabled;
}
}   // namespace f4m_142809ea0

// @f4 0x142809ea0
// BSPreCulledObjects::SetTempDisabled   bspreculledobjects.cpp:174
namespace f4m_142809eb0 {
extern uint8_t BSPreCulledObjects_bWantEnabled;
extern uint8_t BSPreCulledObjects_bTempDisabled;
extern uint8_t DAT_1438c7890;

void BSPreCulledObjects_TriggerAllVisibilityCallbacks(void);

void BSPreCulledObjects_SetTempDisabled(uint8_t enable, uint8_t forceUpdate)
{
    bool wasEnabled = BSPreCulledObjects_bWantEnabled != 0;
    BSPreCulledObjects_bTempDisabled = enable;
    if (wasEnabled && DAT_1438c7890 != 0) {
        if (enable == 0) {
            return;
        }
    }
    if (forceUpdate != 0) {
        BSPreCulledObjects_TriggerAllVisibilityCallbacks();
    }
}
}   // namespace f4m_142809eb0

// @f4 0x142809ed0
// BSPreCulledObjects::AddToCullingGroup   bspreculledobjects.cpp:352
namespace f4m_142809ee0 {
struct NiBound {
  float x, y, z, radius;
};
struct NiAVObject {
  char sceneState[0xb0];
  NiBound worldBound;
  char properties[0x48];
  union {
    unsigned __int64 flags;
    unsigned char flagBytes[8];
  };
  bool visible() const { return ((flags >> 40) & 1) == 0; }
};
class BSCullingGroup;
void BSPreCulledObjects_TrackVisibility_2(unsigned);
void BSPreCulledObjects_CallVisibilityCallbacks();
extern NiAVObject *BSPreCulledObjects_Get3DForID(unsigned);
extern void BSCullingGroup_Add(BSCullingGroup *, NiAVObject *, const NiBound &,
                          unsigned);
extern unsigned char BSPreCulledObjects_MaxIDMapFileIndex;
extern BSSpinLock BSPreCulledObjects_IDMapLock;

struct CullEntry {
  NiAVObject *object;
  unsigned flags;
};
struct CullPage {
  CullEntry entries[512];
  CullPage *next;
  CullEntry *end() { return entries + 512; }
};
struct CullIterator {
  CullEntry *entry;
  CullPage *page;
  CullIterator(const CullIterator &it) : entry(it.entry), page(it.page) {}
  CullIterator(CullEntry *e, CullPage *p) : entry(e), page(p) {}
  void advance() {
    if (++entry >= page->end()) {
      page = page->next;
      if (page)
        entry = page->entries;
    }
  }
};
struct CullQueue {
  void *heap;
  CullPage *head, **link, *tail, *spare;
  CullEntry *back, *front;
  CullIterator end() const {
    CullEntry *e = back;
    if (tail && e >= tail->end() && tail->next)
      e = tail->next->entries;
    return CullIterator(e, 0);
  }
  CullIterator begin() const {
    return front == back ? end() : CullIterator(head ? front : 0, head);
  }
};
extern CullQueue *BSPreCulledObjects_pPreCulledDynamicObjectsA;
struct IDIterator {
  unsigned *ptr;
  IDIterator(unsigned *p) : ptr(p) {}
  unsigned &operator*() const { return *ptr; }
  IDIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const IDIterator &other) const { return ptr != other.ptr; }
};
struct IDRange {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  bool empty() const { return count.size == 0; }
  IDIterator begin() const {
    return empty() ? 0 : static_cast<unsigned *>(storage.data);
  }
  IDIterator end() const {
    unsigned *p = 0;
    if (!empty())
      p = static_cast<unsigned *>(storage.data) + count.size;
    return p;
  }
};
extern IDRange BSPreCulledObjects_PreCulledIDA;
namespace BSPreCulledObjects {
// src: PC_PDB_2019 0x142809ee0
void AddToCullingGroup(BSCullingGroup &arCullingGroup,
                       BSCullingGroup &arNonShadowCullingGroup) {
  BSPreCulledObjects_IDMapLock.Lock();
  const IDRange &ids = BSPreCulledObjects_PreCulledIDA;
  for (auto &&it = ids.begin(), &&end = ids.end(); it != end; ++it) {
    unsigned id = *it;
    unsigned group = id >> 24;
    if (!group || group == 0xfd) {
      NiAVObject *object = BSPreCulledObjects_Get3DForID(id);
      if (object && !(object->flagBytes[0] & 1)) {
        if (object->visible())
          BSCullingGroup_Add(&arCullingGroup, object, object->worldBound, 0);
        else
          BSCullingGroup_Add(&arNonShadowCullingGroup, object, object->worldBound,
                        0);
        BSPreCulledObjects_TrackVisibility_2(id);
      }
    } else {
      for (unsigned i = 1; i <= BSPreCulledObjects_MaxIDMapFileIndex; ++i) {
        if (i != 0xfd) {
          id = (id & 0xffffff) | (i << 24);
          NiAVObject *object = BSPreCulledObjects_Get3DForID(id);
          if (object && !(object->flagBytes[0] & 1)) {
            if (object->visible())
              BSCullingGroup_Add(&arCullingGroup, object, object->worldBound, 0);
            else
              BSCullingGroup_Add(&arNonShadowCullingGroup, object,
                            object->worldBound, 0);
            BSPreCulledObjects_TrackVisibility_2(id);
          }
        }
      }
    }
  }
  BSPreCulledObjects_IDMapLock.Unlock();
  CullQueue *queue = BSPreCulledObjects_pPreCulledDynamicObjectsA;
  if (queue) {
    CullIterator cursor = queue->begin(), stop = queue->end();
    for (; cursor.entry != stop.entry; cursor.advance()) {
      CullEntry &item = *cursor.entry;
      if (item.object->visible())
        BSCullingGroup_Add(&arCullingGroup, item.object, item.object->worldBound,
                      item.flags);
      else
        BSCullingGroup_Add(&arNonShadowCullingGroup, item.object,
                      item.object->worldBound, item.flags);
    }
  }
  BSPreCulledObjects_CallVisibilityCallbacks();
}
} // namespace BSPreCulledObjects
}   // namespace f4m_142809ee0

// @f4 0x14280a150
// BSPreCulledObjects::AddToShadowCullingGroup   bspreculledobjects.cpp:416
namespace f4m_14280a160 {
struct NiBound {
  float x, y, z, radius;
};
struct NiAVObject {
  char sceneState[0xb0];
  NiBound worldBound;
  char properties[0x48];
  union {
    unsigned __int64 flags;
    unsigned char flagBytes[8];
  };
  bool visible() const { return ((flags >> 40) & 1) == 0; }
};
struct CullManager;
extern NiAVObject *BSPreCulledObjects_Get3DForID(unsigned);
extern void BSCullingGroup_Add(CullManager *, NiAVObject *, const NiBound &,
                          unsigned);
extern unsigned char BSPreCulledObjects_MaxIDMapFileIndex;
extern BSSpinLock BSPreCulledObjects_IDMapLock;
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);

static void queueObject(CullManager *manager, unsigned id) {
  NiAVObject *object = BSPreCulledObjects_Get3DForID(id);
  if (object && !(object->flagBytes[0] & 1) && object->visible())
    BSCullingGroup_Add(manager, object, object->worldBound, 0);
}
struct CullEntry {
  NiAVObject *object;
  unsigned flags;
};
struct CullPage {
  CullEntry entries[512];
  CullPage *next;
  CullEntry *end() { return entries + 512; }
};
struct CullIterator {
  CullEntry *entry;
  CullPage *page;
  CullIterator(const CullIterator &it) : entry(it.entry), page(it.page) {}
  CullIterator(CullEntry *e, CullPage *p) : entry(e), page(p) {}
  void advance() {
    if (++entry >= page->end()) {
      page = page->next;
      if (page)
        entry = page->entries;
    }
  }
};
struct CullQueue {
  void *heap;
  CullPage *head, **link, *tail, *spare;
  CullEntry *back, *front;
  CullIterator end() const {
    CullEntry *e = back;
    if (tail && e >= tail->end() && tail->next)
      e = tail->next->entries;
    return CullIterator(e, 0);
  }
  CullIterator begin() const {
    return front == back ? end() : CullIterator(head ? front : 0, head);
  }
};
extern CullQueue *BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
struct IDIterator {
  unsigned *ptr;
  IDIterator(unsigned *p) : ptr(p) {}
  unsigned &operator*() const { return *ptr; }
  IDIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const IDIterator &other) const { return ptr != other.ptr; }
};
struct IDRange {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  bool empty() const { return count.size == 0; }
  IDIterator begin() const {
    return empty() ? 0 : static_cast<unsigned *>(storage.data);
  }
  IDIterator end() const {
    unsigned *p = 0;
    if (!empty())
      p = static_cast<unsigned *>(storage.data) + count.size;
    return p;
  }
};
extern IDRange BSPreCulledObjects_PreCulledShadowIDA;
void BSPreCulledObjects_AddToShadowCullingGroup(CullManager *manager) {
  BSSpinLock_Lock(&BSPreCulledObjects_IDMapLock, 0);
  const IDRange &ids = BSPreCulledObjects_PreCulledShadowIDA;
  for (auto &&it = ids.begin(), &&end = ids.end(); it != end; ++it) {
    unsigned id = *it;
    unsigned group = id >> 24;
    if (!group || group == 0xfd) {
      queueObject(manager, id);
    } else {
      for (unsigned i = 1; i <= BSPreCulledObjects_MaxIDMapFileIndex; ++i) {
        if (i != 0xfd) {
          id = (id & 0xffffff) | (i << 24);
          queueObject(manager, id);
        }
      }
    }
  }
  long *count = (long*)&BSPreCulledObjects_IDMapLock.lockCount;
  long previous = *count;
  if (previous - 1 == 0) {
    BSPreCulledObjects_IDMapLock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else
    _InterlockedDecrement(count);
  CullQueue *queue = BSPreCulledObjects_pPreCulledDynamicShadowObjectsA;
  if (queue) {
    CullIterator cursor = queue->begin(), stop = queue->end();
    for (; cursor.entry != stop.entry; cursor.advance()) {
      CullEntry &item = *cursor.entry;
      if (item.object->visible())
        BSCullingGroup_Add(manager, item.object, item.object->worldBound,
                      item.flags);
    }
  }
}
}   // namespace f4m_14280a160

// @f4 0x14280a3b0
// BSPreCulledObjects::AddToRainCullingGroup   bspreculledobjects.cpp:471
namespace f4m_14280a3c0 {
struct Target {
    char objectHeader[0xb0];
    char data[0x58];
    uint8_t flags;
};

// A BSTArray<uint32_t> of form identifiers.
struct HandleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    struct iterator {
        uint32_t* current;

        iterator(uint32_t* current) : current(current) {}
        uint32_t& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };

    iterator begin() const
    {
        return iterator(base.size == 0 ? 0 : static_cast<uint32_t*>(allocator.data));
    }
    iterator end() const
    {
        return iterator(base.size == 0 ? 0 : static_cast<uint32_t*>(allocator.data) + base.size);
    }
};

struct PendingEntry {
    Target* target;
    uint32_t value;
};

struct PendingBlock {
    PendingEntry entries[0x200];
    PendingBlock* next;
};

// A queue of entries kept in a chain of fixed-size blocks.
struct PendingQueue {
    void* allocator;
    PendingBlock* headBlock;
    void* reserved10;
    PendingBlock* firstBlock;
    void* reserved20;
    PendingEntry* tail;
    PendingEntry* head;

    struct iterator {
        PendingEntry* current;
        PendingBlock* block;

        iterator(PendingEntry* current, PendingBlock* block) : current(current), block(block) {}
        iterator& operator++()
        {
            ++current;
            if (current >= block->entries + 0x200) {
                block = block->next;
                if (block) {
                    current = block->entries;
                }
            }
            return *this;
        }
    };

    PendingEntry* Normalize(PendingEntry* entry)
    {
        if (firstBlock && entry >= firstBlock->entries + 0x200 && firstBlock->next) {
            entry = firstBlock->next->entries;
        }
        return entry;
    }

    iterator begin()
    {
        return head == tail ? iterator(Normalize(tail), 0) : iterator(headBlock ? head : 0, headBlock);
    }
    PendingEntry* end() { return Normalize(tail); }
};

extern PendingQueue* BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
extern uint8_t BSPreCulledObjects_MaxIDMapFileIndex;
extern BSSpinLock BSPreCulledObjects_IDMapLock;
extern HandleArray BSPreCulledObjects_PreCulledRainIDA;

Target* BSPreCulledObjects_Get3DForID(uint32_t formID);
void BSCullingGroup_Add(void* owner, Target* target, void* data, uint32_t value);

// Adds every pre-culled object, and every object still pending, to the rain culling group.
void BSPreCulledObjects_AddToRainCullingGroup(void* owner)
{
    BSPreCulledObjects_IDMapLock.Lock();
    HandleArray::iterator handle = BSPreCulledObjects_PreCulledRainIDA.begin();
    HandleArray::iterator handlesEnd = BSPreCulledObjects_PreCulledRainIDA.end();
    for (HandleArray::iterator& cursor = handle; cursor != handlesEnd; ++cursor) {
        uint32_t formID = *cursor;
        uint32_t fileIndex = formID >> 24;
        if (fileIndex == 0 || fileIndex == 0xfd) {
            Target* target = BSPreCulledObjects_Get3DForID(formID);
            if (target && !(target->flags & 1)) {
                BSCullingGroup_Add(owner, target, target->data, 0);
            }
        } else {
            for (uint32_t index = 1; index <= BSPreCulledObjects_MaxIDMapFileIndex; ++index) {
                if (index != 0xfd) {
                    formID = (formID & 0xffffff) | (index << 24);
                    Target* target = BSPreCulledObjects_Get3DForID(formID);
                    if (target && !(target->flags & 1)) {
                        BSCullingGroup_Add(owner, target, target->data, 0);
                    }
                }
            }
        }
    }

    BSPreCulledObjects_IDMapLock.Unlock();

    PendingQueue* queue = BSPreCulledObjects_pPreCulledDynamicRainObjectsA;
    if (queue) {
        PendingQueue::iterator it = queue->begin();
        PendingEntry* last = queue->end();
        for (; it.current != last; ++it) {
            BSCullingGroup_Add(owner, it.current->target, it.current->target->data, it.current->value);
        }
    }
}
}   // namespace f4m_14280a3c0

// @f4 0x14280a680
// BSPreCulledObjects::TrackVisibility   bspreculledobjects.cpp:78
namespace f4m_14280a690 {
extern unsigned char DAT_1438c78dc[];
extern unsigned char DAT_1438c78e8[];
extern unsigned char DAT_1438c78f8[];
extern unsigned char DAT_1438c7938[];
extern unsigned char DAT_1438c7958[];
extern unsigned char BSPreCulledObjects_CallbackMapsLock[];
extern unsigned char DAT_1467222f4[];
void BSSpinLock_Lock(__int64, int);
__int64 BSTScatterTableKernel_SetAt_4(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_4(__int64);
void BSCRC32_GenerateCRC(__int64, int, int);

void BSPreCulledObjects_TrackVisibility_2(int a0)
{
    unsigned int v1002;
    __int64 v1003;
    unsigned int v1004;
    __int64 v1018;
    unsigned int v1019;
    unsigned int v1020;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1036;
    int v_lh2;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1043;
    unsigned int v1044;
    unsigned int v1058;
    int v_lh3;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    unsigned int v1064;
    __int64 v1069;
    __int64 v1078;
    __int64 v1092;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1097;
    unsigned char v1102;
    unsigned int v1111;
    unsigned int v1112;
    char v_lh1;
    __int64 t31;
    int v_w_rax;
    __int64 t35;
    int t37;
    v1002 = (unsigned int)((unsigned int)(a0));
    v1003 = (__int64)((__int64)BSPreCulledObjects_CallbackMapsLock);
    v1004 = (unsigned int)((unsigned int)0);
    BSSpinLock_Lock((__int64)(v1003), (int)((int)(v1004)));
    v1018 = (__int64)((__int64)&v_lh2);
    v1019 = (unsigned int)((unsigned int)0);
    v1020 = (unsigned int)(v1002);
    BSCRC32_GenerateCRC((__int64)(v1018), (int)((int)(v1020)), (int)((int)(v1019)));
    v1034 = (__int64)((__int64)(*(__int64*)DAT_1438c78f8));
    if (v1034 != (__int64)0) {
        v1035 = (unsigned int)((int)(*(int*)DAT_1438c78dc));
        v1036 = (unsigned int)(v_lh2);
        v1037 = (unsigned int)(v1035 - (unsigned int)1);
        v1038 = (__int64)(v1037 & v1036);
        v1039 = (__int64)(v1038 << (unsigned char)5);
        v1040 = (__int64)(v1039 + v1034);
        if (v1040 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1040) + 24) != (__int64)0) {
                v1041 = (__int64)((__int64)(*(__int64*)DAT_1438c78e8));
                L14280a6f6:;
                if ((int)*(int*)((char*)(v1040)) != (int)(v1002)) {
                    v1040 = (__int64)(*(__int64*)((char*)(v1040) + 24));
                    if (v1040 == (__int64)0) goto L14280a79f;
                    if (v1040 != v1041) goto L14280a6f6;
                    goto L14280a79f;
                }
                v1042 = (__int64)((__int64)&v_lh3);
                v1043 = (unsigned int)((unsigned int)0);
                v1044 = (unsigned int)(v1002);
                BSCRC32_GenerateCRC((__int64)(v1042), (int)((int)(v1044)), (int)((int)(v1043)));
                v1058 = (unsigned int)(v_lh3);
                v1059 = (__int64)((__int64)(*(__int64*)DAT_1438c7958));
                v1060 = (__int64)((__int64)&v_lh1);
                v1061 = (__int64)((__int64)&a0);
                v1062 = (__int64)((__int64)DAT_1438c7938);
                v1063 = (__int64)((__int64)&a0);
                v1064 = (unsigned int)(v1058);
                v1069 = (__int64)BSTScatterTableKernel_SetAt_4((__int64)(v1062), (__int64)(v1059), (int)((int)(v1064)), (__int64)(v1061), (__int64)(v1063), (__int64)(v1060));
                if ((unsigned char)(v1069) == (unsigned char)0) {
                    do {
                        v1078 = (__int64)((__int64)DAT_1438c7938);
                        BSTScatterTableBase_Rehash_4((__int64)(v1078));
                        v1092 = (__int64)((__int64)(*(__int64*)DAT_1438c7958));
                        v1093 = (__int64)((__int64)&v_lh1);
                        v1094 = (__int64)((__int64)&a0);
                        v1095 = (__int64)((__int64)&a0);
                        v1096 = (__int64)((__int64)DAT_1438c7938);
                        v1097 = (unsigned int)(v1058);
                        v1102 = (unsigned char)BSTScatterTableKernel_SetAt_4((__int64)(v1096), (__int64)(v1092), (int)((int)(v1097)), (__int64)(v1095), (__int64)(v1094), (__int64)(v1093));
                    } while (v1102 == (unsigned char)0);
                }
            }
        }
    }
    L14280a79f:;
    v1111 = (unsigned int)((int)(*(int*)DAT_1467222f4));
    v1112 = (unsigned int)(v1111 + (unsigned int)(-1));
    if (v1112 == (unsigned int)0) {
        *(int*)BSPreCulledObjects_CallbackMapsLock = (int)(v1112);
        _mm_mfence();
        t31 = (__int64)((__int64)DAT_1467222f4);
        v_w_rax = (int)_InterlockedCompareExchange((long*)(t31), (long)((int)(v1112)), (long)((int)(v1111)));
        (int)((int)(v1111)); return;
    }
    t35 = (__int64)((__int64)DAT_1467222f4);
    t37 = (int)_InterlockedDecrement((long*)(t35));
    (int)((int)(v1111));
}
}   // namespace f4m_14280a690

// @f4 0x14280a7d0
// BSPreCulledObjects::CallVisibilityCallbacks   bspreculledobjects.cpp:95
namespace f4m_14280a7e0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t threadId);
extern "C" void BSTScatterTableBase_ForEachImpl(void* self, void* out);
extern "C" void BSTScatterTableBase_ForEachImpl_2(void* self, void* out);
extern "C" void BSTScatterTableKernel_NoOpFunctor(void* self, void* other);
extern "C" void BSTScatterTableKernel_NoOpFunctor_2(void* self, void* other);

extern "C" BSSpinLock BSPreCulledObjects_CallbackMapsLock;
extern "C" volatile long DAT_1467222f4;
extern "C" uint8_t DAT_1438c78d8;
extern "C" uint8_t DAT_1438c7908;
extern "C" uint8_t* DAT_1438c7958;
extern "C" uint32_t DAT_1438c793c;
extern "C" uint32_t DAT_1438c7940;
extern "C" uint32_t DAT_1438c7944;
extern "C" uint8_t* DAT_1438c7988;
extern "C" uint32_t DAT_1438c796c;
extern "C" uint32_t DAT_1438c7970;
extern "C" uint32_t DAT_1438c7974;

struct Entry_14280a7e0 {
    uint8_t unk00[8];
    void* ptr;
};

extern "C" void BSPreCulledObjects_CallVisibilityCallbacks()
{
    BSSpinLock_Lock(&BSPreCulledObjects_CallbackMapsLock, 0);

    uint8_t local30;
    uint8_t local38;
    BSTScatterTableBase_ForEachImpl(&DAT_1438c78d8, &local30);
    BSTScatterTableBase_ForEachImpl_2(&DAT_1438c7908, &local38);

    uint8_t* rbx = DAT_1438c7958;
    uint32_t edi;
    if (rbx != nullptr) {
        edi = DAT_1438c793c;
        if (edi != 0) {
            do {
                --edi;
                Entry_14280a7e0* e = reinterpret_cast<Entry_14280a7e0*>(rbx);
                if (e->ptr != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor(e, e);
                    e->ptr = nullptr;
                }
                rbx += 0x10;
            } while (edi != 0);
            edi = DAT_1438c793c;
        }
    } else {
        edi = 0;
        DAT_1438c793c = 0;
    }
    DAT_1438c7940 = edi;
    DAT_1438c7944 = edi;

    rbx = DAT_1438c7988;
    if (rbx != nullptr) {
        edi = DAT_1438c796c;
        if (edi != 0) {
            do {
                --edi;
                Entry_14280a7e0* e = reinterpret_cast<Entry_14280a7e0*>(rbx);
                if (e->ptr != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_2(e, e);
                    e->ptr = nullptr;
                }
                rbx += 0x10;
            } while (edi != 0);
            edi = DAT_1438c796c;
        }
    } else {
        edi = 0;
        DAT_1438c796c = 0;
    }
    DAT_1438c7970 = edi;
    DAT_1438c7974 = edi;

    long eax = DAT_1467222f4;
    long ecx = eax - 1;
    if (ecx == 0) {
        BSPreCulledObjects_CallbackMapsLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1467222f4, 0, eax);
    } else {
        _InterlockedDecrement(&DAT_1467222f4);
    }
}
}   // namespace f4m_14280a7e0

// @f4 0x14280a900
// <lambda_6278f97b5d5a078a403ab8ea837567eb>::operator()   bspreculledobjects.cpp:100
namespace f4m_14280a910 {
// A node of the chained hash table: key, padding, next link.  src: reasoned name
struct Node {
    uint32_t key;    // +0
    uint32_t pad;    // +4
    Node*    next;   // +8
};

// Callback record invoked with the lookup result.  src: reasoned name
struct Handler {
    void (*fn)(void*, bool);
    void* ctx;
};

extern "C" Node*    DAT_1438c7958;
extern "C" uint32_t DAT_1438c793c;
extern "C" Node*    DAT_1438c7948;

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t value, uint32_t seed);

// Looks the key up in the global hash table and reports the outcome to the
// handler's callback.  src: reasoned name
int lambda_6278f97b_op_call(void* unused, uint32_t key, Handler* h)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);

    Node* found = NULL;
    Node* base = DAT_1438c7958;
    if (base) {
        Node* bucket = (Node*)((char*)base +
            ((uint64_t)hash & (uint64_t)(DAT_1438c793c - 1)) * 16);
        if (bucket && bucket->next) {
            Node* end = DAT_1438c7948;
            Node* p = bucket;
            do {
                if (p->key == key) {
                    found = p;
                    break;
                }
                p = p->next;
            } while (p != NULL && p != end);
        }
    }

    h->fn(h->ctx, found != NULL);
    return 1;
}
}   // namespace f4m_14280a910

// @f4 0x14280a990
// <lambda_6278f97b5d5a078a403ab8ea837567eb>::<helper_func_cdecl>   bspreculledobjects.cpp:103
namespace f4m_14280a9a0 {
struct Pair_14280a9a0 {
    void* first;
    void* second;
};
void* lambda_6278f97b_op_call(void* a, uint32_t id, Pair_14280a9a0* pair);

// Calls lambda_6278f97b_op_call with a null first argument, the id and a copy of the pair.
void* lambda_6278f97b(uint32_t id, const Pair_14280a9a0* pair)
{
    Pair_14280a9a0 copy = *pair;
    return lambda_6278f97b_op_call(0, id, &copy);
}
}   // namespace f4m_14280a9a0

// @f4 0x14280a9d0
// <lambda_40a65060b8cb92fdac7e59fbb463b436>::operator()   bspreculledobjects.cpp:106
namespace f4m_14280a9e0 {
// An entry of the engine's chained hash map.  src: reasoned name (the table's find code)
struct HashEntry {
    uint64_t key;
    HashEntry* next;
};

// The map's storage.  src: reasoned name (the table's find code)
extern HashEntry* DAT_1438c7988;    // bucket array
extern uint32_t DAT_1438c796c;      // bucket count
extern HashEntry* DAT_1438c7978;    // end-of-chain marker

// src: reasoned name (the map's find code): a callable and its context.
struct Visitee {
    void (*invoke)(void* context, bool found);
    void* context;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

int32_t lambda_40a65060_op_call(uint64_t unused, uint64_t key, Visitee* visitee)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    HashEntry* found = 0;
    if (DAT_1438c7988) {
        HashEntry* entry = (HashEntry*)((char*)DAT_1438c7988
            + ((uint64_t)(hash & (DAT_1438c796c - 1)) << 4));
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != DAT_1438c7978);
        }
    }

    visitee->invoke(visitee->context, found != 0);
    return 1;
}
}   // namespace f4m_14280a9e0

// @f4 0x14280aa60
// <lambda_40a65060b8cb92fdac7e59fbb463b436>::<helper_func_cdecl>   bspreculledobjects.cpp:109
namespace f4m_14280aa70 {
struct Pair_14280aa70 {
    void* first;
    void* second;
};
void* lambda_40a65060_op_call(void* a, void* b, Pair_14280aa70* pair);

// Calls lambda_40a65060_op_call with a null first argument and a copy of the pair.
void* lambda_40a65060(void* b, const Pair_14280aa70* pair)
{
    Pair_14280aa70 copy = *pair;
    return lambda_40a65060_op_call(0, b, &copy);
}
}   // namespace f4m_14280aa70

// @f4 0x14280ac00
// <lambda_21e585828bb4d80b34152a75e924ab47>::operator()   bspreculledobjects.cpp:123
namespace f4m_14280ac10 {
extern "C" {
    typedef void (__fastcall *FUN_VTABLE_ENTRY)(void* self, uint8_t param);
}

int32_t lambda_21e58582_op_call(void* param_rdi, void* param_rsi, void** param_r8)
{
    void** vtable_ptr = (void**)param_r8;
    FUN_VTABLE_ENTRY func = (FUN_VTABLE_ENTRY)(*vtable_ptr);
    
    void* param_r8_8 = *(void**)((uint8_t*)param_r8 + 8);
    func(param_r8_8, 1);
    
    return 1;
}
}   // namespace f4m_14280ac10

// @f4 0x14280ac20
// <lambda_21e585828bb4d80b34152a75e924ab47>::<helper_func_cdecl>   bspreculledobjects.cpp:126
namespace f4m_14280ac30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

typedef void (*Callback2V)(uint64_t, uint8_t);

// <lambda_21e585828bb4d80b34152a75e924ab47>::<helper_func_cdecl> in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): <lambda_21e585828bb4d80b34152a75e924ab47>::<helper_func_cdecl>)
uint64_t lambda_21e58582(uint64_t argument1,uint64_t *argument2)
{
  uint64_t pair[2] = { argument2[0], argument2[1] };
  ((Callback2V)pair[0])(pair[1], (uint8_t)1);
  return 1;
}
}   // namespace f4m_14280ac30

// @f4 0x14280ac50
// <lambda_f17fd0875af3c42c353a9ba7efa7c71b>::operator()   bspreculledobjects.cpp:129
namespace f4m_14280ac60 {
extern "C" {
    typedef void (__fastcall *FUN_VTABLE_ENTRY)(void* self, uint8_t param);
}

int32_t lambda_f17fd087_op_call(void* param_rdi, void* param_rsi, void** param_r8)
{
    void** vtable_ptr = (void**)param_r8;
    FUN_VTABLE_ENTRY func = (FUN_VTABLE_ENTRY)(*vtable_ptr);
    
    void* param_r8_8 = *(void**)((uint8_t*)param_r8 + 8);
    func(param_r8_8, 1);
    
    return 1;
}
}   // namespace f4m_14280ac60

// @f4 0x14280ac70
// <lambda_f17fd0875af3c42c353a9ba7efa7c71b>::<helper_func_cdecl>   bspreculledobjects.cpp:132
namespace f4m_14280ac80 {
typedef void (*Callback2V)(uint64_t, uint8_t);

uint64_t lambda_f17fd087(uint64_t argument1,uint64_t *argument2)
{
  uint64_t pair[2] = { argument2[0], argument2[1] };
  ((Callback2V)pair[0])(pair[1], (uint8_t)1);
  return 1;
}
}   // namespace f4m_14280ac80

// @f4 0x14280acc0
// <lambda_2ba89ec28ffb94e9b840b1b1792221b0>::operator()   bspreculledobjects.cpp:359
namespace f4m_14280acd0 {
struct NiBound
{
    uint32_t data; // +0x0
};

struct NiObject
{
    uint8_t pad0[0xb0]; // +0x0
    NiBound bound; // +0xb0
    uint8_t pad1[0x54]; // +0xb4
    uint64_t flags; // +0x108
};

struct Capture
{
    void* primary; // +0x0
    void* secondary; // +0x8
};

void* BSPreCulledObjects_Get3DForID(uint32_t id);
void BSCullingGroup_Add(void* group, void* object, const NiBound* bound, uint32_t zero);
void BSPreCulledObjects_TrackVisibility_2(uint32_t id);

void lambda_2ba89ec2_op_call(Capture* capture, uint32_t id)
{
    NiObject* object = (NiObject*)BSPreCulledObjects_Get3DForID(id);
    if (object != 0 && (*(uint8_t*)((uint8_t*)object + 0x108) & 1) == 0)
    {
        uint64_t state = object->flags;
        if ((~(uint64_t)(state >> 0x28) & 1) != 0)
        {
            BSCullingGroup_Add(capture->primary, object, &object->bound, 0);
        }
        else
        {
            BSCullingGroup_Add(capture->secondary, object, &object->bound, 0);
        }
        BSPreCulledObjects_TrackVisibility_2(id);
    }
}
}   // namespace f4m_14280acd0

// @f4 0x14280ad40
// <lambda_d6230e15344c01dbc2a1848b1feba19f>::operator()   bspreculledobjects.cpp:424
namespace f4m_14280ad50 {
struct Entry14280ad50 {
    uint8_t unk000[0xb0];
    uint8_t data[0x58];
    union {
        uint64_t flags;
        struct {
            uint8_t disabled : 1;
        } bits;
    };
};

struct Manager14280ad50;

Entry14280ad50* BSPreCulledObjects_Get3DForID(uint32_t id);
void BSCullingGroup_Add(Manager14280ad50* manager, Entry14280ad50* entry, void* data, void* extra);

// Passes the entry for an id on to the manager unless one of its two disabling flags is set.
void lambda_d6230e15_op_call(Manager14280ad50** manager, uint32_t id)
{
    Entry14280ad50* entry = BSPreCulledObjects_Get3DForID(id);
    if (entry && !entry->bits.disabled) {
        bool visible = !((entry->flags >> 40) & 1);
        if (visible)
            BSCullingGroup_Add(*manager, entry, entry->data, nullptr);
    }}
}   // namespace f4m_14280ad50

// @f4 0x14280adb0
// <lambda_c01adde3635184df4bda9674766b341c>::operator()   bspreculledobjects.cpp:478
namespace f4m_14280adc0 {
struct Item_14280adc0 {
    char pad00[0xb0];
    char transform[0x58];  // B0
    uint8_t flags;         // 108
};
struct Object_14280adc0 {
    void* scene;
};
Item_14280adc0* BSPreCulledObjects_Get3DForID(uint32_t id);
void BSCullingGroup_Add(void* scene, Item_14280adc0* item, void* transform, void* extra);

// Adds the item for id to the object's scene (BSCullingGroup_Add) unless its flag bit 0 is set.
void lambda_c01adde3_op_call(Object_14280adc0* object, uint32_t id)
{
    Item_14280adc0* item = BSPreCulledObjects_Get3DForID(id);
    if (item && !(item->flags & 1)) {
        BSCullingGroup_Add(object->scene, item, item->transform, 0);
    }
}
}   // namespace f4m_14280adc0

// @f4 0x14280adf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:606
namespace f4m_14280ae00 {
struct ScatterTableEntry14280ae00
{
    uint32_t key;
    uint64_t value[2];
    ScatterTableEntry14280ae00* next;
};

struct ScatterTable14280ae00
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14280ae00* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_14280ae00(ScatterTable14280ae00* table, ScatterTableEntry14280ae00* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14280ae00* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14280ae00* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14280ae00* next = entry->next;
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
}   // namespace f4m_14280ae00

// @f4 0x14280aeb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiAVObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:606
namespace f4m_14280aec0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RefObj_14075ee30 {
    virtual ~RefObj_14075ee30();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_14075ee30 {
    RefObj_14075ee30* ptr;

    __forceinline ~NiPtr_14075ee30() {
        RefObj_14075ee30* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_14075ee30 {
    uint32_t key;
    NiPtr_14075ee30 value;
    ScatterEntry_14075ee30* next;

    __forceinline ~ScatterEntry_14075ee30() {
        next = 0;
    }
};

struct AlwaysMatch_14075ee30 {};

struct ScatterTable_14075ee30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14075ee30* sentinel;

    bool ConditionalRemoveAt_14280aec0(ScatterEntry_14075ee30* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_14075ee30* pred);
};

// src: PC_PDB_2019 0x14280aec0
bool ScatterTable_14075ee30::ConditionalRemoveAt_14280aec0(ScatterEntry_14075ee30* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_14075ee30* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14075ee30* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14075ee30* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_14075ee30* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_14075ee30();
                    } else {
                        cur->~ScatterEntry_14075ee30();
                        memcpy_s(cur, sizeof(ScatterEntry_14075ee30), next, sizeof(ScatterEntry_14075ee30));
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
}   // namespace f4m_14280aec0

// @f4 0x14280afd0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHea   bstscattertable.h:606
namespace f4m_14280afe0 {
struct ScatterTableEntry14280afe0
{
    uint64_t key;
    uint64_t value[2];
    ScatterTableEntry14280afe0* next;
};

struct ScatterTable14280afe0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14280afe0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_14280afe0(ScatterTable14280afe0* table, ScatterTableEntry14280afe0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14280afe0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14280afe0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14280afe0* next = entry->next;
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
}   // namespace f4m_14280afe0

// @f4 0x14280b0d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1505
namespace f4m_14280b0e0 {
struct CreationCallbackVisitor
{
};

struct ScatterValue14280b0e0
{
    void (__cdecl *First)(void*, bool);
    void* Second;
};

struct ScatterEntry14280b0e0
{
    unsigned int key;
    ScatterValue14280b0e0 value;
    ScatterEntry14280b0e0* pNext;
};

struct ScatterTable14280b0e0
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[0x18];
    ScatterEntry14280b0e0* pTable;
};

// src: PC_PDB_2019 0x14280b0e0
void BSTScatterTableBase_ForEachImpl_3(const ScatterTable14280b0e0* table,
                   const CreationCallbackVisitor& aFunctor)
{
    (void)aFunctor;
    ScatterEntry14280b0e0* pTable = table->pTable;
    ScatterEntry14280b0e0* end = nullptr;
    ScatterEntry14280b0e0* current = nullptr;
    ScatterEntry14280b0e0* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        current = table->pTable;
        scanEnd = pTable + table->uiSize;
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = pTable + table->uiSize;
    else
        end = nullptr;
    while (current != end)
    {
        ScatterValue14280b0e0 value = current->value;
        value.First(value.Second, true);
        do
        {
            ++current;
        } while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_14280b0e0

// @f4 0x14280b170
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapA   bstscattertable.h:1505
namespace f4m_14280b180 {
struct ScatterEntry {
    void* key;
    void (*invoke)(void*, bool);
    void* context;
    uint64_t occupied;
};

struct ScatterTable {
    uint8_t pad00[4];
    uint32_t count;
    uint8_t pad08[0x18];
    ScatterEntry* entries;
};

struct HashEntry {
    uint64_t key;
    HashEntry* next;
};

extern HashEntry* DAT_1438c7988;
extern uint32_t DAT_1438c796c;
extern HashEntry* DAT_1438c7978;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScanFunctor {};

void BSTScatterTableBase_ForEachImpl_2(const ScatterTable* table, const ScanFunctor& aFunctor)
{
    ScatterEntry* cur = 0;
    ScatterEntry* limit = 0;
    if (table->entries) {
        const uint32_t count = table->count;
        cur = table->entries;
        limit = cur + count;
        while (true) {
            if (cur >= limit) {
                // reached the end
            } else if (cur->occupied != 0) {
                break;
            }
            if (cur >= limit)
                break;
            ++cur;
        }
    }
    ScatterEntry* end = table->entries ? table->entries + table->count : 0;

    while (cur != end) {
        const uint64_t key = (uint64_t)cur->key;
        void (*const invoke)(void*, bool) = cur->invoke;
        void* const context = cur->context;

        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        HashEntry* found = 0;
        if (DAT_1438c7988) {
            HashEntry* entry = (HashEntry*)((uint8_t*)DAT_1438c7988
                + ((uint64_t)(hash & (DAT_1438c796c - 1)) << 4));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != DAT_1438c7978);
            }
        }
        invoke(context, found != 0);

        do {
            ++cur;
        } while (cur < limit && cur->occupied == 0);
    }
}
}   // namespace f4m_14280b180

// @f4 0x14280b280
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1505
namespace f4m_14280b290 {
typedef struct {
    unsigned int key;
    unsigned int unk04;
    void* next;
} GlobalEntry_14280b290;

typedef struct {
    unsigned int key;
    unsigned int unk04;
    void (*callback)(void* context, bool found);
    void* context;
    void* unk18;
} Listener_14280b290;

typedef struct {
    unsigned int unk00;
    unsigned int count;
    unsigned char unk08[0x18];
    Listener_14280b290* slots;
} Table_14280b290;

extern unsigned int DAT_1438c793c;
extern GlobalEntry_14280b290* DAT_1438c7948;
extern GlobalEntry_14280b290* DAT_1438c7958;

namespace BSCRC32 { void GenerateCRC(unsigned int& hash, unsigned int key, unsigned int seed); }

static inline GlobalEntry_14280b290* Find_14280b290(unsigned int key)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, key, 0);

    GlobalEntry_14280b290* found = 0;
    GlobalEntry_14280b290* base = DAT_1438c7958;
    if (base) {
        unsigned int count = DAT_1438c793c;
        GlobalEntry_14280b290* entry = &base[hash & (count - 1)];
        if (entry && entry->next) {
            GlobalEntry_14280b290* sentinel = DAT_1438c7948;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = (GlobalEntry_14280b290*)entry->next;
                if (!entry)
                    break;
            } while (entry != sentinel);
        }
    }
    return found;
}

// src: PC_PDB_2019 0x14280b290
void ForEachImpl_14280b290(Table_14280b290* table)
{
    Listener_14280b290* slot = 0;
    Listener_14280b290* scanEnd = 0;
    if (table->slots) {
        slot = table->slots;
        unsigned int count = table->count;
        scanEnd = slot + count;
        bool done = false;
        do {
            if (slot >= scanEnd) { done = true; break; }
            if (slot->unk18 != 0) { done = true; break; }
            ++slot;
        } while (!done);
    }

    Listener_14280b290* end = table->slots ? (table->slots + table->count) : 0;

    if (slot == end)
        return;

    do {
        unsigned int key = slot->key;
        void (*callback)(void*, bool) = slot->callback;
        void* context = slot->context;

        callback(context, Find_14280b290(key) != 0);

        do {
            ++slot;
        } while (slot < scanEnd && slot->unk18 == 0);
    } while (slot != end);
}
}   // namespace f4m_14280b290

// @f4 0x14280b390
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapA   bstscattertable.h:1505
namespace f4m_14280b3a0 {
struct LambdaF17fd0875af3c42c353a9ba7efa7c71b
{
};

struct ScatterValue14280b3a0
{
    void (__cdecl *First)(void*, bool);
    void* Second;
};

struct ScatterEntry14280b3a0
{
    void* key;
    ScatterValue14280b3a0 value;
    ScatterEntry14280b3a0* pNext;
};

struct ScatterTable14280b3a0
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[0x18];
    ScatterEntry14280b3a0* pTable;
};

// src: PC_PDB_2019 0x14280b3a0
void BSTScatterTableBase_ForEachImpl_4(const ScatterTable14280b3a0* table,
                   const LambdaF17fd0875af3c42c353a9ba7efa7c71b& aFunctor)
{
    (void)aFunctor;
    ScatterEntry14280b3a0* pTable = table->pTable;
    ScatterEntry14280b3a0* end = nullptr;
    ScatterEntry14280b3a0* current = nullptr;
    ScatterEntry14280b3a0* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        current = table->pTable;
        scanEnd = pTable + table->uiSize;
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = pTable + table->uiSize;
    else
        end = nullptr;
    while (current != end)
    {
        ScatterValue14280b3a0 value = current->value;
        value.First(value.Second, true);
        do
        {
            ++current;
        } while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_14280b3a0

// @f4 0x14280c700
// BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>::`scalar deleting destructor'
namespace f4m_14280c710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTObjectArena_dtor(void*, int);

void* BSTObjectArena_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTObjectArena_dtor(apArg1, apArg2);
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
}   // namespace f4m_14280c710

// @f4 0x14280caf0
// BSTObjectArena<BSPreCulledObjects::ObjectRecord,BSTObjectArenaScrapAlloc,512>::ClearFront   bstobjectarena.h:346
namespace f4m_14280cb00 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSPreCulledObjects::ObjectRecord (16 bytes, read from the page size).  src: reasoned
struct BSPreCulledObjects_ObjectRecordItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSPreCulledObjects_ObjectRecordItem, BSTObjectArenaScrapAlloc, 512>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSPreCulledObjects_ObjectRecordItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_14280cb00

// @f4 0x14280d4e0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTDefaultScatterTable<unsigned int,BSTTuple<void (__cdecl*)(void *,bool),void *> > > >::Remove   bsthashmap.h:238
namespace f4m_14280d4f0 {
struct UnkMap_14280d4f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14280d4f0
{
    uint64_t unk00;
    UnkMap_14280d4f0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_14280d4f0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_14280d4f0* a_this, const uint32_t* a_key)
{
    UnkMap_14280d4f0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14280d4f0

// @f4 0x14280d580
// BSTHashMapBase<BSTHashMapTraits<NiAVObject *,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTDefaultScatterTable<NiAVObject *,BSTTuple<void (__cdecl*)(void *,bool),void *> > > >::Remove   bsthashmap.h:238
namespace f4m_14280d590 {
struct UnkTable_14280d590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14280d590
{
    uint64_t unk00;
    UnkTable_14280d590 table;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_3(UnkTable_14280d590* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_3(UnkOwner_14280d590* owner, uint64_t* key)
{
    UnkTable_14280d590* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_3(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14280d590

// @f4 0x14280d5d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:691
namespace f4m_14280d5e0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_14280d5e0

// @f4 0x14280d610
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHea   bstscattertable.h:691
namespace f4m_14280d620 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_3(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_14280d620

// @f4 0x14280d6b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:1159
namespace f4m_14280d6c0 {
struct UnkMap_14280d6c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_14280d6c0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_14280d6c0* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14280d6c0

// @f4 0x14280d750
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapA   bstscattertable.h:1159
namespace f4m_14280d760 {
struct HashMap_14280d760
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(HashMap_14280d760* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_3(HashMap_14280d760* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_3(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14280d760

// @f4 0x14280d810
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHea   bstscattertable.h:370
namespace f4m_14280d820 {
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
bool BSTScatterTableKernel_SetAt_6(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_14280d820

// @f4 0x14280d9a0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,BSTTuple<void (__cdecl*)(void *,bool),void *>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHea   bstscattertable.h:370
namespace f4m_14280d9b0 {
struct SetEntry
{
    uint64_t key;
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
bool BSTScatterTableKernel_SetAt_7(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_14280d9b0

// @f4 0x142b4b2b0
// BSPreCulledObjects::`dynamic initializer for 'CallbackMapsLock''   bspreculledobjects.cpp:58
namespace f4m_142b4b2c0 {
extern int DAT_1467222f4;

void BSPreCulledObjects_init_CallbackMapsLock()
{
    DAT_1467222f4 = 0;
}
}   // namespace f4m_142b4b2c0

// @f4 0x142b4b2c0
// BSPreCulledObjects::`dynamic initializer for 'IDMapLock''   bspreculledobjects.cpp:33
namespace f4m_142b4b2d0 {
extern int DAT_1467222a4;

void BSPreCulledObjects_init_IDMapLock()
{
    DAT_1467222a4 = 0;
}
}   // namespace f4m_142b4b2d0

// @f4 0x142b4b2d0
// BSPreCulledObjects::`dynamic initializer for 'IDto3Dmap''   bspreculledobjects.cpp:31
namespace f4m_142b4b2e0 {
struct MemoryManager_142b4b2e0;
extern MemoryManager_142b4b2e0 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager_142b4b2e0* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager_142b4b2e0* manager, size_t size, uint32_t alignment, bool aligned);

extern uint32_t DAT_1438c78ac;
extern uint32_t DAT_1438c78b0;
extern uint32_t DAT_1438c78b4;
extern void* DAT_1438c78c8;

struct Object_142b4b2e0
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
};

struct Target_142b4b2e0;
extern Target_142b4b2e0 BSPreCulledObjects_destroy_IDto3Dmap;
void atexit_f(Target_142b4b2e0* target);

void BSPreCulledObjects_init_IDto3Dmap()
{
    uint32_t size = 1;
    uint32_t count = 0x1f;
    do {
        if (count-- == 0)
            break;
        size += size;
    } while (size < 0x4000);

    DAT_1438c78ac = size;
    DAT_1438c78b0 = size;
    DAT_1438c78b4 = size;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* buffer = MemoryManager_Allocate(&DAT_1438cc980, (uint64_t)size * sizeof(Object_142b4b2e0), 0, false);
    DAT_1438c78c8 = buffer;
    if (buffer != 0) {
        uint32_t remaining = DAT_1438c78ac;
        if (remaining != 0) {
            Object_142b4b2e0* entry = (Object_142b4b2e0*)buffer;
            do {
                entry->unk10 = 0;
                ++entry;
            } while (--remaining != 0);
        }
    }

    atexit_f(&BSPreCulledObjects_destroy_IDto3Dmap);
}
}   // namespace f4m_142b4b2e0

// @f4 0x142b4b380
// BSPreCulledObjects::`dynamic initializer for 'IDtoCallbackMap''   bspreculledobjects.cpp:54
namespace f4m_142b4b390 {
void atexit_f(void (*)());
void BSPreCulledObjects_destroy_IDtoCallbackMap();

void BSPreCulledObjects_init_IDtoCallbackMap()
{
    atexit_f(BSPreCulledObjects_destroy_IDtoCallbackMap);
}
}   // namespace f4m_142b4b390

// @f4 0x142b4b390
// BSPreCulledObjects::`dynamic initializer for 'ObjToCallbackMap''   bspreculledobjects.cpp:56
namespace f4m_142b4b3a0 {
void atexit_f(void (*)());
void BSPreCulledObjects_destroy_ObjToCallbackMap();

void BSPreCulledObjects_init_ObjToCallbackMap()
{
    atexit_f(BSPreCulledObjects_destroy_ObjToCallbackMap);
}
}   // namespace f4m_142b4b3a0

// @f4 0x142b4b3a0
// BSPreCulledObjects::`dynamic initializer for 'PreCulledIDA''   bspreculledobjects.cpp:38
namespace f4m_142b4b3b0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char BSPreCulledObjects_PreCulledIDA[];
extern unsigned char DAT_1467222b8[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void BSPreCulledObjects_destroy_PreCulledIDA();

void BSPreCulledObjects_init_PreCulledIDA()
{
    BSTArrayHeapAllocator_ctor(BSPreCulledObjects_PreCulledIDA);
    BSTArrayBase_ctor(DAT_1467222b8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = BSPreCulledObjects_PreCulledIDA;
        BSTArrayBase_InitialReserve(DAT_1467222b8, &tmp, 0x1000, 4);
    }
    atexit_f(BSPreCulledObjects_destroy_PreCulledIDA);
}
}   // namespace f4m_142b4b3b0

// @f4 0x142b4b400
// BSPreCulledObjects::`dynamic initializer for 'PreCulledRainIDA''   bspreculledobjects.cpp:48
namespace f4m_142b4b410 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // BSTArrayHeapAllocator constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // BSTArrayBase constructor
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void BSPreCulledObjects_destroy_PreCulledRainIDA();                                 // destroys the array at exit
int  atexit_f(void (*function)());               // atexit

// src: modding community (BSTArray of 4-byte elements)
struct BSTArray_142b4b410 : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern BSTArrayHeapAllocator BSPreCulledObjects_PreCulledRainIDA; // the array's block
extern BSTArrayBase          DAT_1467222e8; // the array's size

// Start-up initialiser: constructs the global array with room for 4096 elements and registers its destructor.
int BSPreCulledObjects_init_PreCulledRainIDA()
{
    BSTArrayHeapAllocator_ctor(&BSPreCulledObjects_PreCulledRainIDA);
    BSTArrayBase_ctor(&DAT_1467222e8);
    BSTArrayBase_InitialReserve(&DAT_1467222e8, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&BSPreCulledObjects_PreCulledRainIDA), 0x1000, 4);
    return atexit_f(BSPreCulledObjects_destroy_PreCulledRainIDA);
}
}   // namespace f4m_142b4b410

// @f4 0x142b4b460
// BSPreCulledObjects::`dynamic initializer for 'PreCulledShadowIDA''   bspreculledobjects.cpp:43
namespace f4m_142b4b470 {
extern "C" char BSPreCulledObjects_PreCulledShadowIDA[];
extern "C" char DAT_1467222d0[];
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" char BSTArrayBase_InitialReserve(void* self,
                               const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>& functor,
                               uint32_t capacity, uint32_t itemSize);
extern "C" void BSPreCulledObjects_destroy_PreCulledShadowIDA();
extern "C" int atexit_f(void (*fn)());

// Dynamic initialiser of the engine's shared 4-byte BSTArray: it constructs the
// heap allocator and the array base, reserves 0x1000 elements, and registers the
// array's destructor with the CRT.  src: reasoned name
void BSPreCulledObjects_init_PreCulledShadowIDA()
{
    BSTArrayHeapAllocator* allocator = (BSTArrayHeapAllocator*)BSPreCulledObjects_PreCulledShadowIDA;
    BSTArrayHeapAllocator_ctor(allocator);

    BSTArrayBase* array = (BSTArrayBase*)DAT_1467222d0;
    BSTArrayBase_ctor(array);

    BSTArrayBase_InitialReserve(array, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(allocator),
                  0x1000, 4);

    atexit_f(&BSPreCulledObjects_destroy_PreCulledShadowIDA);
}
}   // namespace f4m_142b4b470

// @f4 0x142b4b4c0
// BSPreCulledObjects::`dynamic initializer for 'VisibleTrackedIDSet''   bspreculledobjects.cpp:61
namespace f4m_142b4b4d0 {
void atexit_f(void (*)());
void BSPreCulledObjects_destroy_VisibleTrackedIDSet();

void BSPreCulledObjects_init_VisibleTrackedIDSet()
{
    atexit_f(BSPreCulledObjects_destroy_VisibleTrackedIDSet);
}
}   // namespace f4m_142b4b4d0

// @f4 0x142b4b4d0
// BSPreCulledObjects::`dynamic initializer for 'VisibleTrackedObjSet''   bspreculledobjects.cpp:63
namespace f4m_142b4b4e0 {
void atexit_f(void (*)());
void BSPreCulledObjects_destroy_VisibleTrackedObjSet();

void BSPreCulledObjects_init_VisibleTrackedObjSet()
{
    atexit_f(BSPreCulledObjects_destroy_VisibleTrackedObjSet);
}
}   // namespace f4m_142b4b4e0

// @f4 0x142c08de0
// BSPreCulledObjects::`dynamic atexit destructor for 'IDto3Dmap''
namespace f4m_142c08df0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c78a8;
void BSTScatterTableBase_dtor_3(void *object);

void BSPreCulledObjects_destroy_IDto3Dmap_2() { BSTScatterTableBase_dtor_3(&DAT_1438c78a8); }
}   // namespace f4m_142c08df0

// @f4 0x142c08df0
// BSPreCulledObjects::`dynamic atexit destructor for 'IDtoCallbackMap''
namespace f4m_142c08e00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c78d8;
void BSTScatterTableBase_dtor(void *object);

void BSPreCulledObjects_destroy_IDtoCallbackMap() { BSTScatterTableBase_dtor(&DAT_1438c78d8); }
}   // namespace f4m_142c08e00

// @f4 0x142c08e00
// BSPreCulledObjects::`dynamic atexit destructor for 'ObjToCallbackMap''
namespace f4m_142c08e10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c7908;
void BSTScatterTableBase_dtor_2(void *object);

void BSPreCulledObjects_destroy_ObjToCallbackMap() { BSTScatterTableBase_dtor_2(&DAT_1438c7908); }
}   // namespace f4m_142c08e10

// @f4 0x142c08e10
// BSPreCulledObjects::`dynamic atexit destructor for 'PreCulledIDA''
namespace f4m_142c08e20 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSPreCulledObjects_PreCulledIDA;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void BSPreCulledObjects_destroy_PreCulledIDA()
{
    if (BSPreCulledObjects_PreCulledIDA.heap.data) {
        BSTArray_DestructItems(&BSPreCulledObjects_PreCulledIDA, 0, BSPreCulledObjects_PreCulledIDA.base.size);
        BSPreCulledObjects_PreCulledIDA.heap.Deallocate();
        BSPreCulledObjects_PreCulledIDA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSPreCulledObjects_PreCulledIDA.base);
    BSTArrayHeapAllocator_dtor(&BSPreCulledObjects_PreCulledIDA.heap);
}
}   // namespace f4m_142c08e20

// @f4 0x142c08e70
// BSPreCulledObjects::`dynamic atexit destructor for 'PreCulledRainIDA''
namespace f4m_142c08e80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSPreCulledObjects_PreCulledRainIDA;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void BSPreCulledObjects_destroy_PreCulledRainIDA()
{
    if (BSPreCulledObjects_PreCulledRainIDA.heap.data) {
        BSTArray_DestructItems(&BSPreCulledObjects_PreCulledRainIDA, 0, BSPreCulledObjects_PreCulledRainIDA.base.size);
        BSPreCulledObjects_PreCulledRainIDA.heap.Deallocate();
        BSPreCulledObjects_PreCulledRainIDA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSPreCulledObjects_PreCulledRainIDA.base);
    BSTArrayHeapAllocator_dtor(&BSPreCulledObjects_PreCulledRainIDA.heap);
}
}   // namespace f4m_142c08e80

// @f4 0x142c08ed0
// BSPreCulledObjects::`dynamic atexit destructor for 'PreCulledShadowIDA''
namespace f4m_142c08ee0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSPreCulledObjects_PreCulledShadowIDA;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void BSPreCulledObjects_destroy_PreCulledShadowIDA()
{
    if (BSPreCulledObjects_PreCulledShadowIDA.heap.data) {
        BSTArray_DestructItems(&BSPreCulledObjects_PreCulledShadowIDA, 0, BSPreCulledObjects_PreCulledShadowIDA.base.size);
        BSPreCulledObjects_PreCulledShadowIDA.heap.Deallocate();
        BSPreCulledObjects_PreCulledShadowIDA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSPreCulledObjects_PreCulledShadowIDA.base);
    BSTArrayHeapAllocator_dtor(&BSPreCulledObjects_PreCulledShadowIDA.heap);
}
}   // namespace f4m_142c08ee0

// @f4 0x142c08f30
// BSPreCulledObjects::`dynamic atexit destructor for 'VisibleTrackedIDSet''
namespace f4m_142c08f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c7938;
void BSTScatterTableBase_dtor_4(void *object);

void BSPreCulledObjects_destroy_VisibleTrackedIDSet() { BSTScatterTableBase_dtor_4(&DAT_1438c7938); }
}   // namespace f4m_142c08f40

// @f4 0x142c08f40
// BSPreCulledObjects::`dynamic atexit destructor for 'VisibleTrackedObjSet''
namespace f4m_142c08f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1438c7968;
void BSTScatterTableBase_dtor_5(void *object);

void BSPreCulledObjects_destroy_VisibleTrackedObjSet() { BSTScatterTableBase_dtor_5(&DAT_1438c7968); }
}   // namespace f4m_142c08f50
