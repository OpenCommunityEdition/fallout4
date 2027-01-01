#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include "havok_base.h"
#include <stdint.h>
#include <memory>
#include "MemoryManager.h"
#include <vector>
#include <new>
#include <windows.h>
#include <cstdint>
#include <utility>
#include <map>
#include <list>
#include <xutility>
#include <stdexcept>

// @f4 0x140256b60
// NVFlex::CollisionGeometryCache::PushToDevice   collisiongeometrycache.cpp:381
namespace f4m_140256b70 {
struct FlexSolver;
struct FlexMesh;
struct FlexShapeGeometry {
  FlexMesh *mesh;
  unsigned shapeData[2];
};
struct FlexVector {
  float x, y, z, w;
};
extern "C" void flexSetShapes(FlexSolver *, const FlexShapeGeometry *, int,
                              const FlexVector *, const FlexVector *,
                              const unsigned *, const FlexVector *,
                              const FlexVector *, const FlexVector *,
                              const FlexVector *, const unsigned *, int, int);

namespace NVFlex {
struct ProfileRange {
  const char *label;
  double startTime;
  bool disabled;
};
void NVFlex_Timer_ctor(ProfileRange *, const char *);
void NVFlex_Timer_dtor(ProfileRange *);
void BSCRC32_GenerateCRC(unsigned *, FlexMesh *, unsigned);
struct MeshState {
  void *deviceData;
  unsigned lastUsed;
  unsigned attributes;
};
struct MeshBucket {
  FlexMesh *key;
  MeshState state;
  MeshBucket *next;
};
struct OverwriteExisting {};
struct MeshMap {
  unsigned metadata, capacity, freeCount, freeIndex;
  MeshBucket *sentinel;
  void *allocation;
  MeshBucket *buckets;
  bool lookup(FlexMesh *key, MeshState &value) const {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    MeshBucket *found = 0;
    if (buckets) {
      MeshBucket *entry = buckets + (hash & (capacity - 1));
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
    bool present = found != 0;
    if (present)
      value = found->state;
    return present;
  }
};
bool BSTScatterTableKernel_SetAt(MeshMap *, MeshBucket *, unsigned, FlexMesh *const *,
                   const MeshState *, const OverwriteExisting &);
void BSTScatterTableBase_Rehash(MeshMap *);
struct PinnedStorage {
  void *data;
  unsigned capacity;
};
template <class T> struct ShapeArray : PinnedStorage, BSTArrayBase {
  T *items() const { return static_cast<T *>(data); }
  T &operator[](unsigned i) const { return items()[i]; }
};
enum ShapeType { Sphere, Capsule, Box, Convex };
inline ShapeType shapeType(unsigned flags) {
  return static_cast<ShapeType>(flags & 7);
}
struct CollisionGeometryCache {
  char objectCaches[0x80];
  MeshMap meshes;
  char otherCaches[0x30];
  ShapeArray<FlexShapeGeometry> geometry;
  ShapeArray<unsigned> flags, indices;
  ShapeArray<FlexVector> boundsMin, boundsMax, positions, rotations,
      previousPositions, previousRotations;
  unsigned generation;
  void PushToDevice(FlexSolver *solver);
};

// src: STRING "NVFlex::CollisionGeometryCache::PushToDevice"
void CollisionGeometryCache::PushToDevice(FlexSolver *solver) {
  ProfileRange operation;
  NVFlex_Timer_ctor(&operation, "NVFlex::CollisionGeometryCache::PushToDevice");
  if (flags.size) {
    for (unsigned i = 0; i < flags.size; ++i) {
      if (shapeType(flags[i]) == Convex) {
        FlexMesh *mesh = geometry[indices[i]].mesh;
        MeshMap &map = meshes;
        MeshState value;
        FlexMesh *key = mesh;
        if (map.lookup(mesh, value)) {
          value.lastUsed = generation;
          unsigned hash;
          BSCRC32_GenerateCRC(&hash, mesh, 0);
          unsigned savedHash = hash;
          OverwriteExisting overwrite;
          while (!BSTScatterTableKernel_SetAt(&map, map.buckets, savedHash, &key, &value,
                                overwrite))
            BSTScatterTableBase_Rehash(&map);
        } else {
          printf("Invalid mesh reference in shape geometries %p\n", mesh);
        }
      }
    }
    {
      ProfileRange upload;
      NVFlex_Timer_ctor(&upload, "flexSetShapes");
      flexSetShapes(solver, geometry.items(), geometry.size, boundsMin.items(),
                    boundsMax.items(), indices.items(), positions.items(),
                    rotations.items(), previousPositions.items(),
                    previousRotations.items(), flags.items(), flags.size, 2);
      NVFlex_Timer_dtor(&upload);
    }
  } else {
    ProfileRange clear;
    NVFlex_Timer_ctor(&clear, "flexSetShapes0");
    flexSetShapes(solver, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
    NVFlex_Timer_dtor(&clear);
  }
  ++generation;
  NVFlex_Timer_dtor(&operation);
}
} // namespace NVFlex
}   // namespace f4m_140256b70

// @f4 0x140256e70
// NVFlex::CollisionGeometryCache::FindTriangleMesh   collisiongeometrycache.cpp:457
namespace f4m_140256e80 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140256e80 { uint64_t key; void* value; Entry_140256e80* next; };

struct Table_140256e80 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140256e80* sentinel;
    uint8_t pad18[0x8];
    Entry_140256e80* entries;

    __forceinline Entry_140256e80* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140256e80* result = 0;
        if (entries) {
            Entry_140256e80* e = &entries[hash & (capacity - 1)];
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

struct Owner_140256e80 {
    uint8_t pad0[0x50];
    Table_140256e80 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140256e80(Owner_140256e80* table, uint64_t key)
{
    void* value = 0;
    Entry_140256e80* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140256e80

// @f4 0x1402570a0
// NVFlex::CollisionGeometryCache::TrimTriangleMeshes   collisiongeometrycache.cpp:466
namespace f4m_1402570b0 {
extern "C" void NVFlex_Timer_ctor(void* self, const char* name);
extern "C" void BSTScatterTableBase_ConditionalRemoveImpl(void* self, void* desc);
extern "C" void NVFlex_Timer_dtor(void* self);
extern "C" const char NVFlex_CollisionGeometryCache_TrimTriangleMeshes[];

struct Cls_1402570b0 {
    uint8_t unk00[0x80];
    uint8_t unk80;
};

extern "C" void NVFlex_CollisionGeometryCache_TrimTriangleMeshes_2(Cls_1402570b0* self)
{
    uint8_t buf30[0x20];
    NVFlex_Timer_ctor(buf30, "TrimTriangleMeshes");
    struct {
        Cls_1402570b0* obj;
        uint32_t* value;
    } desc;
    uint32_t value = 0x258;
    desc.obj = self;
    desc.value = &value;
    BSTScatterTableBase_ConditionalRemoveImpl(&self->unk80, &desc);
    NVFlex_Timer_dtor(buf30);
}
}   // namespace f4m_1402570b0

// @f4 0x140257110
// <lambda_a6001c0dca07d76b4e8e2b680e9ed825>::operator()   collisiongeometrycache.cpp:39
namespace f4m_140257120 {
extern "C" {
    void flexDestroyTriangleMesh_f(void* param);
}

int32_t lambda_a6001c0d_op_call(void* param_rdi, void* param_rsi)
{
    flexDestroyTriangleMesh_f(param_rsi);
    return 1;
}
}   // namespace f4m_140257120

// @f4 0x140257130
// <lambda_a6001c0dca07d76b4e8e2b680e9ed825>::<helper_func_cdecl>   collisiongeometrycache.cpp:47
namespace f4m_140257140 {
uint32_t flexDestroyTriangleMesh_f(void* first, void* second, void* third, void* fourth);

// Forward the incoming arguments to the queued worker and report success.
uint32_t lambda_a6001c0d(void* first, void* second, void* third, void* fourth)
{
    flexDestroyTriangleMesh_f(first, second, third, fourth);
    return 1;
}
}   // namespace f4m_140257140

// @f4 0x140257180
// <lambda_cefb9f69dd93d75ba7ce53cfe9f2f637>::operator()   collisiongeometrycache.cpp:63
namespace f4m_140257190 {
// src: PC_PDB_2019 0x140257190

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

struct hknpBodyId
{
    unsigned int uiID;
    bool operator==(const hknpBodyId& arOther) const { return uiID == arOther.uiID; }
};

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.uiID, 0);
        const entry_type* pFound = 0;
        if (pTable) {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

struct CachedBody
{
    char pad00[0x18];
    bool bUsed;   // +0x18
    char pad19[0x1c - 0x19];
};

struct CollisionGeometryCache
{
    CachedBody* pBodies;                                  // +0x00 (BSTArray data)
    char pad08[0x18 - 0x08];
    BSTHashMap<hknpBodyId, unsigned int> kBodyMap;      // +0x18
};

struct MarkUsedBodiesClosure
{
    CollisionGeometryCache* pThis;
    unsigned int& ruiUsedCount;
};

int lambda_cefb9f69_op_call(const MarkUsedBodiesClosure& arClosure, hknpBodyId aBodyId)
{
    unsigned int uiIndex;
    if (arClosure.pThis->kBodyMap.GetAt(aBodyId, uiIndex)) {
        arClosure.pThis->pBodies[uiIndex].bUsed = true;
        ++arClosure.ruiUsedCount;
    }
    return 1;
}
}   // namespace f4m_140257190

// @f4 0x140257240
// <lambda_8e153a2e6a63337d8ae9ce29303baffb>::operator()   collisiongeometrycache.cpp:474
namespace f4m_140257250 {
// Declarations of the two unnamed helpers used below.  Their addresses come from the pack's symbol map.
void BSCRC32_GenerateCRC(void* out, void* object, uint32_t flags);
void BSTScatterTableKernel_ConditionalRemoveAt(void* params, void* neighbor, uint32_t count, void* owner, void* result);

// The Flex triangle-array destructor is a named import in the game's symbol map.
extern "C" void flexDestroyTriangleMesh(void* mesh);

struct RefObject;

struct RefObjectVTable {
    void* unknown0;
    void* unknown8;
    void* unknown10;
    void (__fastcall* release)(RefObject* self);
};

// A word at +8 holds a 16-bit reference count and a 16-bit tag at +0xA.
union RefWord {
    volatile uint32_t value;
    struct {
        uint16_t count;
        uint16_t tag;
    } halves;
};

struct RefObject {
    RefObjectVTable* vtbl;
    RefWord refs;
    uint32_t trailing;
};

// Small parameter block reached at +0x50 of the generation object.
struct GenParams {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct GenState {
    int32_t f000;
    int32_t f004;
    int32_t f008;
    int32_t f00C;
    int32_t f010;
    int32_t f014;
    int32_t f018;
    int32_t f01C;
    int32_t f020;
    int32_t f024;
    int32_t f028;
    int32_t f02C;
    int32_t f030;
    int32_t f034;
    int32_t f038;
    int32_t f03C;
    int32_t f040;
    int32_t f044;
    int32_t f048;
    int32_t f04C;
    GenParams params;
    void* neighbor;

    int32_t f078;
    int32_t f07C;
    int32_t f080;
    int32_t f084;
    int32_t f088;
    int32_t f08C;
    int32_t f090;
    int32_t f094;
    int32_t f098;
    int32_t f09C;
    int32_t f0A0;
    int32_t f0A4;
    int32_t f0A8;
    int32_t f0AC;
    int32_t f0B0;
    int32_t f0B4;
    int32_t f0B8;
    int32_t f0BC;
    int32_t f0C0;
    int32_t f0C4;
    int32_t f0C8;
    int32_t f0CC;
    int32_t f0D0;
    int32_t f0D4;
    int32_t f0D8;
    int32_t f0DC;
    int32_t f0E0;
    int32_t f0E4;
    int32_t f0E8;
    int32_t f0EC;
    int32_t f0F0;
    int32_t f0F4;
    int32_t f0F8;
    int32_t f0FC;
    int32_t f100;
    int32_t f104;
    int32_t f108;
    int32_t f10C;
    int32_t f110;
    int32_t f114;
    int32_t f118;
    int32_t f11C;
    int32_t f120;
    int32_t f124;
    int32_t f128;
    int32_t f12C;
    int32_t f130;
    int32_t f134;
    int32_t f138;
    int32_t f13C;
    int32_t f140;
    int32_t f144;
    int32_t f148;
    int32_t f14C;
    int32_t f150;
    int32_t f154;
    int32_t f158;
    int32_t f15C;
    int32_t f160;
    int32_t f164;
    int32_t f168;
    int32_t f16C;
    int32_t f170;
    int32_t f174;
    int32_t f178;
    int32_t f17C;
    int32_t f180;
    int32_t f184;
    int32_t f188;
    int32_t f18C;
    int32_t f190;
    int32_t f194;
    int32_t f198;
    int32_t f19C;
    int32_t f1A0;
    int32_t f1A4;
    int32_t f1A8;
    int32_t f1AC;
    int32_t triangleLimit;

};

struct Counter {
    int32_t value;
};

struct TriangleOwner {
    RefObject* ref;
    int32_t refCount;
};

struct GenerationManager {
    GenState* state;
    Counter* counter;
};

// Reasoned name: it checks the triangle budget before releasing a Flex triangle mesh and its parameters.
// src: reasoned name from the flexDestroyTriangleMesh call and the generation-state layout
int32_t ReleaseFlexTriangles(GenerationManager* manager, void* mesh, TriangleOwner* owner, bool* succeeded)
{
    if ((int32_t)(manager->state->triangleLimit - owner->refCount) > manager->counter->value) {
        flexDestroyTriangleMesh(mesh);

        {
            RefObject* const ref = owner->ref;
            if (ref->refs.halves.tag != 0) {
                uint32_t oldValue;
                uint32_t newValue;
                do {
                    oldValue = ref->refs.value;
                    const uint32_t mixed = (oldValue - 1) ^ oldValue;
                    newValue = oldValue ^ (mixed & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&ref->refs.value, (long)newValue, (long)oldValue) != (long)oldValue);

                if ((uint16_t)newValue == 0)
                    ref->vtbl->release(ref);
            }
        }

        GenState* const state = manager->state;
        uint8_t outParams;
        uint32_t resultCount;
        BSCRC32_GenerateCRC(&resultCount, owner->ref, 0);

        BSTScatterTableKernel_ConditionalRemoveAt(&state->params, state->neighbor, resultCount, owner, &outParams);

        *succeeded = true;
    } else {
        *succeeded = false;
    }
    return 1;
}
}   // namespace f4m_140257250

// @f4 0x140257320
// <lambda_08fdaa6ecf8b2459f06f91946fe8cbcf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140257330 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_08fdaa6e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140257330

// @f4 0x1402573a0
// <lambda_d72f437b65860c2f18bac6b79b30c6fe>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402573b0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d72f437b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402573b0

// @f4 0x140257430
// <lambda_5ce802618b15144d506d123597dc14a5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140257440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ce80261_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140257440

// @f4 0x140257480
// <lambda_5ce802618b15144d506d123597dc14a5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140257490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ce80261(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140257490

// @f4 0x140257500
// <lambda_54ab8432a3a919287c7034e9567bd211>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140257510 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_54ab8432_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140257510

// @f4 0x140257520
// <lambda_54ab8432a3a919287c7034e9567bd211>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140257530 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_54ab8432(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140257530

// @f4 0x140257890
// BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatter   bstscattertable.h:1181
namespace f4m_1402578a0 {
struct FlexTriangleMesh;
extern "C" void flexDestroyTriangleMesh(FlexTriangleMesh*);
namespace BSCRC32 {
    void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
class hknpShape : public hkReferencedObject {};

namespace NVFlex {
class CollisionGeometryCache {
public:
    struct ShapeRef {
        const hknpShape* shape;
    };
    struct CachedShape {
        ShapeRef ref;
        int lastUsed;
    };
    struct MeshMap {
        struct Entry {
            ShapeRef key;
            FlexTriangleMesh* mesh;
            Entry* next;
        };
        unsigned metadata, capacity, freeCount, freeIndex;
        Entry* sentinel;
        void* allocator;
        Entry* entries;

        __forceinline void Remove(const ShapeRef& ref) {
            unsigned hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(ref.shape), 0);
            if (!entries)
                return;
            Entry* entry = entries + (hash & (capacity - 1));
            if (!entry->next)
                return;
            Entry* previous = 0;
            do {
                if (entry->key.shape == ref.shape) {
                    Entry* next = entry->next;
                    if (next == sentinel) {
                        if (previous)
                            previous->next = sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++freeCount;
                    return;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != sentinel);
        }
    };
    char objectInfoAndMap[72];
    void* meshMapState;
    MeshMap meshMap;
    char meshUsageAndArrays[312];
    int updateCounter;
};

struct TrimMeshes {
    CollisionGeometryCache* cache;
    const int* maxAge;

    __forceinline bool operator()(FlexTriangleMesh* mesh, CollisionGeometryCache::CachedShape shape) const {
        if (cache->updateCounter - shape.lastUsed <= *maxAge)
            return false;
        flexDestroyTriangleMesh(mesh);
        shape.ref.shape->removeReference();
        cache->meshMap.Remove(shape.ref);
        return true;
    }
};
}

struct BSTScatterTableDefaultKVStorage;
template<class Key> struct BSTScatterTableDefaultHashPolicy;
template<class Key, class Value, class Storage> struct BSTScatterTableEntry;
template<class Entry> struct BSTScatterTableHeapAllocator;
template<class Key, class Value, class Storage, class Hash, class Alloc, unsigned Alignment>
struct BSTScatterTableTraits;

typedef NVFlex::CollisionGeometryCache::CachedShape CachedShape;
typedef BSTScatterTableEntry<FlexTriangleMesh*, CachedShape, BSTScatterTableDefaultKVStorage> MeshEntry;
typedef BSTScatterTableTraits<FlexTriangleMesh*, CachedShape, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<FlexTriangleMesh*>, BSTScatterTableHeapAllocator<MeshEntry>, 8> MeshTraits;

template<class Traits> class BSTScatterTableBase;
template<> class BSTScatterTableBase<MeshTraits> {
    struct Entry {
        FlexTriangleMesh* key;
        CachedShape value;
        Entry* next;
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    struct Iterator {
        Entry* entry;
        Entry* last;
    };
    static bool IsEmpty(Entry* p, Entry* stop) {
        return p < stop && !p->next;
    }
    static Entry* Seek(Entry* p, Entry* stop) {
        while (IsEmpty(p, stop)) ++p;
        return p;
    }
protected:
    template<class Predicate> void ConditionalRemoveImpl(const Predicate& aFunctor);
};

// The two captured pointers supply the cache and age limit for the removal predicate.
template<>
// src: PC_PDB_2019 0x1402578a0
void BSTScatterTableBase<MeshTraits>::ConditionalRemoveImpl(const NVFlex::TrimMeshes& aFunctor)
{
    Entry* first = 0;
    Entry* bound = 0;
    if (entries) {
        bound = entries + capacity;
        first = Seek(entries, bound);
    }
    Iterator iter;
    iter.entry = first;
    iter.last = bound;
    Entry*& curr = iter.entry;
    Entry* limit = iter.last;
    Entry* end = entries ? entries + capacity : 0;
    while (curr != end) {
        if (aFunctor(curr->key, curr->value)) {
            Entry* following = curr;
            Entry* next = curr->next;
            if (next) {
                Entry* removed;
                if (next == sentinel) {
                    unsigned hash;
                    BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(curr->key), 0);
                    Entry* previous = entries + (hash & (capacity - 1));
                    if (previous != curr) {
                        while (previous->next != curr)
                            previous = previous->next;
                        previous->next = sentinel;
                    }
                    removed = curr;
                    ++following;
                } else {
                    curr->key = next->key;
                    curr->value = next->value;
                    curr->next = next->next;
                    removed = next;
                    if (next < curr)
                        ++following;
                }
                removed->next = 0;
                ++freeCount;
            }
            curr = Seek(following, limit);
        } else {
            do {
                ++curr;
            } while (IsEmpty(curr, limit));
        }
    }
}
}   // namespace f4m_1402578a0

// @f4 0x140257b20
// BSTArray<hknpBodyId,BSTArrayHeapAllocator>::ForEach<<lambda_cefb9f69dd93d75ba7ce53cfe9f2f637> >   bstarray.h:712
namespace f4m_140257b30 {
class Visitor
{
public:
    uint32_t lambda_cefb9f69_op_call(uint32_t value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_cefb9f69_op_call(value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140257b30

// @f4 0x140257b90
// BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatter   bstscattertable.h:1505
namespace f4m_140257ba0 {
// addr: 0x140257ba0
// src: reasoned from PC_PDB_2019 0x140257ba0 (BSTScatterTableBase ForEachImpl, CollisionGeometryCache)
// Visits the used slots of a collision-geometry scatter table and destroys
// each cached triangle mesh.

struct FlexTriangleMesh;

struct CachedShape_140257ba0
{
    unsigned long long m_unk00;
    unsigned long long m_unk08;
};

struct FlexEntry_140257ba0
{   static bool IsSlotUnused(const FlexEntry_140257ba0* apEntry, const FlexEntry_140257ba0* apEnd) { return apEntry < apEnd && apEntry->next == nullptr; }
    FlexTriangleMesh* key;           // +0x00
    CachedShape_140257ba0 value;     // +0x08
    FlexEntry_140257ba0* next;       // +0x18
};  // size 0x20

struct FlexTable_140257ba0
{
    unsigned int m_unk00;              // +0x00
    unsigned int m_uiCapacity;         // +0x04
    unsigned int m_unk08;              // +0x08
    unsigned int m_unk0C;              // +0x0C
    unsigned int m_unk10;              // +0x10
    unsigned int m_unk14;              // +0x14
    unsigned int m_unk18;              // +0x18
    unsigned int m_unk1C;              // +0x1C
    const FlexEntry_140257ba0* m_pTable; // +0x20
};

extern "C" void flexDestroyTriangleMesh(FlexTriangleMesh* apMesh);

void BSTScatterTableBase_ForEachImpl(const FlexTable_140257ba0* apTable)
{
    const FlexEntry_140257ba0* pEntry = nullptr;
    const FlexEntry_140257ba0* pEnd = nullptr;
    if (apTable->m_pTable)
    {
        pEntry = apTable->m_pTable;
        pEnd = apTable->m_pTable + apTable->m_uiCapacity;
        while (FlexEntry_140257ba0::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const FlexEntry_140257ba0* pEnd2 = nullptr;
    if (apTable->m_pTable)
        pEnd2 = apTable->m_pTable + apTable->m_uiCapacity;
    while (pEntry != pEnd2)
    {
        flexDestroyTriangleMesh(pEntry->key);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->next);
    }
}
}   // namespace f4m_140257ba0

// @f4 0x140258720
// std::_List_buy<std::pair<double,double>,std::allocator<std::pair<double,double> > >::_Buynode<std::pair<double,double> >   list:850
namespace f4m_140258730 {
struct PairedPointers {
  void *first;
  void *second;
};
extern uint8_t *std_List_alloc_Buynode0(void *owner, const void *key, uint64_t flags);

// src: reasoned append of a record containing a captured pointer pair.
void *AppendCapturedPointerPair(void *owner, const void *key, uint64_t flags,
                                const PairedPointers &value) {
  uint8_t *record = std_List_alloc_Buynode0(owner, key, flags);
  new (record + 0x10) PairedPointers(value);
  return record;
}
}   // namespace f4m_140258730

// @f4 0x140258750
// std::_Tree_buy<std::pair<char const * const,double>,std::allocator<std::pair<char const * const,double> > >::_Buynode<std::pair<char const *,double> >   xtree:945
namespace f4m_140258760 {
struct PairedPointers {
  void *first;
  void *second;
};
extern uint8_t *std_Tree_buy_Buynode0(void *owner);

// src: reasoned append of a reset record containing a pointer pair.
void *AppendResetPointerPair(void *owner, const PairedPointers &value) {
  uint8_t *record = std_Tree_buy_Buynode0(owner);
  PairedPointers *pair = reinterpret_cast<PairedPointers *>(record + 0x20);
  *reinterpret_cast<bool *>(record + 0x18) = false;
  *reinterpret_cast<bool *>(record + 0x19) = false;
  new (pair) PairedPointers(value);
  return record;
}
}   // namespace f4m_140258760

// @f4 0x140258790
// std::_Tree_buy<std::pair<char const * const,std::pair<long,double> >,std::allocator<std::pair<char const * const,std::pair<long,double> > > >::_Buynode<std::pair<char const *,std::pair<long,double> >    xtree:945
namespace f4m_1402587a0 {
struct PointerIndexEntry {
  PointerIndexEntry(const PointerIndexEntry &source)
      : object(source.object), index(source.index), context(source.context) {}
  void *object;
  uint32_t index;
  void *context;
};
struct AllocatedPointerIndexEntry {
  uint8_t unknown00[0x18];
  bool firstFlag;
  bool secondFlag;
  uint8_t unknown1a[6];
  PointerIndexEntry value;
};
extern AllocatedPointerIndexEntry *std_Tree_buy_Buynode0_2(void *owner);
// src: reasoned append of a copied pointer-index entry with reset flags.
AllocatedPointerIndexEntry *
AppendPointerIndexEntry(void *owner, const PointerIndexEntry &value) {
  AllocatedPointerIndexEntry *entry = std_Tree_buy_Buynode0_2(owner);
  entry->firstFlag = false;
  entry->secondFlag = false;
  new (&entry->value) PointerIndexEntry(value);
  return entry;
}
}   // namespace f4m_1402587a0

// @f4 0x1402592b0
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Insert_nohint<std::pair<char const * const,double> &,std::_Tree_no   xtree:1780
namespace f4m_1402592c0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A red-black tree node of a std::map-style container keyed by a 64-bit unsigned value (the Visual C++ 2012 _Tree
// node layout: left, parent, right, colour, nil flag, then the value).
struct TreeValue_1402592c0
{
	unsigned long long m_key;
};

struct TreeNode_1402592c0
{
	TreeNode_1402592c0* m_left;    // 00
	TreeNode_1402592c0* m_parent;  // 08
	TreeNode_1402592c0* m_right;   // 10
	char                m_color;   // 18
	char                m_isNil;   // 19
	TreeValue_1402592c0 m_value;   // 20
};

struct TreeIterator_1402592c0
{
	TreeNode_1402592c0* m_node;

	TreeIterator_1402592c0(TreeNode_1402592c0* a_node) : m_node(a_node) {}

	void Decrement()
	{
		if (m_node->m_isNil)
			m_node = m_node->m_right;
		else if (!m_node->m_left->m_isNil)
		{
			TreeNode_1402592c0* node = m_node->m_left;
			while (!node->m_right->m_isNil)
				node = node->m_right;
			m_node = node;
		}
		else
		{
			TreeNode_1402592c0* parent;
			while (!(parent = m_node->m_parent)->m_isNil && m_node == parent->m_left)
				m_node = parent;
			if (!m_node->m_isNil)
				m_node = parent;
		}
	}
};

struct TreeInsertResult_1402592c0
{
	TreeIterator_1402592c0 m_where;
	bool                   m_inserted;

	TreeInsertResult_1402592c0(const TreeIterator_1402592c0& a_where, bool a_inserted) :
		m_where(a_where), m_inserted(a_inserted) {}
};

// The tree itself: the head (sentinel) node, then the element count.
struct Tree_1402592c0
{
	TreeNode_1402592c0* m_head;  // 00
	unsigned long long  m_size;  // 08

	TreeIterator_1402592c0 std_Tree_Insert_at_2(bool a_addLeft, TreeNode_1402592c0* a_where, TreeValue_1402592c0& a_value,
		TreeNode_1402592c0* a_node);

	void FreeNode(TreeNode_1402592c0* a_node)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(a_node, false);
	}

	TreeInsertResult_1402592c0 std_Tree_Insert_nohint(bool a_leftish, TreeValue_1402592c0& a_value, TreeNode_1402592c0* a_node);
};

// Inserts a node unless its key is already present (std::_Tree::_Insert_nohint of a unique-key tree); a duplicate's
// node is freed through the memory manager.
TreeInsertResult_1402592c0 Tree_1402592c0::std_Tree_Insert_nohint(bool a_leftish, TreeValue_1402592c0& a_value,
	TreeNode_1402592c0* a_node)
{
	TreeNode_1402592c0* tryNode = m_head->m_parent;
	TreeNode_1402592c0* whereNode = m_head;
	bool addLeft = true;

	while (!tryNode->m_isNil)
	{
		whereNode = tryNode;
		if (a_leftish)
			addLeft = !(tryNode->m_value.m_key < a_value.m_key);
		else
			addLeft = a_value.m_key < tryNode->m_value.m_key;
		tryNode = addLeft ? tryNode->m_left : tryNode->m_right;
	}

	TreeIterator_1402592c0 where(whereNode);
	if (!addLeft)
		;
	else if (where.m_node == m_head->m_left)
		return TreeInsertResult_1402592c0(std_Tree_Insert_at_2(true, whereNode, a_value, a_node), true);
	else
		where.Decrement();

	if (where.m_node->m_value.m_key < a_value.m_key)
		return TreeInsertResult_1402592c0(std_Tree_Insert_at_2(addLeft, whereNode, a_value, a_node), true);

	FreeNode(a_node);
	return TreeInsertResult_1402592c0(where, false);
}
}   // namespace f4m_1402592c0

// @f4 0x140259420
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Insert_nohint<std::pair<char cons   xtree:1780
namespace f4m_140259430 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A red-black tree node of a std::map-style container keyed by a 64-bit unsigned value (the Visual C++ 2012 _Tree
// node layout: left, parent, right, colour, nil flag, then the value).
struct TreeValue_140259430
{
	unsigned long long m_key;
};

struct TreeNode_140259430
{
	TreeNode_140259430* m_left;    // 00
	TreeNode_140259430* m_parent;  // 08
	TreeNode_140259430* m_right;   // 10
	char                m_color;   // 18
	char                m_isNil;   // 19
	TreeValue_140259430 m_value;   // 20
};

struct TreeIterator_140259430
{
	TreeNode_140259430* m_node;

	TreeIterator_140259430(TreeNode_140259430* a_node) : m_node(a_node) {}

	void Decrement()
	{
		if (m_node->m_isNil)
			m_node = m_node->m_right;
		else if (!m_node->m_left->m_isNil)
		{
			TreeNode_140259430* node = m_node->m_left;
			while (!node->m_right->m_isNil)
				node = node->m_right;
			m_node = node;
		}
		else
		{
			TreeNode_140259430* parent;
			while (!(parent = m_node->m_parent)->m_isNil && m_node == parent->m_left)
				m_node = parent;
			if (!m_node->m_isNil)
				m_node = parent;
		}
	}
};

struct TreeInsertResult_140259430
{
	TreeIterator_140259430 m_where;
	bool                   m_inserted;

	TreeInsertResult_140259430(const TreeIterator_140259430& a_where, bool a_inserted) :
		m_where(a_where), m_inserted(a_inserted) {}
};

// The tree itself: the head (sentinel) node, then the element count.
struct Tree_140259430
{
	TreeNode_140259430* m_head;  // 00
	unsigned long long  m_size;  // 08

	TreeIterator_140259430 std_Tree_Insert_at(bool a_addLeft, TreeNode_140259430* a_where, TreeValue_140259430& a_value,
		TreeNode_140259430* a_node);

	void FreeNode(TreeNode_140259430* a_node)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(a_node, false);
	}

	TreeInsertResult_140259430 std_Tree_Insert_nohint_2(bool a_leftish, TreeValue_140259430& a_value, TreeNode_140259430* a_node);
};

// Inserts a node unless its key is already present (std::_Tree::_Insert_nohint of a unique-key tree); a duplicate's
// node is freed through the memory manager.
TreeInsertResult_140259430 Tree_140259430::std_Tree_Insert_nohint_2(bool a_leftish, TreeValue_140259430& a_value,
	TreeNode_140259430* a_node)
{
	TreeNode_140259430* tryNode = m_head->m_parent;
	TreeNode_140259430* whereNode = m_head;
	bool addLeft = true;

	while (!tryNode->m_isNil)
	{
		whereNode = tryNode;
		if (a_leftish)
			addLeft = !(tryNode->m_value.m_key < a_value.m_key);
		else
			addLeft = a_value.m_key < tryNode->m_value.m_key;
		tryNode = addLeft ? tryNode->m_left : tryNode->m_right;
	}

	TreeIterator_140259430 where(whereNode);
	if (!addLeft)
		;
	else if (where.m_node == m_head->m_left)
		return TreeInsertResult_140259430(std_Tree_Insert_at(true, whereNode, a_value, a_node), true);
	else
		where.Decrement();

	if (where.m_node->m_value.m_key < a_value.m_key)
		return TreeInsertResult_140259430(std_Tree_Insert_at(addLeft, whereNode, a_value, a_node), true);

	FreeNode(a_node);
	return TreeInsertResult_140259430(where, false);
}
}   // namespace f4m_140259430

// @f4 0x140259b00
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::insert<std::pair<char const *,double> >   xtree:1157
namespace f4m_140259b10 {
// addr: 0x140259b10
// src: PC_PDB_2019 0x140259b10
// src: public symbol name, PC_PDB_2019 0x140259b10

inline void* operator new(unsigned __int64, void* _Where) { return _Where; }
inline void operator delete(void*, void*) {}

// std::pair<char const*, double>
struct Pair_140259b10
{
    const char* first;
    double second;
};

// std::pair<char const* const, double>
struct CPair_140259b10
{
    const char* const first;
    double second;

    CPair_140259b10(Pair_140259b10&& _Right) : first(_Right.first), second(_Right.second) {}
};

// std::_Tree_node
struct Node_140259b10
{
    Node_140259b10* _Left;
    Node_140259b10* _Parent;
    Node_140259b10* _Right;
    char _Color;
    char _Isnil;
    CPair_140259b10 _Myval;
};

// std::_Tree_const_iterator / _Tree_iterator
struct Iter_140259b10
{
    Node_140259b10* _Ptr;
};

// std::_Tree<std::_Tmap_traits<char const*, double, ...>>
class Tree_140259b10
{
public:
    // _Buynode0
    Node_140259b10* std_Tree_buy_Buynode0();
    // _Insert_hint
    Iter_140259b10 std_Tree_Insert_hint(Iter_140259b10 _Where, CPair_140259b10& _Val, Node_140259b10* _Node);

    Node_140259b10* _Buynode(Pair_140259b10&& _Val)
    {
        Node_140259b10* _Pnode = std_Tree_buy_Buynode0();
        _Pnode->_Color = 0;
        _Pnode->_Isnil = 0;
        new ((void*)&_Pnode->_Myval) CPair_140259b10(static_cast<Pair_140259b10&&>(_Val));
        return _Pnode;
    }

    // insert
    Iter_140259b10 std_Tree_insert(Iter_140259b10 _Where, Pair_140259b10&& _Val);
};

Iter_140259b10 Tree_140259b10::std_Tree_insert(Iter_140259b10 _Where, Pair_140259b10&& _Val)
{
    Node_140259b10* _Newnode = _Buynode(static_cast<Pair_140259b10&&>(_Val));
    return std_Tree_Insert_hint(_Where, _Newnode->_Myval, _Newnode);
}
}   // namespace f4m_140259b10

// @f4 0x140259b70
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::insert<std::pair<char const *,std:   xtree:1157
namespace f4m_140259b80 {
// The 0x18-byte value copied into a fresh node.  src: reasoned name
typedef struct
{
    void* p0;       // 0x00
    uint32_t v8;    // 0x08
    void* p10;      // 0x10
} NodeBlock;

// A source entry handed to the insert helper.  src: reasoned name
typedef struct
{
    void* v;        // 0x00
} SourceEntry;

typedef struct
{
    char pad0[0x18];
    uint8_t flag18;   // 0x18
    uint8_t flag19;   // 0x19
    char pad1[6];
    NodeBlock block;  // 0x20
} Node;

void* std_Tree_buy_Buynode0_2(void* a, void* b, SourceEntry c);
void std_Tree_Insert_hint_2(void* a, void* b, SourceEntry c, void* d, void* e);

// Creates a node, fills in its copied value and links it through the helper.
// src: reasoned name - the table it builds is not identified yet
void* LinkNode(void* a, void* b, SourceEntry c, NodeBlock* d)
{
    Node* node = (Node*)std_Tree_buy_Buynode0_2(a, b, c);
    node->flag18 = 0;
    node->flag19 = 0;
    NodeBlock* blk = &node->block;
    if (blk != 0)
    {
        blk->p0 = d->p0;
        blk->v8 = d->v8;
        blk->p10 = d->p10;
    }
    std_Tree_Insert_hint_2(a, b, c, blk, node);
    return b;
}
}   // namespace f4m_140259b80

// @f4 0x140259cc0
// NVFlex::Timer<NVFlex::timer::CPU>::Timer<NVFlex::timer::CPU>   timer.h:64
namespace f4m_140259cd0 {
extern uint8_t NVFlex_timerOff;
extern uint8_t NVFlex_timerInitialized;
extern int DAT_1438cce00;

struct Node_140259cd0 {
    Node_140259cd0* prev;    
    Node_140259cd0* next;    
    double accumulated;      
    double timestamp;        
};

extern Node_140259cd0* NVFlex_timeStack;
extern uint64_t DAT_1458e13d0;
extern CRITICAL_SECTION NVFlex_critSec;

extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
double NVFlex_getTimeDouble();
void NVFlex_setupTimer();

extern "C" __declspec(dllimport) void nvtxRangePushA(const char* name);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
}

struct Scope_140259cd0 {
    const char* name;    
    double time;         
    uint8_t flag;        
};

// src: PC_PDB_2019 0x140259cd0
Scope_140259cd0* NVFlex_Timer_ctor(Scope_140259cd0* scope, const char* name)
{
    scope->name = name;
    scope->flag = NVFlex_timerOff;
    nvtxRangePushA(name);

    if (scope->flag == 0)
    {
        scope->time = NVFlex_getTimeDouble();
        if (NVFlex_timerInitialized == 0)
        {
            NVFlex_setupTimer();
            NVFlex_timerInitialized = 1;
        }
        if (DAT_1458e13d0 != 0)
        {
            Node_140259cd0* head = NVFlex_timeStack;
            double value = scope->time;
            Node_140259cd0* node = head->next;
            node->accumulated += value - node->timestamp;
        }

        EnterCriticalSection(&NVFlex_critSec);

        Node_140259cd0* head = NVFlex_timeStack;
        double value = scope->time;
        Node_140259cd0* oldNext = head->next;

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        Node_140259cd0* node = static_cast<Node_140259cd0*>(DAT_1438cc980.Allocate(0x20, 0, false));
        if (node == 0)
            std::_Xbad_alloc();

        Node_140259cd0** nextSlot = &node->next;
        node->prev = head;
        if (nextSlot != 0)
            *nextSlot = oldNext;

        double* valueSlot = &node->accumulated;
        if (valueSlot != 0)
        {
            valueSlot[1] = value;
            valueSlot[0] = 0.0;
        }

        if (0x7fffffffffffffeULL - DAT_1458e13d0 < 1)
            std::_Xlength_error("list<T> too long");
        ++DAT_1458e13d0;

        head->next = node;
        node->next->prev = node;

        LeaveCriticalSection(&NVFlex_critSec);
    }
    return scope;
}
}   // namespace f4m_140259cd0

// @f4 0x140259fa0
// hkLocalArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::hkLocalArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hklocalarray.h:35
namespace f4m_140259fb0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_140259fb0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

// src: PC_PDB_2019 0x140259fb0 (hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>)
typedef short hknpShapeInstanceId_140259fb0;

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>, 32 bytes)
struct hkLocalArray_140259fb0 {
    hknpShapeInstanceId_140259fb0* m_data;          // src: reasoned (hkArray)
    int m_size;                                     // src: reasoned (hkArray)
    int m_capacityAndFlags;                         // src: reasoned (hkArray)
    hknpShapeInstanceId_140259fb0* m_localMemory;   // src: PC_PDB_2019 0x140259fb0
    int m_initialCapacity;                          // src: PC_PDB_2019 0x140259fb0

    hkLocalArray_140259fb0* hkLocalArray_ctor(int capacity);
};

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>::hkLocalArray(capacity))
hkLocalArray_140259fb0* hkLocalArray_140259fb0::hkLocalArray_ctor(int capacity) {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = (int)0x80000000;
    m_initialCapacity = capacity;
    hknpShapeInstanceId_140259fb0* memory = 0;
    if (capacity) {
        hkLifoAllocator_140259fb0* stack = (hkLifoAllocator_140259fb0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        memory = (hknpShapeInstanceId_140259fb0*)stack->fastBlockAlloc(capacity * (int)sizeof(hknpShapeInstanceId_140259fb0));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | (int)0x80000000;
    return this;
}
}   // namespace f4m_140259fb0

// @f4 0x14025a610
// NVFlex::Timer<NVFlex::timer::CPU>::~Timer<NVFlex::timer::CPU>   timer.h:88
namespace f4m_14025a620 {
extern "C" __declspec(dllimport) int __stdcall nvtxRangePop();

// The game heap: a static buffer that is set up on first use.
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game routes the global delete to its own heap.
inline void __cdecl operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

namespace NVFlex
{
    double getTimeDouble();

    namespace timer
    {
        class CPU;
    }

    template <class T>
    struct Timer
    {
        ~Timer();

        const char* name;
        double enterTime;
        bool myTimerOff;
    };
}

// Shared timer state (guessed roles from the use below).
extern CRITICAL_SECTION NVFlex_critSec;                              // timer lock
extern std::map<const char*, double> NVFlex_timings;                 // total time per timer name
extern std::map<const char*, std::pair<long, double> > NVFlex_timingsCountAndLast; // call count and last time per name
extern std::list<std::pair<double, double> > NVFlex_timeStack;         // stack of open timers: (child time, start time)

// src: PC_PDB_2019 0x14025a620
template <>
NVFlex::Timer<NVFlex::timer::CPU>::~Timer()
{
    nvtxRangePop();
    if (myTimerOff)
        return;

    EnterCriticalSection(&NVFlex_critSec);

    std::pair<double, double> top = NVFlex_timeStack.back();
    NVFlex_timeStack.pop_back();

    double now = getTimeDouble();
    double elapsed = now - top.second + top.first;
    NVFlex_timings[name] += elapsed;
    NVFlex_timingsCountAndLast[name] = std::make_pair(NVFlex_timingsCountAndLast[name].first + 1, elapsed);

    if (!NVFlex_timeStack.empty())
        NVFlex_timeStack.back().second = now;

    LeaveCriticalSection(&NVFlex_critSec);
}
}   // namespace f4m_14025a620

// @f4 0x14025aa10
// std::map<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> > >::operator[]   map:191
namespace f4m_14025aa20 {
typedef std::pair<const uint64_t, void*> MapEntry;

struct MapNode
{
    MapNode* left;
    MapNode* parent;
    MapNode* right;
    uint8_t color;
    bool sentinel;
    MapEntry entry;
};

struct MapIterator
{
    MapNode* node;

    explicit MapIterator(MapNode* current) : node(current) {}

    const uint64_t& Key() const { return node->entry.first; }
    void*& Value() const { return node->entry.second; }
};

struct OrderedMap
{
    MapNode* header;
    size_t size;

    MapIterator LowerBound(const uint64_t& key) const;
};

MapNode* std_Tree_buy_Buynode0(OrderedMap* map);
void std_Tree_Insert_hint(OrderedMap* map, MapNode** inserted, MapIterator hint, const MapEntry& entry, MapNode* node);

inline MapIterator OrderedMap::LowerBound(const uint64_t& key) const
{
    MapNode* candidate = header;
    for (MapNode* current = header->parent; !current->sentinel; )
    {
        if (current->entry.first < key)
        {
            current = current->right;
        }
        else
        {
            candidate = current;
            current = current->left;
        }
    }
    return MapIterator(candidate);
}

void*& std_map_op_at(OrderedMap* map, const uint64_t& key)
{
    MapIterator hint = map->LowerBound(key);
    if (hint.node != map->header && !(key < hint.Key()))
    {
        return hint.Value();
    }

    uint64_t newKey = key;
    MapNode* node = std_Tree_buy_Buynode0(map);
    node->color = 0;
    node->sentinel = false;
    new (&node->entry) MapEntry(newKey, static_cast<void*>(0));

    MapNode* inserted;
    std_Tree_Insert_hint(map, &inserted, hint, node->entry, node);
    return inserted->entry.second;
}
}   // namespace f4m_14025aa20

// @f4 0x14025b0a0
// BSTArray<NVFlex::CollisionObjectInfo,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_14025b0b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Add()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 28);
}
}   // namespace f4m_14025b0b0

// @f4 0x14025bca0
// NVFlex::CollisionGeometryCache::NumShapes   collisiongeometrycache.h:121
namespace f4m_14025bcb0 {
struct Obj {
    char m_pad[0x100];
    int m_value;
};

int NVFlex_CollisionGeometryCache_NumShapes(Obj* self) { return self->m_value; }
}   // namespace f4m_14025bcb0

// @f4 0x14025c0c0
// BSTHashMapBase<BSTHashMapTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTDefaultScatterTable<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *> > >::Remove   bsthashmap.h:238
namespace f4m_14025c0d0 {
struct UnkTable_14025c0d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14025c0d0
{
    uint64_t unk00;
    UnkTable_14025c0d0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_14025c0d0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_14025c0d0* owner, uint64_t* key)
{
    UnkTable_14025c0d0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14025c0d0

// @f4 0x14025ca40
// BSTArray<NVFlex::CollisionObjectInfo,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14025ca50 {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NVFlex_CollisionObjectInfoArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14025ca50

// @f4 0x14025cd70
// std::_Tree_buy<std::pair<char const * const,double>,std::allocator<std::pair<char const * const,double> > >::_Buynode0   xtree:897
namespace f4m_14025cd80 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                           // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed);  // src: PDB 1.10.155

// Tree node links: the head sentinel is stored in each of the three link slots.
struct LinkNode
{
    LinkNode* left;   // 0x00
    LinkNode* right;  // 0x08
    LinkNode* parent; // 0x10
};

struct TreeBuy
{
    LinkNode* head; // 0x00 (_Myhead)  // src: PDB 1.10.155
};

// Allocate a node for a std::map<char const*, double> tree and link it to the head.  // src: PDB 1.10.155
LinkNode* std_Tree_buy_Buynode0(TreeBuy* self)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    LinkNode** node = (LinkNode**)MemoryManager_Allocate(DAT_1438cc980, 0x30, 0, false);
    if (node == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    *node = self->head;
    LinkNode** right = node + 1;
    if (right != nullptr)
        *right = self->head;
    LinkNode** parent = node + 2;
    if (parent != nullptr)
        *parent = self->head;
    return (LinkNode*)node;
}
}   // namespace f4m_14025cd80

// @f4 0x14025cdf0
// std::_Tree_buy<std::pair<char const * const,std::pair<long,double> >,std::allocator<std::pair<char const * const,std::pair<long,double> > > >::_Buynode0   xtree:897
namespace f4m_14025ce00 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct Entry
{
    void* value;
};

Entry* std_Tree_buy_Buynode0_2(const Entry& initialValue)
{
    const size_t capacity = 7;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry* entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    if (!entries)
        std::_Xbad_alloc();

    new (entries) Entry(initialValue);
    new (entries + 1) Entry(initialValue);
    new (entries + 2) Entry(initialValue);
    return entries;
}
}   // namespace f4m_14025ce00

// @f4 0x14025db70
// hknpCompoundShape::getAllInstanceIds   hknpcompoundshape.inl:30
namespace f4m_14025db80 {
struct Element_14025db80
{
    char pad00[0x60];
    uint8_t flag;               // 0x60
    char pad61[0x80 - 0x61];
};

struct Int16Array_14025db80
{
    int16_t* data;              // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

struct Owner_14025db80
{
    char pad00[0x60];
    Element_14025db80* elements;    // 0x60
    int count;                      // 0x68

    void hknpCompoundShape_getAllInstanceIds(Int16Array_14025db80* out);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(void* result, void* info, Int16Array_14025db80* self, int newCapacity, int mode);

void Owner_14025db80::hknpCompoundShape_getAllInstanceIds(Int16Array_14025db80* out)
{
    int n = count;
    int capacity = out->capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int grown = capacity * 2;
        int wanted = n;
        if (n < grown)
            wanted = grown;
        char result[8];
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, out, wanted, 2);
    }
    for (int i = 0; i < n; ++i)
    {
        if (elements[(int16_t)i].flag == 0)
            out->data[out->size++] = (int16_t)i;
    }
}
}   // namespace f4m_14025db80

// @f4 0x14025de30
// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >::push_back   list:1036
namespace f4m_14025de40 {
// A list element: two pointer-sized values copied as a unit into each new node.
struct ListValue {
    void* first;
    void* second;
};

// One node of a doubly linked list. The links come first; the element follows at offset 0x10.
struct ListNode {
    ListNode* next;
    ListNode* prev;
    ListValue value;
};

// The list object: head sentinel and element count.
struct ListHead {
    ListNode* head;
    uint64_t size;
};

// Allocates and links a bare node; the element itself is filled in by the caller.
ListNode* std_List_alloc_Buynode0(void* owner, ListNode* next, ListNode* prev);

// src: reasoned name - the body is an inlined push_back of a std::list whose nodes hold a two-word element.
void ListPushBack(ListHead* self, const ListValue* value)
{
    ListNode* head = self->head;
    ListNode* prev = head->prev;
    ListNode* node = std_List_alloc_Buynode0(self, head, prev);

    ListValue* slot = &node->value;
    if (slot) {
        slot->first = value->first;
        slot->second = value->second;
    }

    const uint64_t maxSize = 0x07FFFFFFFFFFFFFFULL;
    uint64_t count = self->size;
    if (maxSize - count - 1 < 1)
        std::_Xlength_error("list<T> too long");
    self->size = count + 1;

    head->prev = node;
    node->prev->next = node;
}
}   // namespace f4m_14025de40

// @f4 0x1429bd2c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bd2d0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bd2d0

// @f4 0x1429bd2d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bd2e0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bd2e0

// @f4 0x1429bd2e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bd2f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bd2f0

// @f4 0x1429bd2f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429bd300 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429bd300

// @f4 0x1429bd310
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429bd320 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e10b4;
extern "C" float DAT_1458e10b8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e10b4 = v;
    DAT_1458e10b8 = v;
}
}   // namespace f4m_1429bd320

// @f4 0x1429bd340
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429bd350 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e10a4;
extern "C" float DAT_1458e10a8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e10a4 = v;
    DAT_1458e10a8 = v;
}
}   // namespace f4m_1429bd350

// @f4 0x142b60ba0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b60bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b60bb0

// @f4 0x142b60bb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b60bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b60bc0
