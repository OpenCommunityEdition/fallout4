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

// @f4 0x1402576f0
// BSCRC32::CRC<FlexTriangleMesh *>   bscrc32.h:107
namespace f4m_140257700 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140257700

// @f4 0x140257710
// BSCRC32::CRC<FlexTriangleMesh *>   bscrc32.h:96
namespace f4m_140257720 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140257720

// @f4 0x140257730
// BSCRC32::CRC<NVFlex::CollisionGeometryCache::ShapeRef>   bscrc32.h:107
namespace f4m_140257740 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140257740

// @f4 0x140257750
// BSCRC32::CRC<NVFlex::CollisionGeometryCache::ShapeRef>   bscrc32.h:96
namespace f4m_140257760 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_4(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140257760

// @f4 0x140257770
// BSCRC32::CRC<hknpBodyId>   bscrc32.h:107
namespace f4m_140257780 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_5(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140257780

// @f4 0x140257790
// BSCRC32::CRC<hknpBodyId>   bscrc32.h:88
namespace f4m_1402577a0 {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_6(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_1402577a0

// @f4 0x1402577c0
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:606
namespace f4m_1402577d0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1402577d0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1402577d0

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

// @f4 0x140257c80
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:342
namespace f4m_140257c90 {
struct Key;
struct Value;

struct HashEntry
{
    const Key* key;
    Value* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t entryCount;
    const HashEntry* chainEnd;

    const HashEntry* Find(const HashEntry* entries, uint32_t hash, const Key* const& key) const
    {
        const HashEntry* found = 0;
        if (entries)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
            const HashEntry* entry = entries + index;
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt(const HashTable* table, const HashEntry* entries, uint32_t hash,
                  const Key* const& key, Value*& value)
{
    const HashEntry* entry = table->Find(entries, hash, key);
    const bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140257c90

// @f4 0x140257d60
// BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatter   bstscattertable.h:962
namespace f4m_140257d70 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* mgr, uint32_t* initFlag);
void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

struct ScatterValue {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
};

struct ScatterEntry {  // src: reasoned
    uint64_t key;
    ScatterValue value;
    ScatterEntry* next;
};

struct ScatterTable {  // src: reasoned
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSentinel;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    typedef void (*EntryCallback)(uint64_t* key, ScatterValue* value);

    void FreeBuffer(void* ptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    }

    void BSTScatterTableBase_KillTable(EntryCallback callback, bool deallocate);  // src: reasoned
};

void ScatterTable::BSTScatterTableBase_KillTable(EntryCallback callback, bool deallocate) {
    ScatterEntry* cur = entries;
    if (cur) {
        uint32_t remaining = capacity;
        while (remaining != 0) {
            --remaining;
            if (cur->next) {
                callback(&cur->key, &cur->value);
                cur->next = nullptr;
            }
            ++cur;
        }
        if (deallocate) {
            FreeBuffer(entries);
            capacity = 0;
            entries = nullptr;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeSentinel = capacity;
}
}   // namespace f4m_140257d70

// @f4 0x140257e20
// BSTScatterTableBase<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::S   bstscattertable.h:962
namespace f4m_140257e30 {
struct Entry
{
    uint64_t key;
    uint64_t value;
    void* resource;
};

struct EntryTable
{
    uint32_t flags;
    uint32_t count;
    uint32_t firstFree;
    uint32_t nextFree;
    void* allocator;
    uint64_t generation;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeEntries(void* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

void BSTScatterTableBase_KillTable_2(EntryTable* table, void (*release)(Entry*, uint64_t*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->count;
        while (remaining)
        {
            --remaining;
            if (entry->resource)
            {
                release(entry, &entry->value);
                entry->resource = 0;
            }
            ++entry;
        }
        if (freeStorage)
        {
            FreeEntries(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->firstFree = table->count;
    table->nextFree = table->count;
}
}   // namespace f4m_140257e30

// @f4 0x140257ee0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBod   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140257ef0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_3(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140257ef0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140257fa0
// BSTScatterTableKernel<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatt   bstscattertable.h:438
namespace f4m_140257fb0 {
typedef const char* _Key_140257fb0;
struct _Val_140257fb0 { uint64_t a; uint64_t b; };
struct _Entry_140257fb0 { _Key_140257fb0 key; _Val_140257fb0 val; _Entry_140257fb0* next; };

extern "C" {
    _Entry_140257fb0* BSTScatterTableKernel_GetNewEntry(void* table, _Entry_140257fb0* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, _Key_140257fb0 key, uint32_t seed);
}

static inline void FillEntry_140257fb0(_Entry_140257fb0* dst, _Key_140257fb0 key, const _Val_140257fb0& val, _Entry_140257fb0* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_140257fb0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_140257fb0* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert_140257fb0(_Entry_140257fb0* entries, uint32_t hash, const _Key_140257fb0& key, const _Val_140257fb0& val);
};

bool _Table_140257fb0::Insert_140257fb0(_Entry_140257fb0* entries, uint32_t hash, const _Key_140257fb0& key, const _Val_140257fb0& val) {
    bool inserted = false;
    if (entries) {
        _Entry_140257fb0* slot = &entries[(capacity - 1) & hash];
        _Key_140257fb0 k = key;
        if (!slot->next) {
            FillEntry_140257fb0(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_140257fb0* cur = slot;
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
                _Entry_140257fb0* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, slot->key, 0);
                    _Entry_140257fb0* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry_140257fb0(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_140257fb0* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_140257fb0), slot, sizeof(_Entry_140257fb0));
                        prev->next = spare;
                        FillEntry_140257fb0(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140257fb0

// @f4 0x140258140
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:438
namespace f4m_140258150 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140258150

// @f4 0x1402582b0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpB   bstscattertable.h:438
namespace f4m_1402582c0 {
struct HashEntry
{
    uint32_t key;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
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
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1402582c0

// @f4 0x140258420
// BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatter   bstscattertable.h:1058
namespace f4m_140258430 {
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
}   // namespace f4m_140258430

// @f4 0x1402584b0
// BSTScatterTableBase<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::S   bstscattertable.h:1058
namespace f4m_1402584c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_1402584c0

// @f4 0x140258540
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBod   bstscattertable.h:1058
namespace f4m_140258550 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140258550

// @f4 0x1402585d0
// std::_Allocate<std::_List_node<std::pair<double,double>,void *> >   xmemory0:22
namespace f4m_1402585e0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// A 32-byte container element.
struct Element32
{
    uint64_t data[4];
};

// Allocator storage for count elements on the game heap (std::_Allocate shape); throws bad_alloc on overflow or failure.
Element32* std_Allocate(size_t count)
{
    void* memory = 0;
    if (count == 0)
        ;
    else if (((size_t)-1 / sizeof(Element32) < count) || (memory = GameHeapAllocate(count * sizeof(Element32))) == 0)
        std::_Xbad_alloc();
    return static_cast<Element32*>(memory);
}
}   // namespace f4m_1402585e0

// @f4 0x140258640
// std::_Allocate<std::_Tree_node<std::pair<char const * const,double>,void *> >   xmemory0:22
namespace f4m_140258650 {
// std_Allocate_2: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140258650 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140258650(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140258650* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140258650) < a_count ||
               (block = HeapAllocate_140258650(a_count * sizeof(Item_140258650))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140258650*>(block);
}
}   // namespace f4m_140258650

// @f4 0x1402586b0
// std::_Allocate<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> >   xmemory0:22
namespace f4m_1402586c0 {
// std_Allocate_3: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1402586c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1402586c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1402586c0* std_Allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1402586c0) < a_count ||
               (block = HeapAllocate_1402586c0(a_count * sizeof(Item_1402586c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1402586c0*>(block);
}
}   // namespace f4m_1402586c0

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

// @f4 0x140258b40
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Insert_at<std::pair<char const *    xtree:1836
namespace f4m_140258b50 {
// std::_Tree::_Insert_at (with custom MemoryManager allocator) // src: STRING "map/set<T> too long"
// Inserts a pre-allocated red-black tree node at the given position and rebalances the tree.

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" __declspec(dllimport) __declspec(noreturn) void DAT_142c17850(const char* message);

struct RBTreeNode {
    RBTreeNode* left;
    RBTreeNode* parent;
    RBTreeNode* right;
    char color;
    char isNil;
    uint64_t payload[3];
};

struct RBTreeIterator {
    RBTreeNode* node;

    RBTreeIterator(RBTreeNode* ptr) : node(ptr) {}
};

class RBTree {
public:
    enum {
        RED = 0,
        BLACK = 1
    };

    RBTreeNode* head;
    size_t count;

    static size_t MaxSize() {
        return static_cast<size_t>(-1) / sizeof(RBTreeNode);
    }

    void RotateLeft(RBTreeNode* whereNode) {
        RBTreeNode* promoted = whereNode->right;
        whereNode->right = promoted->left;
        if (!promoted->left->isNil) {
            promoted->left->parent = whereNode;
        }
        promoted->parent = whereNode->parent;
        if (whereNode == head->parent) {
            head->parent = promoted;
        } else if (whereNode == whereNode->parent->left) {
            whereNode->parent->left = promoted;
        } else {
            whereNode->parent->right = promoted;
        }
        promoted->left = whereNode;
        whereNode->parent = promoted;
    }

    void RotateRight(RBTreeNode* whereNode) {
        RBTreeNode* promoted = whereNode->left;
        whereNode->left = promoted->right;
        if (!promoted->right->isNil) {
            promoted->right->parent = whereNode;
        }
        promoted->parent = whereNode->parent;
        if (whereNode == head->parent) {
            head->parent = promoted;
        } else if (whereNode == whereNode->parent->right) {
            whereNode->parent->right = promoted;
        } else {
            whereNode->parent->left = promoted;
        }
        promoted->right = whereNode;
        whereNode->parent = promoted;
    }

    RBTreeIterator std_Tree_Insert_at(bool addLeft, RBTreeNode* whereNode, const void* valueRef, RBTreeNode* newNode);
};

RBTreeIterator RBTree::std_Tree_Insert_at(bool addLeft, RBTreeNode* whereNode, const void* valueRef, RBTreeNode* newNode) {
    if (MaxSize() - 1 <= count) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, newNode, false);
        DAT_142c17850("map/set<T> too long");
    }

    ++count;
    newNode->parent = whereNode;

    if (whereNode == head) {
        head->parent = newNode;
        head->left = newNode;
        head->right = newNode;
    } else if (addLeft) {
        whereNode->left = newNode;
        if (whereNode == head->left) {
            head->left = newNode;
        }
    } else {
        whereNode->right = newNode;
        if (whereNode == head->right) {
            head->right = newNode;
        }
    }

    for (RBTreeNode* cur = newNode; cur->parent->color == RED;) {
        if (cur->parent == cur->parent->parent->left) {
            whereNode = cur->parent->parent->right;
            if (whereNode->color == RED) {
                cur->parent->color = BLACK;
                whereNode->color = BLACK;
                cur->parent->parent->color = RED;
                cur = cur->parent->parent;
            } else {
                if (cur == cur->parent->right) {
                    cur = cur->parent;
                    RotateLeft(cur);
                }
                cur->parent->color = BLACK;
                cur->parent->parent->color = RED;
                RotateRight(cur->parent->parent);
            }
        } else {
            whereNode = cur->parent->parent->left;
            if (whereNode->color == RED) {
                cur->parent->color = BLACK;
                whereNode->color = BLACK;
                cur->parent->parent->color = RED;
                cur = cur->parent->parent;
            } else {
                if (cur == cur->parent->left) {
                    cur = cur->parent;
                    RotateRight(cur);
                }
                cur->parent->color = BLACK;
                cur->parent->parent->color = RED;
                RotateLeft(cur->parent->parent);
            }
        }
    }

    head->parent->color = BLACK;
    return RBTreeIterator(newNode);
}
}   // namespace f4m_140258b50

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

// @f4 0x1402597f0
// std::_Wrap_alloc<std::allocator<std::_List_node<std::pair<double,double>,void *> > >::destroy<std::_List_node<std::pair<double,double>,void *> *>   xmemory0:907
namespace f4m_140259800 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy()
{
}
}   // namespace f4m_140259800

// @f4 0x140259800
// std::allocator<std::_List_node<std::pair<double,double>,void *> >::destroy<std::_List_node<std::pair<double,double>,void *> *>   xmemory0:621
namespace f4m_140259810 {
// Does nothing (an empty override or callback).
void std_allocator_destroy()
{
}
}   // namespace f4m_140259810

// @f4 0x140259810
// std::allocator_traits<std::allocator<std::_List_node<std::pair<double,double>,void *> > >::destroy<std::_List_node<std::pair<double,double>,void *> *>   xmemory0:755
namespace f4m_140259820 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy()
{
}
}   // namespace f4m_140259820

// @f4 0x140259820
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> > >::destroy<std::_Tree_node<std::pair<char const * const,double>,void *> *>   xmemory0:907
namespace f4m_140259830 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_2()
{
}
}   // namespace f4m_140259830

// @f4 0x140259830
// std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> >::destroy<std::_Tree_node<std::pair<char const * const,double>,void *> *>   xmemory0:621
namespace f4m_140259840 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_2()
{
}
}   // namespace f4m_140259840

// @f4 0x140259840
// std::allocator_traits<std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> > >::destroy<std::_Tree_node<std::pair<char const * const,double>,void *> *>   xmemory0:755
namespace f4m_140259850 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_2()
{
}
}   // namespace f4m_140259850

// @f4 0x140259850
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> > >::destroy<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *>   xmemory0:907
namespace f4m_140259860 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_3()
{
}
}   // namespace f4m_140259860

// @f4 0x140259860
// std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> >::destroy<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> *>   xmemory0:621
namespace f4m_140259870 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_3()
{
}
}   // namespace f4m_140259870

// @f4 0x140259870
// std::allocator_traits<std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> > >::destroy<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,vo   xmemory0:755
namespace f4m_140259880 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_3()
{
}
}   // namespace f4m_140259880

// @f4 0x140259880
// std::_Wrap_alloc<std::allocator<std::_List_node<std::pair<double,double>,void *> > >::destroy<std::pair<double,double> >   xmemory0:907
namespace f4m_140259890 {
void std_Wrap_alloc_destroy_4()
{
}
}   // namespace f4m_140259890

// @f4 0x140259890
// std::allocator<std::_List_node<std::pair<double,double>,void *> >::destroy<std::pair<double,double> >   xmemory0:621
namespace f4m_1402598a0 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_4()
{
}
}   // namespace f4m_1402598a0

// @f4 0x1402598a0
// std::allocator_traits<std::allocator<std::_List_node<std::pair<double,double>,void *> > >::destroy<std::pair<double,double> >   xmemory0:755
namespace f4m_1402598b0 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_4()
{
}
}   // namespace f4m_1402598b0

// @f4 0x1402598b0
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> > >::destroy<std::pair<char const * const,double> >   xmemory0:907
namespace f4m_1402598c0 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_5()
{
}
}   // namespace f4m_1402598c0

// @f4 0x1402598c0
// std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> >::destroy<std::pair<char const * const,double> >   xmemory0:621
namespace f4m_1402598d0 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_5()
{
}
}   // namespace f4m_1402598d0

// @f4 0x1402598d0
// std::allocator_traits<std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> > >::destroy<std::pair<char const * const,double> >   xmemory0:755
namespace f4m_1402598e0 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_5()
{
}
}   // namespace f4m_1402598e0

// @f4 0x1402598e0
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> > >::destroy<std::pair<char const * const,std::pair<long,double> > >   xmemory0:907
namespace f4m_1402598f0 {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_6()
{
}
}   // namespace f4m_1402598f0

// @f4 0x1402598f0
// std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> >::destroy<std::pair<char const * const,std::pair<long,double> > >   xmemory0:621
namespace f4m_140259900 {
// Does nothing (an empty override or callback).
void std_allocator_destroy_6()
{
}
}   // namespace f4m_140259900

// @f4 0x140259900
// std::allocator_traits<std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> > >::destroy<std::pair<char const * const,std::pair<long,double> > >   xmemory0:755
namespace f4m_140259910 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_6()
{
}
}   // namespace f4m_140259910

// @f4 0x140259910
// hkArrayUtil::destruct<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hkarrayutil.inl:61
namespace f4m_140259920 {
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct()
{
}
}   // namespace f4m_140259920

// @f4 0x140259920
// std::forward<double &>   type_traits:1775
namespace f4m_140259930 {
// Returns the object itself.
void* std_forward(void* self) { return self; }
}   // namespace f4m_140259930

// @f4 0x140259930
// std::forward<std::_List_node<std::pair<double,double>,void *> * &>   type_traits:1775
namespace f4m_140259940 {
// Returns the object itself.
void* std_forward_2(void* self) { return self; }
}   // namespace f4m_140259940

// @f4 0x140259940
// std::forward<std::_Tree_node<std::pair<char const * const,double>,void *> * &>   type_traits:1775
namespace f4m_140259950 {
// Returns the object itself.
void* std_forward_3(void* self) { return self; }
}   // namespace f4m_140259950

// @f4 0x140259950
// std::forward<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> * &>   type_traits:1775
namespace f4m_140259960 {
// Returns the object itself.
void* std_forward_4(void* self) { return self; }
}   // namespace f4m_140259960

// @f4 0x140259960
// std::forward<std::pair<char const * const,double> &>   type_traits:1775
namespace f4m_140259970 {
void *std_forward_5(void *self)
{
    return self;
}
}   // namespace f4m_140259970

// @f4 0x140259970
// std::forward<std::pair<char const * const,std::pair<long,double> > &>   type_traits:1775
namespace f4m_140259980 {
void *std_forward_6(void *self)
{
    return self;
}
}   // namespace f4m_140259980

// @f4 0x140259980
// std::forward<std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > > > &>   type_traits:1775
namespace f4m_140259990 {
void *std_forward_7(void *self)
{
    return self;
}
}   // namespace f4m_140259990

// @f4 0x140259990
// std::forward<std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > > > &>   type_traits:1775
namespace f4m_1402599a0 {
// Returns the object itself.
void* std_forward_8(void* self) { return self; }
}   // namespace f4m_1402599a0

// @f4 0x1402599a0
// std::forward<char const * const &>   type_traits:1775
namespace f4m_1402599b0 {
// Returns the object itself.
void* std_forward_9(void* self) { return self; }
}   // namespace f4m_1402599b0

// @f4 0x1402599b0
// std::forward<long>   type_traits:1775
namespace f4m_1402599c0 {
// Returns the object itself.
void* std_forward_10(void* self) { return self; }
}   // namespace f4m_1402599c0

// @f4 0x1402599c0
// std::forward<double>   type_traits:1775
namespace f4m_1402599d0 {
// Returns the object itself.
void* std_forward_11(void* self) { return self; }
}   // namespace f4m_1402599d0

// @f4 0x1402599d0
// std::forward<std::pair<long,double> >   type_traits:1775
namespace f4m_1402599e0 {
// Returns the object itself.
void* std_forward_12(void* self) { return self; }
}   // namespace f4m_1402599e0

// @f4 0x1402599e0
// std::forward<std::pair<double,double> >   type_traits:1775
namespace f4m_1402599f0 {
// Returns the object itself.
void* std_forward_13(void* self) { return self; }
}   // namespace f4m_1402599f0

// @f4 0x1402599f0
// std::forward<std::pair<char const *,double> >   type_traits:1775
namespace f4m_140259a00 {
// Returns the object itself.
void* std_forward_14(void* self) { return self; }
}   // namespace f4m_140259a00

// @f4 0x140259a00
// std::forward<std::pair<char const *,std::pair<long,double> > >   type_traits:1775
namespace f4m_140259a10 {
// Returns the object itself.
void* std_forward_15(void* self) { return self; }
}   // namespace f4m_140259a10

// @f4 0x140259a10
// std::forward<std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > > > >   type_traits:1775
namespace f4m_140259a20 {
// Returns the object itself.
void* std_forward_16(void* self) { return self; }
}   // namespace f4m_140259a20

// @f4 0x140259a20
// std::forward<std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > > > >   type_traits:1775
namespace f4m_140259a30 {
// Returns the object itself.
void* std_forward_17(void* self) { return self; }
}   // namespace f4m_140259a30

// @f4 0x140259a30
// std::forward<bool>   type_traits:1775
namespace f4m_140259a40 {
// Returns the object itself.
void* std_forward_18(void* self) { return self; }
}   // namespace f4m_140259a40

// @f4 0x140259a40
// hkAllocateStack<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hkmemoryrouter.h:372
namespace f4m_140259a50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint16_t Elem;

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_140259a50

// @f4 0x140259a90
// hkDeallocateStack<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hkmemoryrouter.h:385
namespace f4m_140259aa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadScratchAllocator;
extern void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, void* memory, int alignedBytes);

struct ThreadScratchAllocator
{
    void* owner;
    void* backingAllocator;
    int smallAllocationLimit;
    unsigned int flags;
    char* top;
    void* storage;
    char* base;

    void Release(void* memory, int bytes)
    {
        int alignedBytes = (bytes + 15) & ~15;
        if (bytes <= smallAllocationLimit &&
            static_cast<char*>(memory) + alignedBytes == top &&
            base != memory) {
            top = static_cast<char*>(memory);
            return;
        }
        hkLifoAllocator_slowBlockFree(this, memory, alignedBytes);
    }
};

// src: reasoned name; returns the latest rounded wide-character allocation to thread scratch storage.
void ReleaseWideCharacterScratch(void* memory, int characterCount)
{
    int bytes = (characterCount * 2 + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(
        TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->Release(memory, bytes);
}
}   // namespace f4m_140259aa0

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

// @f4 0x140259f00
// std::_Wrap_alloc<std::allocator<std::_List_node<std::pair<double,double>,void *> > >::_Wrap_alloc<std::allocator<std::_List_node<std::pair<double,double>,void *> > >   xmemory0:830
namespace f4m_140259f10 {
// Returns the object it is given, unchanged.
void* std_Wrap_alloc_ctor(void* object)
{
    return object;
}
}   // namespace f4m_140259f10

// @f4 0x140259f10
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> > >::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> > >   xmemory0:830
namespace f4m_140259f20 {
// Returns the object itself.
void* std_Wrap_alloc_ctor_2(void* self) { return self; }
}   // namespace f4m_140259f20

// @f4 0x140259f20
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> > >::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<lon   xmemory0:830
namespace f4m_140259f30 {
uint64_t std_Wrap_alloc_ctor_3(uint64_t value)
{
    return value;
}
}   // namespace f4m_140259f30

// @f4 0x140259f30
// std::allocator<std::_List_node<std::pair<double,double>,void *> >::allocator<std::_List_node<std::pair<double,double>,void *> >   xmemory0:565
namespace f4m_140259f40 {
// Returns the object itself.
void* std_allocator_ctor(void* self) { return self; }
}   // namespace f4m_140259f40

// @f4 0x140259f40
// std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> >::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> >   xmemory0:565
namespace f4m_140259f50 {
// Returns the object itself.
void* std_allocator_ctor_2(void* self) { return self; }
}   // namespace f4m_140259f50

// @f4 0x140259f50
// std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> >::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> >   xmemory0:565
namespace f4m_140259f60 {
// Returns the object itself.
void* std_allocator_ctor_3(void* self) { return self; }
}   // namespace f4m_140259f60

// @f4 0x140259f60
// hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>::hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>   hkarray.h:308
namespace f4m_140259f70 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArray_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_140259f70

// @f4 0x140259f80
// hkArrayBase<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::hkArrayBase<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hkarray.inl:114
namespace f4m_140259f90 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArrayBase_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_140259f90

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

// @f4 0x14025a0e0
// BSTArray<int,NVFlex::PinnedArrayAllocator>::~BSTArray<int,NVFlex::PinnedArrayAllocator>   bstarray.inl:155
namespace f4m_14025a0f0 {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a0f0

// @f4 0x14025a110
// BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>::~BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>   bstarray.inl:155
namespace f4m_14025a120 {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_dtor_2(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a120

// @f4 0x14025a140
// BSTArray<NVFlex::CollisionObjectInfo,BSTArrayHeapAllocator>::~BSTArray<NVFlex::CollisionObjectInfo,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14025a150 {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_CollisionObjectInfoArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14025a150

// @f4 0x14025a180
// BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>::~BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>   bstarray.inl:155
namespace f4m_14025a190 {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_dtor_4(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a190

// @f4 0x14025a1b0
// BSTArray<NVFlex::Triangle,NVFlex::PinnedArrayAllocator>::~BSTArray<NVFlex::Triangle,NVFlex::PinnedArrayAllocator>   bstarray.inl:155
namespace f4m_14025a1c0 {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_dtor_5(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a1c0

// @f4 0x14025a1e0
// BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>::~BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>   bstarray.inl:155
namespace f4m_14025a1f0 {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_dtor_6(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a1f0

// @f4 0x14025a210
// BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>::~BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>   bstarray.inl:155
namespace f4m_14025a220 {
class NiAVObject {
public:
    void* unk00;
};

void NVFlex_PinnedArrayAllocator_Deallocate(NiAVObject* object);
void BSTArrayBase_dtor(void* arg);

void BSTArray_dtor_7(NiAVObject* apArg1)
{
    if (apArg1->unk00) {
        NVFlex_PinnedArrayAllocator_Deallocate(apArg1);
        *((uint32_t*)apArg1 + 4) = 0;
    }
    BSTArrayBase_dtor((uint8_t*)apArg1 + 0x10);
}
}   // namespace f4m_14025a220

// @f4 0x14025a310
// BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatter   bstscattertable.h:1024
namespace f4m_14025a320 {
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
}   // namespace f4m_14025a320

// @f4 0x14025a3d0
// BSTScatterTableBase<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::S   bstscattertable.h:1024
namespace f4m_14025a3e0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14025a3e0

// @f4 0x14025a490
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBod   bstscattertable.h:1024
namespace f4m_14025a4a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor_3(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor_3(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_3(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_14025a4a0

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

// @f4 0x14025a760
// hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14025a770 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_dtor(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14025a770

// @f4 0x14025a7d0
// hkLocalArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::~hkLocalArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >   hklocalarray.h:54
namespace f4m_14025a7e0 {
// hkLocalArray_dtor: releases a temporary buffer allocated from the Havok
// per-thread stack allocator, then releases the heap block of a two-byte
// element array.  src: reasoned name (Havok allocator idioms).

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkThreadMemory thread-local index

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkThreadMemory;

void hkLifoAllocator_slowBlockFree(hkThreadMemory* memory, void* p, int numBytes);

struct hkThreadMemory
{
    void* m_allocator;    // 0x00
    void* m_allocator2;   // 0x08
    int m_stackSize;      // 0x10
    char* m_stack;        // 0x18
    void* m_unknown;      // 0x20
    char* m_stackBase;    // 0x28

    void deallocate(void* p, int numBytes)
    {
        int aligned = (numBytes + 0xf) & ~0xf;
        if (numBytes <= m_stackSize
            && (char*)p + aligned == m_stack
            && m_stackBase != p)
        {
            m_stack = (char*)p;
        }
        else
        {
            hkLifoAllocator_slowBlockFree(this, p, aligned);
        }
    }
};

struct hkMemoryAllocator
{
    virtual void blockAlloc();             // 0x00
    virtual void blockFree();              // 0x08
    virtual void bufAlloc();               // 0x10
    virtual void bufFree();                // 0x18
    virtual void freeBlock(void* p, int numBytes);  // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::Allocator

struct hkArrayBase
{
    uint16_t* m_data;            // 0x00
    int m_size;                  // 0x08
    int m_capacityAndFlags;      // 0x0c

    void deallocate()
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        if (!(m_capacityAndFlags & 0x80000000))
        {
            allocator->freeBlock(m_data, (m_capacityAndFlags & 0x3fffffff) * 2);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        deallocate();
    }
};

struct hkTempArray
{
    hkArrayBase m_array;      // 0x00
    void* m_temp;             // 0x10
    int m_tempCount;          // 0x18
};

void hkLocalArray_dtor(hkTempArray* self)
{
    void* temp = self->m_temp;

    if (temp == self->m_array.m_data)
    {
        self->m_array.m_size = 0;
    }

    int count = self->m_tempCount;
    int numBytes = (count * 2 + 0x7f) & ~0x7f;
    hkThreadMemory* memory = (hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    memory->deallocate(temp, numBytes);

    self->m_array.clearAndDeallocate();
}
}   // namespace f4m_14025a7e0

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

// @f4 0x14025ae10
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > > >::operator--   xtree:283
namespace f4m_14025ae20 {
void std_Tree_unchecked_const_iterator_op_decrement(void* apThis);

void* std_Tree_const_iterator_op_decrement(void* apThis)
{
	std_Tree_unchecked_const_iterator_op_decrement(apThis);
	return apThis;
}
}   // namespace f4m_14025ae20

// @f4 0x14025ae30
// std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > > >::operator--   xtree:283
namespace f4m_14025ae40 {
void std_Tree_unchecked_const_iterator_op_decrement_2(void* apThis);

void* std_Tree_const_iterator_op_decrement_2(void* apThis)
{
	std_Tree_unchecked_const_iterator_op_decrement_2(apThis);
	return apThis;
}
}   // namespace f4m_14025ae40

// @f4 0x14025ae50
// std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > > >::operator--   xtree:424
namespace f4m_14025ae60 {
void std_Tree_unchecked_const_iterator_op_decrement(void* apThis);

void* std_Tree_iterator_op_decrement(void* apThis)
{
	std_Tree_unchecked_const_iterator_op_decrement(apThis);
	return apThis;
}
}   // namespace f4m_14025ae60

// @f4 0x14025ae70
// std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > > >::operator--   xtree:424
namespace f4m_14025ae80 {
void std_Tree_unchecked_const_iterator_op_decrement_2(void* apThis);

void* std_Tree_iterator_op_decrement_2(void* apThis)
{
	std_Tree_unchecked_const_iterator_op_decrement_2(apThis);
	return apThis;
}
}   // namespace f4m_14025ae80

// @f4 0x14025af10
// std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > >,std::_Iterator_base0>::operator--   xtree:84
namespace f4m_14025af20 {
// A red-black tree node of a std::map (VS2012 layout).
struct TreeNode_14025af20 {
    TreeNode_14025af20* left;
    TreeNode_14025af20* parent;
    TreeNode_14025af20* right;
    char color;
    char isNil;
};

struct TreeIterator_14025af20 {
    TreeNode_14025af20* ptr;

    TreeIterator_14025af20& operator--();
};

// src: reasoned name (std::_Tree iterator operator--: steps to the in-order predecessor)
TreeIterator_14025af20& TreeIterator_14025af20::operator--()
{
    if (ptr->isNil) {
        ptr = ptr->right;
    } else if (!ptr->left->isNil) {
        TreeNode_14025af20* node = ptr->left;
        while (!node->right->isNil)
            node = node->right;
        ptr = node;
    } else {
        TreeNode_14025af20* node;
        while (!(node = ptr->parent)->isNil && ptr == node->left)
            ptr = node;
        if (!ptr->isNil)
            ptr = node;
    }
    return *this;
}
}   // namespace f4m_14025af20

// @f4 0x14025af90
// std::less<char const *>::operator()   xstddef:179
namespace f4m_14025afa0 {
// Comparator: true when the first 64-bit key is below the second (unsigned). The first argument is not read.
bool std_less_op_call(void* a_unused, const unsigned __int64& a_left, const unsigned __int64& a_right)
{
	return a_left < a_right;
}
}   // namespace f4m_14025afa0

// @f4 0x14025afa0
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:128
namespace f4m_14025afb0 {
// Always true (a trivial override).
bool BSTScatterTableKernel_AlwaysMatchFunctor_op_call()
{
    return true;
}
}   // namespace f4m_14025afb0

// @f4 0x14025afb0
// BSTScatterTableEntry<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14025afc0 {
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
}   // namespace f4m_14025afc0

// @f4 0x14025b000
// BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14025b010 {
struct Object
{
    uint8_t unknown000[0x10];
    void* link;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(unsigned char* manager, int* counter);
void MemoryManager_Deallocate(unsigned char* manager, Object* object, void* context);

Object* BSTScatterTableEntry_scalar_deleting_destructor_2(Object* object, unsigned int flags)
{
    object->link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, NULL);
    }
    return object;
}
}   // namespace f4m_14025b010

// @f4 0x14025b050
// BSTScatterTableEntry<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14025b060 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<hknpBodyId, uint>: one slot of the hash table.
struct HknpBodyIdUintEntry {
    uint32_t key;
    uint32_t value;
    HknpBodyIdUintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    HknpBodyIdUintEntry* BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
HknpBodyIdUintEntry* HknpBodyIdUintEntry::BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14025b060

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

// @f4 0x14025b0e0
// BSTArray<NVFlex::CollisionObjectInfo,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14025b0f0 {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_CollisionObjectInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
}
}   // namespace f4m_14025b0f0

// @f4 0x14025b120
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14025b130 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace f4m_14025b130

// @f4 0x14025b170
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14025b180 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_14025b180

// @f4 0x14025b1c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14025b1d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_14025b1d0

// @f4 0x14025b290
// BSTArray<int,NVFlex::PinnedArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14025b2a0 {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b2a0

// @f4 0x14025b2c0
// BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14025b2d0 {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_2(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b2d0

// @f4 0x14025b2f0
// BSTArray<NVFlex::CollisionObjectInfo,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14025b300 {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_CollisionObjectInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14025b300

// @f4 0x14025b320
// BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14025b330 {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_3(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b330

// @f4 0x14025b350
// BSTArray<NVFlex::Triangle,NVFlex::PinnedArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14025b360 {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_4(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b360

// @f4 0x14025b380
// BSTArray<NiPoint3,NVFlex::PinnedArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14025b390 {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_5(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b390

// @f4 0x14025b3b0
// BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14025b3c0 {
void NVFlex_PinnedArrayAllocator_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_6(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            NVFlex_PinnedArrayAllocator_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b3c0

// @f4 0x14025b4e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14025b4f0 {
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
}   // namespace f4m_14025b4f0

// @f4 0x14025b520
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14025b530 {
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
}   // namespace f4m_14025b530

// @f4 0x14025b560
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14025b570 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025b570

// @f4 0x14025b720
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:301
namespace f4m_14025b730 {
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
}   // namespace f4m_14025b730

// @f4 0x14025b7d0
// BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatter   bstscattertable.h:1133
namespace f4m_14025b7e0 {
struct FUN_14025b7e0_Entry {
    uint64_t key;
    uint64_t first;
    uint64_t second;
    FUN_14025b7e0_Entry* next;
};

struct FUN_14025b7e0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_14025b7e0_Entry* sentinel;
    uint64_t reserved2;
    FUN_14025b7e0_Entry* entries;
};

struct FUN_14025b7e0_Value {
    uint64_t first;
    uint64_t second;
};

struct FUN_14025b7e0_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC(FUN_14025b7e0_Hash* result, uint64_t key, int seed);

// Hashes the key, finds its entry in the table and copies the stored pair to the output; false when absent.
bool BSTScatterTableBase_GetAtImpl(FUN_14025b7e0_Table* table, const uint64_t* key, FUN_14025b7e0_Value* value)
{
    FUN_14025b7e0_Hash hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    FUN_14025b7e0_Entry* result = 0;
    if (table->entries) {
        FUN_14025b7e0_Entry* entry = &table->entries[(table->capacity - 1) & hash.value];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        value->first = result->first;
        value->second = result->second;
    }
    return found;
}
}   // namespace f4m_14025b7e0

// @f4 0x14025b870
// BSTScatterTableBase<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::S   bstscattertable.h:1133
namespace f4m_14025b880 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_2(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_14025b880

// @f4 0x14025b910
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBod   bstscattertable.h:1133
namespace f4m_14025b920 {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_3(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_14025b920

// @f4 0x14025b9a0
// BSTScatterTableKernel<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatt   bstscattertable.h:236
namespace f4m_14025b9b0 {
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
}   // namespace f4m_14025b9b0

// @f4 0x14025b9f0
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:236
namespace f4m_14025ba00 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        --table->freeCount;
    }
    return freeEntry;
}
}   // namespace f4m_14025ba00

// @f4 0x14025ba50
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpB   bstscattertable.h:236
namespace f4m_14025ba60 {
struct HashEntry_14025ba60
{
    uint64_t value;     // 00
    HashEntry_14025ba60* next;    // 08
};

struct HashTable_14025ba60
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14025ba60* BSTScatterTableKernel_GetNewEntry_3(HashTable_14025ba60* table, HashEntry_14025ba60* entries)
{
    HashEntry_14025ba60* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14025ba60* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14025ba60

// @f4 0x14025baa0
// BSTScatterTableKernel<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatt   bstscattertable.h:171
namespace f4m_14025bab0 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_14025bab0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_14025bab0(const Entry_14025bab0* a_it, const Entry_14025bab0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_14025bab0* BSTScatterTableKernel_GetOccupied(Entry_14025bab0* a_begin, Entry_14025bab0* a_end)
{
    while (IsEmpty_14025bab0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_14025bab0

// @f4 0x14025bac0
// BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>::Hash   bstscattertable.h:1634
namespace f4m_14025bad0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14025bad0

// @f4 0x14025bae0
// BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::ShapeRef>::Hash   bstscattertable.h:1634
namespace f4m_14025baf0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14025baf0

// @f4 0x14025bb00
// BSTScatterTableDefaultHashPolicy<hknpBodyId>::Hash   bstscattertable.h:1634
namespace f4m_14025bb10 {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash_3(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_14025bb10

// @f4 0x14025bc70
// BSTScatterTableKernel<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatt   bstscattertable.h:148
namespace f4m_14025bc80 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14025bc80

// @f4 0x14025bc80
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:148
namespace f4m_14025bc90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14025bc90

// @f4 0x14025bc90
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpB   bstscattertable.h:148
namespace f4m_14025bca0 {
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_14025bca0

// @f4 0x14025bca0
// NVFlex::CollisionGeometryCache::NumShapes   collisiongeometrycache.h:121
namespace f4m_14025bcb0 {
struct Obj {
    char m_pad[0x100];
    int m_value;
};

int NVFlex_CollisionGeometryCache_NumShapes(Obj* self) { return self->m_value; }
}   // namespace f4m_14025bcb0

// @f4 0x14025bcb0
// NVFlex::PinnedArrayAllocator::QAllocSize   pinnedarrayallocator.h:27
namespace f4m_14025bcc0 {
int32_t NVFlex_PinnedArrayAllocator_QAllocSize(const char *self)
{
    return *reinterpret_cast<const int32_t *>(self + 8);
}
}   // namespace f4m_14025bcc0

// @f4 0x14025bcc0
// NVFlex::PinnedArrayAllocator::QBuffer   pinnedarrayallocator.h:34
namespace f4m_14025bcd0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14025bcd0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NVFlex_PinnedArrayAllocator_QBuffer(Owner_14025bcd0* p) { return p->value; }
}   // namespace f4m_14025bcd0

// @f4 0x14025bcd0
// BSTScatterTableDefaultKVStorage<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape>::QKey   bstscattertable.h:1615
namespace f4m_14025bce0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_14025bce0

// @f4 0x14025bce0
// BSTScatterTableDefaultKVStorage<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *>::QKey   bstscattertable.h:1615
namespace f4m_14025bcf0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* self) { return self; }
}   // namespace f4m_14025bcf0

// @f4 0x14025bcf0
// BSTScatterTableDefaultKVStorage<hknpBodyId,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_14025bd00 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* self) { return self; }
}   // namespace f4m_14025bd00

// @f4 0x14025bd00
// BSTScatterTableEntry<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14025bd10 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14025bd10

// @f4 0x14025bd10
// BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14025bd20 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_2(void* self) { return self; }
}   // namespace f4m_14025bd20

// @f4 0x14025bd20
// BSTScatterTableEntry<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14025bd30 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_3(void* self) { return self; }
}   // namespace f4m_14025bd30

// @f4 0x14025bd30
// BSTScatterTableDefaultKVStorage<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape>::QValue   bstscattertable.h:1616
namespace f4m_14025bd40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025bd40

// @f4 0x14025bd40
// BSTScatterTableDefaultKVStorage<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *>::QValue   bstscattertable.h:1616
namespace f4m_14025bd50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025bd50

// @f4 0x14025bd50
// BSTScatterTableDefaultKVStorage<hknpBodyId,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_14025bd60 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14025bd60

// @f4 0x14025bd60
// BSTScatterTableEntry<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14025bd70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025bd70

// @f4 0x14025bd70
// BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14025bd80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025bd80

// @f4 0x14025bd80
// BSTScatterTableEntry<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14025bd90 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14025bd90

// @f4 0x14025bd90
// BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatter   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14025bda0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14025bda0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025bea0
// BSTScatterTableBase<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::S   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14025beb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_5(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_5(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14025beb0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025bfb0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBod   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14025bfc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_6(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_6(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14025bfc0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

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

// @f4 0x14025c110
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:691
namespace f4m_14025c120 {
// Scatter-table header the kernel statics operate on (uiCapacity at +4). This is the
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh*,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::ShapeRef>,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NVFlex::CollisionGeometryCache::ShapeRef, FlexTriangleMesh*,
// BSTScatterTableDefaultKVStorage> >, 8> instantiation. // src: PDB 1.10.155
struct ShapeRefTableKernel;

// Entry of the same table: key (ShapeRef), value (FlexTriangleMesh*), pNext chain link. // src: PDB 1.10.155
struct ShapeRefTableEntry;

namespace NVFlex
{
	namespace CollisionGeometryCache
	{
		// Hash-map key, compared as one qword by the kernel. // src: PDB 1.10.155
		struct ShapeRef;
	}
}

// Match functor of the kernel that accepts every entry; the key comparison in
// ConditionalRemoveAt decides the match on its own. // src: PDB 1.10.155
struct AlwaysMatchFunctor
{
};

// ConditionalRemoveAt<AlwaysMatchFunctor> of the same kernel. // src: PDB 1.10.155
bool BSTScatterTableKernel_ConditionalRemoveAt(ShapeRefTableKernel* aThis, ShapeRefTableEntry* apTable, unsigned int auiHashValue,
                   const NVFlex::CollisionGeometryCache::ShapeRef& aKey, const AlwaysMatchFunctor& aMatchFunctor);

// Removes the entry matching aKey from the table's bucket chain found with auiHashValue.
// Forwards to ConditionalRemoveAt with the always-match functor. // src: PDB 1.10.155
bool BSTScatterTableKernel_Remove(ShapeRefTableKernel* aThis, ShapeRefTableEntry* apTable, unsigned int auiHashValue,
                   const NVFlex::CollisionGeometryCache::ShapeRef& aKey)
{
	AlwaysMatchFunctor matchFunctor;
	return BSTScatterTableKernel_ConditionalRemoveAt(aThis, apTable, auiHashValue, aKey, matchFunctor);
}
}   // namespace f4m_14025c120

// @f4 0x14025c130
// BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatter   bstscattertable.h:1442
namespace f4m_14025c140 {
extern "C" {
    void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct Entry_14025c140 {
    uint64_t key;
    uint64_t v0;
    uint64_t v1;
    Entry_14025c140* next;
};

struct Iter_14025c140 {
    Entry_14025c140* cur;
    Entry_14025c140* end;
    __forceinline Iter_14025c140(Entry_14025c140* c, Entry_14025c140* e) : cur(c), end(e) {}
};

struct Table_14025c140 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_14025c140* sentinel;
    uint64_t pad18;
    Entry_14025c140* entries;

    // Removes the scatter-table entry at the given iterator and returns the next valid iterator.
    // src: PC_PDB_2019 0x14025c140
    Iter_14025c140 RemoveAtImpl(const Iter_14025c140& it);
};

Iter_14025c140 Table_14025c140::RemoveAtImpl(const Iter_14025c140& it) {
    Entry_14025c140* cur = it.cur;
    if (cur) {
        Entry_14025c140* next = cur->next;
        if (next) {
            Entry_14025c140* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC(&h, cur->key, 0);
                Entry_14025c140* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    while (bucket->next != cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                cur->v0 = next->v0;
                cur->v1 = next->v1;
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            ++freeCount;
        }
        Entry_14025c140* end = it.end;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return Iter_14025c140(cur, it.end);
}
}   // namespace f4m_14025c140

// @f4 0x14025c230
// BSTScatterTableBase<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::S   bstscattertable.h:1159
namespace f4m_14025c240 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14025c240(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14025c240

// @f4 0x14025c2f0
// BSTScatterTableKernel<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatt   bstscattertable.h:370
namespace f4m_14025c300 {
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

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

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
}   // namespace f4m_14025c300

// @f4 0x14025c490
// BSTScatterTableKernel<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache:   bstscattertable.h:370
namespace f4m_14025c4a0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14025c4a0

// @f4 0x14025c5e0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpB   bstscattertable.h:370
namespace f4m_14025c5f0 {
struct SetEntry
{
    uint32_t key;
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

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
}   // namespace f4m_14025c5f0

// @f4 0x14025c770
// BSTScatterTableBase<BSTScatterTableTraits<FlexTriangleMesh *,NVFlex::CollisionGeometryCache::CachedShape,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<FlexTriangleMesh *>,BSTScatter   bstscattertable.h:1077
namespace f4m_14025c780 {
struct HashMap_14025c780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14025c780* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14025c780* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_14025c780* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14025c780

// @f4 0x14025c800
// BSTScatterTableBase<BSTScatterTableTraits<NVFlex::CollisionGeometryCache::ShapeRef,FlexTriangleMesh *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NVFlex::CollisionGeometryCache::S   bstscattertable.h:1077
namespace f4m_14025c810 {
// The key and value object types are opaque here: only their addresses are used.
struct hknpShape;                            // src: PDB 1.10.155
struct FlexTriangleMesh;                     // src: PDB 1.10.155

// src: PDB 1.10.155 (NVFlex::CollisionGeometryCache::ShapeRef)
struct ShapeRef
{
    const hknpShape* shape;
};

// src: PDB 1.10.155 (BSTScatterTableBase for ShapeRef keys)
struct CollisionShapeScatterTable
{
    char reserved[0x20];
    void* pTable;                            // +0x20
};

struct NoOpPreviousValueFunctor {};          // src: PDB 1.10.155

unsigned int* BSCRC32_GenerateCRC(unsigned int* out, unsigned __int64 data, unsigned int seed);  // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
bool BSTScatterTableKernel_SetAt_2(CollisionShapeScatterTable* self, void* table, unsigned int crc,
                   const hknpShape** key, FlexTriangleMesh** value,
                   NoOpPreviousValueFunctor* functor);  // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash_2(CollisionShapeScatterTable* self);   // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_5(CollisionShapeScatterTable* self, const hknpShape** aKey,
                   FlexTriangleMesh** aValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, (unsigned __int64)*aKey, 0);
    unsigned int v6 = aiCRC;
    NoOpPreviousValueFunctor functor;
    bool result = BSTScatterTableKernel_SetAt_2(self, self->pTable, v6, aKey, aValue, &functor);
    while ( !result )
    {
        BSTScatterTableBase_Rehash_2(self);
        result = BSTScatterTableKernel_SetAt_2(self, self->pTable, v6, aKey, aValue, &functor);
    }
    return result;
}
}   // namespace f4m_14025c810

// @f4 0x14025c890
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBod   bstscattertable.h:1077
namespace f4m_14025c8a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14025c8a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14025c8a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_14025c8a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_6(HashMap_14025c8a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_14025c8a0

// @f4 0x14025c920
// BSTArray<int,NVFlex::PinnedArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14025c930 {
struct EntryArray
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
};

bool NVFlex_PinnedArrayAllocator_Allocate(EntryArray* array, uint32_t capacity, uint32_t entrySize);
bool NVFlex_PinnedArrayAllocator_Reallocate(EntryArray* array, uint32_t capacity, uint32_t oldSize,
                    uint32_t firstEntry, uint32_t flags, uint32_t entrySize);

bool BSTArray_SetSize(EntryArray* array, uint32_t size)
{
    bool resized = true;
    if (size == 0)
    {
        if (array->entries)
            array->size = 0;
    }
    else if (size == array->size)
    {
        resized = true;
        goto commit;
    }
    else if (size > array->capacity)
    {
        if (array->capacity == 0)
            resized = NVFlex_PinnedArrayAllocator_Allocate(array, size, sizeof(*array->entries));
        else
            resized = NVFlex_PinnedArrayAllocator_Reallocate(array, size, array->size, 0, 0, sizeof(*array->entries));
    }

    if (resized)
    {
    commit:
        array->size = size;
    }

    return resized;
}
}   // namespace f4m_14025c930

// @f4 0x14025c9b0
// BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14025c9c0 {
struct RecordArrayStorage { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern bool NVFlex_PinnedArrayAllocator_Allocate(RecordArrayStorage* array, unsigned int count, unsigned int itemSize);
extern bool NVFlex_PinnedArrayAllocator_Reallocate(RecordArrayStorage* array, unsigned int count, unsigned int oldCount,
    unsigned int frontCount, unsigned int backCount, unsigned int itemSize);
// src: reasoned name; resizes storage for sixteen-byte records while retaining its allocation.
bool ResizeSixteenByteRecordArray(RecordArrayStorage* array, unsigned int count)
{
    bool success = true;
    if (!count) {
        if (array->allocator.data)
            array->base.size = 0;
    } else {
        if (count == array->base.size) {
            success = true;
        }
        else if (count > array->allocator.capacity) {
        if (!array->allocator.capacity)
            success = NVFlex_PinnedArrayAllocator_Allocate(array, count, 16);
        else
            success = NVFlex_PinnedArrayAllocator_Reallocate(array, count, array->base.size, 0, 0, 16);
    }
    }
    if (success)
        array->base.size = count;
    return success;
}
}   // namespace f4m_14025c9c0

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

// @f4 0x14025cad0
// BSTArray<NVFlex::Quaternion,NVFlex::PinnedArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14025cae0 {
// addr: 0x14025cae0
// src: public symbol name, PC_PDB_2019 0x14025cae0

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}

// NVFlex::Quaternion
struct Quaternion_14025cae0
{
    Quaternion_14025cae0() : q0(0), q1(0) {}
    uint64_t q0;
    uint64_t q1;
};

// NVFlex::PinnedArrayAllocator
struct PinnedArrayAllocator_14025cae0
{
    // Allocate
    bool NVFlex_PinnedArrayAllocator_Allocate(unsigned int auiCount, unsigned int auiElemSize);
    // Reallocate
    bool NVFlex_PinnedArrayAllocator_Reallocate(unsigned int auiCount, unsigned int auiOldSize, unsigned int auiStart, unsigned int auiShift, unsigned int auiElemSize);
    void* pData;
    unsigned int uiCapacity;
};

// BSTArray of NVFlex::Quaternion with NVFlex::PinnedArrayAllocator
struct QuatArray_14025cae0 : public PinnedArrayAllocator_14025cae0
{
    unsigned int uiSize;

    // SetSize
    bool BSTArray_SetSize_2(unsigned int aiNewSize);
};

static inline void ConstructItems(Quaternion_14025cae0* apItems, unsigned int auiCount)
{
    if (auiCount)
    {
        size_t uiLeft = auiCount;
        do
        {
            new (apItems) Quaternion_14025cae0;
            ++apItems;
        } while (--uiLeft);
    }
}

bool QuatArray_14025cae0::BSTArray_SetSize_2(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (pData)
        {
            uiSize = 0;
        }
    }
    else
    {
        unsigned int uiOldSize = uiSize;
        if (aiNewSize == uiOldSize)
        {
            bResult = true;
        }
        else
        {
            unsigned int uiOldCapacity = uiCapacity;
            if (aiNewSize > uiOldCapacity)
            {
                if (uiOldCapacity == 0)
                {
                    bResult = NVFlex_PinnedArrayAllocator_Allocate(aiNewSize, sizeof(Quaternion_14025cae0));
                }
                else
                {
                    bResult = NVFlex_PinnedArrayAllocator_Reallocate(aiNewSize, uiOldSize, 0, 0, sizeof(Quaternion_14025cae0));
                }
                if (bResult)
                {
                    ConstructItems((Quaternion_14025cae0*)pData + uiSize, aiNewSize - uiSize);
                }
            }
            else if (aiNewSize >= uiOldSize)
            {
                ConstructItems((Quaternion_14025cae0*)pData + uiOldSize, aiNewSize - uiOldSize);
            }
        }
    }
    if (bResult)
    {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace f4m_14025cae0

// @f4 0x14025cbc0
// BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14025cbd0 {
struct Array_14025cbd0
{
	void* data;			// 0x00
	uint32_t capacity;	// 0x08
	char pad0c[4];
	uint32_t size;		// 0x10
};

bool NVFlex_PinnedArrayAllocator_Allocate(Array_14025cbd0* a, uint32_t count, uint32_t itemSize);
bool NVFlex_PinnedArrayAllocator_Reallocate(Array_14025cbd0* a, uint32_t count, uint32_t oldSize, uint32_t front, uint32_t back, uint32_t itemSize);

bool BSTArray_SetSize_3(Array_14025cbd0* a, uint32_t n)
{
	bool ok = true;
	if (n == 0) {
		if (a->data)
			a->size = 0;
	}
	else {
		uint32_t size = a->size;
		if (n == size) {
			ok = true;
		}
		else {
			uint32_t capacity = a->capacity;
			if (n > capacity) {
				if (capacity == 0)
					ok = NVFlex_PinnedArrayAllocator_Allocate(a, n, 0x10);
				else
					ok = NVFlex_PinnedArrayAllocator_Reallocate(a, n, size, 0, 0, 0x10);
			}
		}
	}
	if (ok)
		a->size = n;
	return ok;
}
}   // namespace f4m_14025cbd0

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

// @f4 0x14025ce90
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Destroy_if_not_nil   xtree:1651
namespace f4m_14025cea0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_Destroy_if_not_nil(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cea0

// @f4 0x14025ced0
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Destroy_if_not_nil   xtree:1651
namespace f4m_14025cee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_Destroy_if_not_nil_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cee0

// @f4 0x14025cf10
// std::_Tree_buy<std::pair<char const * const,double>,std::allocator<std::pair<char const * const,double> > >::_Freenode0   xtree:916
namespace f4m_14025cf20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_Freenode0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cf20

// @f4 0x14025cf50
// std::_Tree_buy<std::pair<char const * const,std::pair<long,double> >,std::allocator<std::pair<char const * const,std::pair<long,double> > > >::_Freenode0   xtree:916
namespace f4m_14025cf60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_Freenode0_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cf60

// @f4 0x14025cf90
// std::_List_buy<std::pair<double,double>,std::allocator<std::pair<double,double> > >::_Freenode   list:854
namespace f4m_14025cfa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_List_buy_Freenode(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025cfa0

// @f4 0x14025d020
// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >::_Incsize   list:1949
namespace f4m_14025d030 {
extern unsigned char DAT_142c66ef8[];

uint64_t std_list_Incsize(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!((0x7fffffffffffffeULL - value1) >= arg2)) {
        std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c66ef8)));
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value1 + arg2;
    return value1 + arg2;
}
}   // namespace f4m_14025d030

// @f4 0x14025d160
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Lrotate   xtree:2113
namespace f4m_14025d170 {
struct Node_14025d170 {
    Node_14025d170* left;
    Node_14025d170* parent;
    Node_14025d170* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree_14025d170 {
    Node_14025d170* root;
};

extern "C" void std_Tree_Lrotate(Tree_14025d170* self, Node_14025d170* node)
{
    Node_14025d170* successor = node->right;
    node->right = successor->left;
    Node_14025d170* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node_14025d170* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node_14025d170* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace f4m_14025d170

// @f4 0x14025d1c0
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Lrotate   xtree:2113
namespace f4m_14025d1d0 {
struct Node_14025d170 {
    Node_14025d170* left;
    Node_14025d170* parent;
    Node_14025d170* right;
    uint8_t unk18;
    uint8_t color;
};

struct Tree_14025d170 {
    Node_14025d170* root;
};

extern "C" void std_Tree_Lrotate_2(Tree_14025d170* self, Node_14025d170* node)
{
    Node_14025d170* successor = node->right;
    node->right = successor->left;
    Node_14025d170* child = successor->left;
    if (child->color == 0) {
        child->parent = node;
    }
    successor->parent = node->parent;
    Node_14025d170* root = self->root;
    if (node == root->parent) {
        root->parent = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    Node_14025d170* parent = node->parent;
    if (node == parent->left) {
        parent->left = successor;
        successor->left = node;
        node->parent = successor;
        return;
    }
    parent->right = successor;
    successor->left = node;
    node->parent = successor;
}
}   // namespace f4m_14025d1d0

// @f4 0x14025d220
// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >::_Make_iter   list:1156
namespace f4m_14025d230 {
unsigned __int64* std_list_Make_iter(const void* context, unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_14025d230

// @f4 0x14025d230
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > >::_Max   xtree:612
namespace f4m_14025d240 {
struct Node
{
    uint8_t unknown000[0x10];
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

Node* std_Tree_val_Max(Node* object)
{
    Node* result = object;
    Node* node = object->unknown010;
    if (node->unknown019 == 0)
    {
        do
        {
            result = node;
            node = node->unknown010;
        } while (node->unknown019 == 0);
    }
    return result;
}
}   // namespace f4m_14025d240

// @f4 0x14025d260
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > >::_Max   xtree:612
namespace f4m_14025d270 {
struct Node
{
    uint8_t unknown000[0x10];
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

Node* std_Tree_val_Max_2(Node* object)
{
    Node* result = object;
    Node* node = object->unknown010;
    if (node->unknown019 == 0)
    {
        do
        {
            result = node;
            node = node->unknown010;
        } while (node->unknown019 == 0);
    }
    return result;
}
}   // namespace f4m_14025d270

// @f4 0x14025d290
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > >::_Min   xtree:619
namespace f4m_14025d2a0 {
struct Node
{
    Node* unknown000;
    uint8_t unknown008[0x11];
    uint8_t unknown019;
};

Node* std_Tree_val_Min(Node* object)
{
    while (object->unknown000->unknown019 == 0)
        object = object->unknown000;
    return object;
}
}   // namespace f4m_14025d2a0

// @f4 0x14025d2b0
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > >::_Min   xtree:619
namespace f4m_14025d2c0 {
// A node of the engine's ordered tree container. The head node is embedded in the
// owning container and doubles as the "end" marker: its isNil byte is set.
struct TreeNode {
    TreeNode* left;    // 0x00
    TreeNode* parent;  // 0x08
    TreeNode* right;   // 0x10
    uint8_t unused;    // 0x18
    bool isNil;        // 0x19
};

struct TreeContainer {
    TreeNode* root;  // 0x00
};

// Returns the leftmost (smallest) element of the tree, or the head node when the
// tree is empty.  src: reasoned name (leftmost lookup of an ordered tree)
TreeNode* std_Tree_val_Min_2(TreeContainer* self) {
    TreeNode* result = (TreeNode*)self;
    TreeNode* node = self->root;
    if (!node->isNil) {
        do {
            result = node;
            node = node->left;
        } while (!node->isNil);
    }
    return result;
}
}   // namespace f4m_14025d2c0

// @f4 0x14025d2d0
// std::_List_unchecked_const_iterator<std::_List_val<std::_List_simple_types<std::pair<double,double> > >,std::_Iterator_base0>::_Mynode   list:95
namespace f4m_14025d2e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14025d2e0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_List_unchecked_const_iterator_Mynode(Owner_14025d2e0* p) { return p->value; }
}   // namespace f4m_14025d2e0

// @f4 0x14025d2e0
// std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > >,std::_Iterator_base0>::_Mynode   xtree:122
namespace f4m_14025d2f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14025d2f0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_Tree_unchecked_const_iterator_Mynode(Owner_14025d2f0* p) { return p->value; }
}   // namespace f4m_14025d2f0

// @f4 0x14025d2f0
// std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > >,std::_Iterator_base0>::_Mynode   xtree:122
namespace f4m_14025d300 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14025d300 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t std_Tree_unchecked_const_iterator_Mynode_2(Owner_14025d300* p) { return p->value; }
}   // namespace f4m_14025d300

// @f4 0x14025d300
// std::_List_val<std::_List_simple_types<std::pair<double,double> > >::_Myval   list:546
namespace f4m_14025d310 {
char* std_List_val_Myval(char* block)
{
    return block + 16;
}
}   // namespace f4m_14025d310

// @f4 0x14025d310
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > >::_Myval   xtree:607
namespace f4m_14025d320 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* std_Tree_val_Myval(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14025d320

// @f4 0x14025d320
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > >::_Myval   xtree:607
namespace f4m_14025d330 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* std_Tree_val_Myval_2(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14025d330

// @f4 0x14025d330
// std::_List_val<std::_List_simple_types<std::pair<double,double> > >::_Nextnode   list:536
namespace f4m_14025d340 {
// Returns the object itself.
void* std_List_val_Nextnode(void* self) { return self; }
}   // namespace f4m_14025d340

// @f4 0x14025d340
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > >::_Parent   xtree:597
namespace f4m_14025d350 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Tree_val_Parent(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025d350

// @f4 0x14025d350
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > >::_Parent   xtree:597
namespace f4m_14025d360 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Tree_val_Parent_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025d360

// @f4 0x14025d360
// std::_List_val<std::_List_simple_types<std::pair<double,double> > >::_Prevnode   list:541
namespace f4m_14025d370 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_List_val_Prevnode(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025d370

// @f4 0x14025d370
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,double> > >::_Right   xtree:602
namespace f4m_14025d380 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* std_Tree_val_Right(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14025d380

// @f4 0x14025d380
// std::_Tree_val<std::_Tree_simple_types<std::pair<char const * const,std::pair<long,double> > > >::_Right   xtree:602
namespace f4m_14025d390 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* std_Tree_val_Right_2(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14025d390

// @f4 0x14025d390
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Rmost   xtree:2133
namespace f4m_14025d3a0 {
struct Target_14025d3a0
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct Object_14025d3a0
{
    uint8_t* std_Tree_Rmost() const;

    Target_14025d3a0* target; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* Object_14025d3a0::std_Tree_Rmost() const
{
    return &target->member;
}
}   // namespace f4m_14025d3a0

// @f4 0x14025d3a0
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Rmost   xtree:2133
namespace f4m_14025d3b0 {
struct Target_14025d3b0
{
    uint8_t unk00[0x10];
    uint8_t member; // 0x10
};

struct Object_14025d3b0
{
    uint8_t* std_Tree_Rmost_2() const;

    Target_14025d3b0* target; // 0x00
};

// The address of the target's member at 0x10.
uint8_t* Object_14025d3b0::std_Tree_Rmost_2() const
{
    return &target->member;
}
}   // namespace f4m_14025d3b0

// @f4 0x14025d3b0
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Root   xtree:2138
namespace f4m_14025d3c0 {
struct Target_14025d3c0
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct Object_14025d3c0
{
    uint8_t* std_Tree_Root() const;

    Target_14025d3c0* target; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* Object_14025d3c0::std_Tree_Root() const
{
    return &target->member;
}
}   // namespace f4m_14025d3c0

// @f4 0x14025d3c0
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Root   xtree:2138
namespace f4m_14025d3d0 {
struct Target_14025d3d0
{
    uint8_t unk00[0x8];
    uint8_t member; // 0x08
};

struct Object_14025d3d0
{
    uint8_t* std_Tree_Root_2() const;

    Target_14025d3d0* target; // 0x00
};

// The address of the target's member at 0x8.
uint8_t* Object_14025d3d0::std_Tree_Root_2() const
{
    return &target->member;
}
}   // namespace f4m_14025d3d0

// @f4 0x14025d3d0
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Rrotate   xtree:2143
namespace f4m_14025d3e0 {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void std_Tree_Rrotate(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace f4m_14025d3e0

// @f4 0x14025d430
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Rrotate   xtree:2143
namespace f4m_14025d440 {
struct Node
{
    Node* unknown000;
    Node* unknown008;
    Node* unknown010;
    uint8_t unknown018[1];
    uint8_t unknown019;
};

struct List
{
    Node* unknown000;
};

void std_Tree_Rrotate_2(List* list, Node* entry)
{
    Node* node = entry->unknown000;
    entry->unknown000 = node->unknown010;
    if (node->unknown010->unknown019 == 0)
        node->unknown010->unknown008 = entry;
    node->unknown008 = entry->unknown008;
    Node* head = list->unknown000;
    if (entry == head->unknown008)
    {
        head->unknown008 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    if (entry == entry->unknown008->unknown010)
    {
        entry->unknown008->unknown010 = node;
        node->unknown010 = entry;
        entry->unknown008 = node;
        return;
    }
    entry->unknown008->unknown000 = node;
    node->unknown010 = entry;
    entry->unknown008 = node;
}
}   // namespace f4m_14025d440

// @f4 0x14025d490
// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >::_Unchecked_end   list:1146
namespace f4m_14025d4a0 {
void* std_list_Unchecked_end(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_14025d4a0

// @f4 0x14025d4a0
// hkArrayBase<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14025d4b0 {
typedef unsigned short Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array
{
    Element* data;
    int count;
    unsigned capacity;
    void hkArrayBase_clearAndDeallocate(Allocator* allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator* allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_14025d4b0

// @f4 0x14025d500
// hkArrayBase<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> >::_reserve   hkarray.inl:76
namespace f4m_14025d510 {
extern "C" void hkArrayUtil_reserve(void* self, void* param_rdx, void* param_r8, uint32_t param_r9, uint32_t param_stack);

struct FUN_14025d510_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" FUN_14025d510_Struct* hkArrayBase_reserve(FUN_14025d510_Struct* self, FUN_14025d510_Struct* out, void* param_r8, uint32_t param_r9)
{
    uint32_t capacity = self->unk0c & 0x3fffffff;
    if ((int32_t)capacity < (int32_t)param_r9)
    {
        uint32_t doubled = capacity + capacity;
        if ((int32_t)param_r9 < (int32_t)doubled)
        {
            param_r9 = doubled;
        }
        hkArrayUtil_reserve(out, param_r8, self, param_r9, 2);
        return out;
    }
    *(uint32_t*)out = 0;
    return out;
}
}   // namespace f4m_14025d510

// @f4 0x14025d550
// std::_Wrap_alloc<std::allocator<std::_List_node<std::pair<double,double>,void *> > >::allocate   xmemory0:875
namespace f4m_14025d560 {
// std_Wrap_alloc_allocate: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14025d560 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14025d560(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14025d560 {
    Item_14025d560* std_Wrap_alloc_allocate(size_t a_count);
};

Item_14025d560* Allocator_14025d560::std_Wrap_alloc_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14025d560) < a_count ||
               (block = HeapAllocate_14025d560(a_count * sizeof(Item_14025d560))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14025d560*>(block);
}
}   // namespace f4m_14025d560

// @f4 0x14025d5c0
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> > >::allocate   xmemory0:875
namespace f4m_14025d5d0 {
// src: reasoned name; allocates a run of 48-byte blocks from the engine global pool.

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern "C" {
    void MemoryManager_UpdateInitState(void* allocator, BSSpinLock* state);
    void* MemoryManager_Allocate(void* allocator, size_t bytes, unsigned int a3, unsigned int a4);
    extern BSSpinLock DAT_1438cce00;
    extern char DAT_1438cc980;
}

void* std_Wrap_alloc_allocate_2(void* owner, size_t count) {
    (void)owner;
    void* block = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / 48) {
            if (DAT_1438cce00.owningThread != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            block = MemoryManager_Allocate(&DAT_1438cc980, count * 48, 0, 0);
        }
        if (block == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return block;
}
}   // namespace f4m_14025d5d0

// @f4 0x14025d630
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> > >::allocate   xmemory0:875
namespace f4m_14025d640 {
struct MemoryManager;
struct RecordAllocator;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

const size_t recordSize = 56;

inline void* AllocateRecords(size_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, count * recordSize, 0, false);
}

void* std_Wrap_alloc_allocate_3(RecordAllocator* allocator, size_t count)
{
    void* records = 0;
    if (count)
    {
        if (count > static_cast<size_t>(-1) / recordSize || !(records = AllocateRecords(count)))
            std::_Xbad_alloc();
    }
    return records;
}
}   // namespace f4m_14025d640

// @f4 0x14025d6a0
// std::allocator<std::_List_node<std::pair<double,double>,void *> >::allocate   xmemory0:590
namespace f4m_14025d6b0 {
// std_allocator_allocate: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14025d6b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14025d6b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14025d6b0 {
    Item_14025d6b0* std_allocator_allocate(size_t a_count);
};

Item_14025d6b0* Allocator_14025d6b0::std_allocator_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14025d6b0) < a_count ||
               (block = HeapAllocate_14025d6b0(a_count * sizeof(Item_14025d6b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14025d6b0*>(block);
}
}   // namespace f4m_14025d6b0

// @f4 0x14025d710
// std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> >::allocate   xmemory0:590
namespace f4m_14025d720 {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Allocates storage for the given number of 48-byte elements; throws std::bad_alloc when too large or out of memory.
void* std_allocator_allocate_2(void* unused, size_t count)
{
    void* result = 0;
    if (count) {
        if (count <= 0x555555555555555) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            result = MemoryManager_Allocate(&DAT_1438cc980, count * 48, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace f4m_14025d720

// @f4 0x14025d780
// std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> >::allocate   xmemory0:590
namespace f4m_14025d790 {
// std_allocator_allocate_3: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_14025d790 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_14025d790(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_14025d790 {
    Item_14025d790* std_allocator_allocate_3(size_t a_count);
};

Item_14025d790* Allocator_14025d790::std_allocator_allocate_3(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_14025d790) < a_count ||
               (block = HeapAllocate_14025d790(a_count * sizeof(Item_14025d790))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_14025d790*>(block);
}
}   // namespace f4m_14025d790

// @f4 0x14025d860
// hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14025d870 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_clearAndDeallocate(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14025d870

// @f4 0x14025d8c0
// std::_Wrap_alloc<std::allocator<std::_List_node<std::pair<double,double>,void *> > >::deallocate   xmemory0:886
namespace f4m_14025d8d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d8d0

// @f4 0x14025d900
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> > >::deallocate   xmemory0:886
namespace f4m_14025d910 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d910

// @f4 0x14025d940
// std::_Wrap_alloc<std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> > >::deallocate   xmemory0:886
namespace f4m_14025d950 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d950

// @f4 0x14025d980
// std::allocator<std::_List_node<std::pair<double,double>,void *> >::deallocate   xmemory0:585
namespace f4m_14025d990 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d990

// @f4 0x14025d9c0
// std::allocator<std::_Tree_node<std::pair<char const * const,double>,void *> >::deallocate   xmemory0:585
namespace f4m_14025d9d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025d9d0

// @f4 0x14025da00
// std::allocator<std::_Tree_node<std::pair<char const * const,std::pair<long,double> >,void *> >::deallocate   xmemory0:585
namespace f4m_14025da10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025da10

// @f4 0x14025dac0
// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >::erase   list:1416
namespace f4m_14025dad0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListIterator
{
    ListNode* node;

    ListIterator(ListNode* where) : node(where) {}
    ListIterator& operator++()
    {
        node = node->next;
        return *this;
    }
    ListIterator operator++(int)
    {
        ListIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct NodeList
{
    ListNode* head;
    size_t size;

    ListIterator std_list_erase(ListIterator where);
};

// Unlinks and frees the node at where, returning the node after it.
ListIterator NodeList::std_list_erase(ListIterator where)
{
    ListNode* node = (where++).node;
    if (node != head)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(node, false);
        --size;
    }
    return where;
}
}   // namespace f4m_14025dad0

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

// @f4 0x14025dda0
// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >::pop_back   list:1291
namespace f4m_14025ddb0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14025ddb0 {
    Node_14025ddb0* next;
    Node_14025ddb0* prev;
};

struct List_14025ddb0 {
    Node_14025ddb0* head;
    uint64_t count;
};

extern "C" void std_list_pop_back(List_14025ddb0* self)
{
    Node_14025ddb0* sentinel = self->head;
    Node_14025ddb0* node = sentinel->prev;
    if (node != sentinel) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        --self->count;
    }
}
}   // namespace f4m_14025ddb0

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

// @f4 0x14025dec0
// hkArray<hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_14025ded0 {
struct Container_14025ded0 {
    char pad00[0xc];
    uint32_t capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, Container_14025ded0* self, int newCapacity, int mode);

uint32_t* hkArray_reserve(Container_14025ded0* self, uint32_t* result, int wanted)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < wanted)
    {
        int grown = capacity * 2;
        if (wanted < grown)
            wanted = grown;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, self, wanted, 2);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace f4m_14025ded0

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
