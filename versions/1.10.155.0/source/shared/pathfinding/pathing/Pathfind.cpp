#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <atomic>
#include <float.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include <stddef.h>
#include "BSPathingLocation.h"
#include <windows.h>
#include <cstdint>

// @f4 0x140767ec0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140767ed0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140767ed0

// @f4 0x140767f10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140767f20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140767f20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140767f20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140767f20* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140767f20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140767f20** item)
{
    EntryManager140767f20* manager = DAT_1458cd0a0;
    Entry140767f20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140767f20

// @f4 0x140767f60
// Pathing::Pathing   pathfind.cpp:88
namespace f4m_140767f70 {
class MemoryManager;
class Pathing;
class BSPathingCellManager;
extern Pathing *DAT_1458cd038;
extern BSPathingCellManager *DAT_145a060e0;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern char DAT_143744554;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, unsigned __int64, unsigned, bool) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned auiReserveSize, unsigned auiElemSize) throw();
extern void BSPathingRequest_InitSDM() throw();

template <class T> struct SingletonSlot;
template <> struct SingletonSlot<Pathing> {
  static Pathing *&Get() throw() { return DAT_1458cd038; }
};
template <> struct SingletonSlot<BSPathingCellManager> {
  static BSPathingCellManager *&Get() throw() { return DAT_145a060e0; }
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits {
  typedef T Value;
};
template <class Traits>
struct BSTSingletonSDMBase : Traits, BSTSingletonSDMOpStaticBuffer<typename Traits::Value> {};
template <class T, class Buffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> > {
  BSTSingletonSDM() throw() { SingletonSlot<T>::Get() = static_cast<T *>(this); }
};
template <class T> struct BSTSingletonExplicit {
  BSTSingletonExplicit() throw() { SingletonSlot<T>::Get() = static_cast<T *>(this); }
};

class BSPathing {
public:
  BSPathing() throw();
  virtual ~BSPathing();
  char pathingData[0x30];
};

class BSPathingCellManager : public BSTSingletonExplicit<BSPathingCellManager> {
public:
  virtual ~BSPathingCellManager() {}
};

class MovementManager {
public:
  MovementManager() throw();
  void *movementData[7];
};

template <class T> struct BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual unsigned ProcessEvent(const T &aEvent, BSTEventSource<T> *apSource) = 0;
};
struct CellAttachDetachEvent;

class PathingCell;
struct PathingCellInfo {
  unsigned __int64 key;
};
template <class T> struct BSTSmartPointer {
  T *pointer;
};

template <class K, class V> class BSTHashMap {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  char hashPolicy[12];
  unsigned capacity, freeCount, good;
  const char *sentinel;
  void *allocator;
  Entry *entries;
public:
  static unsigned RoundCapacity(unsigned requested) {
    unsigned size = 1;
    unsigned bits = 31;
    while (size < requested && bits--)
      size *= 2;
    return size;
  }
  static Entry *Allocate(unsigned size) {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return static_cast<Entry *>(MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size * sizeof(Entry), 0, false));
  }
  BSTHashMap(const char *end, unsigned size) : capacity(size), freeCount(capacity), good(capacity), sentinel(end) {
    entries = Allocate(capacity);
    ClearEntries();
  }
  void ClearEntries() {
    if (entries) {
      Entry *entry = entries;
      for (unsigned i = capacity; i; --i, ++entry)
        entry->next = 0;
    }
  }
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
};

template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase array;
  BSTArray(unsigned reserve) throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&array);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&array, functor, reserve, sizeof(T));
  }
};

struct CellLock : BSSpinLock {
  CellLock() throw() {
    owningThread = 0;
    lockCount = 0;
  }
};

class Pathing : public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing> >,
                public BSPathing,
                public BSPathingCellManager,
                public MovementManager,
                public BSTEventSink<CellAttachDetachEvent> {
public:
  Pathing();
  virtual ~Pathing();
  virtual unsigned ProcessEvent(const CellAttachDetachEvent &aEvent, BSTEventSource<CellAttachDetachEvent> *apSource);

  CellLock CellCacheLock;
  BSTHashMap<PathingCellInfo, BSTSmartPointer<PathingCell> > LoadedCells;
  BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell> > > RecentCells;
};

// src: PC_PDB_2019 0x140767f70
Pathing::Pathing()
    : LoadedCells(&DAT_143744554, BSTHashMap<PathingCellInfo, BSTSmartPointer<PathingCell> >::RoundCapacity(32)),
      RecentCells(32) {
  BSPathingRequest_InitSDM();
}
}   // namespace f4m_140767f70

// @f4 0x1407680f0
// Pathing::~Pathing   pathfind.cpp:95
namespace f4m_140768100 {
uint64_t BSPathingRequest_KillSDM();
uint64_t BSTArray_dtor(uint64_t);
uint64_t BSTScatterTableBase_KillTable(uint64_t, uint64_t, uint8_t);
uint64_t MovementManager_dtor(uint64_t);
uint64_t BSPathing_dtor(uint64_t);

extern unsigned char DAT_142cff5d8[];
extern unsigned char DAT_142cff638[];
extern unsigned char DAT_142cff698[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor[];
extern unsigned char DAT_142cff5b8[];
extern unsigned char DAT_142cff558[];
extern uint64_t DAT_145a060e0;
extern uint64_t DAT_1458cd038;

uint64_t Pathing_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cff5d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = reinterpret_cast<uintptr_t>(DAT_142cff638);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = reinterpret_cast<uintptr_t>(DAT_142cff698);
    BSPathingRequest_KillSDM();
    BSTArray_dtor(arg1 + 0xc0);
    BSTScatterTableBase_KillTable(arg1 + 0x98, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor), 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = reinterpret_cast<uintptr_t>(DAT_142cff5b8);
    MovementManager_dtor(arg1 + 0x50);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = reinterpret_cast<uintptr_t>(DAT_142cff558);
    DAT_145a060e0 = 0;
    const uint64_t callResult5 = BSPathing_dtor(arg1);
    DAT_1458cd038 = 0;
    return callResult5;
}
}   // namespace f4m_140768100

// @f4 0x140768190
// Pathing::GetAllLoadedNavmeshes   pathfind.cpp:1680
namespace f4m_1407681a0 {
// Pathing_GetAllLoadedNavmeshes: hands a functor made from the given context to NavMeshArray_ForEachNonDeleted for the global manager's current entry (through
// TESObjectCELL_GetNavMeshArray) when there is one, otherwise for every entry of the manager's list that TESObjectCELL_GetNavMeshArray resolves;
// always returns true. The first argument is not used. The manager, its entries and the functor are private stand-ins
// in own words.

struct ListEntry;
struct ResolvedEntry;

struct EntryFunctor
{
    void* context;
};

ResolvedEntry* TESObjectCELL_GetNavMeshArray(ListEntry* entry);
void NavMeshArray_ForEachNonDeleted(ResolvedEntry* entry, EntryFunctor& functor);

struct EntryManager
{
    uint32_t TES_GetExteriorBufferSize();   // the number of entries in the list

    uint8_t unknown000[0x58];
    ListEntry* current;
    uint8_t unknown060[0x8];
    ListEntry** entries;
};

extern EntryManager* tes_f;

bool Pathing_GetAllLoadedNavmeshes(void* unused, void* context)
{
    EntryFunctor functor = { context };
    EntryManager* manager = tes_f;
    if (manager->current)
    {
        if (ResolvedEntry* resolved = TESObjectCELL_GetNavMeshArray(manager->current))
            NavMeshArray_ForEachNonDeleted(resolved, functor);
        return true;
    }
    uint32_t count = manager->TES_GetExteriorBufferSize();
    for (uint32_t i = 0; i < count; ++i)
    {
        ListEntry* entry = tes_f->entries[i];
        if (entry)
        {
            if (ResolvedEntry* resolved = TESObjectCELL_GetNavMeshArray(entry))
                NavMeshArray_ForEachNonDeleted(resolved, functor);
        }
    }
    return true;
}
}   // namespace f4m_1407681a0

// @f4 0x140768230
// Pathing::GetAllLoadedNavmeshes   pathfind.cpp:1689
namespace f4m_140768240 {
uint32_t ForEachLoadedNavmesh_f(void* const* value);

// Reasoned: ForEachLoadedNavmesh_f of a value passed by address (the owner is not used).
struct FUN_140768240_Owner
{
    uint32_t Pathing_GetAllLoadedNavmeshes_2(void* value);
};

uint32_t FUN_140768240_Owner::Pathing_GetAllLoadedNavmeshes_2(void* value)
{
    void* copy = value;
    return ForEachLoadedNavmesh_f(&copy);
}
}   // namespace f4m_140768240

// @f4 0x140768250
// Pathing::GetAllLoadedNavmeshes   pathfind.cpp:1698
namespace f4m_140768260 {
// Pathing_GetAllLoadedNavmeshes_3: hands a functor made from the given context to NavMeshArray_ForEachNonDeleted_2 for the global manager's current entry (through
// TESObjectCELL_GetNavMeshArray) when there is one, otherwise for every entry of the manager's list that TESObjectCELL_GetNavMeshArray resolves;
// always returns true. The first argument is not used. The manager, its entries and the functor are private stand-ins
// in own words.

struct ListEntry;
struct ResolvedEntry;

struct EntryFunctor
{
    void* context;
};

ResolvedEntry* TESObjectCELL_GetNavMeshArray(ListEntry* entry);
void NavMeshArray_ForEachNonDeleted_2(ResolvedEntry* entry, EntryFunctor& functor);

struct EntryManager
{
    uint32_t TES_GetExteriorBufferSize();   // the number of entries in the list

    uint8_t unknown000[0x58];
    ListEntry* current;
    uint8_t unknown060[0x8];
    ListEntry** entries;
};

extern EntryManager* tes_f;

bool Pathing_GetAllLoadedNavmeshes_3(void* unused, void* context)
{
    EntryFunctor functor = { context };
    EntryManager* manager = tes_f;
    if (manager->current)
    {
        if (ResolvedEntry* resolved = TESObjectCELL_GetNavMeshArray(manager->current))
            NavMeshArray_ForEachNonDeleted_2(resolved, functor);
        return true;
    }
    uint32_t count = manager->TES_GetExteriorBufferSize();
    for (uint32_t i = 0; i < count; ++i)
    {
        ListEntry* entry = tes_f->entries[i];
        if (entry)
        {
            if (ResolvedEntry* resolved = TESObjectCELL_GetNavMeshArray(entry))
                NavMeshArray_ForEachNonDeleted_2(resolved, functor);
        }
    }
    return true;
}
}   // namespace f4m_140768260

// @f4 0x1407682f0
// Pathing::GetAllLoadedNavmeshes   pathfind.cpp:1707
namespace f4m_140768300 {
struct Handler;
struct Context;
struct UpdateData {
    void* target;
};

struct Controller {
    uint64_t state[11];
    Context* activeContext;
    uint64_t updateState;
    Context** contexts;

    uint32_t TES_GetExteriorBufferSize();
};

extern Controller* tes_f;
Handler* TESObjectCELL_GetNavMeshArray(Context*);
void NavMeshArray_ForEachNonDeleted_3(Handler*, const UpdateData&);

bool Pathing_GetAllLoadedNavmeshes_4(void*, void* target)
{
    Controller* controller = tes_f;
    UpdateData update = { target };
    if (Context* context = controller->activeContext) {
        if (Handler* handler = TESObjectCELL_GetNavMeshArray(context))
            NavMeshArray_ForEachNonDeleted_3(handler, update);
    } else {
        uint32_t count = controller->TES_GetExteriorBufferSize();
        if (count) {
            size_t remaining = count;
            size_t offset = 0;
            do {
                const char* entries = reinterpret_cast<const char*>(tes_f->contexts);
                Context* context = *reinterpret_cast<Context* const*>(entries + offset);
                if (context) {
                    if (Handler* handler = TESObjectCELL_GetNavMeshArray(context))
                        NavMeshArray_ForEachNonDeleted_3(handler, update);
                }
                offset += sizeof(Context*);
            } while (--remaining);
        }
    }
    return true;
}
}   // namespace f4m_140768300

// @f4 0x140768390
// Pathing::GetAllLoadedNavmeshes   pathfind.cpp:1716
namespace f4m_1407683a0 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class Key, class Value>
class BSTScrapHashMap;

class BSNavmesh;
class NavMesh;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;   // the lock NavMeshArray::ForEachNonDeleted takes for reading

namespace {
struct FetchNavmeshPtrIntoScrapMap {
    BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& rNavmeshes;   // field name is a guess
};
}

class NavMeshArray {
public:
    template <class Functor>
    struct NonDeletedWrapper {
        Functor& rFunctor;
    };

    template <class Functor>
    void ForEachNonDeleted(Functor& arFunctor);

    BSTArray<BSTSmartPointer<NavMesh> > NavMeshes;
};

// NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>::operator()
BSContainer::ForEachResult NavMeshArray_NonDeletedWrapper_op_call(NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>* apWrapper,
                                         BSTSmartPointer<NavMesh>& aspNavmesh);

template <class Functor>
inline void NavMeshArray::ForEachNonDeleted(Functor& arFunctor)
{
    NonDeletedWrapper<Functor> wrapper = { arFunctor };
    NavMeshArray_ArrayAccessLock.LockForRead();
    for (BSTArray<BSTSmartPointer<NavMesh> >::iterator it = NavMeshes.begin(), itEnd = NavMeshes.end(); it != itEnd; ++it) {
        if (NavMeshArray_NonDeletedWrapper_op_call(&wrapper, *it) != BSContainer::Continue)
            break;
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}

class TESObjectCELL {
public:
    NavMeshArray* GetNavMeshArray();
};

class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
};

extern TES* tes_f;                 // the TES singleton
uint32_t TES_GetExteriorBufferSize(TES* pTES);         // TES::GetInteriorBufferSize

class Pathing {
public:
    virtual bool GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& arRetNavMeshes);
};

// src: PC_PDB_2019 0x1407683a0
bool Pathing::GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& arRetNavMeshes)
{
    FetchNavmeshPtrIntoScrapMap functor = { arRetNavMeshes };
    TESObjectCELL* pInterior = tes_f->pInteriorCell;
    if (pInterior) {
        NavMeshArray* pNavMeshes = pInterior->GetNavMeshArray();
        if (pNavMeshes)
            pNavMeshes->ForEachNonDeleted(functor);
    } else {
        uint32_t uiCount = TES_GetExteriorBufferSize(tes_f);
        for (uint32_t i = 0; i < uiCount; ++i) {
            TESObjectCELL* pCell = tes_f->pExteriorBuffer[i];
            if (pCell) {
                NavMeshArray* pNavMeshes = pCell->GetNavMeshArray();
                if (pNavMeshes)
                    pNavMeshes->ForEachNonDeleted(functor);
            }
        }
    }
    return true;
}
}   // namespace f4m_1407683a0

// @f4 0x140768560
// Pathing::MakePathingLocation   pathfind.cpp:1727
namespace f4m_140768570 {
// Reference-counted object: virtual release at vtable slot 0, count at +8.
struct RefCounted {
    virtual void DeleteThis(int aFree);
    long refCount;
};

// Values handed back to the caller.
struct Settings {
    float minX;
    float minY;
    float minZ;
    void* p10;
    void* p18;
    RefCounted* owner;
    uint16_t formId;
    uint8_t flags;
    uint8_t pad2b;
};

// Source block copied into the settings.
struct OriginBlock {
    float x;
    float y;
    float z;
};

struct OwnerClass {
    uint8_t pad00[0xd0];
    OriginBlock origin;
    uint8_t pad0dc[0x300 - 0xdc];
    void* p300;
};

Settings* BSPathingLocation_ctor(Settings* self);
Settings* BSPathingLocation_ctor_2(Settings* self, OriginBlock* origin, RefCounted** owner);
Settings* BSPathingLocation_op_assign(Settings* self, const Settings* source);
void BSPathingLocation_dtor(Settings* self);
bool Actor_GetCachedPathingLocation(OwnerClass* owner, Settings* settings);
void Pathing_GetPathingCell(void* a1, OwnerClass* owner, RefCounted** out);

Settings* Pathing_MakePathingLocation(void* a1, Settings* settings, OwnerClass* owner)
{
    BSPathingLocation_ctor(settings);
    if (!Actor_GetCachedPathingLocation(owner, settings)) {
        RefCounted* found = 0;
        Pathing_GetPathingCell(a1, owner, &found);
        {
            Settings built;
            BSPathingLocation_op_assign(settings, BSPathingLocation_ctor_2(&built, &owner->origin, &found));
            BSPathingLocation_dtor(&built);
        }
        RefCounted* keep = found;
        if (keep && _InterlockedDecrement(&keep->refCount) == 0)
            keep->DeleteThis(1);
    }
    return settings;
}
}   // namespace f4m_140768570

// @f4 0x140768610
// Pathing::MakePathingLocation   pathfind.cpp:1745
namespace f4m_140768620 {
uint64_t Pathing_GetPathingCell(uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_ctor_2(uint64_t, uint64_t, uint64_t);
class DispatchInterface140768620_52 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Pathing_MakePathingLocation_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    Pathing_GetPathingCell(arg1, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_ctor_2(arg2, arg3 + 0xd0, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value581 = outputValue1;
    if (!(value581 == 0)) {
        const uint32_t atomicValue681 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value581 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue681 != 0)) {
            const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value581);
            reinterpret_cast<DispatchInterface140768620_52*>(value581)->Invoke(1);
        }
    }
    return arg2;
}
}   // namespace f4m_140768620

// @f4 0x140768680
// Pathing::MakePathingLocation   pathfind.cpp:1757
namespace f4m_140768690 {
uint64_t Pathing_GetPathingCell_2(uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_ctor_2(uint64_t, uint64_t, uint64_t);
class DispatchInterface140768690_4e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Pathing_MakePathingLocation_3(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    Pathing_GetPathingCell_2(arg1, arg4, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_ctor_2(arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value541 = outputValue1;
    if (!(value541 == 0)) {
        const uint32_t atomicValue641 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value541 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue641 != 0)) {
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value541);
            reinterpret_cast<DispatchInterface140768690_4e*>(value541)->Invoke(1);
        }
    }
    return arg2;
}
}   // namespace f4m_140768690

// @f4 0x1407686f0
// Pathing::MakePathingLocation   pathfind.cpp:1769
namespace f4m_140768700 {
class TESObjectREFR;
class TESWorldSpace;
uint8_t * Pathing_MakePathingLocation_4(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
class TESObjectREFR {
public:
    TESWorldSpace * GetWorldSpace() const;
};

bool Pathing_GetPathingCell_3(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
uint64_t BSPathingLocation_ctor_2(uint8_t *, uint8_t *, uint8_t *);

inline void decref_12(int * v1, uint64_t * home_10)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_10)(home_10,1);
    }
}

uint8_t * Pathing_MakePathingLocation_4(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    int *v1;
    uint8_t *v2;
    uint64_t *home_10;

    v2 = *(uint8_t **)(a3 + 0xb8);
    home_10 = (uint64_t *)0x0;
    Pathing_GetPathingCell_3(self,a2,v2,(((uint8_t *)(((TESObjectREFR *)(a3))->GetWorldSpace()))), (uint8_t *)&home_10);
    BSPathingLocation_ctor_2(a1,a2, (uint8_t *)&home_10) ;
    if (home_10 != (uint64_t *)0x0) {
        v1 = (int *)(home_10 + 1);
        decref_12(v1, home_10);
    }
    return a1;
}
}   // namespace f4m_140768700

// @f4 0x140768790
// Pathing::MakePathingLocation   pathfind.cpp:1781
namespace f4m_1407687a0 {
// The thread-local marker that records the active work kind.  Its address is the thread-local slot at
// .tls + 0x9c0, so the shared-symbol placeholder keeps the real address.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// Hashes the source into the second half of the lookup key.  src: reasoned name
extern "C" int32_t TESWorldSpace_GetKeyForWorldCoord(void* key);

// Looks the key up in the container and hands back the found object.  src: reasoned name
extern "C" void Pathing_GetPathingCell_4(void* self, const void* key, void** result);

// Copies the source's data into the target.  src: reasoned name
extern "C" void BSPathingLocation_ctor_2(void* self, void* source, void** result);

// The eight-byte lookup key: the caller's id and the hash of the source.  src: reasoned name
struct LookupKey {
    uint32_t first;   // 0x00
    uint32_t second;  // 0x04
};

// The object that supplies the first key half at 0x14.  src: reasoned name
struct KeySource {
    char pad00[0x14];
    uint32_t field14;  // 0x14
};

// A reference-counted result object: vtable first, count at 0x08.  src: reasoned name
class ResultObject {
public:
    virtual void Release(int flags);  // 0x00
    volatile long refCount;           // 0x08
};

// Looks up the keyed object, copies it into the target and drops the temporary reference.  src: reasoned name
void* Lookup_AndAssign(void* lookupOwner, void* target, void* source, KeySource* keySource)
{
    // The result slot is established first so the null value is shared with the key's zero half.
    void* result = NULL;

    int32_t saved = etMemContextS;
    etMemContextS = 0x47;

    LookupKey key = { keySource->field14, 0 };
    key.second = (uint32_t)TESWorldSpace_GetKeyForWorldCoord(source);

    Pathing_GetPathingCell_4(lookupOwner, &key, &result);

    etMemContextS = saved;

    BSPathingLocation_ctor_2(target, source, &result);

    ResultObject* object = (ResultObject*)result;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->Release(1);

    return target;
}
}   // namespace f4m_1407687a0

// @f4 0x140768850
// Pathing::MakePathingLocation   pathfind.cpp:1794
namespace f4m_140768860 {
uint64_t Pathing_GetPathingCell_3(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSPathingLocation_ctor_2(uint64_t, uint64_t, uint64_t);
class DispatchInterface140768860_5e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Pathing_MakePathingLocation_5(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    Pathing_GetPathingCell_3(arg1, arg3, arg4, arg5, reinterpret_cast<uintptr_t>(&outputValue1));
    BSPathingLocation_ctor_2(arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value701 = outputValue1;
    if (!(value701 == 0)) {
        const uint32_t atomicValue801 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value701 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue801 != 0)) {
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value701);
            reinterpret_cast<DispatchInterface140768860_5e*>(value701)->Invoke(1);
        }
    }
    return arg2;
}
}   // namespace f4m_140768860

// @f4 0x1407688d0
// Pathing::MakePathingLocation   pathfind.cpp:1805
namespace f4m_1407688e0 {
extern "C" void Pathing_GetPathingCell_5(void* owner, const void* keys, void** found);
extern "C" void BSPathingLocation_ctor_2(void* dst, const void* keys, void** found);

// The lookup key.  src: reasoned name
struct LookupKeys
{
    uint32_t m_uField00;  // 0x00
    uint32_t m_uField04;  // 0x04
    uint32_t m_uField08;  // 0x08
};

// The reference-counted value the lookup resolves to.  src: reasoned name
struct RefObject
{
    virtual void m_vfunc00(uint32_t mode);
    virtual void m_vfunc08();

    volatile long m_uRefCount;  // 0x08
};

// src: reasoned name — builds the entry for the key and releases the lookup result.
void* Pathing_MakePathingLocation_6(void* owner, void* result, const LookupKeys* keys)
{
    void* found = NULL;
    Pathing_GetPathingCell_5(owner, keys, &found);
    BSPathingLocation_ctor_2(result, keys, &found);

    if (found)
    {
        RefObject* value = (RefObject*)found;
        if (_InterlockedDecrement(&value->m_uRefCount) == 0)
            value->m_vfunc00(1);
    }

    return result;
}
}   // namespace f4m_1407688e0

// @f4 0x140768940
// Pathing::GetPotentialNavMeshInfoForLocation   pathfind.cpp:878
namespace f4m_140768950 {
struct Arg1;

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

extern unsigned __int64 tes_f;
unsigned __int64 PathingCell_GetInteriorCell(Arg1*);
unsigned __int64 TES_GetNavMeshInfoMap(unsigned __int64);
void NavMeshInfoMap_FindNavMeshInfoForCell(unsigned __int64, unsigned __int64);
unsigned __int64 PathingCell_GetWorldSpace(Arg1*);
void NavMeshInfoMap_FindNavMeshInfoForCellKey(unsigned __int64, unsigned __int64, unsigned int);

void Pathing_GetPotentialNavMeshInfoForLocation(void*, Arg1* apArg1)
{
	unsigned __int64 r0 = PathingCell_GetInteriorCell(apArg1);
	if (r0)
	{
	unsigned __int64 r1 = PathingCell_GetInteriorCell(apArg1);
	unsigned __int64 v0 = r1;
	unsigned __int64 r2 = TES_GetNavMeshInfoMap(tes_f);
	NavMeshInfoMap_FindNavMeshInfoForCell(r2, v0);
	return;
	}
	unsigned int v1 = apArg1->u14;
	unsigned __int64 r4 = PathingCell_GetWorldSpace(apArg1);
	unsigned __int64 v2 = r4;
	unsigned __int64 r5 = TES_GetNavMeshInfoMap(tes_f);
	NavMeshInfoMap_FindNavMeshInfoForCellKey(r5, v2, v1);
}
}   // namespace f4m_140768950

// @f4 0x1407689c0
// Pathing::GetPotentialNavMeshInfoForLocation   pathfind.cpp:892
namespace f4m_1407689d0 {
extern void* tes_f;

void* TES_GetNavMeshInfoMap(void*);
void NavMeshInfoMap_FindNavMeshInfoForCell(void*, void*);

void Pathing_GetPotentialNavMeshInfoForLocation_2(void*, void* object)
{
    NavMeshInfoMap_FindNavMeshInfoForCell(TES_GetNavMeshInfoMap(tes_f), object);
}
}   // namespace f4m_1407689d0

// @f4 0x1407689f0
// Pathing::GetPotentialNavMeshInfoForLocation   pathfind.cpp:917
namespace f4m_140768a00 {
extern unsigned __int64 tes_f;
unsigned __int64 TES_GetNavMeshInfoMap(unsigned __int64);
void NavMeshInfoMap_FindNavMeshInfoForCellKey(unsigned __int64, unsigned __int64, unsigned int);

void Pathing_GetPotentialNavMeshInfoForLocation_3(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	unsigned __int64 r0 = TES_GetNavMeshInfoMap(tes_f);
	NavMeshInfoMap_FindNavMeshInfoForCellKey(r0, auiArg1, (unsigned int)auiArg2);
}
}   // namespace f4m_140768a00

// @f4 0x140768a30
// Pathing::GetPotentialNavMeshInfoForLocation   pathfind.cpp:904
namespace f4m_140768a40 {
extern void* tes_f;

void* TES_GetNavMeshInfoMap(void*);
uint32_t TESWorldSpace_GetKeyForWorldCoord(void*);
void NavMeshInfoMap_FindNavMeshInfoForCellKey(void*, void*, uint32_t);

void Pathing_GetPotentialNavMeshInfoForLocation_4(void*, void* object, void* object2)
{
    NavMeshInfoMap_FindNavMeshInfoForCellKey(TES_GetNavMeshInfoMap(tes_f), object, TESWorldSpace_GetKeyForWorldCoord(object2));
}
}   // namespace f4m_140768a40

// @f4 0x140768a80
// Pathing::GetPotentialNavMeshInfoForActorLocation   pathfind.cpp:927
namespace f4m_140768a90 {
extern "C" void* TESObjectREFR_GetWorldSpace(void* self);
extern "C" uint32_t TESWorldSpace_GetKeyForWorldCoord(void* self);
extern "C" void* TES_GetNavMeshInfoMap(void* self);
extern "C" void NavMeshInfoMap_FindNavMeshInfoForCellKey(void* a, void* b, uint32_t c);
extern "C" void NavMeshInfoMap_FindNavMeshInfoForCell(void* a, void* b);
extern "C" void* tes_f;

struct Cls_140768a90 {
    uint8_t unk00[0xb8];
    void* unk_b8;
    uint8_t unk_c0[0x10];
    uint8_t unk_d0;
};

extern "C" void Pathing_GetPotentialNavMeshInfoForActorLocation(void* a, Cls_140768a90* self)
{
    void* rbx = self->unk_b8;
    if (rbx == nullptr) {
        void* world = TESObjectREFR_GetWorldSpace(self);
        uint32_t v = TESWorldSpace_GetKeyForWorldCoord(&self->unk_d0);
        void* mgr = TES_GetNavMeshInfoMap(tes_f);
        NavMeshInfoMap_FindNavMeshInfoForCellKey(mgr, world, v);
        return;
    }
    void* mgr = TES_GetNavMeshInfoMap(tes_f);
    NavMeshInfoMap_FindNavMeshInfoForCell(mgr, rbx);
}
}   // namespace f4m_140768a90

// @f4 0x140768b10
// Pathing::FindClosestPointOnNavmesh   pathfind.cpp:941
namespace f4m_140768b20 {
extern unsigned __int64 DAT_1458ceb18;
void Pathing_FindClosestPointOnNavmesh(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void Pathing_FindClosestPointOnNavmesh_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Pathing_FindClosestPointOnNavmesh(auiArg0, auiArg1, auiArg2, DAT_1458ceb18 + 8, auiArg3);
}
}   // namespace f4m_140768b20

// @f4 0x140768e60
// Pathing::FindClosePoint   pathfind.cpp:104
namespace f4m_140768e70 {
struct Point3 { float x, y, z; };
struct CombatState;
struct WorldSpace;
struct HeightProvider;

struct PositionRecord
{
    uint8_t ownerData[0x10];
    Point3 position;
    uint8_t pathData[0x15c];
    float minimumDistance;
    float maximumDistance;
};

bool Pathing_FindClosePointViaNavMesh(CombatState* state, PositionRecord* const* source, Point3* destination);
float BSRandom_FloatTwoPi();
float cosf(float heading); // Cosine
float sinf(float heading); // Sine
float BSRandom_Float(float minimum, float maximum);
WorldSpace* const* BSPathingLocation_GetCell(const Point3* position);
HeightProvider* PathingCell_GetCell(WorldSpace* world);
bool TESObjectCELL_GetLandHeight(HeightProvider* provider, const Point3* position, float* height);

void Pathing_FindClosePoint(CombatState* state, PositionRecord* const* source, Point3* destination)
{
    if (!Pathing_FindClosePointViaNavMesh(state, source, destination))
    {
        const float heading = BSRandom_FloatTwoPi();
        const float distance = BSRandom_Float((*source)->minimumDistance, (*source)->maximumDistance);
        const float xOffset = cosf(heading) * distance;
        const float yOffset = sinf(heading) * distance;
        const Point3& origin = (*source)->position;
        const float x = xOffset + origin.x;
        const float y = yOffset + origin.y;
        const float z = origin.z;
        destination->x = x;
        destination->z = z;
        destination->y = y;

        HeightProvider* provider = PathingCell_GetCell(*BSPathingLocation_GetCell(&(*source)->position));
        float height;
        if (provider && TESObjectCELL_GetLandHeight(provider, destination, &height))
            destination->z = height;
    }
}
}   // namespace f4m_140768e70

// @f4 0x140769bb0
// Pathing::FindClosestReachableLocation   pathfind.cpp:1816
namespace f4m_140769bc0 {
struct Obj
{
    void** vtable; // +0x0
    long refCount; // +0x8

    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0)
        {
            ((void (*)(Obj*, int))vtable[0])(this, 1);
        }
    }
};

struct Object3
{
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual void find(void*, float, void*);
};

struct StackObj58
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct StackObj78
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct StackObjc8
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct StackObja8
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct BigObj
{
    uint8_t pad0[0x170];
    float m170;
    uint8_t pad174[0x22c];
    float m3a0;
};

struct Frame
{
    unsigned short goalTri; // +0x0
    unsigned short reserved; // +0x2
    unsigned short startTri; // +0x4
    Obj* startMesh; // +0x8
    Obj* goalMesh; // +0x10
    StackObj58 infos; // +0x18
    int req1; // +0x30
    StackObj78 ignoreBadNodes; // +0x38
    int req2; // +0x50
    uint32_t reserved2; // +0x54
    uint8_t retPoint[0x10]; // +0x58
    StackObja8 goalNode; // +0x68
    StackObjc8 startNode; // +0x88
    uint8_t retLoc[0x38]; // +0xa8
    uint8_t storage[0x150]; // +0xe0
    uint8_t search[0x1e0]; // +0x230
};

extern "C" Object3* DAT_145a060e0;
extern "C" void PathingRequest_dtor(void*);
extern "C" void NavMeshSearchMaxCost_ctor(void*, void*, void*, void*);
extern "C" void NavMeshSearchMaxCost_dtor(void*);
extern "C" void NavMeshSearchMaxCost_FindClosestPoint(void*, void*, void*, void*, void*, void*, float);
extern "C" void PathingRequestOptimalLocation_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
extern "C" void BSPathingLocation_ctor_3(void*, void*);
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSPathingLocation_SetLocation(void*, void*);
extern "C" bool BSPathingLocation_GetNavMeshAndTriangle(void*, void*, void*);
extern "C" bool BSPathingLocation_ResolveNavMeshInfo(Obj*);

void* Pathing_FindClosestReachableLocation(void* apThis, void* aStartLocation, void* aGoalLocation, void* afMaxPathingDistance, float apArg5)
{
    Frame f;
    float maxDist;

    if (BSPathingLocation_ResolveNavMeshInfo((Obj*)aGoalLocation))
    {
        f.startMesh = 0;
        if (BSPathingLocation_GetNavMeshAndTriangle(aGoalLocation, &f.startMesh, &f.startTri))
        {
            f.startNode.m0 = f.startMesh;
            f.startNode.m8 = f.startTri;
            if (f.startMesh != 0)
            {
                f.startMesh->Release();
            }

            f.goalNode.m0 = 0;
            f.goalNode.m8 = 0xffff;
            if (BSPathingLocation_ResolveNavMeshInfo((Obj*)afMaxPathingDistance))
            {
                f.goalMesh = 0;
                if (BSPathingLocation_GetNavMeshAndTriangle(afMaxPathingDistance, &f.goalMesh, &f.goalTri))
                {
                    f.goalNode.m0 = f.goalMesh;
                    f.goalNode.m8 = f.goalTri;
                }
                if (f.goalMesh != 0)
                {
                    f.goalMesh->Release();
                }
            }

            PathingRequestOptimalLocation_ctor(f.storage);
            f.infos.m0 = 0;
            f.infos.m8 = 0;
            f.infos.m10 = 0;
            BSTArrayBase_ctor(&f.req1);
            maxDist = ((BigObj*)aGoalLocation)->m3a0;
            DAT_145a060e0->find(aGoalLocation, apArg5, &f.infos);
            f.ignoreBadNodes.m0 = 0;
            f.ignoreBadNodes.m8 = 0;
            f.ignoreBadNodes.m10 = 0;
            BSTArrayBase_ctor(&f.req2);
            NavMeshSearchMaxCost_ctor(f.search, f.storage, &f.infos, &f.ignoreBadNodes);
            NavMeshSearchMaxCost_FindClosestPoint(f.search, f.retPoint, aGoalLocation, &f.startNode, afMaxPathingDistance, &f.goalNode, apArg5);
            BSPathingLocation_ctor_3(f.retLoc, aGoalLocation);
            BSPathingLocation_SetLocation(f.retLoc, f.retPoint);
            BSPathingLocation_ctor_3(aStartLocation, f.retLoc);
            BSPathingLocation_dtor(f.retLoc);
            NavMeshSearchMaxCost_dtor(f.search);
            if (f.ignoreBadNodes.m8 != 0)
            {
                BSScrapArrayAllocator_Deallocate(&f.ignoreBadNodes);
                f.req2 = 0;
            }
            BSTArrayBase_dtor(&f.req2);
            if (f.infos.m8 != 0)
            {
                BSScrapArrayAllocator_Deallocate(&f.infos);
                f.req1 = 0;
            }
            BSTArrayBase_dtor(&f.req1);
            PathingRequest_dtor(f.storage);
        }
        else
        {
            BSPathingLocation_ctor_3(aStartLocation, aGoalLocation);
            if (f.startMesh != 0)
            {
                f.startMesh->Release();
            }
        }
    }
    else
    {
        BSPathingLocation_ctor_3(aStartLocation, aGoalLocation);
    }
    return aStartLocation;
}
}   // namespace f4m_140769bc0

// @f4 0x14076acc0
// Pathing::ComputeTeleportDoorPathLength   pathfind.cpp:407
namespace f4m_14076acd0 {
struct PathSearch;
struct PathActor;
struct PathFilter;

struct Point3
{
    float x, y, z;
};

struct PathArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct PathResult
{
    PathArray nodes;
    PathArray segments;
    Point3 start;
    Point3 end;
    bool complete;
};

void TeleportPath_ctor(PathResult* result);
void TeleportPath_dtor(PathResult* result);
float TeleportPath_ComputeLength(const PathResult* result);
bool Pathing_BuildTeleportDoorPath(PathSearch* search, PathActor* actor, const Point3* destination,
                   PathResult* result, uint32_t options, float range,
                   const PathFilter* filter, uint32_t searchFlags);

float Pathing_ComputeTeleportDoorPathLength(PathSearch* search, PathActor* actor, const Point3* destination,
                   float range, const PathFilter* filter, uint32_t searchFlags)
{
    PathResult path;
    TeleportPath_ctor(&path);
    const bool found = Pathing_BuildTeleportDoorPath(search, actor, destination, &path, 0, range,
                                     filter, searchFlags);
    const float length = found ? TeleportPath_ComputeLength(&path) : FLT_MAX;
    TeleportPath_dtor(&path);
    return length;
}
}   // namespace f4m_14076acd0

// @f4 0x14076ad70
// Pathing::BuildLowStraightLinePath   pathfind.cpp:531
namespace f4m_14076ad80 {
// A point (three floats).
struct AD80Point {
    float x;   // 00
    float y;   // 04
    float z;   // 08
};

// A recorded step (24 bytes): whether it has a start, the start and the end.
struct AD80Step {
    bool hasStart;     // 00
    void* start;       // 08
    void* end;         // 10
};

// The step list: the steps, then the two points of the request.
struct AD80StepList {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase steps;                // 10
    char unk14[0x1C];                  // 14
    AD80Point from;                    // 30
    AD80Point to;                      // 3C
};

void** BSPathingLocation_GetCell(const AD80Point* point);   // the shape held at a point
void* PathingCell_GetWorldSpace(void* shape);               // the shape's start
void* PathingCell_GetInteriorCell(void* shape);               // the shape's end

// src: reasoned name (records a step between two points; the real name is not known yet).
// Fails without a list or a shape at the end point; otherwise appends the shape's start and end as a step and stores
// both points.
bool Pathing_BuildLowStraightLinePath(void* unused, const AD80Point* from, const AD80Point* to, AD80StepList* list)
{
    if (!list || !*BSPathingLocation_GetCell(to)) {
        return false;
    }
    void* shape = *BSPathingLocation_GetCell(to);
    void* start = PathingCell_GetWorldSpace(shape);
    void* end = PathingCell_GetInteriorCell(shape);
    AD80Step step;
    step.hasStart = PathingCell_GetWorldSpace(shape) != NULL;
    step.start = start;
    step.end = end;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
    const uint32_t index = list->steps.AddUninitialized(functor, list->allocator.capacity, sizeof(AD80Step));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<AD80Step*>(list->allocator.data)[index]) AD80Step(step);
    }
    list->from = *from;
    list->to = *to;
    return true;
}
}   // namespace f4m_14076ad80

// @f4 0x14076b7a0
// Pathing::FindTeleportDoorsForLocation   pathfind.cpp:1532
namespace f4m_14076b7b0 {
void* TESWorldSpace_FindTeleportDoorsForLocation(void* obj, void* a, float f, uint64_t e);
void* TESObjectCELL_FindTeleportDoorsForLocation(void* obj, void* a, float f, uint64_t e);

class Obj2 {
public:
    uint8_t pad0[0x1a];
    uint8_t type;
};

class Handler {
public:
    void* Dispatch(Obj2* obj, void* a, float f, uint64_t e);
};

void* Handler::Dispatch(Obj2* obj, void* a, float f, uint64_t e)
{
    if (obj) {
        if (obj->type == 0x4a) {
            return TESWorldSpace_FindTeleportDoorsForLocation(obj, a, f, e);
        }
        return TESObjectCELL_FindTeleportDoorsForLocation(obj, a, f, e);
    }
    return 0;
}
}   // namespace f4m_14076b7b0

// @f4 0x14076b880
// Pathing::GetNavMeshZForLocation   pathfind.cpp:1554
namespace f4m_14076b890 {
struct Localm48;
class Type1_0;

struct Member8_Localm48
{
	char data[0x8];
};

struct Localm48
{
	Type1_0* p0;
	Member8_Localm48 k8;
	char pad10[0x30];
};

class Type1_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void Pathing_GetPathingCell_3(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void BSPathingLocation_ctor_2(void*, unsigned __int64, void*);
unsigned char BSPathing_GetNavMeshZForLocation(unsigned __int64, void*, unsigned __int64);
void BSPathingLocation_dtor(void*);

unsigned char Pathing_GetNavMeshZForLocation(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm48 kLocalm48;
	kLocalm48.p0 = 0;
	Pathing_GetPathingCell_3(auiArg0, auiArg1, auiArg2, auiArg3, &kLocalm48);
	BSPathingLocation_ctor_2(&kLocalm48.k8, auiArg1, &kLocalm48);
	Type1_0* v0 = (Type1_0*)kLocalm48.p0;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	unsigned char r3 = BSPathing_GetNavMeshZForLocation(auiArg0, &kLocalm48.k8, auiArg4);
	unsigned int v1 = (unsigned char)r3;
	BSPathingLocation_dtor(&kLocalm48.k8);
	return (unsigned char)v1;
}
}   // namespace f4m_14076b890

// @f4 0x14076b9f0
// Pathing::FindPotentialNavmeshesForLocation   pathfind.cpp:1338
namespace f4m_14076ba00 {
void FindNavmeshesForLocation(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_2(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_3(void* unk1, float unk2, void* unk3, void* unk4);

// src: RTTI .?AVPathing@@; slots 3, 4 and 10 of its vtable forward their arguments to free helpers with a null last
// argument. Their real names are not known yet.
class Pathing {
public:
    virtual void Pathing_FindPotentialNavmeshesForLocation(void* unk1, float unk2, void* unk3);  // vtable slot 3
    virtual void Pathing_FindPotentialNavmeshesForLocation_2(void* unk1, float unk2, void* unk3);  // vtable slot 4
    virtual void Pathing_FindPotentialNavmeshesForLocation_3(void* unk1, float unk2, void* unk3);  // vtable slot 10
};

// Forwards to the slot 4 helper.
void Pathing::Pathing_FindPotentialNavmeshesForLocation_2(void* unk1, float unk2, void* unk3)
{
    FindNavmeshesForLocation_2(unk1, unk2, unk3, NULL);
}
}   // namespace f4m_14076ba00

// @f4 0x14076ba10
// Pathing::FindPotentialNavmeshesForLocation   pathfind.cpp:1348
namespace f4m_14076ba20 {
void FindNavmeshesForLocation(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_2(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_3(void* unk1, float unk2, void* unk3, void* unk4);

// src: RTTI .?AVPathing@@; slots 3, 4 and 10 of its vtable forward their arguments to free helpers with a null last
// argument. Their real names are not known yet.
class Pathing {
public:
    virtual void Pathing_FindPotentialNavmeshesForLocation(void* unk1, float unk2, void* unk3);  // vtable slot 3
    virtual void Pathing_FindPotentialNavmeshesForLocation_2(void* unk1, float unk2, void* unk3);  // vtable slot 4
    virtual void Pathing_FindPotentialNavmeshesForLocation_3(void* unk1, float unk2, void* unk3);  // vtable slot 10
};

// Forwards to the slot 10 helper.
void Pathing::Pathing_FindPotentialNavmeshesForLocation_3(void* unk1, float unk2, void* unk3)
{
    FindNavmeshesForLocation(unk1, unk2, unk3, NULL);
}
}   // namespace f4m_14076ba20

// @f4 0x14076ba30
// Pathing::FindPotentialNavmeshesForLocation   pathfind.cpp:1358
namespace f4m_14076ba40 {
void FindNavmeshesForLocation(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_2(void* unk1, float unk2, void* unk3, void* unk4);
void FindNavmeshesForLocation_3(void* unk1, float unk2, void* unk3, void* unk4);

// src: RTTI .?AVPathing@@; slots 3, 4 and 10 of its vtable forward their arguments to free helpers with a null last
// argument. Their real names are not known yet.
class Pathing {
public:
    virtual void Pathing_FindPotentialNavmeshesForLocation(void* unk1, float unk2, void* unk3);  // vtable slot 3
    virtual void Pathing_FindPotentialNavmeshesForLocation_2(void* unk1, float unk2, void* unk3);  // vtable slot 4
    virtual void Pathing_FindPotentialNavmeshesForLocation_3(void* unk1, float unk2, void* unk3);  // vtable slot 10
};

// Forwards to the slot 3 helper.
void Pathing::Pathing_FindPotentialNavmeshesForLocation(void* unk1, float unk2, void* unk3)
{
    FindNavmeshesForLocation_3(unk1, unk2, unk3, NULL);
}
}   // namespace f4m_14076ba40

// @f4 0x14076ba50
// Pathing::FindConnectedNavmeshesForLocation   pathfind.cpp:1368
namespace f4m_14076ba60 {
extern float DAT_142c4b1f4;
extern float DAT_142c48d68;

struct PathingLocation
{
    float x;
    float y;
    float z;
    uint32_t unk0C;
    void* navMesh;
};

bool BSPathingLocation_ResolveNavMeshInfo(PathingLocation* location);
void ForEachConnectedNavmeshWithinRadiusRecursive_f(void* navMesh, const NiPoint3* min, const NiPoint3* max, const uint64_t* filter);

class Pathing
{
public:
    void Pathing_FindConnectedNavmeshesForLocation(PathingLocation* location, float radius, uint64_t filter);
};

void Pathing::Pathing_FindConnectedNavmeshesForLocation(PathingLocation* location, float radius, uint64_t filter)
{
    uint64_t search = filter;
    NiPoint3 max;
    NiPoint3 min;
    min.x = location->x - radius;
    min.y = location->y - radius;
    min.z = DAT_142c4b1f4;
    max.x = location->x + radius;
    max.y = location->y + radius;
    max.z = DAT_142c48d68;
    if (BSPathingLocation_ResolveNavMeshInfo(location))
        ForEachConnectedNavmeshWithinRadiusRecursive_f(location->navMesh, &min, &max, &search);
}
}   // namespace f4m_14076ba60

// @f4 0x14076bae0
// Pathing::FindConnectedNavmeshesForLocation   pathfind.cpp:1380
namespace f4m_14076baf0 {
// Pathing_FindConnectedNavmeshesForLocation_2: visits what lies within a square around an area's point: builds the box from the point less and plus
// the radius in x and y (the height bounds are the fixed values in DAT_142c4b1f4 and DAT_142c48d68) and, when
// BSPathingLocation_ResolveNavMeshInfo accepts the area, hands the box and a visitor made from the given context to ForEachConnectedNavmeshWithinRadiusRecursive_2 with the
// area's cells. The first argument is not used. The area, its cells and the visitor are private stand-ins in own words.

struct Point3
{
    float x;
    float y;
    float z;
};

struct CellSet;

struct Area
{
    float x;
    float y;
    uint8_t unknown008[0x8];
    CellSet* cells;
};

struct Visitor
{
    void* context;
};

extern float DAT_142c4b1f4;   // the lowest height of the box
extern float DAT_142c48d68;   // the highest height of the box

bool BSPathingLocation_ResolveNavMeshInfo(Area* area);
void ForEachConnectedNavmeshWithinRadiusRecursive_2(CellSet* cells, const Point3& lower, const Point3& upper, Visitor& visitor);

void Pathing_FindConnectedNavmeshesForLocation_2(void* owner, Area* area, float radius, void* context)
{
    Visitor visitor = { context };
    Point3 lower = { area->x - radius, area->y - radius, DAT_142c4b1f4 };
    Point3 upper = { area->x + radius, area->y + radius, DAT_142c48d68 };
    if (BSPathingLocation_ResolveNavMeshInfo(area))
        ForEachConnectedNavmeshWithinRadiusRecursive_2(area->cells, lower, upper, visitor);
}
}   // namespace f4m_14076baf0

// @f4 0x14076bb70
// Pathing::FindConnectedNavmeshesForLocation   pathfind.cpp:1392
namespace f4m_14076bb80 {
// Pathing_FindConnectedNavmeshesForLocation_3: visits what lies within a square around an area's point: builds the box from the point less and plus
// the radius in x and y (the height bounds are the fixed values in DAT_142c4b1f4 and DAT_142c48d68) and, when
// BSPathingLocation_ResolveNavMeshInfo accepts the area, hands the box and a visitor made from the given context to ForEachConnectedNavmeshWithinRadiusRecursive_3 with the
// area's cells. The first argument is not used. The area, its cells and the visitor are private stand-ins in own words.

struct Point3
{
    float x;
    float y;
    float z;
};

struct CellSet;

struct Area
{
    float x;
    float y;
    uint8_t unknown008[0x8];
    CellSet* cells;
};

struct Visitor
{
    void* context;
};

extern float DAT_142c4b1f4;   // the lowest height of the box
extern float DAT_142c48d68;   // the highest height of the box

bool BSPathingLocation_ResolveNavMeshInfo(Area* area);
void ForEachConnectedNavmeshWithinRadiusRecursive_3(CellSet* cells, const Point3& lower, const Point3& upper, Visitor& visitor);

void Pathing_FindConnectedNavmeshesForLocation_3(void* owner, Area* area, float radius, void* context)
{
    Visitor visitor = { context };
    Point3 lower = { area->x - radius, area->y - radius, DAT_142c4b1f4 };
    Point3 upper = { area->x + radius, area->y + radius, DAT_142c48d68 };
    if (BSPathingLocation_ResolveNavMeshInfo(area))
        ForEachConnectedNavmeshWithinRadiusRecursive_3(area->cells, lower, upper, visitor);
}
}   // namespace f4m_14076bb80

// @f4 0x14076bc00
// Pathing::FindConnectedNavmeshesForLocation   pathfind.cpp:1404
namespace f4m_14076bc10 {
// Pathing_FindConnectedNavmeshesForLocation_4: visits what lies within a square around an area's point: builds the box from the point less and plus
// the radius in x and y (the height bounds are the fixed values in DAT_142c4b1f4 and DAT_142c48d68) and, when
// BSPathingLocation_ResolveNavMeshInfo accepts the area, hands the box and a visitor made from the given context to ForEachConnectedNavmeshWithinRadiusRecursive_4 with the
// area's cells. The first argument is not used. The area, its cells and the visitor are private stand-ins in own words.

struct Point3
{
    float x;
    float y;
    float z;
};

struct CellSet;

struct Area
{
    float x;
    float y;
    uint8_t unknown008[0x8];
    CellSet* cells;
};

struct Visitor
{
    void* context;
};

extern float DAT_142c4b1f4;   // the lowest height of the box
extern float DAT_142c48d68;   // the highest height of the box

bool BSPathingLocation_ResolveNavMeshInfo(Area* area);
void ForEachConnectedNavmeshWithinRadiusRecursive_4(CellSet* cells, const Point3& lower, const Point3& upper, Visitor& visitor);

void Pathing_FindConnectedNavmeshesForLocation_4(void* owner, Area* area, float radius, void* context)
{
    Visitor visitor = { context };
    Point3 lower = { area->x - radius, area->y - radius, DAT_142c4b1f4 };
    Point3 upper = { area->x + radius, area->y + radius, DAT_142c48d68 };
    if (BSPathingLocation_ResolveNavMeshInfo(area))
        ForEachConnectedNavmeshWithinRadiusRecursive_4(area->cells, lower, upper, visitor);
}
}   // namespace f4m_14076bc10

// @f4 0x14076bc90
// Pathing::GetWaterHeight   pathfind.cpp:2453
namespace f4m_14076bca0 {
typedef uint64_t vfunc_t(...);

class NiPoint3;
class PathingCell;
class TESObjectCELL;
class TESWorldSpace;
float Pathing_GetWaterHeight(uint8_t *self,uint8_t *a1);
class PathingCell {
public:
    TESWorldSpace * GetWorldSpace() const;
    TESObjectCELL * GetInteriorCell() const;
};
class TESWorldSpace {
public:
    bool GetWaterHeight(NiPoint3 const &, float &);
};

bool TESObjectCELL_GetWaterHeight(uint8_t *, uint8_t *, float *, uint8_t *);

int PathingCell_GetClassType();

uint8_t * BSPathingLocation_GetCell(uint8_t *);

float Pathing_GetWaterHeight(uint8_t *self,uint8_t *a1)
{
    uint8_t *v1;
    uint8_t *this_00;
    float v2;
    int v3;
    int v4;
    uint8_t *v5;
    uint8_t *this_01;
    uint8_t *this_02;
    float home_18;

    home_18 = -3.402823466e+38f;
    v5 = BSPathingLocation_GetCell(a1);
    this_00 = *(uint8_t **)v5;
    if (this_00 != (uint8_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(this_00 + 8));
        if (this_00 > 0) {
            v3 = (*(int (**)(uint8_t *))(*(int64_t *)this_00 + 8))(this_00);
            v4 = PathingCell_GetClassType();
            if (v3 == v4) {
                this_01 = ((uint8_t *)(((PathingCell *)(this_00))->GetWorldSpace()));
                if (this_01 != (uint8_t *)0x0) {
                    ((TESWorldSpace *)(this_01))->GetWaterHeight(*(NiPoint3 const *)((uint8_t *)a1), *(float *)(&home_18));
                }
                else {
                    this_02 = ((uint8_t *)(((PathingCell *)(this_00))->GetInteriorCell()));
                    if (this_02 != (uint8_t *)0x0) {
                        TESObjectCELL_GetWaterHeight(this_02,(uint8_t *)a1,&home_18, (uint8_t *)0x0);
                    }
                }
            }
        }
    }
    v2 = home_18;
    if (this_00 != (uint8_t *)0x0) {
        v1 = this_00 + 8;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)this_00))(this_00,1);
        }
    }
    return v2;
}
}   // namespace f4m_14076bca0

// @f4 0x14076bd60
// Pathing::FindConnectedNavmeshes   pathfind.cpp:1413
namespace f4m_14076bd70 {
void ForEachConnectedNavmesh_f(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    ForEachConnectedNavmesh_f(arg1, &local, arg2);
}
}   // namespace f4m_14076bd70

// @f4 0x14076bd90
// Pathing::FindConnectedNavmeshes   pathfind.cpp:1422
namespace f4m_14076bda0 {
void ForEachConnectedNavmesh_2(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes_2(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    ForEachConnectedNavmesh_2(arg1, &local, arg2);
}
}   // namespace f4m_14076bda0

// @f4 0x14076bdc0
// Pathing::FindConnectedNavmeshes   pathfind.cpp:1431
namespace f4m_14076bdd0 {
void ForEachConnectedNavmesh_3(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes_3(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    ForEachConnectedNavmesh_3(arg1, &local, arg2);
}
}   // namespace f4m_14076bdd0

// @f4 0x14076bdf0
// Pathing::FindConnectedNavmeshes   pathfind.cpp:1441
namespace f4m_14076be00 {
void ForEachConnectedNavmesh_4(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes_4(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    ForEachConnectedNavmesh_4(arg1, &local, arg2);
}
}   // namespace f4m_14076be00

// @f4 0x14076be20
// Pathing::FindConnectedNavmeshes   pathfind.cpp:1451
namespace f4m_14076be30 {
void ForEachConnectedNavmesh_5(void* arg0, void* arg1, void* arg2);

void Pathing_FindConnectedNavmeshes_5(void* arg0, void* arg1, void* arg2)
{
    void* local = arg2;
    ForEachConnectedNavmesh_5(arg1, &local, arg2);
}
}   // namespace f4m_14076be30

// @f4 0x14076be50
// Pathing::CheckLocationsConnected   pathfind.cpp:1461
namespace f4m_14076be60 {
extern "C" bool BSPathingLocation_ResolveNavMeshInfo(void* object);
extern "C" bool Pathing_CheckNavmeshesConnected(void* owner, void* first, void* second);

// The state object whose first field at +0x10 is used.
// src: reasoned name
struct Tracked {
    char pad0[0x10];
    void* value;  // +0x10
};

// Combines the two tracked values when both are usable.
// src: reasoned name
bool CombineValues(void* owner, Tracked* first, Tracked* second)
{
    if (!BSPathingLocation_ResolveNavMeshInfo(first) || !BSPathingLocation_ResolveNavMeshInfo(second))
        return false;
    return Pathing_CheckNavmeshesConnected(owner, first->value, second->value);
}
}   // namespace f4m_14076be60

// @f4 0x14076bec0
// Pathing::CheckNavmeshesConnected   pathfind.cpp:1508
namespace f4m_14076bed0 {
class ScrapHeap;  // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c49db8[];

// Navmesh link counts  // src: PDB 1.10.155
struct BSNavmeshInfo
{
    char pad0[0x30];
    uint16_t adjacentDynamicMeshCount;  // AdjacentDynamicMeshesA.iSize  // src: PDB 1.10.155
    char pad32[8];
    uint16_t adjacentMeshCount;  // src: PDB 1.10.155
};

// BSTArray<const BSNavmeshInfo*, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct VisitedNavmeshArray
{
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

extern "C" {
// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* apBase);
// BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
void BSScrapArrayAllocator_Deallocate(VisitedNavmeshArray* apArray);
// anonymous namespace::CheckNavmeshesConnectedRecursive  // src: PDB 1.10.155
bool CheckNavmeshesConnectedRecursive_f(const BSNavmeshInfo* apNavmesh1, const BSNavmeshInfo* apNavmesh2, VisitedNavmeshArray* apVisited);
}

// Pathing::CheckNavmeshesConnected  // src: PDB 1.10.155
bool Pathing_CheckNavmeshesConnected(void* aThis, const BSNavmeshInfo* apNavmesh1, const BSNavmeshInfo* apNavmesh2)
{
    if (apNavmesh1 == apNavmesh2)
        return true;

    unsigned short n1 = apNavmesh1->adjacentMeshCount + apNavmesh1->adjacentDynamicMeshCount;
    unsigned short n2 = apNavmesh2->adjacentMeshCount + apNavmesh2->adjacentDynamicMeshCount;
    if (n1 == 0 || n2 == 0)
        return false;

    VisitedNavmeshArray visited;
    visited.allocator.pScrapHeap = nullptr;
    visited.allocator.pBuffer = nullptr;
    visited.allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&visited.base);

    ScrapAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &visited.allocator;
    BSTArrayBase_InitialReserve(&visited.base, &functor, 0x20u, 8u);

    bool connected = CheckNavmeshesConnectedRecursive_f(apNavmesh1, apNavmesh2, &visited);

    if (visited.allocator.pBuffer != nullptr)
    {
        BSScrapArrayAllocator_Deallocate(&visited);
        visited.base.size = 0;
    }
    BSTArrayBase_dtor(&visited.base);
    return connected;
}
}   // namespace f4m_14076bed0

// @f4 0x14076bfb0
// Pathing::GetExteriorCellWidth   pathfind.cpp:1875
namespace f4m_14076bfc0 {
extern float CELL_WIDTH_FLOAT;

float Pathing_GetExteriorCellWidth()
{
    return CELL_WIDTH_FLOAT;
}
}   // namespace f4m_14076bfc0

// @f4 0x14076c060
// Pathing::GetPathingCell   pathfind.cpp:1974
namespace f4m_14076c070 {
// Pathing_GetPathingCell: 186 bytes.
// Real name (PC_PDB_2019): Pathing::GetPathingCell
// Declaration: bool Pathing::GetPathingCell(TESObjectREFR const* apRef, BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>& aspRetCell)
// Decorated: ?GetPathingCell@Pathing@@QEAA_NPEBVTESObjectREFR@@AEAV?$BSTSmartPointer@VBSPathingCell@@UBSTSmartPointerIntrusiveRefCount@@@@@Z
// Locals: newCellInfo
// Original source file: Shared/Pathfinding/Pathing/Pathfind.cpp
// Tag it: // src: PC_PDB_2019 0x14076c070   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14076c070` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x14076c070 (names, layouts and the callee names below)
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

class TESWorldSpace
{
public:
    static int GetKeyForWorldCoord(const NiPoint3& arPos) throw();

    char pad0[0x14];
    uint32_t formID;
};

class TESObjectCELL
{
public:
    char pad0[0x14];
    uint32_t formID;
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace() throw();

    char pad0[0xb8];
    TESObjectCELL* parentCell;
    char pad1[0xd0 - 0xc0];
    NiPoint3 kPosition;
};

class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pObject;
};

struct PathingCellInfo
{
    PathingCellInfo() : uiWorldSpaceID(0), iCellKey(0) {}

    uint32_t uiWorldSpaceID;
    int iCellKey;
};

class Pathing
{
public:
    bool GetPathingCell(const PathingCellInfo& arInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
    bool GetPathingCell(const TESObjectREFR* apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
};

bool Pathing::GetPathingCell(const TESObjectREFR* apRef, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    MemoryContextScope kScope(0x47);
    PathingCellInfo kInfo;
    uint32_t uiWorldSpaceID = 0;
    if (const_cast<TESObjectREFR*>(apRef)->GetWorldspace())
        uiWorldSpaceID = const_cast<TESObjectREFR*>(apRef)->GetWorldspace()->formID;
    kInfo.uiWorldSpaceID = uiWorldSpaceID;
    bool bResult = false;
    if (uiWorldSpaceID) {
        kInfo.iCellKey = TESWorldSpace::GetKeyForWorldCoord(const_cast<TESObjectREFR*>(apRef)->kPosition);
        bResult = GetPathingCell(kInfo, aspRetCell);
    } else if (const_cast<TESObjectREFR*>(apRef)->parentCell) {
        kInfo.iCellKey = const_cast<TESObjectREFR*>(apRef)->parentCell->formID;
        bResult = GetPathingCell(kInfo, aspRetCell);
    }
    return bResult;
}
}   // namespace f4m_14076c070

// @f4 0x14076c120
// Pathing::GetPathingCell   pathfind.cpp:2008
namespace f4m_14076c130 {
// src: PC_PDB_2019 0x14076c130 (Pathing::GetPathingCell, Shared/Pathfinding/Pathing/Pathfind.cpp)

extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
	MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

class TESWorldSpace
{
public:
	uint8_t pad00[0x14];
	uint32_t iFormID;   // 14
};

class TESObjectCELL
{
public:
	enum
	{
		CF_INTERIOR = 1,
	};

	bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
	TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
	uint32_t GetWorldSpaceID() const
	{
		uint32_t iID = 0;
		if (GetWorldSpace())
			iID = GetWorldSpace()->iFormID;
		return iID;
	}
	void GetDataXandY(int& aiX, int& aiY) const throw();

	uint8_t pad00[0x14];
	uint32_t iFormID;              // 14
	uint8_t pad18[0x40 - 0x18];
	uint16_t sCellFlags;           // 40
	uint8_t pad42[0xC8 - 0x42];
	TESWorldSpace* pWorldSpace;    // C8
};

class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// The key of a loaded pathing cell: the worldspace (0 for interiors) and either the packed grid coordinates or the
// interior cell's form ID.
struct PathingCellInfo
{
	uint32_t iWorldSpaceID;
	uint32_t iCellKey;
};

class Pathing
{
public:
	bool GetPathingCell(const PathingCellInfo& arInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) throw();
	bool GetPathingCell(TESObjectCELL* apCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

bool Pathing::GetPathingCell(TESObjectCELL* apCell, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
	MemoryContextScope kScope(0x47);
	if (apCell)
	{
		PathingCellInfo kInfo = { 0, 0 };
		kInfo.iWorldSpaceID = apCell->GetWorldSpaceID();
		if (kInfo.iWorldSpaceID)
		{
			int iX;
			int iY;
			apCell->GetDataXandY(iX, iY);
			kInfo.iCellKey = ((int16_t)iX << 16) | (uint16_t)iY;
		}
		else
		{
			kInfo.iCellKey = apCell->iFormID;
		}
		return GetPathingCell(kInfo, aspRetCell);
	}
	return false;
}
}   // namespace f4m_14076c130

// @f4 0x14076c210
// Pathing::GetPathingCell   pathfind.cpp:2036
namespace f4m_14076c220 {
struct Local18;
struct Arg2;

struct Local18
{
	unsigned int u0;
	unsigned int u4;
};

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
};

extern __declspec(thread) unsigned int etMemContextS;
unsigned int TESWorldSpace_GetKeyForWorldCoord(unsigned __int64);
void Pathing_GetPathingCell_4(unsigned __int64, void*, unsigned __int64);

void Pathing_GetPathingCell_6(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	Local18 kLocal18;
	kLocal18.u4 = 0;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x47;
	kLocal18.u0 = apArg2->u14;
	unsigned int r0 = TESWorldSpace_GetKeyForWorldCoord(auiArg1);
	kLocal18.u4 = (unsigned int)r0;
	Pathing_GetPathingCell_4(auiArg0, &kLocal18, auiArg3);
	etMemContextS = v0;
}
}   // namespace f4m_14076c220

// @f4 0x14076c2a0
// Pathing::GetPathingCell   pathfind.cpp:2054
namespace f4m_14076c2b0 {
// addr: 0x14076c2b0
// src: reasoned; PC_PDB_2019 0x14076c2b0 (Pathing::GetPathingCell)

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

class NiPoint3_14076c2b0 { public: float x, y, z; };

struct BSTSmartPointerIntrusiveRefCount_14076c2b0;
class BSPathingCell_14076c2b0;
template <class T, class P> class BSTSmartPointer_14076c2b0 { public: T* pPtr; };

struct PathingCellInfo_14076c2b0
{
    uint32_t worldID;
    int cellKey;
};

class TESForm_14076c2b0
{
public:
    virtual void v0();
    char pad08[0xc];
    uint32_t formID;            // 0x14
};

class TESWorldSpace_14076c2b0 : public TESForm_14076c2b0
{
public:
    static int TESWorldSpace_GetKeyForWorldCoord(const NiPoint3_14076c2b0& arLocation) throw();
};

class TESObjectCELL_14076c2b0 : public TESForm_14076c2b0
{
public:
    void TESObjectCELL_GetDataXandY(int& x, int& y) const throw();

    char pad18[0x28];
    uint16_t sCellFlags;        // 0x40
    char pad42[0x86];
    TESWorldSpace_14076c2b0* pWorldSpace; // 0xc8
};

class Pathing_14076c2b0
{
public:
    bool Pathing_GetPathingCell_3(const NiPoint3_14076c2b0& arLocation, TESObjectCELL_14076c2b0* apCell, TESWorldSpace_14076c2b0* apWorldSpace, BSTSmartPointer_14076c2b0<BSPathingCell_14076c2b0, BSTSmartPointerIntrusiveRefCount_14076c2b0>& aspRetCell) throw();
    bool Pathing_GetPathingCell_4(const PathingCellInfo_14076c2b0& info, BSTSmartPointer_14076c2b0<BSPathingCell_14076c2b0, BSTSmartPointerIntrusiveRefCount_14076c2b0>& aspRetCell) throw();
};

struct Scope_14076c2b0
{
    uint32_t saved;
    Scope_14076c2b0(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~Scope_14076c2b0() throw() { etMemContextS = saved; }
};

// Pathing::GetPathingCell(arLocation, apCell, apWorldSpace, aspRetCell)
bool Pathing_14076c2b0::Pathing_GetPathingCell_3(const NiPoint3_14076c2b0& arLocation, TESObjectCELL_14076c2b0* apCell, TESWorldSpace_14076c2b0* apWorldSpace, BSTSmartPointer_14076c2b0<BSPathingCell_14076c2b0, BSTSmartPointerIntrusiveRefCount_14076c2b0>& aspRetCell)
{
    Scope_14076c2b0 scope(0x47);
    PathingCellInfo_14076c2b0 newCellInfo = {0};
    bool valid = true;
    uint32_t worldID = newCellInfo.worldID;
    if (apWorldSpace)
        worldID = apWorldSpace->formID;
    if (worldID)
    {
        newCellInfo.worldID = worldID;
        newCellInfo.cellKey = TESWorldSpace_14076c2b0::TESWorldSpace_GetKeyForWorldCoord(arLocation);
    }
    else
    {
        valid = apCell != 0;
        if (valid)
        {
            if (!(apCell->sCellFlags & 1) && apCell->pWorldSpace)
            {
                int icellx, icelly;
                newCellInfo.worldID = apCell->pWorldSpace->formID;
                apCell->TESObjectCELL_GetDataXandY(icellx, icelly);
                newCellInfo.cellKey = ((int)(short)icellx << 16) | (uint16_t)icelly;
            }
            else
                newCellInfo.cellKey = apCell->formID;
        }
    }
    return valid && Pathing_GetPathingCell_4(newCellInfo, aspRetCell);
}
}   // namespace f4m_14076c2b0

// @f4 0x14076c770
// Pathing::MakePathingSpace   pathfind.cpp:2215
namespace f4m_14076c780 {
// A game form, as far as this lookup needs it.
struct Form {
    void* vtable;
    void* sourceFile;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

// An object with an intrusive reference count and a virtual release.
struct RefCountedObject {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Release(uint32_t freeMemory);

    uint32_t refCount;
};

// A counted pointer that releases what it used to hold when it is reassigned.
struct RefCountedPtr {
    RefCountedObject* object;
};

Form* TESForm_GetFormByNumericID(uint32_t formId);
void MemoryManager_UpdateInitState(void* lock, int* state);
void* MemoryManager_Allocate(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
RefCountedObject* PathingSpace_ctor(void* owner, void* first, void* second);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Looks the form up, splits it into the two roles by type and stores the result.
void Pathing_MakePathingSpace(void* unused, uint32_t formId, RefCountedPtr* target)
{
    Form* secondary = 0;
    Form* primary = 0;
    Form* form = TESForm_GetFormByNumericID(formId);
    if (form->type == 0x3f)
        primary = form;
    else
        secondary = form;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* owner = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, 0);
    RefCountedObject* created = owner ? PathingSpace_ctor(owner, secondary, primary) : 0;

    RefCountedObject* previous = target->object;
    if (created != previous)
    {
        if (created)
            _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));
        target->object = created;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_14076c780

// @f4 0x14076c830
// Pathing::GetCell   pathfind.cpp:1916
namespace f4m_14076c840 {
extern void* PathingCell_GetCell(void* reference);

// src: REASONED resolves the referenced form when present.
void* ResolveOptionalFormReferenceAt0(const void*, void* const* fields) {
    if (fields[0]) {
        return PathingCell_GetCell(fields[0]);
    }
    return nullptr;
}
}   // namespace f4m_14076c840

// @f4 0x14076c850
// Pathing::GetWorldSpace   pathfind.cpp:1926
namespace f4m_14076c860 {
extern void* PathingCell_GetWorldSpace(void* reference);

// src: REASONED resolves the referenced form when present.
void* ResolveOptionalTaggedFormReferenceAt0(const void*, void* const* fields) {
    if (fields[0]) {
        return PathingCell_GetWorldSpace(fields[0]);
    }
    return nullptr;
}
}   // namespace f4m_14076c860

// @f4 0x14076c870
// Pathing::MakePathingDoor   pathfind.cpp:2245
namespace f4m_14076c880 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct CreatedObject;
CreatedObject* PathingDoor_ctor(void* memory, uint32_t id);

struct CreationSource {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t id;
};

// Creates a 0x78-byte object for source's id; null when out of memory.
CreatedObject* Pathing_MakePathingDoor(void* unused, const CreationSource* source) {
    void* memory = GetMemoryManager().Allocate(0x78, 0, false);
    if (memory) {
        return PathingDoor_ctor(memory, source->id);
    }
    return 0;
}
}   // namespace f4m_14076c880

// @f4 0x14076c8d0
// Pathing::MakePathingDoor   pathfind.cpp:2255
namespace f4m_14076c8e0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void PathingDoor_ctor(void* self, uint32_t flags);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void Pathing_MakePathingDoor_2(void* self, uint32_t flags)
{
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* p = MemoryManager_Allocate(&DAT_1438cc980, 0x78, 0, 0);
    if (p != nullptr) {
        PathingDoor_ctor(p, flags);
    }
}
}   // namespace f4m_14076c8e0

// @f4 0x14076c930
// Pathing::GetFormByNumericID   pathfind.cpp:2265
namespace f4m_14076c940 {
struct Form;

Form* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form up by id on behalf of its owner.
Form* Pathing_GetFormByNumericID(void* owner, uint32_t formID)
{
    return TESForm_GetFormByNumericID(formID);
}
}   // namespace f4m_14076c940

// @f4 0x14076c940
// Pathing::GetPathingDoorFromCollision   pathfind.cpp:2302
namespace f4m_14076c950 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    uint8_t notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class NiPoint3A {
    __m128 value;
public:
    const NiPoint3A& operator=(const NiPoint3A& rhs) {
        value = rhs.value;
        return *this;
    }
};

class TESBoundObject : public TESForm {};
class TESObjectDOOR : public TESBoundObject {
public:
    enum { kFormType = 0x20 };
};

template <class T> T* FormCast(TESForm* form)
{
    return form && form->formType == T::kFormType ? static_cast<T*>(form) : 0;
}
class TESObjectCELL;
class NiAVObject;
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

// The base offsets are present in RTTI. The reference constructor at
// 0x1403eb590 initializes the event source before pParentCell and data.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* object);
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct BSIntrusiveRefCounted {
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* p) { _InterlockedIncrement(&p->refCount); }
    template <class T> static void Release(T* p) {
        if (_InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
public:
    BSTSmartPointer& operator=(T* next) {
        T* previous = pPtr;
        if (next != previous) {
            if (next)
                Policy::Acquire(next);
            pPtr = next;
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};
class PathingDoor : public BSPathingDoor {};
class Pathing {
public:
    PathingDoor* MakePathingDoor(TESObjectREFR* reference);
    virtual bool GetPathingDoorFromCollision(NiAVObject* object, BSTSmartPointer<BSPathingDoor>& door);
};

// src: PC_PDB_2019 0x14076c950
bool Pathing::GetPathingDoorFromCollision(NiAVObject* object, BSTSmartPointer<BSPathingDoor>& door)
{
    bool found = false;
    TESObjectREFR* reference = TESObjectREFR::FindReferenceFor3D(object);
    TESBoundObject* base = reference ? reference->GetObjectReference() : 0;
    if (FormCast<TESObjectDOOR>(base)) {
        door = MakePathingDoor(reference);
        found = true;
    }
    return found;
}
}   // namespace f4m_14076c950

// @f4 0x14076ca40
// Pathing::FindClosestLocationForSphere   pathfind.cpp:2343
namespace f4m_14076ca50 {
// The search object built on the stack.  src: RTTI (NavMeshSearchFitSphere)
struct NavMeshSearchFitSphere {
    uint8_t m_auData[0x1b0];
};

// Constructs the search object.  src: traced callee
extern "C" void NavMeshSearchFitSphere_ctor(NavMeshSearchFitSphere* pSelf);
// Runs the search with the caller's parameters.  src: traced callee
extern "C" bool NavMeshSearchFitSphere_FindClosestLocationForSphere(NavMeshSearchFitSphere* pSelf, void* pArg,
                              float f3, float f4, uint64_t ui5, uint64_t ui6,
                              uint8_t uc7, uint8_t uc8);
// Destroys the search object.  src: traced callee
extern "C" void NavMeshSearchFitSphere_dtor(NavMeshSearchFitSphere* pSelf);

// Builds the search object, runs it and destroys it.
// src: RTTI (NavMeshSearchFitSphere)
bool Pathing_FindClosestLocationForSphere(void* a1, void* pArg, float f3, float f4, uint64_t ui5,
                   uint64_t ui6, uint8_t uc7, uint8_t uc8)
{
    NavMeshSearchFitSphere search;
    NavMeshSearchFitSphere_ctor(&search);
    bool result = NavMeshSearchFitSphere_FindClosestLocationForSphere(&search, pArg, f3, f4, ui5, ui6, uc7, uc8);
    NavMeshSearchFitSphere_dtor(&search);
    return result;
}
}   // namespace f4m_14076ca50

// @f4 0x14076cae0
// Pathing::AddAvoidNodesForActorFunctor::AddAvoidNodesForActorFunctor   pathfind.cpp:2501
namespace f4m_14076caf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    uint8_t paddc[0x4c];
    unsigned char m128; // +0x128
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    float m20; // +0x20
    float m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual float vf11(void*, Object*);
};


void* Pathing_AddAvoidNodesForActorFunctor_ctor(Object2* apArg1, void* apArg2, Object* apArg3, float apArg4)
{
    apArg1->m0 = apArg3->md0;
    apArg1->m4 = apArg3->md4;
    apArg1->m8 = apArg3->md8;
    (&apArg1->m10)[0] = apArg2;
    apArg1->m18 = apArg3;
    Object3* sub = (Object3*)&apArg3->m128;
    float result = sub->vf11(apArg2, apArg3);
    apArg1->m24 = apArg4;
    apArg1->m20 = result;
    return apArg1;
}
}   // namespace f4m_14076caf0

// @f4 0x14076ced0
// `anonymous namespace'::CheckNavmeshesConnectedRecursive   pathfind.cpp:1478
namespace f4m_14076cee0 {
class BSNavmesh;
class BSPathingDoor;
class BSCompressedNavmeshBounds;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arA, const T& arB) const
    {
        if (arA > arB)
        {
            return 1;
        }
        if (arB <= arA)
        {
            return 0;
        }
        return -1;
    }
};

template <class T, class TFunctor, class TAllocator>
inline bool FindSorted(const BSTArray<T, TAllocator>& arArray, const T& arValue, unsigned int& auiIndex, const TFunctor& arFunctor)
{
    int iFoundIndex = -1;
    bool bFound = false;
    unsigned int uiSize = arArray.size;
    if (uiSize == 0)
    {
        iFoundIndex = 0;
    }
    else
    {
        int iLo = 0;
        int iHi = static_cast<int>(uiSize) - 1;
        while (iLo <= iHi && iFoundIndex == -1)
        {
            int iMid = iLo + ((iHi - iLo) >> 1);
            const T* pItems = static_cast<const T*>(arArray.data);
            int iCmp = arFunctor(arValue, pItems[static_cast<unsigned int>(iMid)]);
            if (iCmp > 0)
            {
                iLo = iMid + 1;
            }
            else if (iCmp == 0)
            {
                iFoundIndex = iMid;
                bFound = true;
            }
            else
            {
                iHi = iMid - 1;
            }
        }
        if (iFoundIndex == -1)
        {
            iFoundIndex = iLo;
        }
    }
    auiIndex = static_cast<unsigned int>(iFoundIndex);
    return bFound;
}

template <class T, class TAllocator>
inline unsigned int SortedFind(const BSTArray<T, TAllocator>& arArray, const T& arValue)
{
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    return FindSorted(arArray, arValue, uiIndex, ArrayQuickSortFunctor<T>()) ? uiIndex : static_cast<unsigned int>(-1);
}

class BSNavmeshInfo;

unsigned int SortedInsert_f(BSScrapArray<const BSNavmeshInfo*>& arArray, const BSNavmeshInfo* const& arValue)
{
    unsigned int uiIndex = static_cast<unsigned int>(-1);
    if (!FindSorted(arArray, arValue, uiIndex, ArrayQuickSortFunctor<const BSNavmeshInfo*>()) &&
        uiIndex != static_cast<unsigned int>(-1))
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(&arArray);
        if (arArray.InsertUninitialized(kFunctor, arArray.data, uiIndex, 1, sizeof(const BSNavmeshInfo*)))
        {
            static_cast<const BSNavmeshInfo**>(arArray.data)[uiIndex] = arValue;
        }
    }
    return uiIndex;
}

class BSNavmeshInfo
{
public:
    unsigned short QAdjacentMeshCount() const
    {
        return static_cast<unsigned short>(usAdjacentMeshCount + AdjacentDynamicMeshesA.size);
    }

    unsigned int QAdjacentMesh(unsigned short ausIndex) const
    {
        unsigned int uiMeshID = 0;
        if (ausIndex < usAdjacentMeshCount)
        {
            if (pAdjacentMeshesA)
            {
                uiMeshID = pAdjacentMeshesA[ausIndex];
            }
        }
        else
        {
            unsigned short usDynamicIndex = static_cast<unsigned short>(ausIndex - usAdjacentMeshCount);
            if (usDynamicIndex < AdjacentDynamicMeshesA.size)
            {
                uiMeshID = static_cast<const unsigned int*>(AdjacentDynamicMeshesA.data)[usDynamicIndex];
            }
        }
        return uiMeshID;
    }

    bool HasNavMesh() const { return pNavMesh != 0; }

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

class BSNavmeshInfoMap
{
public:
    class IVisitor;
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int) = 0;
    virtual BSNavmeshInfo* GetNavmeshInfo(unsigned int auiNavMeshID) = 0;
    virtual void GetAllNavMeshInfo(BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*) = 0;
    virtual void BuildListOfConnectedInfos(const BSNavmeshInfo*, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*) = 0;
    virtual void ForEach(IVisitor&) = 0;
};

extern BSNavmeshInfoMap* DAT_145a05f90;

namespace
{
    // src: PC_PDB_2019 0x14076cee0
    bool CheckNavmeshesConnectedRecursive(const BSNavmeshInfo* apNavmesh1, const BSNavmeshInfo* apNavmesh2,
                                          BSScrapArray<const BSNavmeshInfo*>& arVisitedNavmeshArray)
    {
        bool bConnected = false;
        SortedInsert_f(arVisitedNavmeshArray, apNavmesh1);
        for (unsigned short usIndex = 0; usIndex < apNavmesh1->QAdjacentMeshCount() && !bConnected; ++usIndex)
        {
            bConnected = (apNavmesh1->QAdjacentMesh(usIndex) == apNavmesh2->NavMeshID);
        }
        if (!bConnected)
        {
            for (unsigned short usIndex = 0; usIndex < apNavmesh1->QAdjacentMeshCount() && !bConnected; ++usIndex)
            {
                BSNavmeshInfoMap* pNavmeshInfoMap = DAT_145a05f90;
                const BSNavmeshInfo* pAdjacentInfo = pNavmeshInfoMap->GetNavmeshInfo(apNavmesh1->QAdjacentMesh(usIndex));
                if (pAdjacentInfo && pAdjacentInfo->HasNavMesh() &&
                    SortedFind(arVisitedNavmeshArray, pAdjacentInfo) == static_cast<unsigned int>(-1))
                {
                    bConnected = CheckNavmeshesConnectedRecursive(pAdjacentInfo, apNavmesh2, arVisitedNavmeshArray);
                }
            }
        }
        return bConnected;
    }
}
}   // namespace f4m_14076cee0

// @f4 0x14076d0d0
// `anonymous namespace'::FindMatchingOrOldestCell   pathfind.cpp:2123
namespace f4m_14076d0e0 {
struct Key_14076d0e0 {
    uint32_t unk00;
    uint32_t unk04;
};

struct Entry_14076d0e0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls_14076d0e0 {
    uint8_t* data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" void FindMatchingOrOldestCell_f(Cls_14076d0e0* self, Key_14076d0e0* key, uint32_t* outMatch, uint32_t* outNearest)
{
    *outNearest = 0xFFFFFFFFU;
    *outMatch = 0xFFFFFFFFU;
    uint32_t count = self->count;
    uint64_t best = 0xFFFFFFFFFFFFFFFFULL;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (*outMatch != 0xFFFFFFFFU) {
                break;
            }
            uint8_t* data = self->data;
            Entry_14076d0e0* entry = *reinterpret_cast<Entry_14076d0e0**>(data + offset + 8);
            if (entry->unk10 == key->unk00 && entry->unk14 == key->unk04) {
                *outMatch = i;
                *outNearest = 0xFFFFFFFFU;
            } else {
                uint64_t v = *reinterpret_cast<uint64_t*>(data + offset);
                if (v < best) {
                    best = v;
                    *outNearest = i;
                }
            }
            ++i;
            offset += 0x10;
        } while (i < count);
    }
}
}   // namespace f4m_14076d0e0

// @f4 0x14076d180
// <lambda_0d8004acfe01136f8aa426e8e4cd0173>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14076d190 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0d8004ac_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14076d190

// @f4 0x14076d200
// <lambda_bdd412e92919fa267869616890aeddbd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14076d210 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_bdd412e9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14076d210

// @f4 0x14076d2b0
// <lambda_e0e69d45e7804712a066d481a568d39b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14076d2c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14076d2c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14076d2c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14076d2c0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry14076d2c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_e0e69d45_op_call(void* context, Entry14076d2c0** item)
{
    EntryManager14076d2c0* manager = DAT_1438ccfd0;
    Entry14076d2c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14076d2c0

// @f4 0x14076d300
// <lambda_e0e69d45e7804712a066d481a568d39b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14076d310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e0e69d45(ManagedObject* const& object)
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
}   // namespace f4m_14076d310

// @f4 0x14076d380
// <lambda_e637cd72bfaa9c4ba1b31407816632c7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14076d390 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e637cd72_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14076d390

// @f4 0x14076d3a0
// <lambda_e637cd72bfaa9c4ba1b31407816632c7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14076d3b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_e637cd72(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14076d3b0

// @f4 0x14076d510
// BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>::operator=<PathingCell>   bstsmartpointer.h:224
namespace f4m_14076d520 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_14076d520

// @f4 0x14076d560
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::Add<NiPoint3 const &,float,float>   bstarray.inl:653
namespace f4m_14076d570 {
// addr: 0x14076d570
// src: PC_PDB_2019 0x14076d570
// src: public symbol BSTArray Add of a pathing avoid node from a point and two floats

struct NiPoint3_14076d570
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

struct BSPathingAvoidNode_14076d570
{
    NiPoint3_14076d570 position;  // 0x00
    float unk0c;                  // 0x0c
    float unk10;                  // 0x10
    float unk14;                  // 0x14
    float f18;                    // 0x18
    float f1c;                    // 0x1c
    uint32_t unk20;               // 0x20
};

struct AvoidNodeArray_14076d570 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

unsigned int BSTArray_Add(AvoidNodeArray_14076d570* arr, NiPoint3_14076d570 const& aP0, float aP1, float aP2)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, capacity, sizeof(BSPathingAvoidNode_14076d570));
    if (index != 0xffffffff)
    {
        BSPathingAvoidNode_14076d570* element = (BSPathingAvoidNode_14076d570*)arr->data + index;
        if (element)
        {
            NiPoint3_14076d570& pos = element->position;
            pos.x = aP0.x;
            pos.y = aP0.y;
            pos.z = aP0.z;
            element->unk20 = 0;
            element->f18 = aP1;
            element->f1c = aP2;
        }
    }
    return index;
}
}   // namespace f4m_14076d570

// @f4 0x14076d600
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::Add<BSNavmeshInfo *>   bstarray.inl:629
namespace f4m_14076d610 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_Add_2(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_14076d610

// @f4 0x14076d660
// BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator>::Add<BSNavmeshInfo *>   bstarray.inl:629
namespace f4m_14076d670 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_14076d670

// @f4 0x14076d6c0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount> >   bstarray.inl:629
namespace f4m_14076d6d0 {
struct Object_14076d6d0;
struct Object2_14076d6d0;
struct Object3_14076d6d0;
struct Object4_14076d6d0;
struct Object5_14076d6d0;

struct Object_14076d6d0
{
    void* mHeap;
    void* m0; 
    int m8; 
    uint8_t padc[0x4]; 
    unsigned char m10; 
};

struct Object2_14076d6d0
{
    Object3_14076d6d0* m0; 
};

struct Object3_14076d6d0
{
    virtual void* unk0(int);
    uint8_t pad8[0x20]; 
    unsigned char m28; 
    uint8_t pad29[0x7]; 
    int m30; 
};

struct Object4_14076d6d0
{
    void* m0; 
};

struct Object5_14076d6d0
{
    virtual void* unk0(int);
};

struct StackObj20_14076d6d0
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x10]; 
    Object5_14076d6d0* m20; 
};

extern unsigned char DAT_142c49db8[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

// BSTArray_Add_4: BSTArray<BSTSmartPointer<BSNavmesh>, BSScrapArrayAllocator>::Add<BSTSmartPointer<NavMesh>> (the
// scrap-array twin of 0x14076d7b0).
int BSTArray_Add_4(Object_14076d6d0* apArg1, Object2_14076d6d0* apArg2)
{
    void* functor[2];
    StackObj20_14076d6d0* tmp = (StackObj20_14076d6d0*)functor;
    int value;
    unsigned int result;
    Object3_14076d6d0* value4;
    void* value3;
    Object3_14076d6d0* value7;
    Object4_14076d6d0* sub;
    void* result2;
    Object3_14076d6d0* value9;
    void* result3;
    value = apArg1->m8;
    tmp->m8 = apArg1;
    tmp->m0 = DAT_142c49db8;
    result = BSTArrayBase_AddUninitialized(&apArg1->m10, tmp, value, 8);
    if (result != -1)
    {
        tmp->m20 = (Object5_14076d6d0*)apArg2->m0;
        value4 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            value3 = apArg2->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m30);
            value4 = (Object3_14076d6d0*)tmp->m20;
        }
        value7 = value4;
        void** base = (void**)apArg1->m0;
        uintptr_t slotAddr = (uintptr_t)(base + result);
        if (slotAddr != 0)
        {
            void* value5;
            if (value4 != 0)
                value5 = &value4->m28;
            else
                value5 = 0;
            sub = (Object4_14076d6d0*)slotAddr;
            sub->m0 = value5;
            if (value4 == 0)
                goto L_a5;
            _InterlockedIncrement((long*)&value4->m30);
            value7 = (Object3_14076d6d0*)tmp->m20;
        }
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m30);
            if (count0 == 0)
                result2 = tmp->m20->unk0(1);
        }
    }
L_a5:
    if (apArg2->m0 != 0)
    {
        value9 = apArg2->m0;
        long count1 = _InterlockedDecrement((long*)&apArg2->m0->m30);
        if (count1 == 0)
        {
            result3 = value9->unk0(1);
        }
    }
    return result;
}
}   // namespace f4m_14076d6d0

// @f4 0x14076d7a0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount> >   bstarray.inl:629
namespace f4m_14076d7b0 {
struct Object_14076d7b0;
struct Object2_14076d7b0;
struct Object3_14076d7b0;
struct Object4_14076d7b0;
struct Object5_14076d7b0;

struct Object_14076d7b0
{
    void* m0; 
    int m8; 
    uint8_t padc[0x4]; 
    unsigned char m10; 
};

struct Object2_14076d7b0
{
    Object3_14076d7b0* m0; 
};

struct Object3_14076d7b0
{
    virtual void* unk0(int);
    uint8_t pad8[0x20]; 
    unsigned char m28; 
    uint8_t pad29[0x7]; 
    int m30; 
};

struct Object4_14076d7b0
{
    void* m0; 
};

struct Object5_14076d7b0
{
    virtual void* unk0(int);
};

struct StackObj20_14076d7b0
{
    void* m0; 
    void* m8; 
    uint8_t pad10[0x10]; 
    Object5_14076d7b0* m20; 
};

extern unsigned char DAT_142c4a948[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_5(Object_14076d7b0* apArg1, Object2_14076d7b0* apArg2)
{
    void* functor[2];
    StackObj20_14076d7b0* tmp = (StackObj20_14076d7b0*)functor;
    int value;
    unsigned int result;
    Object3_14076d7b0* value4;
    void* value3;
    Object3_14076d7b0* value7;
    Object4_14076d7b0* sub;
    void* result2;
    Object3_14076d7b0* value9;
    void* result3;
    value = apArg1->m8;
    tmp->m8 = apArg1;
    tmp->m0 = DAT_142c4a948;
    result = BSTArrayBase_AddUninitialized(&apArg1->m10, tmp, value, 8);
    if (result != -1)
    {
        tmp->m20 = (Object5_14076d7b0*)apArg2->m0;
        value4 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            value3 = apArg2->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m30);
            value4 = (Object3_14076d7b0*)tmp->m20;
        }
        value7 = value4;
        void** base = (void**)apArg1->m0;
        uintptr_t slotAddr = (uintptr_t)(base + result);
        if (slotAddr != 0)
        {
            void* value5;
            if (value4 != 0)
                value5 = &value4->m28;
            else
                value5 = 0;
            sub = (Object4_14076d7b0*)slotAddr;
            sub->m0 = value5;
            if (value4 == 0)
                goto L_a5;
            _InterlockedIncrement((long*)&value4->m30);
            value7 = (Object3_14076d7b0*)tmp->m20;
        }
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m30);
            if (count0 == 0)
                result2 = tmp->m20->unk0(1);
        }
    }
L_a5:
    if (apArg2->m0 != 0)
    {
        value9 = apArg2->m0;
        long count1 = _InterlockedDecrement((long*)&apArg2->m0->m30);
        if (count1 == 0)
        {
            result3 = value9->unk0(1);
        }
    }
    return result;
}
}   // namespace f4m_14076d7b0

// @f4 0x14076d8e0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::Add<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefC   bstarray.inl:641
namespace f4m_14076d8f0 {
// src: PC_PDB_2019 0x14076d8f0

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

class PathingCell
{
public:
    virtual ~PathingCell();
    BSIntrusiveRefCounted kRef; // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (rhs.pPtr)
            _InterlockedIncrement(&rhs.pPtr->kRef.iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->kRef.iRefCount) == 0)
            delete p;
    }
    T* pPtr;
};

template <class T1, class T2> struct BSTTuple
{
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1> void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }
    template <class P0, class P1> __declspec(nothrow) unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell> >, BSTArrayHeapAllocator> PathingCellPairArray;

template unsigned int PathingCellPairArray::Add<unsigned __int64, BSTSmartPointer<PathingCell> >(unsigned __int64, BSTSmartPointer<PathingCell>);
}   // namespace f4m_14076d8f0

// @f4 0x14076d9b0
// BSCRC32::CRC<PathingCellInfo>   bscrc32.h:107
namespace f4m_14076d9c0 {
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
}   // namespace f4m_14076d9c0

// @f4 0x14076d9d0
// BSCRC32::CRC<PathingCellInfo>   bscrc32.h:96
namespace f4m_14076d9e0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_14076d9e0

// @f4 0x14076d9f0
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:606
namespace f4m_14076da00 {
struct CellKey_14076da00 {
    uint32_t a;
    uint32_t b;
};

struct RefObj_14076da00 {
    virtual ~RefObj_14076da00();
    volatile long refCount;
};

struct SmartPtr_14076da00 {
    RefObj_14076da00* ptr;
    __forceinline ~SmartPtr_14076da00() {
        RefObj_14076da00* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry_14076da00 {
    CellKey_14076da00 key;
    SmartPtr_14076da00 value;
    ScatterEntry_14076da00* next;
    __forceinline ~ScatterEntry_14076da00() { next = 0; }
};

struct AlwaysMatch_14076da00 {};

struct ScatterTable_14076da00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14076da00* sentinel;
    bool ConditionalRemoveAt(ScatterEntry_14076da00* entries, uint32_t hash, const CellKey_14076da00* key, AlwaysMatch_14076da00* pred);
};

// src: PC_PDB_2019 0x14076da00
bool ScatterTable_14076da00::ConditionalRemoveAt(ScatterEntry_14076da00* entries, uint32_t hash, const CellKey_14076da00* key, AlwaysMatch_14076da00* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14076da00* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14076da00* prev = 0;
            do {
                if (cur->key.a == key->a && cur->key.b == key->b) {
                    ScatterEntry_14076da00* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry_14076da00();
                    } else {
                        cur->~ScatterEntry_14076da00();
                        memcpy_s(cur, sizeof(ScatterEntry_14076da00), next, sizeof(ScatterEntry_14076da00));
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
}   // namespace f4m_14076da00

// @f4 0x14076db20
// BSTArray<float,BSScrapArrayAllocator>::ConstructItems<float const &>   bstarray.inl:1352
namespace f4m_14076db30 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    unsigned capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template <>
template <>
// src: PC_PDB_2019 0x14076db30
void BSTArray<float, BSScrapArrayAllocator>::ConstructItems<const float&>(
    unsigned aiStartIndex, unsigned aiCount, const float& aP0)
{
    float* next = static_cast<float*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) float(aP0);
}
}   // namespace f4m_14076db30

// @f4 0x14076dbb0
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::ConstructItems<ParentSpaceNode const &>   bstarray.inl:1352
namespace f4m_14076dbc0 {
// A 24-byte record copied by this routine.
struct Elem {
    uint64_t field0;
    uint64_t field1;
    uint64_t field2;
};

struct Holder {
    Elem* items;
};

void BSTArray_ConstructItems(Holder* self, uint32_t index, uint32_t count, const Elem* src)
{
    Elem* dst = self->items + index;
    if (count == 0)
        return;
    size_t remaining = count;
    do {
        if (dst != nullptr)
            *dst = *src;
        ++dst;
    } while (--remaining != 0);
}
}   // namespace f4m_14076dbc0

// @f4 0x14076dbf0
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::ConstructItems<TeleportLink const &>   bstarray.inl:1352
namespace f4m_14076dc00 {
class TESObjectREFR;

// A point in 3D space: three floats, copied member by member (members and the copy
// constructor inferred; same shape as the confirmed Library claim on the 3-float point).
class NiPoint3 {
public:
	NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}

	float x;
	float y;
	float z;
};

// A door and where it teleports to, 24 bytes.  src: PC_PDB_2019 0x14076dc00
struct TeleportLink {
	TESObjectREFR* pDoor;
	NiPoint3 DoorTeleportLocation;
};

// A growable array: the heap allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x14076dc00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	template <class P0>
	void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0);
};

// Copy-constructs aiCount elements from aP0, starting at aiStartIndex.
// src: PC_PDB_2019 0x14076dc00
template <class T, class Allocator>
template <class P0>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, P0 aP0)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++item) {
		new (item) T(aP0);
	}
}

template void BSTArray<TeleportLink, BSTArrayHeapAllocator>::
	ConstructItems<const TeleportLink&>(uint32_t, uint32_t, const TeleportLink&);
}   // namespace f4m_14076dc00

// @f4 0x14076dd90
// BSTArray<BSPathingAvoidNode,BSTArrayHeapAllocator>::ConstructItems<NiPoint3 const &,float,float>   bstarray.inl:1380
namespace f4m_14076dda0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BSPathingAvoidNode {
    enum AVOID_NODE_TYPE { kPoint };
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    AVOID_NODE_TYPE eType;
public:
    BSPathingAvoidNode(const NiPoint3& point, float radius, float cost)
        : Point1(point), fRadius(radius), fCost(cost), eType(kPoint) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template<> template<>
// src: PC_PDB_2019 0x14076dda0
void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&, float, float>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0, float aP1, float aP2)
{
    BSPathingAvoidNode* next = static_cast<BSPathingAvoidNode*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingAvoidNode(aP0, aP1, aP2);
}
}   // namespace f4m_14076dda0

// @f4 0x14076e160
// Find<BSNavmeshInfo const *,ArrayEqualFunctor<BSNavmeshInfo const *,BSNavmeshInfo const *>,BSTArrayHeapAllocator,BSNavmeshInfo const *>   bstarrayalg.h:197
namespace f4m_14076e170 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14076e170

// @f4 0x14076e1b0
// Find<BSNavmeshInfo const *,BSTArrayHeapAllocator,BSNavmeshInfo const *>   bstarrayalg.h:220
namespace f4m_14076e1c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14076e1c0

// @f4 0x14076e200
// Find<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,`anonymous namespace'::FindCellByInfoFunctor,BSTArrayHeapAllocator,PathingCellInfo>   bstarrayalg.h:197
namespace f4m_14076e210 {
// A cell lookup key: world-space id and cell key.  // src: PDB 1.10.155
struct PathingCellInfo {
    uint32_t worldSpaceId;
    uint32_t cellId;
};

// A pathing cell carries its world-space id and cell key after a fixed prefix.  // src: PDB 1.10.155
struct PathingCell {
    char pad[0x10];
    uint32_t worldSpaceId;
    uint32_t cellId;
};

struct PathingCellEntry {
    uint64_t key;
    PathingCell* cell;
};

struct PathingCellArray {
    PathingCellEntry* entries;
    char pad[0x8];
    uint32_t size;
};

// Finds the pathing cell whose world-space id and cell key match.  // src: PDB 1.10.155
uint32_t Find_3(const PathingCellArray* arArray, const PathingCellInfo* arValue, uint32_t aiStartIndex)
{
    uint32_t iSize = arArray->size;
    int result = -1;
    if (aiStartIndex < iSize)
    {
        do
        {
            if (result != -1)
                break;
            PathingCell* cell = arArray->entries[aiStartIndex].cell;
            if (cell->worldSpaceId == arValue->worldSpaceId)
            {
                if (cell->cellId == arValue->cellId)
                    result = aiStartIndex;
            }
            ++aiStartIndex;
        } while (aiStartIndex < iSize);
    }
    return result;
}
}   // namespace f4m_14076e210

// @f4 0x14076e260
// Find<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCoun   bstarrayalg.h:226
namespace f4m_14076e270 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock14076e270 {
    void* items[32];
    PointerBlock14076e270* next;
};

struct SegmentIterator14076e270 {
    void** current;
    PointerBlock14076e270* block;

    SegmentIterator14076e270(void** position, PointerBlock14076e270* owner) : current(position), block(owner) {}
    SegmentIterator14076e270(const SegmentIterator14076e270& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray14076e270 {
    void* unk00;
    PointerBlock14076e270* readBlock;
    void* unk10;
    PointerBlock14076e270* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock14076e270* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator14076e270 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator14076e270(Normalize(writeCursor), 0)
                                         : SegmentIterator14076e270(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_14076e270(SegmentedPointerArray14076e270* array, void* const* value)
{
    int index = 0;
    SegmentIterator14076e270 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock14076e270* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_14076e270

// @f4 0x14076e330
// Find<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCoun   bstarrayalg.h:197
namespace f4m_14076e340 {
int32_t Find_4(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14076e340

// @f4 0x14076e380
// Find<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCoun   bstarrayalg.h:197
namespace f4m_14076e390 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14076e390

// @f4 0x14076e3e0
// Find<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_14076e3f0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_6(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_14076e3f0

// @f4 0x14076e430
// Find<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_14076e440 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_7(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14076e440

// @f4 0x14076e480
// FindFirstGreaterEqualSorted<BSNavmeshInfo const *,ArrayQuickSortFunctor<BSNavmeshInfo const *>,BSScrapArrayAllocator,BSNavmeshInfo const *>   bstarrayalg.inl:262
namespace f4m_14076e490 {
// src: modding community (Buffout 4 PDB)
class BSNavmeshInfo;

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
template <>
class BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSNavmeshInfo*, ArrayQuickSortFunctor<BSNavmeshInfo*>, BSScrapArrayAllocator, BSNavmeshInfo*>(BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>& array, BSNavmeshInfo*& key, ArrayQuickSortFunctor<BSNavmeshInfo*>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSNavmeshInfo*& item = static_cast<BSNavmeshInfo**>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_14076e490

// @f4 0x14076e500
// FindFirstGreaterEqualSorted<BSNavmeshInfo const *,ArrayQuickSortFunctor<BSNavmeshInfo const *>,BSScrapArrayAllocator,BSNavmeshInfo const *>   bstarrayalg.inl:210
namespace f4m_14076e510 {
class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x14076e510
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class BSNavmeshInfo;
typedef const BSNavmeshInfo* SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSScrapArrayAllocator, SearchKey>(
    const BSTArray<SearchKey, BSScrapArrayAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace f4m_14076e510

// @f4 0x14076fd00
// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshInfo<BSScrapArrayAllocator> > >   bstarray.h:676
namespace f4m_14076fd10 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int NavMeshArray_NonDeletedWrapper_op_call_2(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = NavMeshArray_NonDeletedWrapper_op_call_2(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14076fd10

// @f4 0x14076fd70
// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshInfo<BSTArrayHeapAllocator> > >   bstarray.h:676
namespace f4m_14076fd80 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int NavMeshArray_NonDeletedWrapper_op_call_3(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = NavMeshArray_NonDeletedWrapper_op_call_3(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14076fd80

// @f4 0x14076fde0
// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNav   bstarray.h:676
namespace f4m_14076fdf0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int NavMeshArray_NonDeletedWrapper_op_call_4(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_3(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = NavMeshArray_NonDeletedWrapper_op_call_4(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14076fdf0

// @f4 0x14076fe50
// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshPtr<BSTObjectArena<BSTSmartPointer   bstarray.h:676
namespace f4m_14076fe60 {
namespace BSContainer
{
    // src: PC_PDB_2019 return type, with the continue value inferred from the traversal
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (formFlags & (1u << 5)) != 0; }
};

// src: modding community child-cell interface
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 type name, with the reference count inferred from the lifetime operations
class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    long refCount;
};

// src: PC_PDB_2019 type name, with the bases inferred from the form flags and mesh conversion
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
};

// src: PC_PDB_2019 smart pointer and reference counting policy
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object)
    {
        _InterlockedIncrement(&object->refCount);
    }

    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCount>& other) : pointer(other.get())
    {
        if (other.get())
            RefCount::Acquire(other.get());
    }

    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer)
    {
        if (pointer)
            RefCount::Acquire(pointer);
    }

    ~BSTSmartPointer()
    {
        if (pointer)
            RefCount::Release(pointer);
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 arena and allocator type names
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
public:
    void Create(const T& value)
    {
        if (void* slot = Reserve())
            new (slot) T(value);
    }

private:
    // src: PC_PDB_2019 0x140775990
    void* Reserve() throw(); // Q14: The allocation call does not require temporary cleanup on unwind.
};

// src: PC_PDB_2019 functor type name
namespace
{
    template <class Arena>
    struct FetchNavmeshPtr
    {
        Arena& arena;

        BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& mesh)
        {
            arena.Create(mesh);
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 wrapper type and reference member
class NavMeshArray
{
public:
    template <class Functor>
    struct NonDeletedWrapper
    {
        Functor& rFunctor;

        BSContainer::ForEachResult operator()(const BSTSmartPointer<NavMesh>& mesh)
        {
            if (!mesh->IsDeleted())
                return rFunctor(mesh);
            return BSContainer::kContinue;
        }
    };
};

// src: PC_PDB_2019 iterator names, with element access inferred from traversal
template <class T>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    const T& operator*() const { return *item; }

    friend bool operator!=(const BSTArrayConstIterator& left, const BSTArrayConstIterator& right)
    {
        return left.item != right.item;
    }

protected:
    const T* item;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    explicit BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(BSTArrayConstIterator<T>::operator*()); }

    BSTArrayIterator& operator++()
    {
        ++this->item;
        return *this;
    }
};

// src: PC_PDB_2019 template name and base classes
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> Iterator;

    T* FirstItem()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data);
    }

    T* PastLastItem()
    {
        if (size == 0)
            return nullptr;
        return static_cast<T*>(this->data) + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;
typedef NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<NavmeshArena>> FetchNonDeletedNavmesh;

// src: PC_PDB_2019 0x14076fe60
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator>::ForEach(
    FetchNonDeletedNavmesh& functor)
{
    Iterator&& current = Iterator(FirstItem());
    const Iterator last(PastLastItem());
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (current != last)
    {
        result = functor(*current);
        if (result != BSContainer::kContinue)
            break;
        ++current;
    }
    return result;
}
}   // namespace f4m_14076fe60

// @f4 0x14076ff20
// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshPtrIntoScrapMap> >   bstarray.h:676
namespace f4m_14076ff30 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int NavMeshArray_NonDeletedWrapper_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_4(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = NavMeshArray_NonDeletedWrapper_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14076ff30

// @f4 0x14076ff90
// `anonymous namespace'::ForEachConnectedNavmesh<`anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> > > >   pathfind.cpp:1169
namespace f4m_14076ffa0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FetchConnectedNavmeshPtrFunctor_op_call(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_2(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FetchConnectedNavmeshPtrFunctor_op_call(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_2(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_14076ffa0

// @f4 0x1407700a0
// `anonymous namespace'::ForEachConnectedNavmesh<`anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> > >   pathfind.cpp:1169
namespace f4m_1407700b0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FetchConnectedNavmeshPtrFunctor_op_call_2(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_f(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FetchConnectedNavmeshPtrFunctor_op_call_2(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_f(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_1407700b0

// @f4 0x1407701b0
// `anonymous namespace'::ForEachConnectedNavmesh<`anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAllo   pathfind.cpp:1169
namespace f4m_1407701c0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FetchConnectedNavmeshPtrFunctor_op_call_3(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_3(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FetchConnectedNavmeshPtrFunctor_op_call_3(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_3(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_1407701c0

// @f4 0x1407702c0
// `anonymous namespace'::ForEachConnectedNavmesh<`anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator> >   pathfind.cpp:1169
namespace f4m_1407702d0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FetchConnectedNavmeshinfoFunctor_op_call(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_5(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FetchConnectedNavmeshinfoFunctor_op_call(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_5(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_1407702d0

// @f4 0x1407703d0
// `anonymous namespace'::ForEachConnectedNavmesh<`anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSTArrayHeapAllocator> >   pathfind.cpp:1169
namespace f4m_1407703e0 {
// A form that owns two id lists: a fixed one and an extra one.
struct IdListOwner
{
    void* vtable;          // 00
    void* unk08;           // 08
    void* unk10;           // 10
    uint32_t* fixedIds;    // 18
    uint32_t* extraIds;    // 20
    void* unk28;           // 28
    uint32_t extraCount;   // 30
    uint32_t unk34;        // 34
    uint16_t unk38;        // 38
    uint16_t fixedCount;   // 3A
    uint32_t unk3C;        // 3C
    void* payload;         // 40
};

struct IdResolver
{
    virtual void Unk00();
    virtual void Unk01();
    virtual IdListOwner* Resolve(uint32_t id);
};

extern IdResolver* DAT_145a05f90;

int FetchConnectedNavmeshinfoFunctor_op_call_2(void* visitor, IdListOwner* owner);

// Visits the owner, then every resolved entry of its two id lists, stopping at the first failure.
bool ForEachConnectedNavmesh_4(IdListOwner* owner, void* visitor)
{
    bool ok = owner != 0;
    if (ok && FetchConnectedNavmeshinfoFunctor_op_call_2(visitor, owner) == 1)
    {
        for (uint16_t i = 0; ok && i < (uint16_t)(owner->fixedCount + (uint16_t)owner->extraCount); ++i)
        {
            IdResolver* resolver = DAT_145a05f90;
            uint32_t id = 0;
            if (i < owner->fixedCount)
            {
                if (owner->fixedIds)
                    id = owner->fixedIds[i];
            }
            else
            {
                uint16_t j = i - owner->fixedCount;
                if (j < owner->extraCount)
                    id = owner->extraIds[j];
            }
            IdListOwner* child = resolver->Resolve(id);
            if (child && child->payload)
                ok = ok && ForEachConnectedNavmesh_4(child, visitor);
        }
    }
    return ok;
}
}   // namespace f4m_1407703e0

// @f4 0x1407704e0
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadius<`anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAlloc   pathfind.cpp:1096
namespace f4m_1407704f0 {
bool BSPathingLocation_ResolveNavMeshInfo();
bool ForEachConnectedNavmeshWithinRadiusRecursive_f(void* tree, const NiPoint3* lower, const NiPoint3* upper, void* results);

// A position on the ground with a spatial index of nearby objects.
struct GroundQuery {
    float x;
    float y;
    uint64_t unknown08;
    void* tree;

    bool ForEachConnectedNavmeshWithinRadius_f(float radius, void* results);
};

// Collects everything within radius of the position on the ground, at any height.
bool GroundQuery::ForEachConnectedNavmeshWithinRadius_f(float radius, void* results)
{
    NiPoint3 lower;
    lower.x = x - radius;
    lower.y = y - radius;
    lower.z = -FLT_MAX;
    NiPoint3 upper;
    upper.x = x + radius;
    upper.y = y + radius;
    upper.z = FLT_MAX;
    if (BSPathingLocation_ResolveNavMeshInfo() && ForEachConnectedNavmeshWithinRadiusRecursive_f(tree, &lower, &upper, results)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1407704f0

// @f4 0x140770580
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadius<`anonymous namespace'::FetchConnectedNavmeshPtrFunctor<BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectAr   pathfind.cpp:1096
namespace f4m_140770590 {
extern float DAT_142c4b1f4;
extern float DAT_142c48d68;

struct Obj {
    float x;
    float y;
    uint8_t pad8[0x8];
    void* ptr;
};

struct Box {
    float x;
    float y;
    float z;
    float w;
};

bool BSPathingLocation_ResolveNavMeshInfo(Obj* a1);
bool ForEachConnectedNavmeshWithinRadiusRecursive_2(void* a1, Box* a2, Box* a3, void* a4);

bool ForEachConnectedNavmeshWithinRadius_2(Obj* a1, float a2, void* a3)
{
    Box lo;
    Box hi;
    lo.x = a1->x - a2;
    lo.z = DAT_142c4b1f4;
    lo.y = a1->y - a2;
    hi.z = DAT_142c48d68;
    hi.x = a1->x + a2;
    hi.y = a1->y + a2;

    if (BSPathingLocation_ResolveNavMeshInfo(a1)) {
        if (ForEachConnectedNavmeshWithinRadiusRecursive_2(a1->ptr, &lo, &hi, a3)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140770590

// @f4 0x140770620
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadius<`anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator> >   pathfind.cpp:1096
namespace f4m_140770630 {
class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x;
    float y;
    float z;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray;
class BSTArrayHeapAllocator;

template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

class BSPathingLocation {
public:
    bool ResolveNavMeshInfo();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// `anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator> (placeholder name).
struct FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator;

// `anonymous namespace'::ForEachConnectedNavmeshWithinRadiusRecursive<FetchConnectedNavmeshinfoFunctor<...> >
bool ForEachConnectedNavmeshWithinRadiusRecursive_4(const BSNavmeshInfo* apNavMesh, const NiPoint3& arSearchAABBMin, const NiPoint3& arSearchAABBMax,
                   FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator& arFunctor);

// src: PC_PDB_2019 0x140770630
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadius<FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator> >
bool ForEachConnectedNavmeshWithinRadius_3(BSPathingLocation& aLocation, float afRadius,
                   FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator& arFunctor) {
    NiPoint3 searchAABBMin(aLocation.Location.x - afRadius, aLocation.Location.y - afRadius, -FLT_MAX);
    NiPoint3 searchAABBMax(aLocation.Location.x + afRadius, aLocation.Location.y + afRadius, FLT_MAX);
    if (aLocation.ResolveNavMeshInfo() &&
        ForEachConnectedNavmeshWithinRadiusRecursive_4(aLocation.pNavMesh, searchAABBMin, searchAABBMax, arFunctor)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140770630

// @f4 0x1407706c0
// `anonymous namespace'::ForEachConnectedNavmeshWithinRadius<`anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSTArrayHeapAllocator> >   pathfind.cpp:1096
namespace f4m_1407706d0 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj30
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

extern float DAT_142c48d68;
extern float DAT_142c4b1f4;
unsigned char ForEachConnectedNavmeshWithinRadiusRecursive_3(void*, void*, void*, void*);
unsigned char BSPathingLocation_ResolveNavMeshInfo(float, float, float, float);

bool ForEachConnectedNavmeshWithinRadius_4(Object* apArg1, float apArg2, void* apArg3)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    float value = apArg1->m0;
    float value2 = apArg1->m4;
    tmp.m0 = apArg1->m0 - apArg2;
    tmp.m8 = DAT_142c4b1f4;
    tmp2.m8 = DAT_142c48d68;
    tmp.m4 = value2 - apArg2;
    tmp2.m0 = value + apArg2;
    tmp2.m4 = value2 + apArg2;
    if ((BSPathingLocation_ResolveNavMeshInfo(DAT_142c48d68, apArg2, value2 - apArg2, value2 + apArg2)) != 0 && (ForEachConnectedNavmeshWithinRadiusRecursive_3(apArg1->m10, &tmp, &tmp2, apArg3)) != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1407706d0

// @f4 0x1407710a0
// `anonymous namespace'::ForEachLoadedNavmesh<`anonymous namespace'::FetchNavmeshInfo<BSScrapArrayAllocator> >   pathfind.cpp:1645
namespace f4m_1407710b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* tes_f;
int TES_GetExteriorBufferSize(void*);
void* TESObjectCELL_GetNavMeshArray(void*);
void* NavMeshArray_ForEachNonDeleted_3(void*, void*);

bool ForEachLoadedNavmesh_2(void* arFunctor)
{
    if (tes_f->m58 != 0)
    {
        void* result = TESObjectCELL_GetNavMeshArray(tes_f->m58);
        if (result == 0)
        {
            return true;
        }
        NavMeshArray_ForEachNonDeleted_3(result, arFunctor);
        return true;
    }
    int result3 = TES_GetExteriorBufferSize(tes_f);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)tes_f->m68 + cur)) != 0)
            {
                void* result4 = TESObjectCELL_GetNavMeshArray((*(void**)((uint8_t*)tes_f->m68 + cur)));
                if (result4 != 0)
                {
                    NavMeshArray_ForEachNonDeleted_3(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace f4m_1407710b0

// @f4 0x140771140
// `anonymous namespace'::ForEachLoadedNavmesh<`anonymous namespace'::FetchNavmeshInfo<BSTArrayHeapAllocator> >   pathfind.cpp:1645
namespace f4m_140771150 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* tes_f;
int TES_GetExteriorBufferSize(void*);
void* TESObjectCELL_GetNavMeshArray(void*);
void* NavMeshArray_ForEachNonDeleted_2(void*, void*);

bool ForEachLoadedNavmesh_3(void* arFunctor)
{
    if (tes_f->m58 != 0)
    {
        void* result = TESObjectCELL_GetNavMeshArray(tes_f->m58);
        if (result == 0)
        {
            return true;
        }
        NavMeshArray_ForEachNonDeleted_2(result, arFunctor);
        return true;
    }
    int result3 = TES_GetExteriorBufferSize(tes_f);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)tes_f->m68 + cur)) != 0)
            {
                void* result4 = TESObjectCELL_GetNavMeshArray((*(void**)((uint8_t*)tes_f->m68 + cur)));
                if (result4 != 0)
                {
                    NavMeshArray_ForEachNonDeleted_2(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace f4m_140771150

// @f4 0x1407711e0
// `anonymous namespace'::ForEachLoadedNavmesh<`anonymous namespace'::FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> > >   pathfind.cpp:1645
namespace f4m_1407711f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* tes_f;
int TES_GetExteriorBufferSize(void*);
void* TESObjectCELL_GetNavMeshArray(void*);
void* NavMeshArray_ForEachNonDeleted(void*, void*);

bool ForEachLoadedNavmesh_4(void* arFunctor)
{
    if (tes_f->m58 != 0)
    {
        void* result = TESObjectCELL_GetNavMeshArray(tes_f->m58);
        if (result == 0)
        {
            return true;
        }
        NavMeshArray_ForEachNonDeleted(result, arFunctor);
        return true;
    }
    int result3 = TES_GetExteriorBufferSize(tes_f);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)tes_f->m68 + cur)) != 0)
            {
                void* result4 = TESObjectCELL_GetNavMeshArray((*(void**)((uint8_t*)tes_f->m68 + cur)));
                if (result4 != 0)
                {
                    NavMeshArray_ForEachNonDeleted(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace f4m_1407711f0

// @f4 0x140771280
// `anonymous namespace'::ForEachLoadedNavmesh<`anonymous namespace'::FetchNavmeshPtr<BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32> > >   pathfind.cpp:1645
namespace f4m_140771290 {
struct BSReadWriteLock_140771290
{
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
};

struct BSAutoReadLock_140771290
{
    explicit BSAutoReadLock_140771290(BSReadWriteLock_140771290* l) throw() : lock(l) /* acquire */ { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock_140771290() throw() { if (lock) lock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock_140771290* lock;
};

class NavMeshArray_140771290;

class TESObjectCELL_140771290
{
public:
    NavMeshArray_140771290* TESObjectCELL_GetNavMeshArray();   // GetNavMeshArray
};

struct TES_140771290
{
    char pad00[0x58];
    TESObjectCELL_140771290* pInteriorCell;     // 0x58
    char pad60[8];
    TESObjectCELL_140771290** pGridCells;       // 0x68

    uint32_t TES_GetExteriorBufferSize() throw();           // loaded grid cell count
};

struct FetchNavmeshPtr_140771290;

struct NonDeletedWrapper_140771290
{
    FetchNavmeshPtr_140771290* functor;
};

extern TES_140771290* tes_f;
extern BSReadWriteLock_140771290 NavMeshArray_ArrayAccessLock;
void BSTArray_ForEach_5(NavMeshArray_140771290* arr, NonDeletedWrapper_140771290* w) throw();

struct CellVisitor_140771290
{
    static void Visit(TESObjectCELL_140771290* cell, FetchNavmeshPtr_140771290& arFunctor) // one cell
    {
        NavMeshArray_140771290* arr = cell->TESObjectCELL_GetNavMeshArray();
        if (arr)
        {
            NonDeletedWrapper_140771290 w = { &arFunctor };
            BSAutoReadLock_140771290 guard(&NavMeshArray_ArrayAccessLock);
            BSTArray_ForEach_5(arr, &w);
        }
    }
};

// addr: 0x140771290
// src: reasoned from PC_PDB_2019 0x140771290 (ForEachLoadedNavmesh)
bool ForEachLoadedNavmesh_f(FetchNavmeshPtr_140771290& arFunctor)
{
    TESObjectCELL_140771290* cell = tes_f->pInteriorCell;
    if (cell)
    {
        CellVisitor_140771290::Visit(cell, arFunctor);
    }
    else
    {
        uint32_t n = tes_f->TES_GetExteriorBufferSize();
        for (uint32_t i = 0; i < n; i++)
        {
            TESObjectCELL_140771290* c = tes_f->pGridCells[i];
            if (c)
                CellVisitor_140771290::Visit(c, arFunctor);
        }
    }
    return true;
}
}   // namespace f4m_140771290

// @f4 0x140771370
// `anonymous namespace'::ForEachLoadedNavmesh<`anonymous namespace'::FetchNavmeshPtrIntoScrapMap>   pathfind.cpp:1645
namespace f4m_140771380 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* tes_f;
int TES_GetExteriorBufferSize(void*);
void* TESObjectCELL_GetNavMeshArray(void*);
void* NavMeshArray_ForEachNonDeleted_4(void*, void*);

bool ForEachLoadedNavmesh_5(void* arFunctor)
{
    if (tes_f->m58 != 0)
    {
        void* result = TESObjectCELL_GetNavMeshArray(tes_f->m58);
        if (result == 0)
        {
            return true;
        }
        NavMeshArray_ForEachNonDeleted_4(result, arFunctor);
        return true;
    }
    int result3 = TES_GetExteriorBufferSize(tes_f);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)tes_f->m68 + cur)) != 0)
            {
                void* result4 = TESObjectCELL_GetNavMeshArray((*(void**)((uint8_t*)tes_f->m68 + cur)));
                if (result4 != 0)
                {
                    NavMeshArray_ForEachNonDeleted_4(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace f4m_140771380

// @f4 0x1407717f0
// NavMeshArray::ForEachNonDeleted<`anonymous namespace'::FetchNavmeshPtr<BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32> > >   navmesharray.h:149
namespace f4m_140771800 {
extern unsigned char NavMeshArray_ArrayAccessLock[];

extern "C" void BSTArray_ForEach_5(void* array, void* functor);
extern "C" void BSReadWriteLock_LockForRead(void* lock, void* arg2);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);

// src: PC_PDB_2019 0x140771800
void NavMeshArray_ForEachNonDeleted_5(void* array, void* arFunctor)
{
    void* savedArray = array;
    {
        void* wrapper = arFunctor;
        BSReadWriteLock_LockForRead(NavMeshArray_ArrayAccessLock, arFunctor);
        BSTArray_ForEach_5(savedArray, &wrapper);
    }
    BSReadWriteLock_UnlockRead(NavMeshArray_ArrayAccessLock);
}
}   // namespace f4m_140771800

// @f4 0x140771830
// NavMeshArray::ForEachNonDeleted<`anonymous namespace'::FetchNavmeshPtrIntoScrapMap>   navmesharray.h:149
namespace f4m_140771840 {
// src: PC_PDB_2019 0x140771840
struct NavMesh;

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
    uint32_t threadId;
    uint32_t lockCount;
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

struct NavMeshPtr {
    NavMesh* ptr;
};

struct NavMeshPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    NavMeshPtr* begin() { if (!size) return 0; return static_cast<NavMeshPtr*>(data); }
    NavMeshPtr* end() { if (!size) return 0; return static_cast<NavMeshPtr*>(data) + size; }
};

struct FetchNavmeshPtrIntoScrapMap {
    void* unk00;
};

struct NonDeletedWrapper {
    FetchNavmeshPtrIntoScrapMap* pFunctor;
};

int NavMeshArray_NonDeletedWrapper_op_call(NonDeletedWrapper* apWrapper, NavMeshPtr* apPtr);

class NavMeshArray {
public:
    void NavMeshArray_ForEachNonDeleted_4(FetchNavmeshPtrIntoScrapMap& arFunctor);

    NavMeshPtrArray NavMeshes;
};

void NavMeshArray::NavMeshArray_ForEachNonDeleted_4(FetchNavmeshPtrIntoScrapMap& arFunctor)
{
    {
        NonDeletedWrapper wrapper;
        wrapper.pFunctor = &arFunctor;
        NavMeshArray_ArrayAccessLock.LockForRead();
        NavMeshPtr* it = NavMeshes.begin();
        NavMeshPtr* last = NavMeshes.end();
        for (; it != last; ++it) {
            if (NavMeshArray_NonDeletedWrapper_op_call(&wrapper, it) != 1)
                break;
        }
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace f4m_140771840

// @f4 0x1407718b0
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:342
namespace f4m_1407718c0 {
// Refcount at +0x08, first virtual releases the object. src: reasoned from lock inc/dec and the virtual call.
struct RefCounted {
    virtual void Destroy(int flags) = 0;
    volatile long refCount;
};

// 24-byte chained bucket: two key dwords, a refcounted pointer, then next.
// src: reasoned from the 24-byte stride and the compares at +0x00, +0x04 and +0x10.
struct PairHashEntry {
    uint32_t keyA;
    uint32_t keyB;
    RefCounted* value;
    PairHashEntry* next;
};

struct PairKey {
    uint32_t a;
    uint32_t b;
};

// capacity at +0x04, sentinel at +0x10. src: reasoned from the mask and the chain end.
class PairHashMap {
public:
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    PairHashEntry* sentinel;

    bool BSTScatterTableKernel_GetAt(PairHashEntry* buckets, uint32_t hash, const PairKey* key, RefCounted** slot);
};

bool PairHashMap::BSTScatterTableKernel_GetAt(PairHashEntry* buckets, uint32_t hash, const PairKey* key, RefCounted** slot) {
    PairHashEntry* found = nullptr;
    if (buckets) {
        PairHashEntry* entry = &buckets[hash & (capacity - 1u)];
        if (entry && entry->next) {
            do {
                if (entry->keyA == key->a && entry->keyB == key->b) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry || entry == sentinel)
                    break;
            } while (true);
        }
    }

    bool hit = found != nullptr;
    if (hit) {
        RefCounted* next = found->value;
        RefCounted* prev = *slot;
        if (next != prev) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            *slot = next;
            if (prev && _InterlockedDecrement(&prev->refCount) == 0)
                prev->Destroy(1);
        }
    }
    return hit;
}
}   // namespace f4m_1407718c0

// @f4 0x140771960
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:962
namespace f4m_140771970 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr
{
    RefCountedObject* object;
};

// One slot of a hash table with a plain key and a reference-counted value.
struct HashEntry
{
    uint64_t key;         // 00
    RefCountedPtr value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr* value);

// Hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_140771970

// @f4 0x140771a50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTS   bstscattertable.h:438
namespace f4m_140771a60 {
struct RefObj_140771a60 {
    virtual ~RefObj_140771a60();
    volatile long refCount;
};

struct Ptr_140771a60 {
    RefObj_140771a60* ptr;

    __forceinline Ptr_140771a60& operator=(const Ptr_140771a60& other) {
        RefObj_140771a60* old = ptr;
        RefObj_140771a60* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr_140771a60(const Ptr_140771a60& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_140771a60 {
    uint32_t key;
    Ptr_140771a60 value;
    ScatterEntry_140771a60* next;
    ScatterEntry_140771a60(const uint32_t& newKey, const Ptr_140771a60& newValue, ScatterEntry_140771a60* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140771a60;
extern ScatterEntry_140771a60* BSTScatterTableKernel_GetNewEntry(ScatterTable_140771a60* table, ScatterEntry_140771a60* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140771a60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140771a60* sentinel;
    bool SetAt(ScatterEntry_140771a60* entries, uint32_t hash, const uint32_t* key, const Ptr_140771a60* value);
};

// src: PC_PDB_2019 0x140771a60
bool ScatterTable_140771a60::SetAt(ScatterEntry_140771a60* entries, uint32_t hash, const uint32_t* key, const Ptr_140771a60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140771a60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140771a60(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140771a60* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140771a60* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140771a60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140771a60(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140771a60), entry, sizeof(ScatterEntry_140771a60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140771a60(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140771a60

// @f4 0x140771c10
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:438
namespace f4m_140771c20 {
struct RefTarget {
    virtual ~RefTarget() = 0;
    volatile long refCount;
};
struct SmartVal {
    RefTarget* ptr;
    __forceinline SmartVal(const SmartVal& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }
    __forceinline SmartVal& operator=(const SmartVal& o) {
        RefTarget* np = o.ptr;
        RefTarget* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    delete op;
                }
            }
        }
        return *this;
    }
};
struct ScatterKey {
    uint32_t a;
    uint32_t b;
    __forceinline ScatterKey(const ScatterKey& o) : a(o.a), b(o.b) {}
    __forceinline bool operator==(const ScatterKey& o) const {
        return a == o.a && b == o.b;
    }
};
typedef SmartVal ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_2(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140771c20
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == key) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, *reinterpret_cast<const uint64_t*>(&slot->key), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140771c20

// @f4 0x140771e10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSca   bstscattertable.h:1058
namespace f4m_140771e20 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140771e20

// @f4 0x140771ea0
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:1058
namespace f4m_140771eb0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_2(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_2(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_2(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140771eb0

// @f4 0x140771f30
// SortedFind<BSNavmeshInfo const *,ArrayQuickSortFunctor<BSNavmeshInfo const *>,BSScrapArrayAllocator,BSNavmeshInfo const *>   bstarrayalg.inl:372
namespace f4m_140771f40 {
class BSNavmeshInfo;

struct NavmeshInfoArray
{
    void* allocatorState;
    BSNavmeshInfo const** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1C;
};

struct NavmeshInfoCompareFunctor
{
    int32_t operator()(BSNavmeshInfo const* const& a, BSNavmeshInfo const* const& b) const
    {
        if (a > b)
            return 1;
        if (b <= a)
            return 0;
        return -1;
    }
};

uint32_t SortedFind_f(const NavmeshInfoArray& arArray, BSNavmeshInfo const* const& arValue,
                       const NavmeshInfoCompareFunctor& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp == 0)
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
            else
            {
                high = mid - 1;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_140771f40

// @f4 0x140771fd0
// SortedFind<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarrayalg.inl:381
namespace f4m_140771fe0 {
struct SortedArray_140771fe0
{
    char pad00[8];
    uint64_t* data;     // 0x08
    char pad10[8];
    uint32_t size;      // 0x18
};

static inline int Compare(uint64_t a, uint64_t b) { int r = 0; if (a > b) r = 1; else if (b > a) r = -1; return r; }
// Binary search for key; returns its index or 0xFFFFFFFF.
uint32_t SortedFind_2(SortedArray_140771fe0* array, const uint64_t* key)
{
    uint32_t index = 0xffffffff;
    bool found = false;
    int lo = 0;
    if (array->size == 0)
    {
        index = lo;
    }
    else
    {
        int hi = array->size - 1;
        if (hi >= 0)
        {
            do
            {
                if (index != 0xffffffff)
                    break;
                uint64_t kv = *key;
                uint32_t mid = lo + ((hi - lo) >> 1);
                uint64_t k = array->data[mid];
                int c = Compare(kv, k);
                if (c > 0)
                    lo = mid + 1;
                else if (c < 0)
                    hi = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            } while (lo <= hi);
        }
        if (index == 0xffffffff)
            index = lo;
    }
    return found ? index : 0xffffffff;
}
}   // namespace f4m_140771fe0

// @f4 0x140772070
// SortedInsert<BSNavmeshInfo const *,ArrayQuickSortFunctor<BSNavmeshInfo const *>,BSScrapArrayAllocator>   bstarrayalg.inl:336
namespace f4m_140772080 {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const uint64_t& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t SortedInsert_2(SortedArray* entries, const uint64_t& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140772080

// @f4 0x1407720b0
// SortedInsert<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarrayalg.inl:346
namespace f4m_1407720c0 {
class BSNavmeshInfo;
typedef const BSNavmeshInfo* NavmeshInfoPointer;

class ScrapHeap;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1407720c0
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<NavmeshInfoPointer, BSScrapArrayAllocator>&, const NavmeshInfoPointer&);
}   // namespace f4m_1407720c0

// @f4 0x140772160
// BSPathfindingTemporary<BSPathingSolution>::BSPathfindingTemporary<BSPathingSolution>   bspathfind.h:76
namespace f4m_140772170 {
extern "C" void BSPathingSolution_ctor(void* self);
extern "C" void* DAT_142cff770;

struct BSPathfindingTemporary_140772170 {
    void* vtable;
    volatile long refCount;
};

extern "C" BSPathfindingTemporary_140772170* BSPathfindingTemporary_ctor(BSPathfindingTemporary_140772170* self)
{
    BSPathingSolution_ctor(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &DAT_142cff770;
    _InterlockedIncrement(&self->refCount);
    return self;
}
}   // namespace f4m_140772170

// @f4 0x1407721a0
// BSPathfindingTemporary<PathingRequest>::BSPathfindingTemporary<PathingRequest>   bspathfind.h:76
namespace f4m_1407721b0 {
extern unsigned char DAT_142cff728[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequest_ctor(void* object);

Object* BSPathfindingTemporary_ctor_2(Object* object)
{
    PathingRequest_ctor(object);
    object->unknown000 = DAT_142cff728;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace f4m_1407721b0

// @f4 0x1407721d0
// BSPathfindingTemporary<PathingRequestClosePoint>::BSPathfindingTemporary<PathingRequestClosePoint>   bspathfind.h:76
namespace f4m_1407721e0 {
extern unsigned char DAT_142cff788[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequestClosePoint_ctor(void* object);

Object* BSPathfindingTemporary_ctor_3(Object* object)
{
    PathingRequestClosePoint_ctor(object);
    object->unknown000 = DAT_142cff788;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace f4m_1407721e0

// @f4 0x140772200
// BSPathfindingTemporary<PathingRequestSafeStraightLine>::BSPathfindingTemporary<PathingRequestSafeStraightLine>   bspathfind.h:76
namespace f4m_140772210 {
extern unsigned char DAT_142cff6d8[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequestSafeStraightLine_ctor(void* object);

Object* BSPathfindingTemporary_ctor_4(Object* object)
{
    PathingRequestSafeStraightLine_ctor(object);
    object->unknown000 = DAT_142cff6d8;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace f4m_140772210

// @f4 0x140772230
// BSScrapArray<float>::BSScrapArray<float>   bsscraparray.inl:48
namespace f4m_140772240 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140772240

// @f4 0x140772250
// BSScrapArray<BSNavmeshInfo const *>::BSScrapArray<BSNavmeshInfo const *>   bsscraparray.inl:23
namespace f4m_140772260 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140772260 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140772260* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls140772260* Cls140772260::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140772260

// @f4 0x140772280
// BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray<BSFastNavmeshEdgeHandle>   bsscraparray.inl:48
namespace f4m_140772290 {
void BSTArray_ctor_2(void* apThis);

void* BSScrapArray_ctor_3(void* apThis)
{
	BSTArray_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140772290

// @f4 0x1407722a0
// BSScrapArray<BSFastNavmeshEdgeHandle>::BSScrapArray<BSFastNavmeshEdgeHandle>   bsscraparray.inl:23
namespace f4m_1407722b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407722b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407722b0* BSScrapArray_ctor_4();
};

extern void BSTArrayBase_ctor(void*);

Cls1407722b0* Cls1407722b0::BSScrapArray_ctor_4()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1407722b0

// @f4 0x1407722d0
// BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray<BSFastNavmeshTriLocation>   bsscraparray.inl:48
namespace f4m_1407722e0 {
void BSTArray_ctor_3(void* apThis);

void* BSScrapArray_ctor_5(void* apThis)
{
	BSTArray_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_1407722e0

// @f4 0x1407722f0
// BSTArray<float,BSScrapArrayAllocator>::BSTArray<float,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140772300 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _140772300_Functor {
    void* vtbl;
    void* target;
};

struct _140772300_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _140772300_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_140772300_Arr* __fastcall _140772300_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _140772300_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 4)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_140772300

// @f4 0x140772380
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140772390 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140772390 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140772390* BSTArray_ctor_4();
};

extern void BSTArrayBase_ctor(void*);

Cls140772390* Cls140772390::BSTArray_ctor_4()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140772390

// @f4 0x1407723b0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointe   bstarray.inl:56
namespace f4m_1407723c0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_1407723c0

// @f4 0x140772410
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_140772420 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct BSScrapArrayAllocator_140318750 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

struct Functor_140318750 {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator_140318750* BSTArray_ctor_2(BSScrapArrayAllocator_140318750* self, uint32_t capacity, uint32_t size)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->size);
    Functor_140318750 functor;
    functor.vtable = &DAT_142c49db8;
    uint32_t allocCount = capacity > size ? capacity : size;
    self->size = 0;
    functor.allocator = self;
    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, allocCount, 0x18);
    if (ok && size != 0) {
        self->size = size;
    }
    return self;
}
}   // namespace f4m_140772420

// @f4 0x1407724a0
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1407724b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407724b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407724b0* BSTArray_ctor_5();
};

extern void BSTArrayBase_ctor(void*);

Cls1407724b0* Cls1407724b0::BSTArray_ctor_5()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1407724b0

// @f4 0x1407724d0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_1407724e0 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _1407724e0_Functor {
    void* vtbl;
    void* target;
};

struct _1407724e0_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _1407724e0_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_1407724e0_Arr* __fastcall _1407724e0_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _1407724e0_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 32)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_1407724e0

// @f4 0x140772580
// BSTDefaultScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCo   bstscattertable.h:1679
namespace f4m_140772590 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140772590

// @f4 0x1407725b0
// BSTHashMap<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable>::BSTHashMap<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCoun   bsthashmap.h:455
namespace f4m_1407725c0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1407725c0

// @f4 0x1407725d0
// BSTHashMapBase<BSTHashMapTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiv   bsthashmap.h:153
namespace f4m_1407725e0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1407725e0

// @f4 0x1407725f0
// BSTScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatt   bstscattertable.h:1593
namespace f4m_140772600 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140772600

// @f4 0x140772610
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:1012
namespace f4m_140772620 {
extern char DAT_143744554;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_143744554;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140772620

// @f4 0x140772ac0
// PathingCoverLocation::PathingCoverLocation
namespace f4m_140772ad0 {
// src: PDB 1.10.155
struct PathingCoverLocation
{
    void *__vftable;                // 0x00
    BSPathingLocation CellLoc;      // 0x08
    NiPoint3 LeftVertex;            // 0x38
    NiPoint3 RightVertex;           // 0x44
    NiPoint3 EdgeDirection;         // 0x50
    unsigned __int8 cCoverHeight;   // 0x5c
    bool bStandCover;               // 0x5d
    bool bHigherThanCrouch;         // 0x5e
    bool bLeftEdgeOpen;             // 0x5f
    bool bRightEdgeOpen;            // 0x60
    unsigned __int8 cEdge;          // 0x61
    unsigned __int8 cState;         // 0x62
};

extern const unsigned char DAT_142cff6b0[];
void BSPathingLocation_ctor_3(BSPathingLocation *self, const BSPathingLocation *that);

// PathingCoverLocation::PathingCoverLocation  // src: PDB 1.10.155
PathingCoverLocation *PathingCoverLocation_ctor(PathingCoverLocation *self, const PathingCoverLocation *that)
{
    const BSPathingLocation *thatCell = that != nullptr
        ? (const BSPathingLocation *)((const char *)that + 8)
        : nullptr;
    BSPathingLocation_ctor_3((BSPathingLocation *)((char *)self + 8), thatCell);
    self->__vftable = (void *)DAT_142cff6b0;
    self->LeftVertex.x = that->LeftVertex.x;
    self->LeftVertex.y = that->LeftVertex.y;
    self->LeftVertex.z = that->LeftVertex.z;
    self->RightVertex.x = that->RightVertex.x;
    self->RightVertex.y = that->RightVertex.y;
    self->RightVertex.z = that->RightVertex.z;
    self->EdgeDirection.x = that->EdgeDirection.x;
    self->EdgeDirection.y = that->EdgeDirection.y;
    self->EdgeDirection.z = that->EdgeDirection.z;
    self->cCoverHeight = that->cCoverHeight;
    self->bStandCover = that->bStandCover;
    self->bHigherThanCrouch = that->bHigherThanCrouch;
    self->bLeftEdgeOpen = that->bLeftEdgeOpen;
    self->bRightEdgeOpen = that->bRightEdgeOpen;
    self->cEdge = that->cEdge;
    self->cState = that->cState;
    return self;
}
}   // namespace f4m_140772ad0

// @f4 0x140772be0
// BSPathfindingTemporary<PathingRequestClosePoint>::~BSPathfindingTemporary<PathingRequestClosePoint>   bspathfind.h:92
namespace f4m_140772bf0 {
struct Object;
class Type1_140;

struct Member148_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	volatile long u8;
	char pad0c[0x134];
	Type1_140* p140;
	Member148_Object k148;
};

class Type1_140
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_142cff788[];
void BSPathingLocation_dtor(void*);
void PathingRequest_dtor(Object*);

void BSPathfindingTemporary_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cff788;
	_InterlockedDecrement(&apThis->u8);
	BSPathingLocation_dtor(&apThis->k148);
	Type1_140* v0 = apThis->p140;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	PathingRequest_dtor(apThis);
}
}   // namespace f4m_140772bf0

// @f4 0x140772c40
// BSPathfindingTemporary<PathingRequestSafeStraightLine>::~BSPathfindingTemporary<PathingRequestSafeStraightLine>   bspathfind.h:92
namespace f4m_140772c50 {
extern "C" void* DAT_142cff6d8;
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);

struct RefCounted_140772c50 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140772c50 {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[0x134];
    void* ptr140;
    uint8_t unk148[0x148];
};

extern "C" void BSPathfindingTemporary_dtor_2(Cls_140772c50* self)
{
    self->vtable = &DAT_142cff6d8;
    _InterlockedDecrement(&self->refCount);
    BSPathingLocation_dtor(self->unk148);
    RefCounted_140772c50* p = static_cast<RefCounted_140772c50*>(self->ptr140);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    PathingRequest_dtor(self);
}
}   // namespace f4m_140772c50

// @f4 0x140772ca0
// BSScrapArray<float>::~BSScrapArray<float>
namespace f4m_140772cb0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void FloatArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140772cb0

// @f4 0x140772cd0
// BSScrapArray<BSFastNavmeshEdgeHandle>::~BSScrapArray<BSFastNavmeshEdgeHandle>
namespace f4m_140772ce0 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_2();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFastNavmeshEdgeHandleArrayScrap::BSScrapArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140772ce0

// @f4 0x140772d00
// BSScrapArray<BSFastNavmeshTriLocation>::~BSScrapArray<BSFastNavmeshTriLocation>
namespace f4m_140772d10 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
struct BSFastNavmeshTriLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_3();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFastNavmeshTriLocationArrayScrap::BSScrapArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140772d10

// @f4 0x140772d30
// BSTArray<float,BSScrapArrayAllocator>::~BSTArray<float,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140772d40 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140772d40

// @f4 0x140772d60
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPoint   bstarray.inl:155
namespace f4m_140772d70 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedEntry {
    void* key;
    RefCountedObject* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_dtor(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                RefCountedObject* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140772d70

// @f4 0x140772de0
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::~BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140772df0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140772df0

// @f4 0x140772e10
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::~BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140772e20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140772e20

// @f4 0x140773080
// PathingRequestClosePoint::~PathingRequestClosePoint
namespace f4m_140773090 {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);

struct RefCounted_140773090 {
    const void* vtable;
    volatile long refCount;
};

extern "C" void PathingRequestClosePoint_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x148);
    RefCounted_140773090* obj = *reinterpret_cast<RefCounted_140773090**>(p + 0x140);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*ReleaseFunc)(RefCounted_140773090*, int);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(const_cast<void*>(obj->vtable));
            func(obj, 1);
        }
    }
    PathingRequest_dtor(self);
}
}   // namespace f4m_140773090

// @f4 0x1407730d0
// PathingRequestSafeStraightLine::~PathingRequestSafeStraightLine
namespace f4m_1407730e0 {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);

struct RefCounted_140773090 {
    const void* vtable;
    volatile long refCount;
};

extern "C" void PathingRequestSafeStraightLine_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x148);
    RefCounted_140773090* obj = *reinterpret_cast<RefCounted_140773090**>(p + 0x140);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*ReleaseFunc)(RefCounted_140773090*, int);
            ReleaseFunc func = *reinterpret_cast<ReleaseFunc*>(const_cast<void*>(obj->vtable));
            func(obj, 1);
        }
    }
    PathingRequest_dtor(self);
}
}   // namespace f4m_1407730e0

// @f4 0x140773110
// BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140773120 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140773120 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140773120 {
    RefCounted140773120* object;

    SmartPointer140773120* BSTSmartPointer_op_assign_2(const SmartPointer140773120& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140773120* SmartPointer140773120::BSTSmartPointer_op_assign_2(const SmartPointer140773120& other)
{
    RefCounted140773120* newObject = other.object;
    RefCounted140773120* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140773120

// @f4 0x140773150
// BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140773160 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_3(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_3(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140773160

// @f4 0x140773190
// BSTSmartPointer<PathingSpace,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1407731a0 {
struct RefCounted_1407731a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(int mode);

    uint32_t field08;
};

struct RefSlot_1407731a0
{
    RefCounted_1407731a0* object;
};

RefSlot_1407731a0* BSTSmartPointer_op_assign_4(RefSlot_1407731a0* slot, RefCounted_1407731a0* incoming)
{
    RefCounted_1407731a0* previous = slot->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement((long*)&incoming->field08);

        slot->object = incoming;

        if (previous != 0 && _InterlockedDecrement((long*)&previous->field08) == 0)
            previous->unk18(1);
    }

    return slot;
}
}   // namespace f4m_1407731a0

// @f4 0x140773680
// `anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSScrapArrayAllocator>::operator()   pathfind.cpp:1032
namespace f4m_140773690 {
// addr: 0x140773690
// src: Fallout 4 PC_PDB_2019 0x140773690

class BSScrapArrayAllocator;
class BSNavmeshInfo;

struct NavmeshInfoArray_140773690 {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t pad14;
    BSTArrayBase base;

    const BSNavmeshInfo** GetData() const { return static_cast<const BSNavmeshInfo**>(pBuffer); }

    uint32_t Find(const BSNavmeshInfo* apItem) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == apItem)
                index = i;
        }
        return index;
    }

    uint32_t Add(const BSNavmeshInfo* apItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(this));
        uint32_t index = base.AddUninitialized(functor, uiBufferSize, sizeof(const BSNavmeshInfo*));
        ::new (&GetData()[index]) const BSNavmeshInfo*(apItem);
        return index;
    }
};

struct FetchConnectedNavmeshinfoFunctor_140773690 {
    NavmeshInfoArray_140773690* pArray;

    uint32_t FetchConnectedNavmeshinfoFunctor_op_call(const BSNavmeshInfo& arInfo);
};

uint32_t FetchConnectedNavmeshinfoFunctor_140773690::FetchConnectedNavmeshinfoFunctor_op_call(const BSNavmeshInfo& arInfo)
{
    uint32_t result = 0;
    if (pArray->Find(&arInfo) == 0xFFFFFFFF) {
        pArray->Add(&arInfo);
        result = 1;
    }
    return result;
}
}   // namespace f4m_140773690

// @f4 0x140773720
// `anonymous namespace'::FetchConnectedNavmeshinfoFunctor<BSTArrayHeapAllocator>::operator()   pathfind.cpp:1032
namespace f4m_140773730 {
class BSNavmeshInfo;

struct NavmeshInfoArray {
    void* data;
    uint32_t capacity;
    uint32_t pad_c;
    uint32_t size;

    const BSNavmeshInfo** GetData() const { return static_cast<const BSNavmeshInfo**>(data); }

    uint32_t Find(const BSNavmeshInfo* apItem) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == apItem)
                index = i;
        }
        return index;
    }

    uint32_t Add(const BSNavmeshInfo* apItem)
    {
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>((uint8_t*)this + 0x10);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(this));
        uint32_t index = base->AddUninitialized(functor, capacity, sizeof(const BSNavmeshInfo*));
        ::new (&GetData()[index]) const BSNavmeshInfo*(apItem);
        return index;
    }
};

struct FetchConnectedNavmeshinfoFunctor {
    NavmeshInfoArray* pArray;

    uint32_t FetchConnectedNavmeshinfoFunctor_op_call_2(const BSNavmeshInfo& arInfo);
};

uint32_t FetchConnectedNavmeshinfoFunctor::FetchConnectedNavmeshinfoFunctor_op_call_2(const BSNavmeshInfo& arInfo)
{
    uint32_t result = 0;
    if (pArray->Find(&arInfo) == 0xFFFFFFFF) {
        pArray->Add(&arInfo);
        result = 1;
    }
    return result;
}
}   // namespace f4m_140773730

// @f4 0x1407737c0
// `anonymous namespace'::FetchNavmeshInfo<BSScrapArrayAllocator>::operator()   pathfind.cpp:1600
namespace f4m_1407737d0 {
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapPtrArray_1407737d0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

void* BSNavmesh_QNavmeshInfo(void* value);

int FetchNavmeshInfo_op_call(ScrapPtrArray_1407737d0** self, void** source)
{
    void* value = BSNavmesh_QNavmeshInfo(*source);
    ScrapPtrArray_1407737d0* array = *self;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        void** item = array->data + index;
        if (item)
            *item = value;
    }
    return 1;
}
}   // namespace f4m_1407737d0

// @f4 0x140773840
// `anonymous namespace'::FetchNavmeshInfo<BSTArrayHeapAllocator>::operator()   pathfind.cpp:1600
namespace f4m_140773850 {
struct Resolved;
struct SourceItem {
    void* source;
};
Resolved* BSNavmesh_QNavmeshInfo(void* source);

struct ResolvedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ResolveCollector {
    uint32_t FetchNavmeshInfo_op_call_2(SourceItem* item);

    ResolvedArray* results;
};

// Resolves the item and appends it; always continues.
uint32_t ResolveCollector::FetchNavmeshInfo_op_call_2(SourceItem* item) {
    Resolved* resolved = BSNavmesh_QNavmeshInfo(item->source);
    ResolvedArray* array = results;
    uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), array->allocator.capacity, sizeof(Resolved*));
    if (index != 0xffffffff) {
        Resolved** slot = static_cast<Resolved**>(array->allocator.data) + index;
        if (slot) {
            *slot = resolved;
        }
    }
    return 1;
}
}   // namespace f4m_140773850

// @f4 0x1407738c0
// `anonymous namespace'::FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> >::operator()   pathfind.cpp:1574
namespace f4m_1407738d0 {
struct FUN_1407738d0_Element {
    uint8_t base[8];
    volatile long refCount;
};

struct FUN_1407738d0_Pointer {
    FUN_1407738d0_Element* object;
};

struct FUN_1407738d0_Array {
    FUN_1407738d0_Pointer* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

// Appends a smart pointer to the heap-allocated array, taking a reference on its object; always reports success.
uint32_t FetchNavmeshPtr_op_call(FUN_1407738d0_Array** arrayPointer, const FUN_1407738d0_Pointer* value)
{
    FUN_1407738d0_Array* array = *arrayPointer;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff) {
        FUN_1407738d0_Pointer* slot = &array->data[index];
        if (slot) {
            slot->object = value->object;
            if (value->object) {
                _InterlockedIncrement(&value->object->refCount);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1407738d0

// @f4 0x140773930
// `anonymous namespace'::FetchNavmeshPtr<BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32> >::operator()   pathfind.cpp:1574
namespace f4m_140773940 {
extern "C" void* BSTObjectArena_Reserve(void* self);

struct RefCounted_140773940 {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

extern "C" int32_t FetchNavmeshPtr_op_call_2(void** self, RefCounted_140773940** out)
{
    void* result = BSTObjectArena_Reserve(*self);
    if (result != nullptr) {
        RefCounted_140773940* value = *out;
        *reinterpret_cast<RefCounted_140773940**>(result) = value;
        RefCounted_140773940* reloaded = *out;
        if (reloaded != nullptr) {
            _InterlockedIncrement(&reloaded->refCount);
        }
    }
    return 1;
}
}   // namespace f4m_140773940

// @f4 0x140773970
// NavMeshArray::NonDeletedWrapper<`anonymous namespace'::FetchNavmeshInfo<BSScrapArrayAllocator> >::operator()   navmesharray.h:127
namespace f4m_140773980 {
// addr: 0x140773980
// src: Fallout 4 PC_PDB_2019 0x140773980

class BSScrapArrayAllocator;

struct NiRefObject_140773980 {
    virtual void DeleteThis(int aiFlags);
    long m_uiRefCount;

    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis(1);
    }
};

struct BSNavmesh_140773980 : NiRefObject_140773980 {
};

struct TESForm_140773980 {
    virtual void V00();
    char pad08[0x08];
    uint32_t iFormFlags;
    char pad14[0x28 - 0x14];

    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

struct NavMesh_140773980 : TESForm_140773980, BSNavmesh_140773980 {
};

template <class T>
struct NiPointer_140773980 {
    T* m_pObject;

    NiPointer_140773980(T* apObject) : m_pObject(apObject) {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    template <class U>
    NiPointer_140773980(const NiPointer_140773980<U>& aspObject) : m_pObject(aspObject.m_pObject) {
        if (aspObject.m_pObject)
            _InterlockedIncrement(&aspObject.m_pObject->m_uiRefCount);
    }
    ~NiPointer_140773980() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

struct NavmeshInfo_140773980;

// NavMeshInfoMap lookup
NavmeshInfo_140773980* BSNavmesh_QNavmeshInfo(BSNavmesh_140773980* apNavmesh) throw();

struct InfoArray_140773980 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;

    void Add(NavmeshInfo_140773980* item) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(this));
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
        if (index != 0xFFFFFFFF)
            ::new (&static_cast<NavmeshInfo_140773980**>(data)[index]) NavmeshInfo_140773980*(item);
    }
};

struct FetchNavmeshInfo_140773980 {
    InfoArray_140773980* pArray;
};

struct NonDeletedWrapper_140773980 {
    FetchNavmeshInfo_140773980* pFunctor;

    uint32_t NavMeshArray_NonDeletedWrapper_op_call_2(const NiPointer_140773980<NavMesh_140773980>& aspNavmesh) throw();
};

uint32_t NonDeletedWrapper_140773980::NavMeshArray_NonDeletedWrapper_op_call_2(const NiPointer_140773980<NavMesh_140773980>& aspNavmesh) throw()
{
    if (!aspNavmesh.m_pObject->IsDeleted()) {
        NiPointer_140773980<BSNavmesh_140773980> spNavmesh(aspNavmesh);
        FetchNavmeshInfo_140773980* pFetch = pFunctor;
        NavmeshInfo_140773980* pInfo = BSNavmesh_QNavmeshInfo(spNavmesh.m_pObject);
        pFetch->pArray->Add(pInfo);
    }
    return 1;
}
}   // namespace f4m_140773980

// @f4 0x140773d80
// `anonymous namespace'::FetchNavmeshPtrIntoScrapMap::operator()   pathfind.cpp:1625
namespace f4m_140773d90 {
class Key_140773d90 {
public:
    virtual void Dummy0();
    virtual uint32_t GetHash();
};

struct ScatterTable_1407755b0 {
    char pad00[0x20];
    void* entries;                  // 0x20

    void Rehash();
};

struct Inner_140773d90 {
    char pad00[8];
    ScatterTable_1407755b0 table;   // 0x08
};

struct Owner_140773d90 {
    Inner_140773d90* inner;         // 0x00

    uint32_t FetchNavmeshPtrIntoScrapMap_op_call(Key_140773d90** key);
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t hash, uint32_t seed) throw();
bool BSTScatterTableKernel_SetAt(ScatterTable_1407755b0* table, void* entries, uint32_t index, uint32_t* hash, Key_140773d90** key, void* out) throw();

uint32_t Owner_140773d90::FetchNavmeshPtrIntoScrapMap_op_call(Key_140773d90** key)
{
    bool slot;
    uint32_t hash = (*key)->GetHash();
    ScatterTable_1407755b0* t = &inner->table;
    uint32_t result;
    BSCRC32_GenerateCRC_2(&result, hash, 0);
    uint32_t index = result;
    while (!BSTScatterTableKernel_SetAt(t, t->entries, index, &hash, key, &slot))
        t->Rehash();
    return 1;
}
}   // namespace f4m_140773d90

// @f4 0x140773e60
// BSPathfindingTemporary<BSPathingSolution>::`scalar deleting destructor'
namespace f4m_140773e70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_142cff770[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingSolution_dtor(Object2*, int);

void* BSPathfindingTemporary_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cff770;
    Object2* sub = (Object2*)&apArg1->m8;
    _InterlockedDecrement((long*)&sub->m0);
    BSPathingSolution_dtor(sub, apArg2);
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
}   // namespace f4m_140773e70

// @f4 0x140773ed0
// BSPathfindingTemporary<PathingRequest>::`scalar deleting destructor'
namespace f4m_140773ee0 {
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142cff728;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct BSPathfindingTemporary_PathingRequest {
    void* vtable;
    volatile long refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" BSPathfindingTemporary_PathingRequest* BSPathfindingTemporary_scalar_deleting_destructor_2(BSPathfindingTemporary_PathingRequest* self, uint32_t flags)
{
    self->vtable = &DAT_142cff728;
    _InterlockedDecrement(&self->refCount);
    PathingRequest_dtor(self);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140773ee0

// @f4 0x140773f40
// BSPathfindingTemporary<PathingRequestClosePoint>::`scalar deleting destructor'
namespace f4m_140773f50 {
// Reference: saved FNV nimaterialcolorcontroller.cpp retained child/base/free lifecycle; target includes self-count decrement and embedded cleanup.
struct Child {virtual ~Child();long count;};inline void Release(Child* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct Member {void* field0;void BSPathingLocation_dtor();};struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern const unsigned char DAT_142cff788[];
class PathingRequestClosePoint;
// src: original RTTI BSPathfindingTemporary<PathingRequestClosePoint>. Explicit ABI prefix; member148 extent not asserted.
template<class Request>struct BSPathfindingTemporary {const void* vtable;long references;unsigned fieldc;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
Child* child;Member member;void PathingRequest_dtor();BSPathfindingTemporary* BSPathfindingTemporary_scalar_deleting_destructor_3(unsigned);};
template<> BSPathfindingTemporary<PathingRequestClosePoint>* BSPathfindingTemporary<PathingRequestClosePoint>::BSPathfindingTemporary_scalar_deleting_destructor_3(unsigned flags){vtable=DAT_142cff788;_InterlockedDecrement(&references);member.BSPathingLocation_dtor();Release(child);PathingRequest_dtor();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_140773f50

// @f4 0x140773fe0
// BSPathfindingTemporary<PathingRequestSafeStraightLine>::`scalar deleting destructor'
namespace f4m_140773ff0 {
// Sibling family: own task1022; independently checked target instructions, request type and vtable binding.
// Reference: saved FNV nimaterialcolorcontroller.cpp retained child/base/free lifecycle; target includes self-count decrement and embedded cleanup.
struct Child {virtual ~Child();long count;};inline void Release(Child* p){if(p && !_InterlockedDecrement(&p->count))delete p;}
struct Member {void* field0;void BSPathingLocation_dtor();};struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;extern const unsigned char DAT_142cff6d8[];
class PathingRequestSafeStraightLine;
// src: original RTTI BSPathfindingTemporary<PathingRequestSafeStraightLine>. Explicit ABI prefix; member148 extent not asserted.
template<class Request>struct BSPathfindingTemporary {const void* vtable;long references;unsigned fieldc;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
Child* child;Member member;void PathingRequest_dtor();BSPathfindingTemporary* BSPathfindingTemporary_scalar_deleting_destructor_4(unsigned);};
template<> BSPathfindingTemporary<PathingRequestSafeStraightLine>* BSPathfindingTemporary<PathingRequestSafeStraightLine>::BSPathfindingTemporary_scalar_deleting_destructor_4(unsigned flags){vtable=DAT_142cff6d8;_InterlockedDecrement(&references);member.BSPathingLocation_dtor();Release(child);PathingRequest_dtor();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_140773ff0

// @f4 0x140774080
// BSTEventSink<CellAttachDetachEvent>::`scalar deleting destructor'
namespace f4m_140774090 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff5b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff5b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140774090

// @f4 0x1407740d0
// BSTScatterTableEntry<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1407740e0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_1407740e0)(void*, int);

struct RefCounted_1407740e0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1407740e0_Struct {
    uint64_t unk00;
    RefCounted_1407740e0* ptr08;
    uint64_t unk10;
};

extern "C" FUN_1407740e0_Struct* BSTScatterTableEntry_scalar_deleting_destructor(FUN_1407740e0_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted_1407740e0* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_1407740e0 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1407740e0>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1407740e0

// @f4 0x140774150
// BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >::`scalar deleting destructor'
namespace f4m_140774160 {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager DAT_1438cc980;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* BSTTuple_scalar_deleting_destructor(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace f4m_140774160

// @f4 0x1407741c0
// BSPathingCellManager::`scalar deleting destructor'
namespace f4m_1407741d0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint8_t DAT_142cff558;
extern "C" uint64_t DAT_145a060e0;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct BSPathingCellManager_1407741d0 {
    void* vtable;
};

extern "C" BSPathingCellManager_1407741d0* BSPathingCellManager_scalar_deleting_destructor(BSPathingCellManager_1407741d0* self, uint8_t flags)
{
    self->vtable = &DAT_142cff558;
    DAT_145a060e0 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1407741d0

// @f4 0x140774220
// Pathing::`scalar deleting destructor'
namespace f4m_140774230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Pathing_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Pathing_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Pathing_dtor(apArg1, apArg2);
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
}   // namespace f4m_140774230

// @f4 0x140774280
// PathingCoverLocation::`scalar deleting destructor'
namespace f4m_140774290 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cff6b0[];
void BSPathingLocation_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* PathingCoverLocation_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142cff6b0;
    BSPathingLocation_dtor(self + 1);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140774290

// @f4 0x140774350
// BSTArray<TESObjectCELL *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140774360 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};



unsigned int BSTArray_Add_6(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	}
	return r0;
}
}   // namespace f4m_140774360

// @f4 0x1407743b0
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1407743c0 {
// src: modding community (Buffout 4 PDB)
class BSNavmeshInfo;

class ScrapHeap;

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSNavmeshInfo*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSNavmeshInfoPtrArrayScrap::Add(BSNavmeshInfo*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
    new (&static_cast<BSNavmeshInfo**>(data)[index]) BSNavmeshInfo*(static_cast<BSNavmeshInfo*&&>(item));
    return index;
}
}   // namespace f4m_1407743c0

// @f4 0x140774410
// BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140774420 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_7(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140774420

// @f4 0x140774470
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140774480 {
// ParentSpaceNode
struct ParentSpaceNode {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const ParentSpaceNode& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t ParentSpaceNodeArray::Add(const ParentSpaceNode& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ParentSpaceNode));
    if (index != (uint32_t)-1) {
        new (&static_cast<ParentSpaceNode*>(data)[index]) ParentSpaceNode(item);
    }
    return index;
}
}   // namespace f4m_140774480

// @f4 0x1407744f0
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140774500 {
// addr: 0x140774500
// src: public symbol PC_PDB_2019 0x140774500
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::Add(aValue)

struct NiPoint3_140774500
{
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08

    NiPoint3_140774500(const NiPoint3_140774500& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

struct TeleportLink_140774500
{
    void* pDoor;                     // 0x00
    NiPoint3_140774500 position;     // 0x08
};

struct TeleportLinkArray_140774500 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t BSTArray_Add_8(TeleportLinkArray_140774500* arr, const TeleportLink_140774500& aValue)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, capacity, sizeof(TeleportLink_140774500));
    if (index != 0xffffffff)
    {
        TeleportLink_140774500* element = (TeleportLink_140774500*)arr->data + index;
        if (element)
            new (element) TeleportLink_140774500(aValue);
    }
    return index;
}
}   // namespace f4m_140774500

// @f4 0x140774570
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140774580 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray_140774580 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_9(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray_140774580::BSTArray_Add_9(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(a_item);
    return index;
}
}   // namespace f4m_140774580

// @f4 0x1407745e0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407745f0 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_10(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_1407745f0

// @f4 0x140774650
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140774660 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* BSTObjectArena_Reserve(TargetObject* object, RefCounted** source);

extern "C" long _InterlockedIncrement(long* addend);

uint32_t BSTObjectArena_Add(TargetObject* object, RefCounted** source)
{
    Wrapper* wrapper = BSTObjectArena_Reserve(object, source);
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *source;
        if (*source != NULL)
            _InterlockedIncrement(&(*source)->refCount);
    }
    return object->unknown038 - 1;
}
}   // namespace f4m_140774660

// @f4 0x140774690
// BSTArray<BSNavmeshInfo const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407746a0 {
// Element type of the array; only its pointer is ever stored.
struct BSNavmeshInfo;

// A BSTArray of BSNavmeshInfo pointers: the heap block followed by the element count.
struct BSNavmeshInfoArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BSNavmeshInfoArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BSNavmeshInfo*));
}
}   // namespace f4m_1407746a0

// @f4 0x1407746d0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407746e0 {
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCount;  // BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>

// BSTArray<BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_1407746e0

// @f4 0x140774710
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140774720 {
struct ParentSpaceNode;  // ParentSpaceNode

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ParentSpaceNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(ParentSpaceNode) */);
}
}   // namespace f4m_140774720

// @f4 0x140774750
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140774760 {
struct TeleportLink;  // TeleportLink

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TeleportLinkArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(TeleportLink) */);
}
}   // namespace f4m_140774760

// @f4 0x140774790
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407747a0 {
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1407747a0

// @f4 0x1407747d0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407747e0 {
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSNavmeshBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1407747e0

// @f4 0x140774810
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140774820 {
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
}   // namespace f4m_140774820

// @f4 0x140774880
// BSTArray<float,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140774890 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140774890

// @f4 0x1407748b0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407748c0 {
// BSTArray_Clear_2: empties a heap array of keyed entries: when it has a buffer, releases each entry's counted object
// (the last release deletes it), gives the buffer back when asked, and sets the size to 0. The array uses include/
// BSTArray.h; the entry, its counted pointer and the counted object are private stand-ins in own words.

struct CountedObject
{
    virtual ~CountedObject();

    long refCount;
};

// A pointer that holds one reference to its object.
struct CountedPointer
{
    ~CountedPointer()
    {
        CountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    CountedObject* object;
};

struct KeyedEntry
{
    void* key;
    CountedPointer value;
};

struct KeyedEntryArray
{
    void BSTArray_Clear_2(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void KeyedEntryArray::BSTArray_Clear_2(bool release)
{
    KeyedEntry* entries = static_cast<KeyedEntry*>(allocator.data);
    if (entries)
    {
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size; ++i)
            entries[i].~KeyedEntry();
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1407748c0

// @f4 0x140774930
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140774940 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140774940

// @f4 0x140774960
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140774970 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140774970

// @f4 0x140774a20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140774a30 {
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
}   // namespace f4m_140774a30

// @f4 0x140774ab0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140774ac0 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

struct Entry
{
    uint64_t key;
    RefCountedObject* object;
};

struct EntryArray
{
    Entry* data;
};

void BSTArray_DestructItems(EntryArray* array, uint32_t start, uint32_t count)
{
    Entry* entries = array->data + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCountedObject* object = entries[i].object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace f4m_140774ac0

// @f4 0x140774b60
// BSTHashMapBase<BSTHashMapTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiv   bsthashmap.h:211
namespace f4m_140774b70 {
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
}   // namespace f4m_140774b70

// @f4 0x140774bc0
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:301
namespace f4m_140774bd0 {
struct FormPair {
    __forceinline bool operator==(const FormPair& rhs) const { return first == rhs.first && second == rhs.second; }

    uint32_t first;
    uint32_t second;
};

struct PairEntry {
    FormPair key;
    void* value;
    PairEntry* next;
};

struct PairMap {
    PairEntry* BSTScatterTableKernel_GetAt_2(PairEntry* entries, uint32_t hash, const FormPair* key);

    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    PairEntry* sentinel;
};

// Finds the entry for key in its hash chain.
PairEntry* PairMap::BSTScatterTableKernel_GetAt_2(PairEntry* entries, uint32_t hash, const FormPair* key) {
    PairEntry* result = 0;
    if (entries) {
        PairEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140774bd0

// @f4 0x140774c30
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:1133
namespace f4m_140774c40 {
// BSTScatterTableBase_GetAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140774c40
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value);
};

void Table_140774c40::BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value)
{
	Table_140774c40* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140774c40

// @f4 0x140774d90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTS   bstscattertable.h:236
namespace f4m_140774da0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140774da0

// @f4 0x140774df0
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:236
namespace f4m_140774e00 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_2(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140774e00

// @f4 0x140774ea0
// BSTScatterTableDefaultHashPolicy<PathingCellInfo>::Hash   bstscattertable.h:1634
namespace f4m_140774eb0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140774eb0

// @f4 0x140774f40
// BSTArray<float,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140774f50 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace f4m_140774f50

// @f4 0x140774f80
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140774f90 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140774f90

// @f4 0x140774fc0
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140774fd0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace f4m_140774fd0

// @f4 0x140775000
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140775010 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_4(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_4(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_140775010

// @f4 0x140775040
// BSTArray<float,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140775050 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor4ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x4) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140775050

// @f4 0x1407750a0
// BSTArray<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_1407750b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char DAT_142c49db8;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base1407750b0 {
    uint32_t size;          // +0x00
};

class Cls1407750b0 {
public:
    void* unk00;            // +0x00
    void* unk08;            // +0x08
    void* unk10;            // +0x10
    Base1407750b0 f18;      // +0x18

    void BSTArray_InitialSetup(uint32_t a2, uint32_t a3);
};

struct FunctorF_1407750b0 {
    void* vtbl;
    void* owner;
};

extern bool BSTArrayBase_InitialReserve(Base1407750b0*, FunctorF_1407750b0*, uint32_t, uint32_t);

void Cls1407750b0::BSTArray_InitialSetup(uint32_t a2, uint32_t a3)
{
    FunctorF_1407750b0 functor;
    functor.owner = this;
    f18.size = 0;
    functor.vtbl = &DAT_142c49db8;
    uint32_t m = a2 > a3 ? a2 : a3;
    bool ok = BSTArrayBase_InitialReserve(&f18, &functor, m, 0x18);
    if (ok && a3 != 0) {
        f18.size = a3;
    }
}
}   // namespace f4m_1407750b0

// @f4 0x140775100
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140775110 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor20ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x20) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140775110

// @f4 0x1407751a0
// BSTArray<float,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1407751b0 {
// addr: 0x1407751b0
// src: PC_PDB_2019 0x1407751b0
// src: public symbol name BSTArray<float, BSScrapArrayAllocator>::Insert

class BSScrapArrayAllocator;

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct FloatScrapArray_1407751b0
{
    bool BSTArray_Insert_2(uint32_t aiIndex, const float& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool FloatScrapArray_1407751b0::BSTArray_Insert_2(uint32_t aiIndex, const float& aValue)
{
    bool inserted = BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(float));
    if (inserted)
        new (&static_cast<float*>(data)[aiIndex]) float(aValue);
    return inserted;
}
}   // namespace f4m_1407751b0

// @f4 0x140775210
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_140775220 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert(ScrapArray* array, uint32_t position, void* const& entry)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + position;
        if (slot)
            *slot = entry;
    }
    return inserted;
}
}   // namespace f4m_140775220

// @f4 0x140775290
// BSTArray<PathingCoverLocation,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1407752a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
void* BSTArray_ConstructItems_2(void*, int, int, void*);
unsigned char BSTArrayBase_InsertUninitialized(void*, void*, void*, int, int, int);

int BSTArray_Insert_3(Object* apArg1, int apArg2, void* apArg3)
{
    StackObj30 tmp;
    int value = apArg1->m10;
    void* value2 = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    unsigned char result = BSTArrayBase_InsertUninitialized(&apArg1->m18, &tmp, value2, value, apArg2, 0x68);
    if (result != 0)
    {
        BSTArray_ConstructItems_2(apArg1, apArg2, 1, apArg3);
    }
    return result;
}
}   // namespace f4m_1407752a0

// @f4 0x140775320
// BSTArray<float,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140775330 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t BSTArray_InsertUninitialized(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 4);
    return callResult1;
}
}   // namespace f4m_140775330

// @f4 0x140775360
// BSTArray<BSNavmeshInfo const *,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140775370 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t BSTArray_InsertUninitialized_2(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 8);
    return callResult1;
}
}   // namespace f4m_140775370

// @f4 0x1407753a0
// BSTArray<PathingCoverLocation,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1407753b0 {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t BSTArray_InsertUninitialized_3(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 0x68);
    return callResult1;
}
}   // namespace f4m_1407753b0

// @f4 0x1407753e0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407753f0 {
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCount;  // BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>

// BSTArray<BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUInt64BSTSmartPointerPathingCellBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<unsigned___int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>>) */);
}
}   // namespace f4m_1407753f0

// @f4 0x140775410
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:148
namespace f4m_140775420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140775420

// @f4 0x1407755a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSca   bstscattertable.h:916
namespace f4m_1407755b0 {
struct Entry_1407755b0 {
    uint32_t key;
    uint8_t pad_key[12];
    Entry_1407755b0* next;
};

extern "C" Entry_1407755b0* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_3(void* table, Entry_1407755b0* entries, uint32_t hash, Entry_1407755b0* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable_1407755b0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_1407755b0* entries;
    void Rehash();
};

static inline Entry_1407755b0* AllocEntries_1407755b0(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry_1407755b0) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_1407755b0::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_1407755b0* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_1407755b0* newEntries = AllocEntries_1407755b0(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_1407755b0* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_1407755b0* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_3(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace f4m_1407755b0

// @f4 0x140775670
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:916
namespace f4m_140775680 {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable::Grow  // src: reasoned
    void Grow();
};

void BSTScatterTable::Grow() {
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
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140775680

// @f4 0x140775800
// BSTHashMapBase<BSTHashMapTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiv   bsthashmap.h:238
namespace f4m_140775810 {
struct UnkTable_140775810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140775810
{
    uint64_t unk00;
    UnkTable_140775810 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_140775810* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_140775810* owner, uint64_t* key)
{
    UnkTable_140775810* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140775810

// @f4 0x140775850
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:691
namespace f4m_140775860 {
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
}   // namespace f4m_140775860

// @f4 0x140775870
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140775880 {
// A reference-counted object: vtable at +0, count at +8.  src: reasoned name
struct RefObject {
    void** vtable;     // 0x00
    long refCount;     // 0x08
};

// One 0x10-byte element: an unused word and a counted pointer.
// src: reasoned name
struct Element {
    uint8_t pad00[8];   // 0x00
    RefObject* object;  // 0x08
};

// The array: data at +0, capacity at +8, count at +0x10.
// src: reasoned name
struct Array {
    void* data;          // 0x00
    uint32_t capacity;   // 0x08
    uint32_t pad0c;      // 0x0c
    BSTArrayBase base;   // 0x10
};

// Destroys `count` elements at `first` and compacts the tail into the hole.
// src: reasoned name
void BSTArray_RemoveFast(Array* self, uint32_t first, uint32_t count)
{
    uint32_t tail = self->base.size - first - count;
    uint32_t move = count;
    if (tail < count)
        move = tail;

    Element* element = &((Element*)self->data)[first];
    for (uint32_t i = 0; i < count; ++i) {
        RefObject* object = element[i].object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            reinterpret_cast<void (*)(RefObject*, uint32_t)>(object->vtable[0])(object, 1);
    }

    self->base.MoveItems(self->data, first, self->base.size - move, move,
                         sizeof(Element));
    self->base.size -= count;
}
}   // namespace f4m_140775880

// @f4 0x140775930
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:1159
namespace f4m_140775940 {
struct HashMap_140775940
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_140775940* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_140775940* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140775940

// @f4 0x140775980
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140775990 {
struct PoolBlock_140775990
{
    void* items[32];
    PoolBlock_140775990* next;
};

struct BlockPool_140775990
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140775990** tailLink;
    PoolBlock_140775990* current;
    PoolBlock_140775990* freeList;
    void** cursor;
    PoolBlock_140775990* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140775990* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_140775990* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140775990* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140775990*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140775990));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140775990

// @f4 0x140775a60
// BSTArray<ParentSpaceNode,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140775a70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_140775a70

// @f4 0x140775aa0
// BSTArray<TeleportLink,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140775ab0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_140775ab0

// @f4 0x140775ae0
// BSTArray<PathingCoverLocation,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140775af0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 104);
}
}   // namespace f4m_140775af0

// @f4 0x140775b40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTS   bstscattertable.h:370
namespace f4m_140775b50 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140775b50

// @f4 0x140775c90
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:370
namespace f4m_140775ca0 {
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

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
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
}   // namespace f4m_140775ca0

// @f4 0x140775de0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSca   bstscattertable.h:1077
namespace f4m_140775df0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140775df0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140775df0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140775df0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140775df0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140775df0

// @f4 0x140775e70
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:1077
namespace f4m_140775e80 {
struct HashMap_140775e80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140775e80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140775e80* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140775e80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140775e80

// @f4 0x142a652b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a652c0 {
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
}   // namespace f4m_142a652c0

// @f4 0x142a652e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a652f0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a652f0

// @f4 0x142a652f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a65300 {
extern char destroy_MaxKeyValue;
void atexit_f(void *object);

void init_MaxKeyValue() { atexit_f(&destroy_MaxKeyValue); }
}   // namespace f4m_142a65300

// @f4 0x142a65300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a65310 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a65310

// @f4 0x142a65310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a65320 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a65320

// @f4 0x142a65320
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a65330 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a65330

// @f4 0x142a65330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a65340 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a65340

// @f4 0x142a65340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a65350 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a65350

// @f4 0x142a65350
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a65360 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a65360

// @f4 0x142a65370
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a65380 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a65380

// @f4 0x142a65390
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a653a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a653a0

// @f4 0x142a653a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a653b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a653b0

// @f4 0x142a653c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a653d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a653d0

// @f4 0x142a653e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a653f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a653f0

// @f4 0x142a65400
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a65410 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a65410

// @f4 0x142a65420
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a65430 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a060d4;
extern float DAT_145a060d8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a060d4 = fBS2HkScaleSC_f;
    DAT_145a060d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a65430

// @f4 0x142a65450
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a65460 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a060c4;
extern float DAT_145a060c8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a060c4 = fHk2BSScaleSC;
    DAT_145a060c8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a65460

// @f4 0x142bbdf50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbdf60 {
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
void DestroyNiPtrArray_142bbdf60() {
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
}   // namespace f4m_142bbdf60

// @f4 0x142bbdfb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbdfc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bbdfc0

// @f4 0x142bbdfc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbdfd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbdfd0

// @f4 0x142bbdfd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbdfe0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbdfe0

// @f4 0x142bbdfe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbdff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbdff0

// @f4 0x142bbdff0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbe000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbe000

// @f4 0x142bbe000
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbe010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbe010
