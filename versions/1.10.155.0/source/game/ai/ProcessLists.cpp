#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include "NiRefObject.h"
#include "Actor.h"
#include "Setting.h"
#include "AIProcess.h"
#include "BSSimpleList.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include <new>
#include <utility>
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <cstdint>
#include "NiPointer.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <string.h>
#include <Windows.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x140f02c90
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140f02ca0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140f02ca0

// @f4 0x140f02cb0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140f02cc0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f02cc0

// @f4 0x140f02cf0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140f02d00 {
struct Pair140f02d00 { int value; };

Pair140f02d00* lambda_3917b636_ctor(Pair140f02d00* self, Pair140f02d00* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f02d00

// @f4 0x140f02d00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f02d10 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f02d10

// @f4 0x140f02d50
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f02d60 {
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
}   // namespace f4m_140f02d60

// @f4 0x140f02da0
// IMovementControllerNPCFunctor::~IMovementControllerNPCFunctor   processlists.cpp:209
namespace f4m_140f02db0 {
// src: RTTI
class IMovementControllerNPCFunctor
{
public:
    IMovementControllerNPCFunctor() {}
    virtual ~IMovementControllerNPCFunctor();

    void IMovementControllerNPCFunctor_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IMovementControllerNPCFunctor::IMovementControllerNPCFunctor_dtor()
{
    this->IMovementControllerNPCFunctor::IMovementControllerNPCFunctor();
}
}   // namespace f4m_140f02db0

// @f4 0x140f02dc0
// ActorRelativeToPlayer::GetNActors   processlists.cpp:639
namespace f4m_140f02dd0 {
struct Entry_140f02dd0
{
    uint32_t id;
    float value;
};

struct Buffer_140f02dd0
{
    Entry_140f02dd0 entries[64];
};

struct ID_140f02dd0
{
    uint32_t value;
    ID_140f02dd0(uint32_t v) : value(v) {}
    ID_140f02dd0(const ID_140f02dd0& o) : value(o.value) {}
};

extern uint32_t ActorRelativeToPlayer_uiFront;      // active buffer
extern uint32_t ActorRelativeToPlayer_uiCount[];    // entry count per buffer
extern Buffer_140f02dd0 ActorRelativeToPlayer_ActorsA[];

uint32_t ActorRelativeToPlayer_GetNActors(uint32_t* out, uint32_t maxCount, float threshold, bool (*filter)(const ID_140f02dd0&))
{
    uint32_t buffer = ActorRelativeToPlayer_uiFront;
    Entry_140f02dd0* entry = ActorRelativeToPlayer_ActorsA[buffer].entries;
    uint32_t n = maxCount;
    uint32_t count = ActorRelativeToPlayer_uiCount[buffer];
    if (count < n)
        n = count;
    uint32_t found = 0;
    while (n != 0)
    {
        --n;
        if (!(entry->value < threshold)) break;
        if (!filter || filter(ID_140f02dd0(entry->id)))
        {
            uint32_t i = found++;
            out[i] = entry->id;
        }
        ++entry;
    }
    return found;
}
}   // namespace f4m_140f02dd0

// @f4 0x140f02e60
// ProcessLists::ProcessLists   processlists.cpp:2112
namespace f4m_140f02e70 {
extern "C" __declspec(dllimport) void *__stdcall
CreateSemaphoreA(void *, long, long, const char *);
extern "C" __declspec(dllimport) int __stdcall
QueryPerformanceFrequency(__int64 *);
extern __int64 iPerformanceCounterFrequency;
extern float DAT_14372bc40;
struct ProcessLists;
extern ProcessLists *DAT_1458cee98;
struct MemoryContext {
  volatile unsigned category;
};
extern __declspec(thread) MemoryContext etMemContextS;
struct PositionPlayerEvent;
template <class T> struct BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual unsigned ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits {
  typedef T Value;
};
template <class Traits>
struct BSTSingletonSDMBase
    : Traits,
      BSTSingletonSDMOpStaticBuffer<typename Traits::Value> {};
template <class T>
struct BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
  BSTSingletonSDM() { DAT_1458cee98 = static_cast<T *>(this); }
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
template <class T> struct ProcessArray {
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
  ProcessArray() {
    BSTArrayHeapAllocator_ctor(&block);
    BSTArrayBase_ctor(&count);
  }
};
struct ActorHandle {
  unsigned value;
  ActorHandle() : value(0) {}
};
struct TempEffect;
struct SyncQueueObj;
template <class T> struct ProcessList {
  T value;
  void *next;
  ProcessList() : value(), next(0) {}
};
struct ProcessLock {
  volatile BSSpinLock state;
  ProcessLock() {
    state.owningThread = 0;
    state.lockCount = 0;
  }
};
struct BSSemaphore {
  void *handle;
  BSSemaphore(long start, long max) {
    handle = CreateSemaphoreA(0, start, max, 0);
  }
};
struct ProcessLists : BSTEventSink<PositionPlayerEvent>,
                      BSTSingletonSDM<ProcessLists> {
  virtual ~ProcessLists();
  virtual unsigned ProcessEvent(const PositionPlayerEvent &,
                                BSTEventSource<PositionPlayerEvent> *);
  ProcessLists();
  BSSemaphore movementSemaphore;
  float crimeUpdateTimer, removeExcessDeadTimer;
  int numberHighActors, numberFullyEnabledHighActors, crimeNumber;
  ActorHandle statDetect;
  bool runDetection, showDetectionStats, processHigh, processLow;
  bool processMHigh, processMLow, processSchedules, showSubtitle,
      updatingLowList;
  float secondsPassedNoProcess;
  ProcessArray<ActorHandle> high, low, middleHigh, middleLow;
  ProcessArray<ActorHandle> *allProcess[4];
  void *globalCrimes[7];
  ProcessArray<TempEffect *> globalEffects;
  ProcessLock globalLock;
  ProcessArray<TempEffect *> magicEffects;
  ProcessLock magicLock;
  ProcessArray<TempEffect *> interfaceEffects;
  ProcessLock interfaceLock;
  ProcessList<void *> muzzleFlashes;
  ProcessArray<ActorHandle> tempShouldMoves;
  ProcessList<ActorHandle> aliveActors, idleChatterActors, randomDialogueActors;
  ProcessArray<ActorHandle> initPackageLocations;
  ProcessLock packageLock;
  ProcessArray<ActorHandle> initAnimPositions;
  ProcessArray<SyncQueueObj *> syncPositions;
  float playerActionCommentTimer, playerKnockObjectCommentTimer;
  unsigned currentLowActor, currentMiddleHighActor, currentMiddleLowActor;
  bool runSchedules, runMovement, runAnimations, updateActorsInPlayerCell;
};
ProcessLists::ProcessLists()
    : movementSemaphore(0, 40), crimeUpdateTimer(0), numberHighActors(0),
      numberFullyEnabledHighActors(0), crimeNumber(0), runDetection(true),
      showDetectionStats(false), processHigh(true), processLow(true),
      processMHigh(true), processMLow(true), processSchedules(true),
      showSubtitle(false), updatingLowList(false), secondsPassedNoProcess(0),
      globalLock(), magicLock(), interfaceLock(), packageLock(),
      playerActionCommentTimer(0), playerKnockObjectCommentTimer(0),
      currentLowActor(0), currentMiddleHighActor(0), currentMiddleLowActor(0),
      runSchedules(true), runMovement(true), runAnimations(true),
      updateActorsInPlayerCell(false) {
  memset(globalCrimes, 0, sizeof(globalCrimes));
  removeExcessDeadTimer = DAT_14372bc40;
  allProcess[0] = &high;
  allProcess[1] = &middleHigh;
  allProcess[2] = &middleLow;
  allProcess[3] = &low;
  QueryPerformanceFrequency(&iPerformanceCounterFrequency);
  unsigned previous = etMemContextS.category;
  etMemContextS.category = previous;
}
}   // namespace f4m_140f02e70

// @f4 0x140f03150
// ProcessLists::~ProcessLists   processlists.cpp:2129
namespace f4m_140f03160 {
// src: PC_PDB_2019 0x140f03160

// ProcessLists destructor: frees the seven global crime lists, clears the
// queued lists and the static arrays, then destroys every member array.

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle) throw();

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_1458cee98;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

static inline void HeapFree(void* memory)
{
    MemoryManager* heap = &DAT_1438cc980;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(heap, &DAT_1438cce00);
    heap->Deallocate(memory, false);
}

class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();

    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement((long*)&refCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    uint32_t refCount;
};

class BSIntrusiveRefCounted_FUN_140f03160 {
public:
    virtual ~BSIntrusiveRefCounted_FUN_140f03160() throw();

    uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefHandle()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESForm_FUN_140f03160 {
public:
    virtual ~TESForm_FUN_140f03160();

    void* unk08;
    void* unk10;
    void* unk18;
};

class TESObjectREFR : public TESForm_FUN_140f03160, public BSHandleRefObject {
};

struct RefPointer {
    NiRefObject* ptr;

    ~RefPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

struct OwnedPointer {
    BSIntrusiveRefCounted_FUN_140f03160* ptr;

    ~OwnedPointer()
    {
        BSIntrusiveRefCounted_FUN_140f03160* object = ptr;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            delete object;
    }
};

struct RefEntry {
    TESObjectREFR* ref;
    uint64_t unk08;

    ~RefEntry()
    {
        if (ref)
            ref->DecRefHandle();
    }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        T* items = (T*)data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }

    ~BSTArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct DetectionArray_FUN_140f1aa10 : BSTArrayHeapAllocator, BSTArrayBase {
};

void BSTArray_DestructItems(DetectionArray_FUN_140f1aa10* array, uint32_t first, uint32_t count) throw();

struct ProcessItem_FUN_140f501a0 {
    uint64_t unk00;
};

void Crime_dtor(ProcessItem_FUN_140f501a0* item) throw();

struct ProcessListNode_FUN_1400aa840 {
    ProcessItem_FUN_140f501a0* item;
    ProcessListNode_FUN_1400aa840* next;
};

void BSSimpleList_dtor(ProcessListNode_FUN_1400aa840* node) throw();

static inline bool HasItem(const ProcessListNode_FUN_1400aa840* list)
{
    return list->item != 0;
}

struct QueueNode_FUN_140f187e0 {
    uint32_t count;
    QueueNode_FUN_140f187e0* next;

    ~QueueNode_FUN_140f187e0();

    static void operator delete(void* memory) { HeapFree(memory); }

    __forceinline void Clear()
    {
        while (next) {
            QueueNode_FUN_140f187e0* rest = next->next;
            next->next = 0;
            delete next;
            next = rest;
        }
        count = 0;
    }
};

void BSSimpleList_dtor_2(QueueNode_FUN_140f187e0* node) throw();

inline QueueNode_FUN_140f187e0::~QueueNode_FUN_140f187e0()
{
    BSSimpleList_dtor_2(this);
}

struct Map_FUN_140f18740 {
    void* unk00;
    void* unk08;
};

void BSSimpleList_dtor_3(Map_FUN_140f18740* map) throw();

struct MapHolder {
    Map_FUN_140f18740 map;

    ~MapHolder() { BSSimpleList_dtor_3(&map); }
};

struct ThreadEvent {
    void* handle;

    ~ThreadEvent() { CloseHandle(handle); }
};

template <class Q>
__forceinline void ClearQueue(Q& arQueue)
{
    while (arQueue.next) {
        Q* rest = arQueue.next->next;
        arQueue.next->next = 0;
        delete arQueue.next;
        arQueue.next = rest;
    }
    arQueue.count = 0;
}

extern DetectionArray_FUN_140f1aa10 DAT_145ac8ed8;
extern BSTArray<RefEntry> ProcessListJobs_ActorProcessDataA;
extern BSTArray<uint32_t> ProcessListJobs_MFJobDataA;
extern BSTArray<RefPointer> ProcessListJobs_RagdollVelUpdateDataA;

struct PositionPlayerEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

struct ProcessListsSingleton {
    ~ProcessListsSingleton() { DAT_1458cee98 = 0; }
};

class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public ProcessListsSingleton {
public:
    virtual ~ProcessLists() throw();
    virtual int ProcessEvent(const PositionPlayerEvent& event, void* source);

    uint64_t unk08;
    ThreadEvent MovementSyncSema;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTArray<uint32_t> HighActorHandleArray;
    BSTArray<uint32_t> LowActorHandleArray;
    BSTArray<uint32_t> MiddleHighActorHandleArray;
    BSTArray<uint32_t> MiddleLowActorHandleArray;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    ProcessListNode_FUN_1400aa840* GlobalCrimeListArray[7];
    BSTArray<RefPointer> GlobalTempEffectA;
    uint64_t unk110;
    BSTArray<RefPointer> MagicEffectA;
    uint64_t unk130;
    BSTArray<RefPointer> InterfaceEffectA;
    uint64_t unk150;
    MapHolder ReferenceMuzzleFlashList;
    BSTArray<uint32_t> TempShouldMoveArray;
    QueueNode_FUN_140f187e0 AliveActorList;
    QueueNode_FUN_140f187e0 IdleChatterActorList;
    QueueNode_FUN_140f187e0 RandomDialogueActorList;
    BSTArray<uint32_t> InitPackageLocationsQueue;
    uint64_t unk1C8;
    BSTArray<uint32_t> InitAnimPositionQueue;
    BSTArray<OwnedPointer> SyncPositionQueue;
};

ProcessLists::~ProcessLists() throw()
{
    ProcessListNode_FUN_1400aa840** it = GlobalCrimeListArray;
    ProcessListNode_FUN_1400aa840** end = it + 7;
    for (; it != end; ++it) {
        ProcessListNode_FUN_1400aa840* list = *it;
        while (list && list->item) {
            ProcessItem_FUN_140f501a0* item = list->item;
            Crime_dtor(item);
            HeapFree(item);
            ProcessListNode_FUN_1400aa840* next = list->next;
            if (next) {
                list->next = next->next;
                list->item = next->item;
                next->next = 0;
                BSSimpleList_dtor(next);
                HeapFree(next);
            } else {
                list->item = 0;
            }
        }
        if (list) {
            BSSimpleList_dtor(list);
            HeapFree(list);
        }
    }
    AliveActorList.Clear();
    if (DAT_145ac8ed8.data) {
        BSTArray_DestructItems(&DAT_145ac8ed8, 0, DAT_145ac8ed8.size);
        DAT_145ac8ed8.Deallocate();
        DAT_145ac8ed8.size = 0;
    }
    ProcessListJobs_ActorProcessDataA.Clear();
    ProcessListJobs_MFJobDataA.Clear();
    ProcessListJobs_RagdollVelUpdateDataA.Clear();
    IdleChatterActorList.Clear();
}
}   // namespace f4m_140f03160

// @f4 0x140f03780
// ProcessLists::AddReferenceUnique   processlists.cpp:2168
namespace f4m_140f03790 {
// src: PC_PDB_2019 0x140f03790

class Actor;
class HandleManager;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
struct ActorLayout { char m_pad00[0x20]; BSHandleRefObject m_refObject; };
static inline void releaseRefr(Actor* p) throw() {
    BSHandleRefObject* rc = &((ActorLayout*)p)->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};


template <class T, class Alloc> class BSTArray {
public:
    Alloc m_alloc;
    unsigned int m_size;
};

template <class T, class Alloc>
unsigned int AddUnique(BSTArray<T, Alloc>& arr, const T& item);
extern "C" BSSpinLock DAT_145ac8ed0;
extern "C" unsigned int DAT_145ac8ed4;

enum PROCESS_TYPE { PROCESS_TYPE_DUMMY };

class ProcessLists {
    char m_pad00[0xa0];
    BSTArray<ActorPtrHandle, BSTArrayHeapAllocator >* m_arrays[8];
    char m_pad100[0x536 - 0x100];
public:
    void AddReferenceUnique(ActorPtrHandle ahActor, PROCESS_TYPE aWhichList);
};

// src: PC_PDB_2019 0x140f03790
void ProcessLists::AddReferenceUnique(ActorPtrHandle ahActor, PROCESS_TYPE aWhichList)
{
    DAT_145ac8ed0.Lock();
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    struct ActorRef { Actor* p; };
    ActorRef ar = { spactor };
    if (ar.p) {
        AddUnique<ActorPtrHandle, BSTArrayHeapAllocator>(*m_arrays[aWhichList], ahActor);
        releaseRefr(ar.p);
    }
    DAT_145ac8ed0.Unlock();
}
}   // namespace f4m_140f03790

// @f4 0x140f03840
// ProcessLists::AddReference   processlists.cpp:2151
namespace f4m_140f03850 {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : uiHandle(r.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& r) const { return uiHandle == r.uiHandle; }
    uint32_t uiHandle;
};

class Actor;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& r) : H(r) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(const T& item) const
    {
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < size && idx == (uint32_t)-1; ++i)
            if (((T*)data)[i] == item)
                idx = i;
        return idx;
    }
    void Push(const T& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(this);
        uint32_t idx = AddUninitialized(f, capacity, sizeof(T));
        if (idx != (uint32_t)-1)
        {
            T* p = (T*)data + idx;
            if (p)
                *(uint32_t*)p = item.uiHandle;
        }
    }
};

enum PROCESS_TYPE {};

extern BSSpinLock DAT_145ac8ed0;

class ProcessLists
{
public:
    void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);

    char pad[0xa0];
    HandleArray<ActorHandle>* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x140f03850
void ProcessLists::AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList)
{
    DAT_145ac8ed0.Lock();
    if (AllProcessArrays[aWhichList]->Find(ahActor) == (uint32_t)-1)
        AllProcessArrays[aWhichList]->Push(ahActor);
    DAT_145ac8ed0.Unlock();
}
}   // namespace f4m_140f03850

// @f4 0x140f03940
// ProcessLists::RemoveReference   processlists.cpp:2190
namespace f4m_140f03950 {
// The engine's global lock guarding the owner's arrays.  src: reasoned name
extern "C" BSSpinLock DAT_145ac8ed0;

// The global lock's acquire side.  src: traced callee
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);

// Removes a run of elements from an int array.  src: traced callee
extern "C" void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);

// One int array: the heap allocator block followed by the shared array base.
// src: reasoned name
struct IntArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The owner holding one array per index.  src: reasoned name
struct Owner {
    char pad00[0xa0];
    IntArray* arrays[1];              // +0xa0
};

// Removes the first occurrence of a value from one of the owner's indexed
// arrays, under the global lock.  src: reasoned name
void ProcessLists_RemoveReference(Owner* self, const int32_t* value, int index)
{
    BSSpinLock_Lock(&DAT_145ac8ed0, 0);

    if (index < 4 && index != -1) {
        IntArray* array = self->arrays[index];

        int found = -1;
        for (uint32_t i = 0; i < array->base.size; ++i) {
            if (found != -1)
                break;
            if (((int32_t*)array->allocator.data)[i] == *value)
                found = i;
        }

        if (found != -1)
            BSTArray_RemoveFast(array, found, 1);
    }

    // Release the global lock: the last holder clears the owner as well.
    DAT_145ac8ed0.Unlock();
}
}   // namespace f4m_140f03950

// @f4 0x140f03c40
// ProcessLists::ProcessEvent   processlists.cpp:940
namespace f4m_140f03c50 {
// Reasoned: an event sink: handles events of kind 4; always continues.
struct FUN_140f03c50_Sink
{
    void ProcessLists_RemoveStaleHandles(const int32_t* kind);
    int32_t ProcessLists_ProcessEvent(const int32_t* kind);
};

int32_t FUN_140f03c50_Sink::ProcessLists_ProcessEvent(const int32_t* kind)
{
    if (*kind == 4)
        ProcessLists_RemoveStaleHandles(kind);
    return 0;
}
}   // namespace f4m_140f03c50

// @f4 0x140f048f0
// ProcessLists::QueueLowMovementMessage   processlists.cpp:925
namespace f4m_140f04900 {
extern "C" uint32_t* Actor_GetActorHandle(void* arg, uint32_t* out);
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* arg1, void* arg2);
extern "C" void** Actor_QMovementControllerNPC(void* arg);
extern "C" void MovementControllerNPC_ProcessMessages(void* arg);

extern "C" char DAT_145ace580;
extern "C" char DAT_145aca380;

// ProcessLists_QueueLowMovementMessage: 117 bytes.
extern "C" void ProcessLists_QueueLowMovementMessage(void* arg1, void* arg2)
{
    (void)arg1;
    uint32_t value;
    uint32_t* pValue = Actor_GetActorHandle(arg2, &value);
    void* ptr = BSTLocklessQueue_PtrMultiProdCons_Next(&DAT_145ace580);
    if (ptr != nullptr) {
        *(uint32_t*)ptr = *pValue;
        BSTLocklessQueue_PtrMultiProdCons_Add(&DAT_145aca380, ptr);
        return;
    }

    void** obj = Actor_QMovementControllerNPC(arg2);
    if (*obj != nullptr) {
        MovementControllerNPC_ProcessMessages(*Actor_QMovementControllerNPC(arg2));
    }
}
}   // namespace f4m_140f04900

// @f4 0x140f04990
// ProcessLists::UpdateNonHighActors   processlists.cpp:2274
namespace f4m_140f049a0 {
// src: PC_PDB_2019 0x140f049a0
// ProcessLists::UpdateNonHighActors (Game/ai/ProcessLists.cpp)

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	uint32_t GetSize() const { return size; }
};

class Actor;
// BSPointerHandle<Actor> (the handle value)
typedef uint32_t ActorHandle;

class Calendar;
// Calendar::GetHour (not bound by name)
float Calendar_GetHour(Calendar* apCalendar);
// Calendar::pinstanceS
extern Calendar* DAT_1458d0ac0;

// Counter decremented and event signalled after the list updates (runtime-initialized)
extern long LowListIndex_Active;
extern void* LowListIndex_EndEvent;

class LowListIndex
{
public:
	LowListIndex(float afUnknown, float afHour, bool abSleeping, float afSecondsPassed, unsigned int auiCount);
	static void Reset();

	unsigned int uiIndex;
};

class ProcessLists
{
public:
	enum LevelFlags
	{
		LOW = 1,
		MIDDLE_LOW = 2,
		MIDDLE_HIGH = 4,
	};

	void UpdateNonHighActors(float afSecondsPassed, bool abSleeping, LevelFlags aeFlags);
	void UpdateMiddleHighList(bool abForce);
	void UpdateMiddleLowList(bool abForce);
	void LowMovementMessages();

protected:
	void DoUpdateLowList(bool abForce);

public:
	void* pSinkVtbl00;
	void* pSingleton08;
	void* pMovementSyncSema10;
	float fCrimeUpdateTimer;
	float fRemoveExcessDeadTimer;
	int iNumberHighActors;
	int iNumberFullyEnabledHighActors;
	int iCrimeNumber;
	unsigned int hStatdetect;
	bool bRunDetection;
	bool bShowDetectionStats;
	bool bProcessHigh;
	bool bProcessLow;
	bool bProcessMHigh;
	bool bProcessMLow;
	bool bProcessSche;
	bool bShowSubtitle;
	bool bUpdatingLowList;
	float fSecondsPassedNoProcess;
	BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
	BSTArray<ActorHandle, BSTArrayHeapAllocator> LowActorHandleArray;
};

void ProcessLists::UpdateNonHighActors(float afSecondsPassed, bool abSleeping, LevelFlags aeFlags)
{
	LowListIndex::Reset();
	// 20.0f
	LowListIndex Indexer(20.0f, Calendar_GetHour(DAT_1458d0ac0), abSleeping, afSecondsPassed, LowActorHandleArray.GetSize());
	if (aeFlags & MIDDLE_HIGH)
		UpdateMiddleHighList(false);
	if (aeFlags & MIDDLE_LOW)
		UpdateMiddleLowList(false);
	if (aeFlags & LOW)
		DoUpdateLowList(false);
	_InterlockedDecrement(&LowListIndex_Active);
	SetEvent(LowListIndex_EndEvent);
	if (aeFlags & LOW)
		LowMovementMessages();
}
}   // namespace f4m_140f049a0

// @f4 0x140f04a70
// ProcessLists::UpdateLowList   processlists.cpp:897
namespace f4m_140f04a80 {
uint64_t ProcessLists_UpdateMiddleLowList(uint64_t, uint32_t);
uint64_t ProcessLists_DoUpdateLowList(uint64_t, uint32_t);

extern volatile long LowListIndex_Active;
extern uint64_t LowListIndex_StartEvent;
extern uint64_t LowListIndex_EndEvent;

void ProcessLists_UpdateLowList(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x214);
    if (value1 == 0) {
        return;
    }
    _InterlockedIncrement(&LowListIndex_Active);
    const uint64_t value3 = LowListIndex_StartEvent;
    static_cast<uint32_t>(WaitForSingleObjectEx(reinterpret_cast<void*>(value3), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu)), static_cast<BOOL>(0)));
    ProcessLists_UpdateMiddleLowList(arg1, 0);
    ProcessLists_DoUpdateLowList(arg1, 0);
    _InterlockedDecrement(&LowListIndex_Active);
    const uint64_t value8 = LowListIndex_EndEvent;
    static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value8)));
    return;
}
}   // namespace f4m_140f04a80

// @f4 0x140f04ae0
// ProcessLists::UpdateLowListHelp   processlists.cpp:914
namespace f4m_140f04af0 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void ProcessLists_DoUpdateLowList(void* self, uint32_t flags);
extern "C" void* LowListIndex_StartEvent;
extern "C" void* LowListIndex_EndEvent;
extern "C" volatile long LowListIndex_Active;

struct Cls_140f04af0 {
    uint8_t unk00[0x214];
    uint8_t flag214;
};

extern "C" void ProcessLists_UpdateLowListHelp(Cls_140f04af0* self)
{
    if (self->flag214 == 0) {
        return;
    }
    _InterlockedIncrement(&LowListIndex_Active);
    WaitForSingleObjectEx(LowListIndex_StartEvent, 0xFFFFFFFFU, 0);
    ProcessLists_DoUpdateLowList(self, 0);
    _InterlockedDecrement(&LowListIndex_Active);
    SetEvent(LowListIndex_EndEvent);
}
}   // namespace f4m_140f04af0

// @f4 0x140f05020
// ProcessLists::UpdateActorsMovementImmediate   processlists.cpp:2431
namespace f4m_140f05030 {
template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
    uint32_t bits;
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface;
template <class T> class NiPointer;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    void GetSmartPointer(NiPointer<T>& result) const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}

    T* get() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Handle>
void BSPointerHandle<T, Handle>::GetSmartPointer(NiPointer<T>& result) const {
    BSPointerHandle copy(*this);
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(copy, result);
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

enum BUMP_TYPE { BUMP_NONE = -1 };

class AIProcess {
public:
    void SetBumped(BUMP_TYPE bumpType);
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t unknown08[8];
    uint32_t formFlags;
    uint8_t unknown14[12];

    bool IgnoresMovement() const { return (formFlags >> 21) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
public:
    void UpdateMovement(float delta);

    uint8_t unknown30[0x2a0];
    uint32_t boolFlags;
    bool ProcessesMovement() const { return (boolFlags >> 1) & 1; }
    bool SkipsMovement() const { return (boolFlags >> 9) & 1; }
    uint8_t unknown2d4[0x2c];
    AIProcess* currentProcess;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;
    const_iterator begin() const {
        if (!size)
            return const_iterator();
        return static_cast<const T*>(this->data);
    }
    const_iterator end() const {
        if (!size)
            return const_iterator();
        return static_cast<const T*>(this->data) + size;
    }
};

class ProcessLists {
public:
    void UpdateActorsMovementImmediate(float delta) const;

private:
    uint8_t unknown00[0x40];
    BSTArray<BSPointerHandle<Actor> > highActorHandles;
    uint8_t unknown58[0x1bd];
    bool updateHighActors;
};

// src: PC_PDB_2019 0x140f05030
void ProcessLists::UpdateActorsMovementImmediate(float delta) const {
    if (!updateHighActors)
        return;

    auto first = highActorHandles.begin();
    const auto last = highActorHandles.end();
    for (; first != last; ++first) {
        NiPointer<Actor> resolved;
        (*first).GetSmartPointer(resolved);
        if (Actor* actor = resolved.get()) {
            if (!actor->SkipsMovement() && !actor->IgnoresMovement() && actor->ProcessesMovement()) {
                if (AIProcess* process = actor->currentProcess) {
                    process->SetBumped(BUMP_NONE);
                    actor->UpdateMovement(delta);
                }
            }
            actor->DecRefCount();
        }
    }
}
}   // namespace f4m_140f05030

// @f4 0x140f05140
// ProcessLists::UpdateActorsMovementPlayerSleepWait   processlists.cpp:2451
namespace f4m_140f05150 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Actor;

struct HandleArray_140f05150
{
    uint32_t* data;     // 0x00
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10

    uint32_t* begin() { return size == 0 ? 0 : data; }
    uint32_t* end() { return size == 0 ? 0 : data + size; }
};

class ActorRef_140f05150
{
public:
    char pad00[0x20];
    class Handle {
    public:
        virtual void Slot0();
        virtual void DeleteThis() throw();
        volatile long count;
        void DecRefHandle() throw()
        {
            if ((AtomicDecrement(&count) & 0x3ff) == 0)
                DeleteThis();
        }
    } handle;   // 0x20
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, ActorRef_140f05150** out);
// Actor::UpdateLowMovement
void Actor_UpdateLowMovement(ActorRef_140f05150* actor, float afDelta);

class ProcessLists
{
public:
    char pad00[0x40];
    HandleArray_140f05150 HighActorHandleArray;     // 0x40
    char pad58[0x215 - 0x58];
    bool bUpdateActorsInPlayerCell;                 // 0x215

    void UpdateActorsMovementPlayerSleepWait(float afDelta) const;
};

// src: PC_PDB_2019 0x140f05150
void ProcessLists::UpdateActorsMovementPlayerSleepWait(float afDelta) const
{
    if (bUpdateActorsInPlayerCell)
    {
        HandleArray_140f05150& arr = const_cast<HandleArray_140f05150&>(HighActorHandleArray);
        uint32_t* it = arr.begin();
        uint32_t* last = arr.end();
        for (; it != last; ++it)
        {
            uint32_t hactor = *it;
            ActorRef_140f05150* spactor = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(&hactor, &spactor);
            ActorRef_140f05150* actor = spactor;
            if (actor)
            {
                Actor_UpdateLowMovement(actor, afDelta);
                actor->handle.DecRefHandle();
            }
        }
    }
}
}   // namespace f4m_140f05150

// @f4 0x140f05210
// ProcessLists::Update3DAfterResting   processlists.cpp:5230
namespace f4m_140f05220 {
// The handle-counted base embedded in a reference.
struct BSHandleRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();

    void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

struct BaseForm {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;

    bool IsFlag13Set() const { return (flags >> 13) & 1; }
};

struct RefComponent {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual int GetState();
};

struct Record_1400e4680;
bool IsStateByteOne(const void* owner, const Record_1400e4680* record);

struct Ref {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88(void* target, bool flag);
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void* Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void Unk_AA();
    virtual void Unk_AB();
    virtual void Unk_AC();
    virtual void Unk_AD();
    virtual void Unk_AE();
    virtual void Unk_AF();
    virtual void Unk_B0();
    virtual void Unk_B1();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void Unk_B7();
    virtual void Unk_B8();
    virtual void Unk_B9();
    virtual bool Unk_BA();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    BaseForm* baseForm;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    RefComponent component;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    void* unk300;
};

struct HandleArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern void* tes_f;
extern void* DAT_1458cee90;
void BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t* handle, Ref** out);
void AIProcess_CheckforNewPackage(void* manager, Ref* ref, bool flag);
void Actor_ClearPath(Ref* ref);
bool TES_IsCellLoaded(void* owner, BaseForm* form, bool flag);
bool TESObjectCELL_CheckRefWants3D(BaseForm* form, Ref* ref);
void TESObjectCELL_AddReference(BaseForm* form, Ref* ref, bool flag);
void Actor_InitializeChairBedQuickPosition(Ref* ref);
bool TESObjectREFR_IsCellAttached(Ref* ref);
void AIProcess_InitActorAnimPose(void* manager, Ref* ref);

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    HandleArray* lists[4];

    void ProcessLists_Update3DAfterResting();
};

void Owner::ProcessLists_Update3DAfterResting() {
    for (HandleArray* list : lists) {
        if (!list) {
            continue;
        }
        for (uint32_t i = 0; i < list->base.size; ++i) {
            Ref* found = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_2(static_cast<uint32_t*>(list->alloc.data) + i, &found);
            Ref* ref = found;
            if (!ref) {
                continue;
            }
            if (ref->unk300) {
                AIProcess_CheckforNewPackage(ref->unk300, ref, true);
            }
            Actor_ClearPath(ref);
            BaseForm* base = ref->baseForm;
            if (base && base->IsFlag13Set()) {
                if (ref->Unk_BA()) {
                    i = 0;
                }
            } else if (ref->Unk_8C() && (!base || !TES_IsCellLoaded(tes_f, base, false))) {
                ref->Unk_88(nullptr, true);
            } else if (!ref->Unk_8C() && !IsStateByteOne(DAT_1458cee90, reinterpret_cast<const Record_1400e4680*>(ref)) && base &&
                       TES_IsCellLoaded(tes_f, base, true) && TESObjectCELL_CheckRefWants3D(base, ref)) {
                TESObjectCELL_AddReference(base, ref, false);
                Actor_InitializeChairBedQuickPosition(ref);
                i = 0;
            } else if (ref->Unk_8C() && TESObjectREFR_IsCellAttached(ref) && !IsStateByteOne(DAT_1458cee90, reinterpret_cast<const Record_1400e4680*>(ref)) &&
                       ref->unk300 && ref->component.GetState() == 0) {
                AIProcess_InitActorAnimPose(ref->unk300, ref);
            }
            ref->handleRef.DecRefHandle();
        }
    }
}
}   // namespace f4m_140f05220

// @f4 0x140f05510
// ProcessLists::UpdateLowProcessStaticGameTimeValues   processlists.cpp:2228
namespace f4m_140f05520 {
// src: imports anonymous namespace 0x140f05520, settings cache refresh.

extern "C" void* DAT_1458d0ac0;

float Calendar_GetHour(void* setting);
int32_t Calendar_GetYear(void* setting);
int32_t Calendar_GetMonth(void* setting);
int32_t Calendar_GetDay(void* setting);

extern "C" float AIProcess_fCurrentGameHour;
extern "C" int32_t AIProcess_iCurrentGameYear;
extern "C" int32_t AIProcess_eCurrentGameMonth;
extern "C" uint8_t AIProcess_cCurrentGameDay;

void ProcessLists_UpdateLowProcessStaticGameTimeValues()
{
    AIProcess_fCurrentGameHour = Calendar_GetHour(DAT_1458d0ac0);
    AIProcess_iCurrentGameYear = Calendar_GetYear(DAT_1458d0ac0);
    AIProcess_eCurrentGameMonth = Calendar_GetMonth(DAT_1458d0ac0);
    AIProcess_cCurrentGameDay = (uint8_t)Calendar_GetDay(DAT_1458d0ac0);
}
}   // namespace f4m_140f05520

// @f4 0x140f05d80
// ProcessLists::ProcessInitPackageLocationsQueue   processlists.cpp:3476
namespace f4m_140f05d90 {
class Actor;
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
template<class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};
template<class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T *pCurrent;
    BSTArrayIterator(T *p) : pCurrent(p) {}
    T &operator*() const { return *pCurrent; }
    BSTArrayIterator &operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator &rhs) const { return pCurrent != rhs.pCurrent; }
};
template<class T> class HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T *begin() { return !size ? 0 : static_cast<T *>(data); }
    T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
    T *erase(iterator it) {
        unsigned index = static_cast<unsigned>(it.pCurrent - static_cast<T *>(data));
        if (size == 1) {
            if (data) size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
        it.pCurrent = !size ? 0 : static_cast<T *>(data) + index;
        return it.pCurrent;
    }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
};
class BSPathingSolution {
public:
    long refCount;
};
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSActorPathingMessage {
public:
    unsigned type;
    BSPathingRequest *request;
    BSPathingSolution *solution;
    BSActorPathingMessage();
    ~BSActorPathingMessage() {
        BSPathingSolution *path = solution;
        if (path && !_InterlockedDecrement(&path->refCount)) {
            BSPathingSolution_dtor(path);
            MemoryManager::Instance().Deallocate(path, false);
        }
        BSPathingRequest *pending = request;
        if (pending && !_InterlockedDecrement(&pending->refCount)) delete pending;
    }
};
struct PathingMessageVisitor { BSActorPathingMessage *msg; };
class InitPackageLocationVisitor {};
class ActorPathingQueue;
extern ActorPathingQueue DAT_145ac8ed8;
extern void BSTArray_ConditionalRemove(ActorPathingQueue *, PathingMessageVisitor &, bool);
extern int lambda_fb826251_op_call(InitPackageLocationVisitor *, ActorHandle &, bool &);
enum CALENDAR_MONTH {};
class Calendar { public: unsigned GetYear() const; CALENDAR_MONTH GetMonth() const; };
extern Calendar *DAT_1458d0ac0;
extern float AIProcess_fCurrentGameHour;
extern unsigned AIProcess_iCurrentGameYear;
extern int AIProcess_eCurrentGameMonth;
extern unsigned char AIProcess_cCurrentGameDay;
extern float Calendar_GetHour(const Calendar *);
extern unsigned char Calendar_GetDay(const Calendar *);
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
class ProcessLists {
public:
    char processState[0x1b0];
    HandleArray<ActorHandle> InitPackageLocationsQueue;
    BSSpinLock PackageLocationsQueueLock;
    void ProcessInitPackageLocationsQueue() throw(); // Q14: nonthrowing queue processing
};

// src: PC_PDB_2019 0x140f05d90
void ProcessLists::ProcessInitPackageLocationsQueue() throw() {
    MemoryContext context(0x70);
    PackageLocationsQueueLock.Lock();
    AIProcess_fCurrentGameHour = Calendar_GetHour(DAT_1458d0ac0);
    AIProcess_iCurrentGameYear = DAT_1458d0ac0->GetYear();
    AIProcess_eCurrentGameMonth = DAT_1458d0ac0->GetMonth();
    AIProcess_cCurrentGameDay = Calendar_GetDay(DAT_1458d0ac0);
    BSActorPathingMessage msg;
    PathingMessageVisitor visitor = { &msg };
    BSTArray_ConditionalRemove(&DAT_145ac8ed8, visitor, false);
    InitPackageLocationVisitor init;
    typedef HandleArray<ActorHandle>::iterator Iterator;
    Iterator it = InitPackageLocationsQueue.begin();
    int result = 1;
    while (it != Iterator(InitPackageLocationsQueue.end()) && result == 1) {
        bool remove = false;
        result = lambda_fb826251_op_call(&init, *it, remove);
        if (remove) it = InitPackageLocationsQueue.erase(it);
        else ++it;
    }
    PackageLocationsQueueLock.Unlock();
}
}   // namespace f4m_140f05d90

// @f4 0x140f06080
// ProcessLists::ProcessSyncPositionQueue   processlists.cpp:3624
namespace f4m_140f06090 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140f06090 {
    uint8_t unk00[0x1c8];
    BSSpinLock lock;
    uint8_t unk1d0[0x18];
    uint8_t sub1e8[8];
};

extern "C" void BSTArray_ConditionalRemove_2(void* sub, uint64_t* out, uint8_t flag);

void ProcessLists_ProcessSyncPositionQueue(Obj_140f06090* self) {
    LockGuard guard(&self->lock);
    uint64_t val;
    BSTArray_ConditionalRemove_2(self->sub1e8, &val, 1);
}
}   // namespace f4m_140f06090

// @f4 0x140f060f0
// ProcessLists::InitPackageLocationsStillWaitingP   processlists.cpp:3470
namespace f4m_140f06100 {
extern uint32_t DAT_145ac8ee8;

bool ProcessLists_InitPackageLocationsStillWaitingP()
{
    return DAT_145ac8ee8 != 0;
}
}   // namespace f4m_140f06100

// @f4 0x140f061f0
// ProcessLists::GetAliveActorList   processlists.cpp:2626
namespace f4m_140f06200 {
// src: reasoned - address of subobject at 0x180
void* ProcessLists_GetAliveActorList(void* self)
{
    return (char*)self + 0x180;
}
}   // namespace f4m_140f06200

// @f4 0x140f06200
// ProcessLists::InsertAliveActor   processlists.cpp:2720
namespace f4m_140f06210 {
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }
    bool operator!() const { return !kHandle.uiBits; }
    operator bool() const { return kHandle.uiBits != 0; }

    Handle kHandle;
};

// One slot of the handle table: the handle bits (index 0-20, age 21-25, in use 26) and the object.
struct HandleEntry
{
    unsigned int uiBits;
    NiRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];   // the handle table

// Whether a handle still names a live object.
template <class T>
inline bool IsHandleValid(BSPointerHandle<T> arHandle)
{
    const unsigned int uiHandle = arHandle.kHandle.uiBits;
    const unsigned int uiIndex = uiHandle & 0x1fffff;
    const unsigned int uiEntryBits = BSPointerHandleManager_HandleEntries[uiIndex].uiBits;
    if (!(uiEntryBits & 0x4000000))
        return false;
    if ((uiEntryBits ^ uiHandle) & 0x3e00000)
        return false;
    return (BSPointerHandleManager_HandleEntries[uiIndex].pObject->GetRefCount() >> 11) == uiIndex;
}

// src: Gamebryo (BSSimpleList: a singly linked list whose head node is held in place)
template <class T>
class BSSimpleList
{
public:
    typedef BSSimpleList* (*CreateNodeFunction)(T, void*);

    // The node that holds the item, or null.
    BSSimpleList* Find(const T& arItem)
    {
        for (BSSimpleList* pNode = this; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == arItem)
                return pNode;
        }
        return 0;
    }

    BSSimpleList() : m_item(), m_pkNext(0) {}
    explicit BSSimpleList(const T& arItem) : m_item(arItem), m_pkNext(0) {}

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void* operator new(size_t, void* apWhere) { return apWhere; }

    bool IsEmpty() const { return !m_item; }

    // Puts the item in front; the old head moves into a new second node.
    __forceinline void AddHead(const T& arItem)
    {
        if (!IsEmpty())
        {
            BSSimpleList* pNode = new BSSimpleList(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
            m_item = arItem;
        }
        else
            m_item = arItem;
    }

    T m_item;
    BSSimpleList* m_pkNext;
};

// src: PC_PDB_2019 (ProcessLists, 536 bytes; only the live-actor list is spelled out)
class ProcessLists
{
public:
    void InsertAliveActor(BSPointerHandle<Actor> ahActor);

    char cProcessListsData[0x180];
    BSSimpleList<BSPointerHandle<Actor> > AliveActorList;   // 0x180
    char cProcessListsData2[0x218 - 0x190];
};

// Adds the actor to the list of live actors when its handle is live and it is not listed yet.
// src: PC_PDB_2019 0x140f06210
void ProcessLists::InsertAliveActor(BSPointerHandle<Actor> ahActor)
{
    if (IsHandleValid(ahActor) && !AliveActorList.Find(ahActor) && ahActor)
        AliveActorList.AddHead(ahActor);
}
}   // namespace f4m_140f06210

// @f4 0x140f06300
// ProcessLists::RemoveAliveActor   processlists.cpp:2730
namespace f4m_140f06310 {
void BSSimpleList_Remove(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void ProcessLists_RemoveAliveActor(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSSimpleList_Remove(auiArg0 + 0x180, auiArg1, 0, 0);
}
}   // namespace f4m_140f06310

// @f4 0x140f064e0
// ProcessLists::PopIdleChatterActorList   processlists.cpp:2634
namespace f4m_140f064f0 {

typedef BSSimpleList<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > ActorHandleList;

template <class T>
class NiPointer
{
public:
    T* m_pObject;   // 0x0
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >&, NiPointer<T>&);
};

// src: PDB 1.10.155 (DIALOGUE_TYPE / DIALOGUE_SUBTYPE)
enum DIALOGUE_TYPE
{
    DT_MISCELLANEOUS = 7
};

enum DIALOGUE_SUBTYPE
{
    DST_MISC_IDLE = 0x68
};

class BGSDialogueBranch;
// src: PC_PDB_2019 (AIProcess::ProcessGreet)
bool AIProcess_ProcessGreet(AIProcess* apProcess, Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                   TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abFlag7, bool abFlag8,
                   bool abFlag9, bool abFlag10);

// src: PC_PDB_2019 (AIProcess::GetSoundDelay)
float AIProcess_GetSoundDelay(AIProcess* apProcess);

// src: PC_PDB_2019 (AIProcess::SetIdleChatterTimer)
void AIProcess_SetIdleChatterTimer(AIProcess* apProcess, float afTimer);

// src: PC_PDB_2019 (AIProcess::GetIdleChatterTimer)
float AIProcess_GetIdleChatterTimer(AIProcess* apProcess);

// src: PC_PDB_2019 (BSSimpleList<...>::RemoveAll)
void BSSimpleList_RemoveAll(ActorHandleList* apList, void* apItem, void* apArg);

// src: PDB 1.10.155 (PlayerCharacter derives from Actor; bIdleChatter is bit 0 of the flag byte at 0xe02)
class PlayerCharacter : public Actor
{
public:
    struct ChatterState { unsigned char bIdleChatter : 1; };
    ChatterState& Chatter() { return *reinterpret_cast<ChatterState*>(reinterpret_cast<char*>(this) + 0xe02); }
    bool HasIdleChatter() { return Chatter().bIdleChatter != 0; }
    AIProcess& CurrentProcess() { return *pCurrentProcess; }
};

// src: PDB 1.10.155 (ProcessLists; IdleChatterActorList at 0x190)
class ProcessLists
{
public:
    void PopIdleChatterActorList();

    ActorHandleList& ChatterActors() { return *reinterpret_cast<ActorHandleList*>(reinterpret_cast<char*>(this) + 0x190); }
};

extern NiPointer<PlayerCharacter> pPlayer;   // the player character
extern float DAT_145b5b6d0;               // appTimer.fDelta
extern SettingT<GameSettingCollection> fTimeBetweenIdleChatter;

// src: PC_PDB_2019 0x140f064f0
void ProcessLists::PopIdleChatterActorList()
{
    ActorHandleList& pIdleChatterActorList = ChatterActors();   // 0x190

    // Q14: keep handle resolution separate from the local ownership of the actor.
    NiPointer<Actor> actor;
    if (pIdleChatterActorList.m_pkNext != nullptr || pIdleChatterActorList.m_item.iBits != 0)
    {
        NiPointer<Actor> spActor;
        spActor.m_pObject = nullptr;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pIdleChatterActorList.m_item, spActor);
        actor.m_pObject = spActor.m_pObject;
        if (actor.m_pObject != nullptr && actor.m_pObject->pCurrentProcess != nullptr && !pPlayer.m_pObject->Chatter().bIdleChatter)
        {
            if (AIProcess_ProcessGreet(actor.m_pObject->pCurrentProcess, actor.m_pObject, DT_MISCELLANEOUS, DST_MISC_IDLE,
                              nullptr, nullptr, false, false, true, false)
                && AIProcess_GetSoundDelay(actor.m_pObject->pCurrentProcess) >= 0.0f)
            {
                pPlayer.m_pObject->Chatter().bIdleChatter = 1;
                AIProcess_SetIdleChatterTimer(pPlayer.m_pObject->pCurrentProcess, 0.0f);
            }
        }
        ActorHandleList* pNode = pIdleChatterActorList.m_pkNext;
        if (pNode != nullptr)
        {
            pIdleChatterActorList.m_pkNext = pNode->m_pkNext;
            pIdleChatterActorList.m_item.iBits = pNode->m_item.iBits;
            pNode->m_pkNext = nullptr;
            BSSimpleList_RemoveAll(pNode, nullptr, nullptr);
            MemoryManager::Instance().Deallocate(pNode, false);
        }
        else
        {
            pIdleChatterActorList.m_item.iBits = 0;
        }
        if (actor.m_pObject != nullptr)
            actor.m_pObject->DecRefCount();
    }

    if (pPlayer.m_pObject->HasIdleChatter())
    {
        float fDelta = DAT_145b5b6d0;
        AIProcess& process = pPlayer.m_pObject->CurrentProcess();
        float fTimer = AIProcess_GetIdleChatterTimer(&process);
        AIProcess_SetIdleChatterTimer(&process, fTimer + fDelta);
        AIProcess* pPlayerProcess = pPlayer.m_pObject->pCurrentProcess;
        float fMaxTimer = fTimeBetweenIdleChatter.Float();
        if (AIProcess_GetIdleChatterTimer(pPlayerProcess) > fMaxTimer)
            pPlayer.m_pObject->Chatter().bIdleChatter = 0;
    }
}
}   // namespace f4m_140f064f0

// @f4 0x140f066c0
// ProcessLists::InsertIdleChatterActorList   processlists.cpp:2663
namespace f4m_140f066d0 {
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};

// One slot of the handle table: the handle bits (index 0-20, age 21-25, in use 26) and the object.
struct HandleEntry
{
    unsigned int uiBits;
    NiRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];   // the handle table

// Whether a handle still names a live object.
template <class T>
inline bool IsHandleValid(BSPointerHandle<T> arHandle)
{
    const unsigned int uiHandle = arHandle.kHandle.uiBits;
    const unsigned int uiIndex = uiHandle & 0x1fffff;
    const unsigned int uiEntryBits = BSPointerHandleManager_HandleEntries[uiIndex].uiBits;
    if (!(uiEntryBits & 0x4000000))
        return false;
    if ((uiEntryBits ^ uiHandle) & 0x3e00000)
        return false;
    return (BSPointerHandleManager_HandleEntries[uiIndex].pObject->GetRefCount() >> 11) == uiIndex;
}

// src: Gamebryo (BSSimpleList: a singly linked list whose head node is held in place)
template <class T>
class BSSimpleList
{
public:
    typedef BSSimpleList* (*CreateNodeFunction)(T, void*);

    // The node that holds the item, or null.
    BSSimpleList* Find(const T& arItem)
    {
        for (BSSimpleList* pNode = this; pNode; pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == arItem)
                return pNode;
        }
        return 0;
    }

    void AddTail(const T& arItem, CreateNodeFunction apCreateNode = 0, void* apData = 0);

    T m_item;
    BSSimpleList* m_pkNext;
};

// src: PC_PDB_2019 (ProcessLists, 536 bytes; only the idle-chatter list is spelled out)
class ProcessLists
{
public:
    void InsertIdleChatterActorList(BSPointerHandle<Actor> ahActor);

    char cProcessListsData[0x190];
    BSSimpleList<BSPointerHandle<Actor> > IdleChatterActorList;     // 0x190
    BSSimpleList<BSPointerHandle<Actor> > RandomDialogueActorList;  // 0x1a0
    char cProcessListsData2[0x218 - 0x1b0];
};

// Adds the actor to the idle-chatter list when its handle is live and it is not there yet.
// src: PC_PDB_2019 0x140f066d0
void ProcessLists::InsertIdleChatterActorList(BSPointerHandle<Actor> ahActor)
{
    if (IsHandleValid(ahActor) && !IdleChatterActorList.Find(ahActor))
        IdleChatterActorList.AddTail(ahActor);
}
}   // namespace f4m_140f066d0

// @f4 0x140f06750
// ProcessLists::RemoveIdleChatterActorList   processlists.cpp:2672
namespace f4m_140f06760 {
void BSSimpleList_Remove(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void ProcessLists_RemoveIdleChatterActorList(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSSimpleList_Remove(auiArg0 + 0x190, auiArg1, 0, 0);
}
}   // namespace f4m_140f06760

// @f4 0x140f06770
// ProcessLists::IsInIdleChatterActorList   processlists.cpp:2677
namespace f4m_140f06780 {
struct FUN_140f06780_Node
{
    uint32_t            item; // 0x00
    FUN_140f06780_Node* next; // 0x08
};

// Reasoned: whether the list at 0x190 contains the item.
struct FUN_140f06780_Object
{
    bool ProcessLists_IsInIdleChatterActorList(const uint32_t* item) const;

    uint8_t            unk00[0x190];
    FUN_140f06780_Node list; // 0x190
};

bool FUN_140f06780_Object::ProcessLists_IsInIdleChatterActorList(const uint32_t* item) const
{
    const FUN_140f06780_Node* node = &list;
    while (node && node->item != *item)
        node = node->next;
    return node != NULL;
}
}   // namespace f4m_140f06780

// @f4 0x140f068a0
// ProcessLists::InsertRandomDialogueActorList   processlists.cpp:2700
namespace f4m_140f068b0 {
class Actor {
public:
    char pad[8];
    unsigned int m_handle;
    bool MatchesIndex(unsigned int index) const {
        return (m_handle >> 11) == index;
    }
};

struct HandleEntry {
    unsigned int flags;
    unsigned int pad;
    Actor* object;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other)
        : m_handle(other.m_handle) {}
    bool IsValid() const {
        struct Wrap { unsigned int v; } w = { m_handle };
        unsigned int index = w.v & 0x1fffff;
        HandleEntry* entry = BSPointerHandleManager_HandleEntries + index;
        if ((entry->flags & (1u << 26)) == 0)
            return false;
        if (((entry->flags ^ w.v) & 0x3e00000) != 0)
            return false;
        return entry->object->MatchesIndex(index);
    }
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other)
        : Handle(other) {}
};

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool zeroMemory);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
    friend class ProcessLists;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSSimpleList<ActorHandle> DialogueList;

struct ListNode {
    ActorHandle m_item;
    ListNode* m_pkNext;
    ListNode(const ActorHandle& item) : m_item(item), m_pkNext(0) {}
};

class ProcessLists {
    char pad[0x1a0];
public:
    DialogueList RandomDialogueActorList;
    void InsertRandomDialogueActorList(ActorHandle ahActor);
};

// src: PC_PDB_2019 0x140f068b0
void ProcessLists::InsertRandomDialogueActorList(ActorHandle ahActor)
{
    if (ahActor.IsValid() && ahActor.m_handle != 0) {
        if (RandomDialogueActorList.m_item.m_handle != 0) {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            void* mem = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(0x10, 0, false);
            DialogueList* node = reinterpret_cast<DialogueList*>(mem ? new (mem) ListNode(RandomDialogueActorList.m_item) : 0);
            node->m_pkNext = RandomDialogueActorList.m_pkNext;
            RandomDialogueActorList.m_pkNext = node;
            RandomDialogueActorList.m_item = ahActor;
        } else {
            RandomDialogueActorList.m_item = ahActor;
        }
    }
}
}   // namespace f4m_140f068b0

// @f4 0x140f06990
// ProcessLists::RemoveRandomDialogueActorList   processlists.cpp:2707
namespace f4m_140f069a0 {
void BSSimpleList_Remove(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void ProcessLists_RemoveRandomDialogueActorList(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	BSSimpleList_Remove(auiArg0 + 0x1a0, auiArg1, 0, 0);
}
}   // namespace f4m_140f069a0

// @f4 0x140f069b0
// ProcessLists::IsInRandomDialogueActorList   processlists.cpp:2713
namespace f4m_140f069c0 {
struct Node
{
    uint32_t value;
    uint8_t unknown004[0x4];
    Node* next;
};

struct Object
{
    uint8_t unknown000[0x1a0];
    Node head;
};

bool ProcessLists_IsInRandomDialogueActorList(Object* object, const uint32_t& value)
{
    Node* node = &object->head;
    if (node != nullptr)
    {
        uint32_t target = value;
        while (node != nullptr && node->value != target)
            node = node->next;
    }
    return node != nullptr;
}
}   // namespace f4m_140f069c0

// @f4 0x140f070c0
// ProcessLists::EnableAI   processlists.cpp:2238
namespace f4m_140f070d0 {
void ProcessLists_TurnOffMovementinHigh();

void ProcessLists_EnableAI(void *object, uint8_t value) {
  *reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0x214) = value;
  if (value) {
    return;
  }
  ProcessLists_TurnOffMovementinHigh();
}
}   // namespace f4m_140f070d0

// @f4 0x140f070e0
// ProcessLists::ToggleAI   processlists.cpp:2248
namespace f4m_140f070f0 {
// Reasoned: flips the flag at 0x214; turning it off runs ProcessLists_TurnOffMovementinHigh.
struct FUN_140f070f0_Object
{
    void ProcessLists_TurnOffMovementinHigh();
    void ProcessLists_ToggleAI();

    uint8_t unk000[0x214];
    bool    flag; // 0x214
};

void FUN_140f070f0_Object::ProcessLists_ToggleAI()
{
    flag = !flag;
    if (!flag)
        ProcessLists_TurnOffMovementinHigh();
}
}   // namespace f4m_140f070f0

// @f4 0x140f07100
// ProcessLists::ToggleMovement   processlists.cpp:2256
namespace f4m_140f07110 {
// Reasoned: flips the flag at 0x215.
struct FUN_140f07110_Object
{
    void ProcessLists_ToggleMovement();

    uint8_t unk000[0x215];
    bool    flag; // 0x215
};

void FUN_140f07110_Object::ProcessLists_ToggleMovement()
{
    flag = !flag;
}
}   // namespace f4m_140f07110

// @f4 0x140f07120
// ProcessLists::ToggleAnimation   processlists.cpp:2263
namespace f4m_140f07130 {
// Reasoned: flips the flag at 0x216.
struct FUN_140f07130_Object
{
    void ProcessLists_ToggleAnimation();

    uint8_t unk000[0x216];
    bool    flag; // 0x216
};

void FUN_140f07130_Object::ProcessLists_ToggleAnimation()
{
    flag = !flag;
}
}   // namespace f4m_140f07130

// @f4 0x140f07140
// ProcessLists::UpdateHighListTargets   processlists.cpp:6600
namespace f4m_140f07150 {
// src: PC_PDB_2019 0x140f07150

class Actor;
class HandleManager;
class AIProcess;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

typedef struct {
    void** m_vtable;
    volatile long m_refCount;
} ActorRef;

class Actor {
public:
    char m_pad00[0x10];
    unsigned int m_formFlags;
    char m_pad14[0x0c];
    ActorRef m_refObject;
    char m_pad30[0x2a0];
    unsigned int m_actorFlags;
    char m_pad2d4[0x2c];
    AIProcess* m_currentProcess;
};

static inline void releaseRefr(Actor* p) throw() {
    ActorRef* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(ActorRef*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

class AIProcess {
public:
    void ResetTarget(Actor* p) throw();
};

typedef struct {
    ActorPtrHandle* m_data;
    char m_pad08[0x8];
    unsigned int m_size;
    ActorPtrHandle* begin() const { if (!m_size) return 0; return m_data; }
    ActorPtrHandle* end() const { if (!m_size) return 0; return m_data + m_size; }
} ActorHandleArray;

typedef struct { ActorPtrHandle* p; } ItBox;

class ProcessLists {
    char m_pad00[0x40];
    ActorHandleArray m_high;
    char m_pad58[0x536 - 0x58];
public:
    void UpdateHighListTargets();
};

// src: PC_PDB_2019 0x140f07150
void ProcessLists::UpdateHighListTargets()
{
    ItBox it = { m_high.begin() };
    ItBox* pit = &it;
    ActorPtrHandle* itEnd = m_high.end();
    for (; pit->p != itEnd; ++pit->p)
    {
        ActorPtrHandle hactor = *pit->p;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        Actor* p = spactor;
        if (p)
        {
            AIProcess* ai = p->m_currentProcess;
            if (ai)
            {
                unsigned int flagsA = p->m_actorFlags;
                unsigned int flagsB = p->m_formFlags;
                if (!((unsigned char)(flagsA >> 9) & 1) &&
                    !((unsigned char)(flagsB >> 21) & 1) &&
                    ((unsigned char)(flagsA >> 1) & 1))
                    ai->ResetTarget(p);
            }
            releaseRefr(p);
        }
    }
}
}   // namespace f4m_140f07150

// @f4 0x140f093b0
// ProcessLists::GetSystemTimeClock   processlists.cpp:2207
namespace f4m_140f093c0 {
extern "C" float fSystemTimeClock;

// src: reasoned — getter for a global float
float ProcessLists_GetSystemTimeClock()
{
    return fSystemTimeClock;
}
}   // namespace f4m_140f093c0

// @f4 0x140f094d0
// ProcessLists::StopCombatandAlarmonActor   processlists.cpp:4070
namespace f4m_140f094e0 {
uint64_t CombatManager_StopCombatWithActor(uint64_t);
uint64_t AIProcess_SetEndAlarm(uint64_t, uint8_t);
uint64_t PlayerCharacter_SetEscaping(uint64_t, uint32_t, uint32_t);
uint64_t AIProcess_SetNumberGuardsArresting(uint64_t, uint32_t);
uint64_t ProcessLists_StopCombatandAlarmonPlayerTeammates(uint64_t);

extern uint64_t DAT_1459d9dc8;
extern uint64_t TESObjectREFR_pPlayerRefr;
extern uint64_t pPlayer_f;

void ProcessLists_StopCombatandAlarmonActor(uint64_t arg1, uint64_t arg2, uint8_t arg3)
{
    if (!(arg2 == 0)) {
        const uint64_t value271 = DAT_1459d9dc8;
        CombatManager_StopCombatWithActor(value271);
        const uint64_t value461 = TESObjectREFR_pPlayerRefr;
        if (!(arg2 != value461)) {
            ProcessLists_StopCombatandAlarmonPlayerTeammates(arg1);
        }
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
        if (!(value631 == 0)) {
            AIProcess_SetNumberGuardsArresting(value631, 0);
        }
        const uint64_t value821 = pPlayer_f;
        if (!(arg2 != value821)) {
            *reinterpret_cast<uint64_t*>(value821 + 0xcf8) = 0;
            const uint64_t value1051 = pPlayer_f;
            *reinterpret_cast<uint8_t*>(value1051 + 0xdff) = (*reinterpret_cast<const uint8_t*>(value1051 + 0xdff) & 0xfb);
            const uint64_t value1221 = pPlayer_f;
            PlayerCharacter_SetEscaping(value1221, 0, 0);
        }
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(arg3)) != 0)) {
            const uint64_t value1411 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
            if (!(value1411 == 0)) {
                AIProcess_SetEndAlarm(value1411, 1);
            }
        }
    }
}
}   // namespace f4m_140f094e0

// @f4 0x140f09590
// ProcessLists::StopCombatandAlarmonPlayerTeammates   processlists.cpp:4033
namespace f4m_140f095a0 {
// ---- the objects the handle lists point at ------------------------------------------------------------

class Actor;

// The reference-counting base of every object a handle points at: the table pointer at 0x00, the count at
// 0x08, and the count's low 10 bits keeping the handle references.  src: PDB 1.10.155
class NiRefObject {
public:
    virtual ~NiRefObject();      // 0x00
    virtual void DeleteThis();   // 0x08

    volatile long uiRefCount;    // 0x08
};

// src: PDB 1.10.155 (BSHandleRefObject, Constants)
class BSHandleRefObject : public NiRefObject {
public:
    enum Constants {
        REFCOUNT_BITS = 0xA,
        REFCOUNT_MASK = 0x3FF,
    };
};

// Actor's own virtual table: the slot this routine calls.  src: reasoned (call through [rax+0x800])
struct ActorVtbl {
    void* pfnReserved[0x100];                     // 0x000
    void (*StopCombat)(Actor* apActor);           // 0x800
};

// A word of named bits, as the engine keeps them.  src: PDB 1.10.155 (NiTFlags)
template <class Integral, class T>
class NiTFlags {
public:
    Integral Flags;   // 0x00
};

// Only the members this routine touches: the handle reference object at 0x20 and the flags word at 0x2D0.
// src: PDB 1.10.155 (Actor : TESObjectREFR, whose bases hold the reference object at 0x20)
class Actor {
public:
    enum {
        kFlagShift_Teammate = 26,   // src: reasoned (bit index of F4SE's Actor::kFlag_Teammate)
    };

    const ActorVtbl* pVtbl;                   // 0x000
    uint8_t pad008[0x18];                     // 0x008
    BSHandleRefObject HandleRefObject;        // 0x020
    uint8_t pad030[0x2A0];                    // 0x030
    NiTFlags<unsigned int, Actor> m_uFlags;   // 0x2D0
};

// ---- handles and smart pointers -----------------------------------------------------------------------

// A handle to an object of type T: an index into the handle manager's table.  src: PDB 1.10.155
template <uint32_t SIZE, uint32_t FREE_LIST_SIZE>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;   // 0x00
};

template <class T, class Handle>
class BSPointerHandle {
public:
    Handle _handle;   // 0x00
};

// A counted pointer to an object.  src: PDB 1.10.155
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    T* m_pObject;   // 0x00
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& a_handle, NiPointer<T>& a_smartPointerOut);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// A cursor into the handle lists.  src: PDB 1.10.155 (BSTArrayIterator<ActorHandle> holds pCurrent)
struct ActorHandleIterator {
    const ActorHandle* pCurrent;   // 0x00
};

// BSTArray<ActorHandle, BSTArrayHeapAllocator>: the allocator's block, then the element count.  src: PDB 1.10.155
struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    ActorHandleIterator begin() const
    {
        ActorHandleIterator it;
        it.pCurrent = size == 0 ? nullptr : static_cast<const ActorHandle*>(data);
        return it;
    }

    const ActorHandle* end() const
    {
        return size == 0 ? nullptr : static_cast<const ActorHandle*>(data) + size;
    }
};

// ---- the owning class ---------------------------------------------------------------------------------

class ProcessLists {
public:
    void StopCombatandAlarmonPlayerTeammates();
    void StopCombatandAlarmonActor(Actor* apActor, bool abAlarm);

    uint8_t pad000[0x40];                    // 0x000: the bases and the scalar members before the lists
    ActorHandleArray HighActorHandleArray;   // 0x040
};

// ---- the routine --------------------------------------------------------------------------------------

// src: PC_PDB_2019 0x140f095a0
void ProcessLists::StopCombatandAlarmonPlayerTeammates()
{
    ActorHandleIterator it[1];
    it[0] = HighActorHandleArray.begin();
    const ActorHandle* itEnd = HighActorHandleArray.end();

    for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
        ActorHandle hactor = *it[0].pCurrent;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);

        Actor* const pActor = spactor.m_pObject;
        if (pActor) {
            const unsigned int uiFlags = pActor->m_uFlags.Flags;
            if ((unsigned char)(uiFlags >> Actor::kFlagShift_Teammate) & 1) {
                StopCombatandAlarmonActor(pActor, false);
                pActor->pVtbl->StopCombat(pActor);
            }

            BSHandleRefObject* const pRefObject = &pActor->HandleRefObject;
            if ((_InterlockedDecrement(&pRefObject->uiRefCount) & BSHandleRefObject::REFCOUNT_MASK) == 0) {
                pRefObject->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140f095a0

// @f4 0x140f09930
// ProcessLists::RemoveActorFromTempChangeList   processlists.cpp:2980
namespace f4m_140f09940 {
struct IdList_140f09940 {
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    void* ids;                       
    uint32_t unk170;
    uint32_t unk174;
    uint32_t count;                  
};

struct Target_140f09940 {
    uint8_t unk00[0x2d0];
    uint32_t flags;                  
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
uint32_t* TESObjectREFR_GetHandle(void* source, void* out);

extern BSSpinLock DAT_145ac8ec8;

void ProcessLists_RemoveActorFromTempChangeList(IdList_140f09940* list, Target_140f09940* target)
{
    BSSpinLock_Lock(&DAT_145ac8ec8, 0);

    uint32_t id;
    uint32_t* found = TESObjectREFR_GetHandle(target, &id);

    uint32_t count = list->count;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (static_cast<uint32_t*>(list->ids)[i] == *found)
            index = i;
    }

    if (index != ~0u) {
        if (list->count == 1) {
            if (list->ids != 0)
                list->count = 0;
        } else {
            list->count = list->count;
            BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(&list->count);
            base->MoveItems(list->ids, index, index + 1, list->count - index - 1, sizeof(uint32_t));
            --list->count;
        }
    }

    if (target != 0)
        target->flags &= 0xfffffdff;

    uint32_t previous = DAT_145ac8ec8.lockCount;
    uint32_t remaining = previous - 1;
    if (remaining == 0) {
        DAT_145ac8ec8.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145ac8ec8.lockCount, remaining, previous);
    } else {
        _InterlockedDecrement((long*)&DAT_145ac8ec8.lockCount);
    }
}
}   // namespace f4m_140f09940

// @f4 0x140f09a50
// ProcessLists::LockTempChangeList   processlists.cpp:2765
namespace f4m_140f09a60 {
// The engine's global lock that also stands for the empty reference.
// src: reasoned name
extern "C" BSSpinLock DAT_145ac8ec8;

// The global lock's acquire side.  src: traced callee
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);

// The locked reference target: the owner word and the count at 0x04.
// src: reasoned name
struct LockedRef {
    uint32_t owner;  // 0x00
    uint32_t count;  // 0x04
};

// Points the slot at the empty reference, releasing the old target under the
// global lock.
// src: reasoned name
void RefSlot_Clear(void* unused, LockedRef** slot)
{
    LockedRef* empty = (LockedRef*)&DAT_145ac8ec8;
    if (empty == *slot)
        return;

    BSSpinLock_Lock(&DAT_145ac8ec8, 0);

    LockedRef* old = *slot;
    if (old != NULL) {
        uint32_t count = old->count;
        if (count - 1 == 0) {
            old->owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&old->count, 0, count);
        } else {
            _InterlockedDecrement((long*)&old->count);
        }
    }

    *slot = empty;
}
}   // namespace f4m_140f09a60

// @f4 0x140f0a2c0
// ProcessLists::AddtoGlobalCrimeList   processlists.cpp:3759
namespace f4m_140f0a2d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t hPlayer;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

void* AllocateDefaultAlignedBytes(uint64_t size) throw();

struct Item_140f0a2d0
{
    char pad00[4];
    int32_t slot;                   // 0x04
    char pad08[4];
    uint32_t generation;            // 0x0c
};

struct ListNode_140f0a2d0
{
    Item_140f0a2d0* item;           // 0x00
    ListNode_140f0a2d0* next;       // 0x08

    ListNode_140f0a2d0() throw() { item = 0; next = 0; }
    explicit ListNode_140f0a2d0(Item_140f0a2d0* i) throw() { next = 0; item = i; }
};


struct Registry_140f0a2d0
{
    char padc0[0xc0];
    ListNode_140f0a2d0* lists[7];   // 0xc0

    void ProcessLists_AddtoGlobalCrimeList(Item_140f0a2d0* item);
};

void Registry_140f0a2d0::ProcessLists_AddtoGlobalCrimeList(Item_140f0a2d0* item)
{
    if (!item)
        return;
    if (item->generation != hPlayer)
        return;
    int32_t slot = item->slot;
    if ((uint32_t)slot > 6)
        return;

    ListNode_140f0a2d0* head = lists[slot];
    if (!head)
    {
        void* memory = AllocateDefaultAlignedBytes(sizeof(ListNode_140f0a2d0));
        head = memory ? new (memory) ListNode_140f0a2d0() : 0;
    }
    for (ListNode_140f0a2d0* node = head; node; node = node->next)
    {
        if (node->item == item)
        {
            lists[item->slot] = head;
            return;
        }
    }
    if (head->item)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(sizeof(ListNode_140f0a2d0), 0, false);
        ListNode_140f0a2d0* node = memory ? new (memory) ListNode_140f0a2d0(head->item) : 0;
        node->next = head->next;
        head->next = node;
    }
    head->item = item;
    lists[item->slot] = head;
}
}   // namespace f4m_140f0a2d0

// @f4 0x140f0a9a0
// ProcessLists::IsCrimeinGlobalCrimeList   processlists.cpp:3946
namespace f4m_140f0a9b0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;
inline ActorHandle GetActorHandle(Actor *actor) {
  if (actor && !(actor->refCount & 0x3ff))
    return BSUntypedPointerHandle_hNull;
  return ActorManager::CreateHandle(actor);
}

namespace PackageNS {
enum CRIME_TYPE { CRIME_TYPE_NONE = -1 };
}

class Crime {
public:
  unsigned iRefCount;
  PackageNS::CRIME_TYPE eCrimeType;
  RefHandle hCrimetarget;
  ActorHandle hCriminal;
  char crimeData[0x48 - 0x10];
  unsigned iCrimeNumber;
  bool DoesActorKnowaboutCrime(ActorHandle) const throw();
};

class ProcessLists {
public:
  char processState[0xc0];
  BSSimpleList<Crime *> *GlobalCrimeListArray[7];
  bool IsCrimeinGlobalCrimeList(Actor *apTarget, Actor *apCriminal,
                                Actor *apAwareCrime,
                                PackageNS::CRIME_TYPE aeType, TESForm *,
                                unsigned int aiCrimeNumber);
};

// src: PC_PDB_2019 0x140f0a9b0
bool ProcessLists::IsCrimeinGlobalCrimeList(Actor *apTarget, Actor *apCriminal,
                                            Actor *apAwareCrime,
                                            PackageNS::CRIME_TYPE aeType,
                                            TESForm *,
                                            unsigned int aiCrimeNumber) {
  if (aeType < 0 || aeType > 7)
    return false;
  BSSimpleList<Crime *> *node = GlobalCrimeListArray[aeType];
  while (node) {
    Crime *crime = node->m_item;
    if (!crime)
      break;
    node = node->m_pkNext;
    if (crime->eCrimeType == aeType) {
      NiPointer<Actor> spcriminal;
      ActorManager::GetSmartPointer(ActorHandle(crime->hCriminal), spcriminal);
      NiPointer<TESObjectREFR> spcrimeRef;
      RefManager::GetSmartPointer(RefHandle(crime->hCrimetarget), spcrimeRef);
      if (spcriminal.ptr == apCriminal &&
          (spcrimeRef.ptr == apTarget || !apTarget) &&
          (aiCrimeNumber == -1 || aiCrimeNumber == crime->iCrimeNumber)) {
        if (!apAwareCrime ||
            crime->DoesActorKnowaboutCrime(GetActorHandle(apAwareCrime)))
          return true;
      }
    }
  }
  return false;
}
}   // namespace f4m_140f0a9b0

// @f4 0x140f0aba0
// ProcessLists::RemoveCrimeGlobalCrimeList   processlists.cpp:3975
namespace f4m_140f0abb0 {
struct Item_140f0abb0
{
    uint32_t unk00;
    int32_t  type; // 0x04
};

struct Handler_140f0abb0;
void BSSimpleList_Remove_2(Handler_140f0abb0* handler, Item_140f0abb0*& item, void* a, void* b);

struct Object_140f0abb0
{
    void ProcessLists_RemoveCrimeGlobalCrimeList(Item_140f0abb0* item);

    uint8_t            unk00[0xc0];
    Handler_140f0abb0* handlers[8]; // 0xc0
};

// Hands the item to the handler registered for its type.
void Object_140f0abb0::ProcessLists_RemoveCrimeGlobalCrimeList(Item_140f0abb0* item)
{
    if (item)
    {
        int32_t type = item->type;
        if (type >= 0 && type < 8)
        {
            Handler_140f0abb0* handler = handlers[type];
            if (handler)
            {
                BSSimpleList_Remove_2(handler, item, NULL, NULL);
            }
        }
    }
}
}   // namespace f4m_140f0abb0

// @f4 0x140f0af00
// ProcessLists::IsEnemyFactionofOtherCrime   processlists.cpp:3775
namespace f4m_140f0af10 {
class TESFaction;

class Crime {
public:
    unsigned int iRefCount;
    int ecrime;
    unsigned int hCrimetarget;
    unsigned int hCriminal;
    bool breported;
    void* pObjectStolen;
    unsigned int iNumberstolen;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pOwnership;
    unsigned int iCrimeNumber;
    bool bguardrespond;
    unsigned int iCrimeStamp;
    float fCrimeTimeStamp;
    unsigned int iCrimeGoldAdded;
    TESFaction* pCrimeFaction;
};

class ProcessLists {
public:
    virtual void VirtualSlot00();

    bool IsEnemyFactionofOtherCrime(TESFaction* apFaction, Crime* apCrime);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];
};

// src: PC_PDB_2019 0x140f0af10
bool ProcessLists::IsEnemyFactionofOtherCrime(TESFaction* apFaction, Crime* apCrime) {
    bool bEnemy = false;
    BSSimpleList<Crime*>* pList = GlobalCrimeListArray[3];
    if (pList) {
        for (BSSimpleList<Crime*>* pNode = pList; pNode; pNode = pNode->m_pkNext) {
            if (!pNode->m_pkNext && !pNode->m_item) {
                break;
            }
            if (bEnemy) {
                break;
            }
            Crime* pCrime = pNode->m_item;
            if (pCrime != apCrime && pCrime->pCrimeFaction == apFaction) {
                bEnemy = true;
            }
        }
    }
    if (!bEnemy) {
        pList = GlobalCrimeListArray[4];
        if (pList) {
            for (BSSimpleList<Crime*>* pNode = pList; pNode; pNode = pNode->m_pkNext) {
                if (!pNode->m_pkNext && !pNode->m_item) {
                    break;
                }
                if (bEnemy) {
                    break;
                }
                Crime* pCrime = pNode->m_item;
                if (pCrime != apCrime && pCrime->pCrimeFaction == apFaction) {
                    bEnemy = true;
                }
            }
        }
    }
    return bEnemy;
}
}   // namespace f4m_140f0af10

// @f4 0x140f0b070
// ProcessLists::GetCrimeinGlobalCrimeList   processlists.cpp:3906
namespace f4m_140f0b080 {
struct Item_140f0b080
{
    char pad00[0x48];
    int32_t key;                // 0x48
};

struct Node_140f0b080
{
    Item_140f0b080* item;       // 0x00
    Node_140f0b080* next;       // 0x08
};

class Owner_140f0b080
{
public:
    Item_140f0b080* ProcessLists_GetCrimeinGlobalCrimeList(int32_t kind, int32_t key);

    char pad00[0xc0];
    Node_140f0b080* lists[8];   // 0xc0
};

Item_140f0b080* Owner_140f0b080::ProcessLists_GetCrimeinGlobalCrimeList(int32_t kind, int32_t key)
{
    if ((uint32_t)kind <= 7)
    {
        Node_140f0b080* node = lists[kind];
        Item_140f0b080* result = 0;
        while (node && node->item && !result)
        {
            Item_140f0b080* item = node->item;
            node = node->next;
            if (item && item->key == key)
                result = item;
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_140f0b080

// @f4 0x140f0b200
// ProcessLists::GetCrimeIndex   processlists.cpp:3988
namespace f4m_140f0b210 {
struct Node_140f0b210 {
    uint64_t key;
    Node_140f0b210* next;
};

struct Container_140f0b210 {
    uint8_t unk00[0xC0];
    Node_140f0b210* buckets[1];
};

extern "C" uint16_t ProcessLists_GetCrimeIndex(Container_140f0b210* self, int32_t index, uint64_t key)
{
    uint16_t count = 0;
    Node_140f0b210* node = self->buckets[index];
    for (;;) {
        if (node == nullptr) {
            return 0;
        }
        Node_140f0b210* next = node->next;
        if (next == nullptr && node->key == 0) {
            return 0;
        }
        if (key == node->key) {
            return count;
        }
        ++count;
        node = next;
    }
}
}   // namespace f4m_140f0b210

// @f4 0x140f0b250
// ProcessLists::GetCrimeByIndex   processlists.cpp:4012
namespace f4m_140f0b260 {
// A singly linked list node (an empty list is one node with no item).
struct Node_140f0b260
{
    void*           item; // 0x00
    Node_140f0b260* next; // 0x08
};

struct Object_140f0b260
{
    void* ProcessLists_GetCrimeByIndex(int32_t list, uint16_t index) const;

    uint8_t         unk00[0xc0];
    Node_140f0b260* lists[8]; // 0xc0
};

// Returns the item at the index in one of the lists, or null.
void* Object_140f0b260::ProcessLists_GetCrimeByIndex(int32_t list, uint16_t index) const
{
    uint16_t i = 0;
    for (Node_140f0b260* node = lists[list]; node; node = node->next)
    {
        if (!node->next && !node->item)
        {
            return NULL;
        }
        if (i == index)
        {
            return node->item;
        }
        ++i;
    }
    return NULL;
}
}   // namespace f4m_140f0b260

// @f4 0x140f0b660
// ProcessLists::RemoveCrimeFactionCrime   processlists.cpp:3814
namespace f4m_140f0b670 {
class TESFaction;struct Crime{unsigned char unknown00[0x60];TESFaction*faction;void Crime_dtor();};typedef BSSimpleList<Crime*>List;void BSSimpleList_dtor(List*);
extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Heap DAT_1438cc980;
inline void Free(void*p){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(p,false);}
class ProcessLists{public:unsigned char unknown00[0xc0];List*GlobalCrimeListArray[7];void RemoveCrimeFactionCrime(TESFaction*);};
// src: PC_PDB_2019 0x140f0b670
void ProcessLists::RemoveCrimeFactionCrime(TESFaction*faction){List**begin=GlobalCrimeListArray;List**end=begin+7;for(List**entry=begin;entry!=end;++entry){List*head=*entry;List*current=head;while(current){List*next=current->m_pkNext;if(!next&&!current->m_item)break;Crime*crime=current->m_item;if(crime&&crime->faction==faction){
 List*following=head->m_pkNext;if(following||head->m_item){List*node=head;List*previous=head;while(node&&node->m_item!=crime){previous=node;node=node->m_pkNext;}if(node){if(node==head){if(following){head->m_pkNext=following->m_pkNext;head->m_item=following->m_item;following->m_pkNext=0;BSSimpleList_dtor(following);Free(following);}else head->m_item=0;}else{previous->m_pkNext=node->m_pkNext;node->m_pkNext=0;BSSimpleList_dtor(node);Free(node);}}}crime->Crime_dtor();Free(crime);current=head;}else current=next;}}}
}   // namespace f4m_140f0b670

// @f4 0x140f0c4a0
// ProcessLists::ResetJobs   processlists.cpp:1577
namespace f4m_140f0c4b0 {
struct VObject {
    virtual void Unk_00();
    virtual int Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char ProcessListJobs_ActorProcessDataA[];
extern unsigned char DAT_145ad2790[];
extern unsigned char ProcessListJobs_MFJobDataA[];
extern unsigned char DAT_145ad27a8[];
extern unsigned char ProcessListJobs_RagdollVelUpdateDataA[];
extern unsigned char DAT_145ad27c0[];
void LowListIndex_Reset();

void ProcessLists_ResetJobs(void)
{
    unsigned int value;
    __int64 count;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value3;
    __int64 count2;
    __int64 ptr3;
    int value4;
    __int64 cursor = *(__int64*)ProcessListJobs_ActorProcessDataA;
    if (cursor != 0) {
        value = *(int*)DAT_145ad2790;
        if (value != 0) {
            count = value;
            do {
                ptr = *(__int64*)cursor;
                if (ptr != 0) {
                    ptr2 = ptr + 32;
                    value = (unsigned int)(int)_InterlockedExchangeAdd((long*)((char*)ptr2 + 8), (long)(int)(value | -1)) - 1;
                    if ((value & 1023) == 0) {
                        value = ((VObject*)ptr2)->Unk_01();
                    }
                }
                cursor = cursor + 16;
                count = count - 1;
            } while (count != 0);
        }
        *(int*)DAT_145ad2790 = 0;
    }
    unsigned int value2 = *(int*)DAT_145ad27a8;
    __int64 cursor2 = *(__int64*)ProcessListJobs_RagdollVelUpdateDataA;
    *(int*)DAT_145ad27a8 = *(__int64*)ProcessListJobs_MFJobDataA != 0 ? 0 : value2;
    if (cursor2 != 0) {
        value3 = *(int*)DAT_145ad27c0;
        if (value3 != 0) {
            count2 = value3;
            do {
                ptr3 = *(__int64*)cursor2;
                if (ptr3 != 0) {
                    value4 = _InterlockedDecrement((long*)((char*)ptr3 + 8));
                    if (value4 == 0) {
                        ((VObject2*)ptr3)->Unk_01();
                    }
                }
                cursor2 = cursor2 + 8;
                count2 = count2 - 1;
            } while (count2 != 0);
        }
        *(int*)DAT_145ad27c0 = 0;
    }
    LowListIndex_Reset();
}
}   // namespace f4m_140f0c4b0

// @f4 0x140f0cc00
// ProcessLists::UpdateClothLOD   processlists.cpp:1964
namespace f4m_140f0cc10 {
class Actor;
class BSClothExtraData;
class hclBSWorld;
class bhkWorld {
public:
  char physicsState[0x148];
  hclBSWorld *spClothWorld;
};
class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};
class NiAVObject {
public:
  char sceneState[0x108];
  unsigned __int64 m_uFlags;
  bool Flag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
};
class BSLightingShaderProperty {
public:
  char propertyData[0x60];
  unsigned uiLastAccumTime;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  struct Iterator : BSTArrayIteratorBase {
    const T *ptr;
    Iterator(const T *p) : ptr(p) {}
    const T &operator*() const { return *ptr; }
    void operator++() { ++ptr; }
    bool operator!=(const Iterator &other) const { return ptr != other.ptr; }
  };
  const T *First() const { return !size ? 0 : static_cast<const T *>(data); }
  const T *End() const {
    return !size ? 0 : static_cast<const T *>(data) + size;
  }
};
class AIProcess {
public:
  const BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> *
  GetClothExtraDataCache(const Actor &) const;
  BSLightingShaderProperty *GetLightingShaderProperty();
};
struct ActorState {
  struct Methods {
    void *movement[36];
    int (*DoGetSitSleepState)(const ActorState *);
  } *methods;
  unsigned movementFlags;
  unsigned LifeState() const { return (movementFlags >> 17) & 15; }
  bool IsSwimming() const { return DoGetMoveModeBits(0x400); }

protected:
  bool DoGetMoveModeBits(unsigned short) const;
};
class Actor {
public:
  struct Methods {
    void *references[140];
    NiAVObject *(*Get3D)(const Actor *);
    void *fadeNode;
    bool (*Is3rdPersonVisible)(const Actor *);
    void *actorQueries[192 - 143];
    bool (*IsDead)(const Actor *, bool);
  } *methods;
  char referenceState[0xb8 - 8];
  TESObjectCELL *pParentCell;
  char bases[0x128 - 0xc0];
  ActorState state;
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  bool IsKnockedDown() const;
  bool IsKnockedOut() const;
};
class PlayerCharacter : public Actor {};
class VATSCommand {
public:
  long refCount;
  unsigned eAction;
};
extern void BSTSmartPointerIntrusiveRefCount_Release(VATSCommand *);
struct CommandPtr {
  VATSCommand *ptr;
  CommandPtr() : ptr(0) {}
  ~CommandPtr() { BSTSmartPointerIntrusiveRefCount_Release(ptr); }
};
class VATS {
public:
  char vatsData[0x40];
  unsigned state;
  char commandState[0x90 - 0x44];
  Actor *target;
};
extern bool VATS_GetCurrentAction(const VATS *, CommandPtr &);
class PlayerCamera;
extern bool PlayerCamera_QCameraEquals(const PlayerCamera *, unsigned);
extern VATS *DAT_1458e2a30;
extern PlayerCamera *DAT_1458ceb28;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_f;
extern float DAT_146721ba8, fmaxFrameDifferenceINIS;
extern unsigned DAT_145ad27f4;
extern float DAT_143797b10, DAT_143797b28;
extern unsigned DAT_143797b40, DAT_143797b58;
extern SettingT<INISettingCollection> bAnimateClothOnSitSleep,
    bAnimateClothOnDown, bAnimateClothOnDead, bAnimateClothOnSwim,
    bSimulateClothDisable, fMaxFrameCounterDifferenceToConsiderVisibleS;
extern float AIProcess_GetEssentialDownTimer(const AIProcess *);
namespace BSClothUtils {
enum BSClothLODLevel { low, high };
}
class BSClothExtraData {
public:
  void SetWorld(hclBSWorld *);
  void SetTargetLODLevel(BSClothUtils::BSClothLODLevel);
  float GetTimingData() const;
};
class ProcessLists {
public:
  void UpdateClothLOD(Actor &, float, float, unsigned &, float &) throw();
};
// src: PC_PDB_2019 0x140f0cc10
void ProcessLists::UpdateClothLOD(Actor &arActor, float aActorDistSqrFromPlayer,
                                  float aInvThreadCount,
                                  unsigned &arClothInstanceCount,
                                  float &arCurrentClothTiming) throw() {
  AIProcess *process = arActor.pCurrentProcess;
  if (!process)
    return;
  const BSTArray<BSClothExtraData *, BSTArrayHeapAllocator> *cache =
      process->GetClothExtraDataCache(arActor);
  if (!cache)
    return;
  NiAVObject *root = arActor.methods->Get3D(&arActor);
  bhkWorld *world =
      arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
  bool hasRoot = root != 0;
  bool visible;
  if (world && hasRoot &&
      (!root->Flag(39) || DAT_1458e2a30->target == &arActor ||
       PlayerCamera_QCameraEquals(DAT_1458ceb28, 12)))
    visible = true;
  else {
    visible = false;
    if (hasRoot) {
      if (!(DAT_145ad27f4 & 1)) {
        fmaxFrameDifferenceINIS = fMaxFrameCounterDifferenceToConsiderVisibleS.uValue.f;
        DAT_145ad27f4 |= 1;
      }
      BSLightingShaderProperty *property = process->GetLightingShaderProperty();
      if (property && DAT_146721ba8 - property->uiLastAccumTime < fmaxFrameDifferenceINIS)
        visible = true;
    }
  }
  if (&arActor == TESObjectREFR_pPlayerRefr && visible) {
    CommandPtr spcommand;
    visible =
        pPlayer_f->methods->Is3rdPersonVisible(pPlayer_f) ||
        (DAT_1458e2a30->state == 1 && VATS_GetCurrentAction(DAT_1458e2a30, spcommand) &&
         spcommand.ptr->eAction == 9);
  }
  bool nearPlayer = aActorDistSqrFromPlayer < DAT_143797b10;
  bool animate =
      (bAnimateClothOnSitSleep.uValue.b &&
       arActor.state.methods->DoGetSitSleepState(&arActor.state) != 0) ||
      (bAnimateClothOnDown.uValue.b &&
       (arActor.IsKnockedDown() || arActor.IsKnockedOut() ||
        arActor.state.LifeState() == 7 || AIProcess_GetEssentialDownTimer(process) > 0 ||
        arActor.state.LifeState() == 8)) ||
      (bAnimateClothOnDead.uValue.b &&
       arActor.methods->IsDead(&arActor, false)) ||
      (bAnimateClothOnSwim.uValue.b && arActor.state.IsSwimming()) ||
      bSimulateClothDisable.uValue.b;
  typedef BSTArray<BSClothExtraData *, BSTArrayHeapAllocator>::Iterator
      Iterator;
  Iterator it(cache->First());
  Iterator last(cache->End());
  for (; it != last; ++it) {
    BSClothExtraData *cloth = *it;
    if (!cloth)
      continue;
    enum Level { disabled, reduced, full };
    Level level = disabled;
    if (visible) {
      if (nearPlayer && !animate && arClothInstanceCount < DAT_143797b40 &&
          arCurrentClothTiming < DAT_143797b10 * 0.5f)
        level = full;
      else if (arClothInstanceCount < DAT_143797b58 &&
               arCurrentClothTiming < DAT_143797b28)
        level = reduced;
    }
    hclBSWorld *clothWorld = level && world ? world->spClothWorld : 0;
    cloth->SetWorld(clothWorld);
    if (clothWorld) {
      if (level == full)
        cloth->SetTargetLODLevel(BSClothUtils::high);
      else if (level == reduced)
        cloth->SetTargetLODLevel(BSClothUtils::low);
      arCurrentClothTiming += cloth->GetTimingData() * aInvThreadCount;
      ++arClothInstanceCount;
    }
  }
}
}   // namespace f4m_140f0cc10

// @f4 0x140f0d410
// ProcessLists::SpawnReferenceMuzzleFlash   processlists.cpp:6003
namespace f4m_140f0d420 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState

static __forceinline void* MemoryManagerAllocate(size_t aSize) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(aSize, 0, false);
}

template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    bool operator==(const BSPointerHandle& o) const throw() { return this->uiHandle == o.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle() throw();
};
extern void TESObjectREFR_SetTargeted(TESObjectREFR* self, bool abVal) throw();  // TESObjectREFR::SetBypassHavokSettleOnLoad

class BGSProjectile;
class TESObjectWEAP;
class TESForm;
class Projectile {
public:
    BGSProjectile* GetProjectileBase() const throw();
    char pad00[0x238];
    TESForm* pWeaponSource;
};

class MuzzleFlash {
public:
    MuzzleFlash(Projectile* apProjectile, TESObjectREFR* apParentRef) throw();
    void Enable() throw();
    static void* operator new(size_t aSize) throw() { return MemoryManagerAllocate(aSize); }
    static void operator delete(void*) throw();
    bool bEnabled, bMPSEnabled, bUpdateLight;
    float fEnableTimer, fDurationTimer;
    void* spAVObject;
    void* spFireNode;
    void* spLight;
    BGSProjectile* pProjectile;
    TESForm* pWeaponSource;
    ObjectRefHandle hParentReference;
};

template <> class BSSimpleList<MuzzleFlash*> {
public:
    BSSimpleList(MuzzleFlash* item) throw() : m_item(item), m_pkNext(0) {}
    static void* operator new(size_t aSize) throw() { return MemoryManagerAllocate(aSize); }
    static void operator delete(void*) throw();
    bool IsEmpty() const { return !m_pkNext && !m_item; }
    __forceinline void AddHead(MuzzleFlash* item) throw()
    {
        if (m_item) {
            BSSimpleList* pNode = new BSSimpleList(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
        }
        m_item = item;
    }
    MuzzleFlash* m_item;
    BSSimpleList<MuzzleFlash*>* m_pkNext;
};
typedef BSSimpleList<MuzzleFlash*> FlashList;

class ProcessLists {
public:
    char data[0x158];
    FlashList ReferenceMuzzleFlashList;
    void SpawnReferenceMuzzleFlash(Projectile* apProjectile, TESObjectREFR* apParentRef);
};

// src: PC_PDB_2019 0x140f0d420
void ProcessLists::SpawnReferenceMuzzleFlash(Projectile* apProjectile, TESObjectREFR* apParentRef)
{
    if (apParentRef && apProjectile) {
        ObjectRefHandle pparenthandle = apParentRef->GetHandle();
        MuzzleFlash* pFound = 0;
        FlashList* pIter = &ReferenceMuzzleFlashList;
        while (!pFound) {
            if (!pIter || pIter->IsEmpty())
                break;
            MuzzleFlash* pFlash = pIter->m_item;
            if (pFlash) {
                BGSProjectile* pBase = pFlash->pProjectile;
                if (pBase == apProjectile->GetProjectileBase()
                    && pFlash->pWeaponSource == apProjectile->pWeaponSource
                    && pFlash->hParentReference == pparenthandle)
                    pFound = pFlash;
            }
            pIter = pIter->m_pkNext;
        }
        if (!pFound) {
            pFound = new MuzzleFlash(apProjectile, apParentRef);
            TESObjectREFR_SetTargeted(apParentRef, true);
            if (pFound)
                ReferenceMuzzleFlashList.AddHead(pFound);
        }
        if (pFound)
            pFound->Enable();
    }
}
}   // namespace f4m_140f0d420

// @f4 0x140f0d5a0
// ProcessLists::UpdateReferenceMuzzleFlashes   processlists.cpp:6040
namespace f4m_140f0d5b0 {
namespace BSJobs {
class JobList;
}
class MuzzleFlash {
public:
  bool bEnabled;
};
template <> class BSSimpleList<MuzzleFlash *> {
public:
  MuzzleFlash *m_item;
  BSSimpleList<MuzzleFlash *> *m_pkNext;
  bool IsEmpty() const { return !m_pkNext && !m_item; }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<MuzzleFlash *> *, void *), void *apArg) throw();
};
namespace ProcessListJobs {
void AddMuzzleFlashJob(BSJobs::JobList &arJobList, MuzzleFlash *apFlash, float afDeltaTime, bool abRemoved) throw();
}
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

typedef BSSimpleList<MuzzleFlash *> FlashList;
static __forceinline void FreeNode(FlashList *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(node, false);
}
static __forceinline void RemoveFlash(FlashList *head, MuzzleFlash *ref) {
  if (!head->IsEmpty()) {
    FlashList *node = head;
    FlashList *previous = head;
    while (node) {
      if (node->m_item == ref) {
        if (node == head) {
          FlashList *second = head->m_pkNext;
          if (second) {
            head->m_pkNext = second->m_pkNext;
            head->m_item = second->m_item;
            FreeNode(second);
          } else {
            head->m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          FreeNode(node);
        }
        return;
      }
      previous = node;
      node = node->m_pkNext;
    }
  }
}

class ProcessLists {
public:
  char data[0x158];
  FlashList ReferenceMuzzleFlashList;
  void UpdateReferenceMuzzleFlashes(BSJobs::JobList &arJobList, float afDeltaTime);
};

// src: PC_PDB_2019 0x140f0d5b0
void ProcessLists::UpdateReferenceMuzzleFlashes(BSJobs::JobList &arJobList, float afDeltaTime) {
  if (!ReferenceMuzzleFlashList.IsEmpty()) {
    FlashList *pIter = &ReferenceMuzzleFlashList;
    bool bFirst = true;
    while (pIter) {
      MuzzleFlash *pFlash = pIter->m_item;
      if (!bFirst)
        pIter = pIter->m_pkNext;
      bool bRemove = pFlash != 0;
      if (pFlash) {
        bRemove = !pFlash->bEnabled;
        ProcessListJobs::AddMuzzleFlashJob(arJobList, pFlash, afDeltaTime, bRemove);
        if (bRemove)
          RemoveFlash(&ReferenceMuzzleFlashList, pFlash);
      }
      if (!bRemove && bFirst) {
        pIter = pIter->m_pkNext;
        bFirst = false;
      }
    }
  }
}
}   // namespace f4m_140f0d5b0

// @f4 0x140f0d760
// ProcessLists::RemoveReferenceMuzzleFlash   processlists.cpp:5969
namespace f4m_140f0d770 {
template <int A, int B> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle() throw() { this->uiHandle = 0; }
  BSPointerHandle(const BSPointerHandle &o) throw() { this->uiHandle = o.uiHandle; }
  bool operator==(const BSPointerHandle &o) const throw() { return this->uiHandle == o.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TESObjectREFR {
public:
  ObjectRefHandle GetHandle() throw();
};

class MuzzleFlash {
public:
  char pad00[0x38];
  ObjectRefHandle hParentRef;
};
template <> class BSSimpleList<MuzzleFlash *> {
public:
  MuzzleFlash *m_item;
  BSSimpleList<MuzzleFlash *> *m_pkNext;
  bool IsEmpty() const { return !m_pkNext && !m_item; }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<MuzzleFlash *> *, void *), void *apArg) throw();
};
namespace DeferredDeleter {
void Add(const MuzzleFlash *apFlash) throw();
}
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

typedef BSSimpleList<MuzzleFlash *> FlashList;
static __forceinline void FreeNode(FlashList *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(node, false);
}
static __forceinline void RemoveFlash(FlashList *head, MuzzleFlash *ref) {
  if (!head->IsEmpty()) {
    FlashList *node = head;
    FlashList *previous = head;
    while (node) {
      if (node->m_item == ref) {
        if (node == head) {
          FlashList *second = head->m_pkNext;
          if (second) {
            head->m_pkNext = second->m_pkNext;
            head->m_item = second->m_item;
            FreeNode(second);
          } else {
            head->m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          FreeNode(node);
        }
        return;
      }
      previous = node;
      node = node->m_pkNext;
    }
  }
}

class ProcessLists {
public:
  char data[0x158];
  FlashList ReferenceMuzzleFlashList;
  void RemoveReferenceMuzzleFlash(TESObjectREFR *apParentRef);
};

// src: PC_PDB_2019 0x140f0d770
void ProcessLists::RemoveReferenceMuzzleFlash(TESObjectREFR *apParentRef) {
  if (!ReferenceMuzzleFlashList.IsEmpty()) {
    FlashList *pIter = &ReferenceMuzzleFlashList;
    bool bFirst = true;
    ObjectRefHandle pparenthandle = apParentRef->GetHandle();
    while (pIter) {
      MuzzleFlash *pFlash = pIter->m_item;
      if (!bFirst)
        pIter = pIter->m_pkNext;
      if (pFlash && pFlash->hParentRef == pparenthandle) {
        RemoveFlash(&ReferenceMuzzleFlashList, pFlash);
        DeferredDeleter::Add(pFlash);
      } else if (bFirst) {
        pIter = pIter->m_pkNext;
        bFirst = false;
      }
    }
  }
}
}   // namespace f4m_140f0d770

// @f4 0x140f0d910
// ProcessLists::AddTempEffect   processlists.cpp:4406
namespace f4m_140f0d920 {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueAddTempEffect(void*);

void ProcessLists_AddTempEffect()
{
    TaskQueueInterface_QueueAddTempEffect(TaskQueueInterface_pInstance);
}
}   // namespace f4m_140f0d920

// @f4 0x140f0d930
// ProcessLists::RemoveTempEffect   processlists.cpp:4463
namespace f4m_140f0d940 {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueRemoveTempEffect(void*);

void ProcessLists_RemoveTempEffect()
{
    TaskQueueInterface_QueueRemoveTempEffect(TaskQueueInterface_pInstance);
}
}   // namespace f4m_140f0d940

// @f4 0x140f0daf0
// ProcessLists::RemoveParticleTempEffectsFor3D   processlists.cpp:4538
namespace f4m_140f0db00 {
extern "C" void BSTArray_ConditionalRemove_3(void*, void**, int);

struct LockGuard {
    BSSpinLock* m_lock;
    LockGuard(BSSpinLock* lock) : m_lock(lock) {
        m_lock->Lock(0);
    }
    ~LockGuard() {
        if (m_lock) {
            m_lock->Unlock();
        }
    }
};

void ProcessLists_RemoveParticleTempEffectsFor3D(char* a1, void* a2) {
    LockGuard lock((BSSpinLock*)(a1 + 0x110));
    if (a2 && *(uint32_t*)(a1 + 0x108)) {
        void* p = &a2;
        BSTArray_ConditionalRemove_3(a1 + 0xf8, &p, 0);
    }
}
}   // namespace f4m_140f0db00

// @f4 0x140f0db80
// ProcessLists::UpdateGlobalEffects   processlists.cpp:4575
namespace f4m_140f0db90 {
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();  // kernel32.dll

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct TempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {};

// The callback passed to ConditionalRemove: a pointer to the captured delta time.  // src: PDB 1.10.155
struct UpdateAndRemoveFunctor {
    float* deltaTime;
};

// The allocator callback object used by BSTArrayBase::SetAllocSize.
struct AllocatorFunctor {
    const unsigned char* vftable;
    void* allocator;
};

extern "C" {
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove  // src: PDB 1.10.155
void BSTArray_ConditionalRemove_4(TempEffectArray* array, UpdateAndRemoveFunctor* functor, char clearRemoved);

// BSTArrayBase::SetAllocSize  // src: PDB 1.10.155
void BSTArrayBase_SetAllocSize(BSTArrayBase* base, AllocatorFunctor& functor, uint32_t allocSize, uint32_t size, uint32_t itemSize);
}

// ProcessLists  // src: PDB 1.10.155
struct ProcessLists {
    char pad0[0xf8];                    // 0x000
    TempEffectArray GlobalTempEffectA;  // 0x0f8
    BSSpinLock GlobalEffectsLock;       // 0x110

    void UpdateGlobalEffects(float afDeltaTime);  // src: PDB 1.10.155
};

// ProcessLists::UpdateGlobalEffects  // src: PDB 1.10.155
void ProcessLists::UpdateGlobalEffects(float afDeltaTime)
{
    float deltaTime = afDeltaTime;
    unsigned long currentThreadId = GetCurrentThreadId();

    if (this->GlobalEffectsLock.owningThread == currentThreadId)
    {
        _InterlockedIncrement((long*)&this->GlobalEffectsLock.lockCount);
    }
    else
    {
        bool acquired = _InterlockedCompareExchange((long*)&this->GlobalEffectsLock.lockCount, 1, 0) == 0;
        if (!acquired)
            return;
        this->GlobalEffectsLock.owningThread = currentThreadId;
        _mm_mfence();
    }

    TempEffectArray* effects = &this->GlobalTempEffectA;
    UpdateAndRemoveFunctor functor;
    functor.deltaTime = &deltaTime;
    BSTArray_ConditionalRemove_4(effects, &functor, 1);

    uint32_t iSize = effects->size;
    uint32_t iAllocSize = effects->capacity;
    if (iAllocSize >= 2 * iSize)
    {
        AllocatorFunctor arFunctor;
        arFunctor.vftable = DAT_142c4a948;
        arFunctor.allocator = effects;
        BSTArrayBase_SetAllocSize((BSTArrayBase*)effects, arFunctor, iAllocSize, iSize, 8u);
    }

    uint32_t lockCount = this->GlobalEffectsLock.lockCount;
    uint32_t newCount = lockCount - 1;
    if (newCount == 0)
    {
        this->GlobalEffectsLock.owningThread = newCount;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&this->GlobalEffectsLock.lockCount, newCount, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&this->GlobalEffectsLock.lockCount);
    }
}
}   // namespace f4m_140f0db90

// @f4 0x140f0dc70
// ProcessLists::UpdateMagicEffects   processlists.cpp:4587
namespace f4m_140f0dc80 {
extern uint32_t (__stdcall *const imp_GetCurrentThreadId)();

void BSTArray_ConditionalRemove_4(void* array, float* const* value, bool always);
void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t size, uint32_t itemSize);

extern uint8_t ReferenceEffect_bUpdating;
extern const void* const DAT_142c4a948;

struct ValueList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ThreadOwnedList {
    uint8_t pad0[0x118];
    ValueList list;
    BSSpinLock lock;
};

// src: PC_PDB_2019 0x140f0dc80
void ProcessLists_UpdateMagicEffects(ThreadOwnedList* self, float afDeltaTime)
{
    float localValue = afDeltaTime;
    const uint32_t tid = imp_GetCurrentThreadId();
    if (self->lock.owningThread == tid)
    {
        _InterlockedIncrement((long*)&self->lock.lockCount);
    }
    else
    {
        const bool acquired = _InterlockedCompareExchange((long*)&self->lock.lockCount, 1, 0) == 0;
        if (acquired)
        {
            self->lock.owningThread = tid;
            _mm_mfence();
        }
        else
        {
            return;
        }
    }

    ReferenceEffect_bUpdating = 1;

    ValueList* list = &self->list;
    float* valuePtr = &localValue;
    BSTArray_ConditionalRemove_4(list, &valuePtr, true);

    const uint32_t size = list->base.size;
    if (list->allocator.capacity >= size * 2)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
        BSTArrayBase_SetAllocSize(&list->base, functor, list->allocator.capacity, size, 8);
    }

    self->lock.Unlock();
    ReferenceEffect_bUpdating = 0;
}
}   // namespace f4m_140f0dc80

// @f4 0x140f0dd70
// ProcessLists::UpdateInterfaceTempEffects   processlists.cpp:4601
namespace f4m_140f0dd80 {
// A heap-backed pointer array in the engine's array layout: the heap allocator
// first, then the element count.  src: reasoned name
struct PointerArray
{
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The owner of the pointer array and the spin lock that guards it.
// src: reasoned name
struct Owner
{
    char pad00[0x138];   // +0x000
    PointerArray array;  // +0x138
    BSSpinLock lock;     // +0x150
};

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
extern "C" void BSTArray_ConditionalRemove_4(PointerArray* array, const float** key, bool remove);
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t capacity, uint32_t count, uint32_t itemSize);

// Releases the lock, handing the owning-thread field to the last holder.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedLock()
    {
        if (m_pLock)
            Unlock(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// Removes the entries matching the value from the guarded array and shrinks the
// backing store when it is at least twice the used size.  src: reasoned name
extern "C" void ProcessLists_UpdateInterfaceTempEffects(Owner* self, float value)
{
    float v = value;
    ScopedLock guard(&self->lock);

    const float* key = &v;
    PointerArray* array = &self->array;
    BSTArray_ConditionalRemove_4(array, &key, true);

    if (array->allocator.capacity >= 2 * array->base.size)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        BSTArrayBase_SetAllocSize(&array->base, functor, array->allocator.capacity,
                      array->base.size, sizeof(void*));
    }
}
}   // namespace f4m_140f0dd80

// @f4 0x140f0de30
// ProcessLists::SuspendReferenceTempEffects   processlists.cpp:4655
namespace f4m_140f0de40 {
// addr: 0x140f0de40

// src: PC_PDB_2019 0x140f0de40
// src: public symbol name, PC_PDB_2019 0x140f0de40 ProcessLists::SuspendReferenceTempEffects
// ProcessLists::SuspendReferenceTempEffects: suspend every reference effect of this reference.

struct RefHandle_140f0de40 {
    RefHandle_140f0de40(const RefHandle_140f0de40& other) throw() : m_Handle(other.m_Handle) {}
    bool operator==(const RefHandle_140f0de40& other) const { return m_Handle == other.m_Handle; }
    uint32_t m_Handle;
};

class BSTempEffect_140f0de40 {
public:
    virtual void Unk_000();
    virtual void Unk_008();
    virtual void Unk_010();
    virtual void Unk_018();
    virtual void Unk_020();
    virtual void Unk_028();
    virtual void Unk_030();
    virtual void Unk_038();
    virtual void Unk_040();
    virtual void Unk_048();
    virtual void Unk_050();
    virtual void Unk_058();
    virtual void Unk_060();
    virtual void Unk_068();
    virtual void Unk_070();
    virtual void Unk_078();
    virtual void Unk_080();
    virtual void Unk_088();
    virtual void Unk_090();
    virtual void Unk_098();
    virtual void Unk_0A0();
    virtual void Unk_0A8();
    virtual void Unk_0B0();
    virtual void Unk_0B8();
    virtual void Unk_0C0();
    virtual void Unk_0C8();
    virtual void Unk_0D0();
    virtual void Unk_0D8();
    virtual void Unk_0E0();
    virtual void Unk_0E8();
    virtual void Unk_0F0();
    virtual void Unk_0F8();
    virtual void Unk_100();
    virtual void Unk_108();
    virtual void Unk_110();
    virtual void Unk_118();
    virtual void Unk_120();
    virtual void Unk_128();
    virtual void Unk_130();
    virtual void Unk_138();
    virtual void Unk_140();
    virtual void Unk_148();
    virtual void Unk_150();
    virtual void Unk_158();
    virtual void Unk_160();
    virtual void Unk_168();
    virtual void Unk_170();
    virtual int GetType();
    virtual void Unk_180();
    virtual void Unk_188();
    virtual void Unk_190();
    virtual void Unk_198();
    virtual void Unk_1A0();
    virtual void Unk_1A8();
    virtual void Unk_1B0();
    virtual void Unk_1B8();
    virtual void Unk_1C0();
    virtual void Unk_1C8();
    virtual void Unk_1D0();
    virtual void Suspend();

    unsigned char ucUnused08[0x30];
    RefHandle_140f0de40 hRef;
};


class TempEffectArray_140f0de40 {
public:
    class Iterator_140f0de40 {
    public:
        Iterator_140f0de40(BSTempEffect_140f0de40** apPtr) : pPtr(apPtr) {}
        BSTempEffect_140f0de40*& operator*() const { return *pPtr; }
        Iterator_140f0de40& operator++() { ++pPtr; return *this; }
        bool operator!=(const Iterator_140f0de40& arOther) const { return pPtr != arOther.pPtr; }
        BSTempEffect_140f0de40** pPtr;
    };
    BSTempEffect_140f0de40** data;
    uint32_t uiCapacity;
    uint32_t uiUnused;
    uint32_t size;
    bool empty() const { return size == 0; }
    Iterator_140f0de40 begin() { return empty() ? 0 : data; }
    Iterator_140f0de40 end() { return empty() ? 0 : data + size; }
};

class ProcessLists_140f0de40 {
public:
    void ProcessLists_SuspendReferenceTempEffects(RefHandle_140f0de40 ahReference);

    unsigned char ucUnused[0x118];
    TempEffectArray_140f0de40 MagicEffectA;
    BSSpinLock MagicEffectsLock;
};

extern const uint32_t BSUntypedPointerHandle_hNull;

// Suspends one effect when it is a reference effect on the captured reference.
struct SuspendIfReference_140f0de40 {
    explicit SuspendIfReference_140f0de40(const RefHandle_140f0de40& arRef) throw() : hRef(arRef) {}
    void operator()(BSTempEffect_140f0de40* apEffect) const
    {
        if (apEffect && (apEffect->GetType() == 9 || apEffect->GetType() == 10) && apEffect->hRef == hRef)
            apEffect->Suspend();
    }
    RefHandle_140f0de40 hRef;
};

void ProcessLists_140f0de40::ProcessLists_SuspendReferenceTempEffects(RefHandle_140f0de40 ahReference) throw()
{
    if (ahReference.m_Handle != BSUntypedPointerHandle_hNull)
    {
        SuspendIfReference_140f0de40 functor(ahReference);
        BSAutoLock<BSSpinLock> lock(MagicEffectsLock);
        TempEffectArray_140f0de40::Iterator_140f0de40 it = MagicEffectA.begin();
        TempEffectArray_140f0de40::Iterator_140f0de40 itEnd = MagicEffectA.end();
        for (; it != itEnd; ++it)
        {
            if (*it)
                functor(*it);
        }
    }
}
}   // namespace f4m_140f0de40

// @f4 0x140f0df40
// ProcessLists::SuspendReferenceTempEffects   processlists.cpp:4643
namespace f4m_140f0df50 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x28];
	unsigned int u28;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned int BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(void*);
void ProcessLists_SuspendReferenceTempEffects(unsigned __int64, void*);

void ProcessLists_SuspendReferenceTempEffects_2(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local10 kLocal10;
	if (apArg1)
	{
	unsigned int v0;
	if (!(apArg1->u28 & 0x3ff))
	{
	v0 = BSUntypedPointerHandle_hNull;
	}
	else
	{
	BSPointerHandleManagerInterface_CreateHandle(&kLocal10);
	v0 = kLocal10.u0;
	}
	kLocal10.u0 = v0;
	ProcessLists_SuspendReferenceTempEffects(auiArg0, &kLocal10);
	}
}
}   // namespace f4m_140f0df50

// @f4 0x140f0e290
// ProcessLists::GetTempEffect   processlists.cpp:4619
namespace f4m_140f0e2a0 {
extern uint32_t BSUntypedPointerHandle_hNull;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140f0e2a0
{
    explicit BSAutoLock_140f0e2a0(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140f0e2a0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Query_140f0e2a0
{
    uint32_t id;
    uint32_t tag;
    void* pad08;
    void* result;
};

struct Table_140f0e2a0
{
    char storage[0x18];
};

struct Registry_140f0e2a0
{
    char pad00[0xf8];
    Table_140f0e2a0 secondary;      // 0xf8
    BSSpinLock secondaryLock;       // 0x110
    Table_140f0e2a0 primary;        // 0x118
    BSSpinLock primaryLock;         // 0x130

    void* ProcessLists_GetTempEffect(uint32_t id) throw();
};

void BSTArray_ForEach(Table_140f0e2a0* table, Query_140f0e2a0* query) throw();
void BSTArray_ForEach_2(Table_140f0e2a0* table, Query_140f0e2a0* query) throw();

void* Registry_140f0e2a0::ProcessLists_GetTempEffect(uint32_t id) throw()
{
    Query_140f0e2a0 query;
    query.id = id;
    query.tag = BSUntypedPointerHandle_hNull;
    query.pad08 = 0;
    query.result = 0;
    {
        BSAutoLock_140f0e2a0 guard(&primaryLock);
        BSTArray_ForEach(&primary, &query);
    }
    if (!query.result)
    {
        query.result = 0;
        BSAutoLock_140f0e2a0 guard(&secondaryLock);
        BSTArray_ForEach_2(&secondary, &query);
    }
    return query.result;
}
}   // namespace f4m_140f0e2a0

// @f4 0x140f0e370
// ProcessLists::DetachTempEffects   processlists.cpp:4667
namespace f4m_140f0e380 {
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
struct LockGuard {
  BSSpinLock *lock;
  explicit LockGuard(BSSpinLock &target) : lock(&target) {
    BSSpinLock_Lock(lock, 0);
  }
  LockGuard &operator=(LockGuard &&rhs) {
    if (rhs.lock != lock) {
      std::swap(lock, rhs.lock);
    }
    return *this;
  }
  void unlock() {
    if (lock) {
      long count = lock->lockCount;
      long remaining = count - 1;
      if (remaining == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long *)&lock->lockCount, remaining, count);
      } else {
        _InterlockedDecrement((long *)&lock->lockCount);
      }
    }
  }
};

struct BSTempEffect;
struct EffectMethods {
  void (*destruct)(BSTempEffect *);
  void (*deleteThis)(BSTempEffect *);
  void (*objectMethods[40])();
  void (*detach)(BSTempEffect *);
};
struct BSTempEffect {
  EffectMethods *methods;
  long refCount;
};
struct EffectPointer {
  BSTempEffect *object;
  void release() {
    BSTempEffect *p = object;
    if (p && !_InterlockedDecrement(&p->refCount))
      p->methods->deleteThis(p);
  }
};
struct TempEffectArray {
  struct Iterator {
    EffectPointer *cursor;
    Iterator() : cursor(0) {}
    Iterator(EffectPointer *p) : cursor(p) {}
    Iterator &operator=(EffectPointer *p) {
      cursor = p;
      return *this;
    }
    EffectPointer &operator*() const { return *cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
    Iterator &operator++() {
      ++cursor;
      return *this;
    }
  };
  BSTArrayHeapAllocator allocator;
  BSTArrayBase storage;
  EffectPointer *data() const {
    return static_cast<EffectPointer *>(allocator.data);
  }
  bool empty() const { return !storage.size; }
  void end(Iterator &out) const { out = empty() ? 0 : data() + storage.size; }
  void clearStorage() {
    EffectPointer *first = data();
    if (first) {
      unsigned count = storage.size;
      if (count) {
        size_t left = count;
        do {
          first->release();
          ++first;
        } while (--left);
      }
      allocator.Deallocate();
      storage.size = 0;
    }
  }
  Iterator begin() const { return empty() ? 0 : data(); }
};
struct ProcessLists {
  void ProcessLists_DetachTempEffects(bool immediate);
  char state[0xf8];
  TempEffectArray globalTempEffects;
  BSSpinLock globalEffectsLock;
  TempEffectArray magicEffects;
  BSSpinLock magicEffectsLock;
  TempEffectArray interfaceEffects;
  BSSpinLock interfaceEffectsLock;
};
struct EffectManager;
extern EffectManager *TaskQueueInterface_pInstance;
extern void TaskQueueInterface_QueueDetachTempEffect(EffectManager *, BSTempEffect *);
extern void TaskQueueInterface_QueueRemoveAllDecals(EffectManager *, bool);
void ProcessLists::ProcessLists_DetachTempEffects(bool immediate) {
  LockGuard guard(globalEffectsLock);
  {
    auto &&it = globalTempEffects.begin();
    TempEffectArray::Iterator last;
    globalTempEffects.end(last);
    for (; it != last; ++it) {
      BSTempEffect *effect = (*it).object;
      if (effect) {
        if (immediate)
          effect->methods->detach(effect);
        else
          TaskQueueInterface_QueueDetachTempEffect(TaskQueueInterface_pInstance, effect);
      }
    }
    globalTempEffects.clearStorage();
  }
  {
    LockGuard next(magicEffectsLock);
    guard = std::move(next);
    next.unlock();
  }
  {
    auto &&it = magicEffects.begin();
    TempEffectArray::Iterator last;
    magicEffects.end(last);
    for (; it != last; ++it) {
      BSTempEffect *effect = (*it).object;
      if (effect) {
        if (immediate)
          effect->methods->detach(effect);
        else
          TaskQueueInterface_QueueDetachTempEffect(TaskQueueInterface_pInstance, effect);
      }
    }
    magicEffects.clearStorage();
  }
  TaskQueueInterface_QueueRemoveAllDecals(TaskQueueInterface_pInstance, true);
  guard.unlock();
}
}   // namespace f4m_140f0e380

// @f4 0x140f0e5c0
// ProcessLists::Accumulate1stPersonEffects   processlists.cpp:4681
namespace f4m_140f0e5d0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Mgr_140f0e5d0 {
    uint8_t unk00[0xf8];
    uint8_t sub_f8[0x18];
    BSSpinLock lock;
};

extern "C" {
extern Mgr_140f0e5d0* DAT_1458cee98;
void BSTArray_ForEach_3(void* sub, void** arg);
}

void ProcessLists_Accumulate1stPersonEffects(void* arg) {
    Mgr_140f0e5d0* mgr = DAT_1458cee98;
    void* local = arg;
    LockGuard guard(&mgr->lock);
    BSTArray_ForEach_3(mgr->sub_f8, &local);
}
}   // namespace f4m_140f0e5d0

// @f4 0x140f0e640
// ProcessLists::PrintActorsInDialog   processlists.cpp:4859
namespace f4m_140f0e650 {
// Does nothing (an empty override or callback).
void ProcessLists_PrintActorsInDialog()
{
}
}   // namespace f4m_140f0e650

// @f4 0x140f0f080
// ProcessLists::AlertGuardsToPlayerResistingArrest   processlists.cpp:6552
namespace f4m_140f0f090 {
struct RefHolder_140f0f090
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

class TESObjectREFR_140f0f090
{
public:
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    RefHolder_140f0f090 holder;     // 0x20
    uint64_t field030;
    uint64_t field038;
    uint64_t field040;
    uint64_t field048;
    uint64_t field050;
    uint64_t field058;
    uint64_t field060;
    uint64_t field068;
    uint64_t field070;
    uint64_t field078;
    uint64_t field080;
    uint64_t field088;
    uint64_t field090;
    uint64_t field098;
    uint64_t field0A0;
    uint64_t field0A8;
    uint64_t field0B0;
    uint64_t field0B8;
    uint64_t field0C0;
    uint64_t field0C8;
    uint64_t field0D0;
    uint64_t field0D8;
    uint64_t field0E0;
    uint64_t field0E8;
    uint64_t field0F0;
    uint64_t field0F8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    uint64_t field170;
    uint64_t field178;
    uint64_t field180;
    uint64_t field188;
    uint64_t field190;
    uint64_t field198;
    uint64_t field1A0;
    uint64_t field1A8;
    uint64_t field1B0;
    uint64_t field1B8;
    uint64_t field1C0;
    uint64_t field1C8;
    uint64_t field1D0;
    uint64_t field1D8;
    uint64_t field1E0;
    uint64_t field1E8;
    uint64_t field1F0;
    uint64_t field1F8;
    uint64_t field200;
    uint64_t field208;
    uint64_t field210;
    uint64_t field218;
    uint64_t field220;
    uint64_t field228;
    uint64_t field230;
    uint64_t field238;
    uint64_t field240;
    uint64_t field248;
    uint64_t field250;
    uint64_t field258;
    uint64_t field260;
    uint64_t field268;
    uint64_t field270;
    uint64_t field278;
    uint64_t field280;
    uint64_t field288;
    uint64_t field290;
    uint64_t field298;
    uint64_t field2A0;
    uint64_t field2A8;
    uint64_t field2B0;
    uint64_t field2B8;
    uint64_t field2C0;
    uint64_t field2C8;
    uint32_t flags;                 // 0x2d0

    bool IsFlagged() const { return (flags >> 30) & 1; }
};

struct ConstIter_140f0f090 { explicit ConstIter_140f0f090(uint32_t* q) : p(q) {} ~ConstIter_140f0f090() {} uint32_t* p; };
struct Iter_140f0f090 : ConstIter_140f0f090 { explicit Iter_140f0f090(uint32_t* q) : ConstIter_140f0f090(q) {} };

struct Owner_140f0f090
{
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    uint64_t field020;
    uint64_t field028;
    uint64_t field030;
    uint64_t field038;
    uint32_t* data;                 // 0x40
    uint64_t field048;
    uint32_t size;                  // 0x50

    uint32_t* begin() { return size == 0 ? 0 : data; }
    uint32_t* end() { return size == 0 ? 0 : data + size; }

    void ProcessLists_AlertGuardsToPlayerResistingArrest(void* target);
};

extern void* pPlayer_f;

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR_140f0f090** out) throw();
void* Actor_GetCrimeTrackingFaction(TESObjectREFR_140f0f090* refr) throw();
int Actor_RequestDetectionLevel(TESObjectREFR_140f0f090* refr, void* player, int mode) throw();
void Actor_StartCombat(TESObjectREFR_140f0f090* refr, void* player, int flag) throw();

void Owner_140f0f090::ProcessLists_AlertGuardsToPlayerResistingArrest(void* target)
{
    Iter_140f0f090 it(begin());
    uint32_t* last = end();
    for (; it.p != last; ++it.p)
    {
        uint32_t handle = *it.p;
        TESObjectREFR_140f0f090* out = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, &out);
        TESObjectREFR_140f0f090* refr = out;
        if (refr)
        {
            if (refr->IsFlagged() && Actor_GetCrimeTrackingFaction(refr) == target)
            {
                if (Actor_RequestDetectionLevel(refr, pPlayer_f, 3) > 0)
                    Actor_StartCombat(refr, pPlayer_f, 0);
            }
            RefHolder_140f0f090* h = &refr->holder;
            if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
                h->Destroy();
        }
    }
}
}   // namespace f4m_140f0f090

// @f4 0x140f0f400
// ProcessLists::ClearCachedFactionFightReactions   processlists.cpp:5925
namespace f4m_140f0f410 {
// addr: 0x140f0f410
// src: PC_PDB_2019 0x140f0f410
// ProcessLists::ClearCachedFactionFightReactions (Game/ai/ProcessLists.cpp): every
// high-process actor and the player forget their cached faction fight reactions.

// src: modding community (NiRefObject)
class NiRefObject_140f0f410
{
public:
    virtual ~NiRefObject_140f0f410();
    virtual void DeleteThis();

    long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm_140f0f410
{
public:
    virtual ~TESForm_140f0f410();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (Actor, reduced: the handle reference count base sits at +0x20, low 10 bits of the count are references)
class Actor_140f0f410 : public TESForm_140f0f410, public NiRefObject_140f0f410
{
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle_140f0f410
{
    uint32_t uiHandle;
};

// src: modding community (NiPointer<Actor>)
struct ActorPtr_140f0f410
{
    Actor_140f0f410* m_pObject;
};

// src: PC_PDB_2019 (ProcessLists, reduced to the field this function reads)
struct ProcessLists_140f0f410
{
    char unk00[0x40];
    ActorHandle_140f0f410* highActorHandles;   // 40
    uint64_t highActorCapacity;                // 48
    uint32_t highActorCount;                   // 50
};

extern Actor_140f0f410* pPlayer_f;   // the player singleton

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle_140f0f410& arHandle, ActorPtr_140f0f410& arSmartPointer);
// Actor::ClearCachedFactionFightReaction
void Actor_ClearCachedFactionFightReaction(Actor_140f0f410* apActor, bool abUnused);

void ProcessLists_ClearCachedFactionFightReactions(const ProcessLists_140f0f410* apThis)
{
    ActorHandle_140f0f410* it = !apThis->highActorCount ? 0 : apThis->highActorHandles;
    ActorHandle_140f0f410* last = !apThis->highActorCount ? 0 : apThis->highActorHandles + apThis->highActorCount;
    for (; it != last; ++it) {
        ActorHandle_140f0f410 hactor = *it;
        ActorPtr_140f0f410 spactor;
        spactor.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(hactor, spactor);
        Actor_140f0f410* pActor = spactor.m_pObject;
        if (pActor) {
            Actor_ClearCachedFactionFightReaction(pActor, false);
            NiRefObject_140f0f410* pRef = pActor;
            if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                pRef->DeleteThis();
        }
    }
    Actor_ClearCachedFactionFightReaction(pPlayer_f, false);
}
}   // namespace f4m_140f0f410

// @f4 0x140f0f730
// ProcessLists::CleanUpHandleListsAndMaps   processlists.cpp:6079
namespace f4m_140f0f740 {
// Does nothing (an empty override or callback).
void ProcessLists_CleanUpHandleListsAndMaps()
{
}
}   // namespace f4m_140f0f740

// @f4 0x140f0f740
// ProcessLists::SaveGame   processlists.cpp:4936
namespace f4m_140f0f750 {
// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class Crime
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019
class ProcessLists
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad000[0x18];                               // 00 event sink, singleton, MovementSyncSema
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int32_t iNumberHighActors;                          // 20
    int32_t iNumberFullyEnabledHighActors;              // 24
    int32_t iCrimeNumber;                               // 28
    uint8_t pad02c[0xc0 - 0x2c];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];      // c0
    uint8_t pad0f8[0x200 - 0xf8];
    float fPlayerActionCommentTimer;                    // 200
    float fPlayerKnockObjectCommentTimer;               // 204
};

// src: PC_PDB_2019 0x140f0f750
void ProcessLists::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(fPlayerActionCommentTimer);
    apSaveGameBuffer->Write(fPlayerKnockObjectCommentTimer);
    apSaveGameBuffer->Write(fCrimeUpdateTimer);
    apSaveGameBuffer->Write(iCrimeNumber);
    BSSimpleList<Crime*>** ppList = GlobalCrimeListArray;
    BSSimpleList<Crime*>** const ppEnd = ppList + 7;
    for (; ppList != ppEnd; ++ppList) {
        const BSSimpleList<Crime*>* pList = *ppList;
        uint32_t uiCount = 0;
        const uint32_t uiPosition = apSaveGameBuffer->StartVariableSizedValue();
        for (const BSSimpleList<Crime*>* pNode = pList; pNode; pNode = pNode->m_pkNext) {
            if (pNode->m_item) {
                pNode->m_item->SaveGame(apSaveGameBuffer);
                ++uiCount;
            }
        }
        apSaveGameBuffer->SaveVariableSizedValue(uiCount, uiPosition);
    }
}
}   // namespace f4m_140f0f750

// @f4 0x140f0f890
// ProcessLists::LoadGame   processlists.cpp:4955
namespace f4m_140f0f8a0 {
// src: PC_PDB_2019
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization fence (2 = ready)

// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class Crime
{
public:
    Crime* Crime_ctor();     // Crime::Crime (out of line)
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x88];
};

// src: reasoned name (initialises a new list node, inlined)
template <class T>
__forceinline BSSimpleList<T>* InitNode(void* apMemory, T aItem)
{
    BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(apMemory);
    pNode->m_item = aItem;
    pNode->m_pkNext = 0;
    return pNode;
}

// src: reasoned name (pushes an item to the front of a BSSimpleList, inlined)
template <class T>
__forceinline void PushFront(BSSimpleList<T>& arList, T aItem)
{
    if (aItem) {
        if (arList.m_item) {
            void* pMemory = MemoryManagerAccess::Get().Allocate(sizeof(BSSimpleList<T>), 0, false);
            BSSimpleList<T>* pNode = pMemory ? InitNode(pMemory, arList.m_item) : 0;
            pNode->m_pkNext = arList.m_pkNext;
            arList.m_pkNext = pNode;
            arList.m_item = aItem;
            return;
        }
        arList.m_item = aItem;
    }
}

// src: PC_PDB_2019
class ProcessLists
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad000[0x18];                               // 00 event sink, singleton, MovementSyncSema
    float fCrimeUpdateTimer;                            // 18
    float fRemoveExcessDeadTimer;                       // 1c
    int32_t iNumberHighActors;                          // 20
    int32_t iNumberFullyEnabledHighActors;              // 24
    int32_t iCrimeNumber;                               // 28
    uint8_t pad02c[0xc0 - 0x2c];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];      // c0
    uint8_t pad0f8[0x200 - 0xf8];
    float fPlayerActionCommentTimer;                    // 200
    float fPlayerKnockObjectCommentTimer;               // 204
};

// src: PC_PDB_2019 0x140f0f8a0
void ProcessLists::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&fPlayerActionCommentTimer, sizeof(float), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&fPlayerKnockObjectCommentTimer, sizeof(float), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&fCrimeUpdateTimer, sizeof(float), sizeof(float));
    apLoadGameBuffer->LoadDataEndian(&iCrimeNumber, sizeof(int32_t), sizeof(int32_t));
    BSSimpleList<Crime*>** ppList = GlobalCrimeListArray;
    BSSimpleList<Crime*>** const ppEnd = ppList + 7;
    for (; ppList != ppEnd; ++ppList) {
        const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        if (uiCount) {
            void* pMemory = MemoryManagerAccess::Get().Allocate(sizeof(BSSimpleList<Crime*>), 0, false);
            *ppList = pMemory ? InitNode<Crime*>(pMemory, 0) : 0;
            for (uint32_t i = 0; i < uiCount; ++i) {
                void* pCrimeMemory = MemoryManagerAccess::Get().Allocate(sizeof(Crime), 0, false);
                Crime* pCrime = pCrimeMemory ? static_cast<Crime*>(pCrimeMemory)->Crime_ctor() : 0;
                pCrime->LoadGame(apLoadGameBuffer);
                PushFront(**ppList, pCrime);
            }
        }
    }
}
}   // namespace f4m_140f0f8a0

// @f4 0x140f0fa80
// ProcessLists::InitLoadGame   processlists.cpp:4974
namespace f4m_140f0fa90 {
void ProcessLists_CalculateAliveActorList();

void ProcessLists_InitLoadGame(void)
{
    ProcessLists_CalculateAliveActorList();
    return;
}
}   // namespace f4m_140f0fa90

// @f4 0x140f0fa90
// ProcessLists::Revert   processlists.cpp:4981
namespace f4m_140f0faa0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void * apMem, bool abAlignmentRequired);
class MemoryManager {
public:
    static void Free(void* mem) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), mem, false);
    }
};
class Crime {
public:
    ~Crime();
    static void operator delete(void* ptr) { MemoryManager::Free(ptr); }
};
typedef BSSimpleList<Crime*> CrimeList;
extern void BSSimpleList_dtor(CrimeList*);
class CrimeListNode : public CrimeList {
public:
    ~CrimeListNode() { BSSimpleList_dtor(this); }
    static void operator delete(void* mem) { MemoryManager::Free(mem); }
};
class BGSLoadGameBuffer;
class ProcessLists {
    char processingState[0x28];
    unsigned iCrimeNumber;
    char actorHandles[0x94];
    CrimeListNode* GlobalCrimeListArray[7];
    char effectsAndQueues[0x108];
    float fPlayerActionCommentTimer, fPlayerKnockObjectCommentTimer;
    int iCurrentLowActor, iCurrentMiddleHighActor, iCurrentMiddleLowActor;
public:
    void Revert(BGSLoadGameBuffer*);
};

// src: PC_PDB_2019 0x140f0faa0
void ProcessLists::Revert(BGSLoadGameBuffer*)
{
    fPlayerActionCommentTimer = fPlayerKnockObjectCommentTimer = 0.0f;
    iCrimeNumber = 0;
    for (auto& list : GlobalCrimeListArray) {
        while (list && list->m_item) {
            delete list->m_item;
            CrimeList* head = list;
            CrimeList* next = head->m_pkNext;
            if (next) {
                head->m_pkNext = next->m_pkNext;
                head->m_item = next->m_item;
                next->m_pkNext = nullptr;
                BSSimpleList_dtor(next);
                MemoryManager::Free(next);
            } else {
                head->m_item = nullptr;
            }
        }
        delete list;
        list = nullptr;
    }
    iCurrentLowActor = 0;
    iCurrentMiddleHighActor = 0;
    iCurrentMiddleLowActor = 0;
}
}   // namespace f4m_140f0faa0

// @f4 0x140f0fc10
// ProcessLists::SaveTempEffects   processlists.cpp:5106
namespace f4m_140f0fc20 {
class BSTempEffect;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};


class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiVersion);
    void SaveData(const uint32_t* apData, uint32_t auiSize, uint32_t auiVersion)
    {
        if (auiSize == sizeof(uint32_t))
        {
            uint32_t uiValue = *apData;
            uint32_t uiNewPosition = uiBufferPosition + auiSize;
            if (uiNewPosition > uiBufferSize)
                BGSSaveGameBuffer_ExpandBuffer(uiNewPosition);
            *reinterpret_cast<uint32_t*>(pBuffer + uiBufferPosition) = uiValue;
            uiBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiSize, sizeof(uint32_t), auiVersion);
        }
    }

protected:
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t auiSize);

public:
    char* pBuffer;               
    uint32_t uiBufferSize;       
    uint32_t uiBufferPosition;   
};

class BGSDecalManager
{
public:
    void BGSDecalManager_SaveAllDecals(BGSSaveGameBuffer* apSaveGameBuffer);
};
extern BGSDecalManager* DAT_1458d4660;   
extern uint32_t BSTempEffect_uiNextID;           

typedef BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> TempEffectArray;

namespace
{
    void ConditionedSaveGameArray(BGSSaveGameBuffer* apSaveGameBuffer, TempEffectArray& arArray);
}


template <class T, template <class> class Policy = BSAutoLockDefaultPolicy>
class ScopedLock : public Policy<T>
{
public:
    explicit ScopedLock(T& lock) throw() : pLock(&lock) { Policy<T>::Lock(*pLock); }
    ~ScopedLock() throw() { if (pLock) Policy<T>::Unlock(*pLock); }
    ScopedLock& operator=(ScopedLock&& arOther) throw()
    {
        if (arOther.pLock != pLock)
            std::swap(pLock, arOther.pLock);
        return *this;
    }

    T* pLock;
};


class ProcessLists
{
public:
    // src: PC_PDB_2019 0x140f0fc20
    void SaveTempEffects(BGSSaveGameBuffer* apSaveGameBuffer) throw();

    char pad_0000[0xf8];
    TempEffectArray GlobalTempEffectA;   
    BSSpinLock GlobalEffectsLock;        
    TempEffectArray MagicEffectA;        
    BSSpinLock MagicEffectsLock;         
    TempEffectArray InterfaceEffectA;    
    BSSpinLock InterfaceEffectsLock;     
};


// src: PC_PDB_2019 0x140f0fc20
void ProcessLists::SaveTempEffects(BGSSaveGameBuffer* apSaveGameBuffer) throw()
{
    DAT_1458d4660->BGSDecalManager_SaveAllDecals(apSaveGameBuffer);
    const uint32_t uinextID = BSTempEffect_uiNextID;
    apSaveGameBuffer->SaveData(&uinextID, 4, 0);

    ScopedLock<BSSpinLock> lock(GlobalEffectsLock);
    ConditionedSaveGameArray(apSaveGameBuffer, GlobalTempEffectA);
    lock = ScopedLock<BSSpinLock>(MagicEffectsLock);
    ConditionedSaveGameArray(apSaveGameBuffer, MagicEffectA);
    lock = ScopedLock<BSSpinLock>(InterfaceEffectsLock);
    ConditionedSaveGameArray(apSaveGameBuffer, InterfaceEffectA);
}
}   // namespace f4m_140f0fc20

// @f4 0x140f107e0
// ProcessLists::GetActorsWithinRangeOfReference   processlists.cpp:6305
namespace f4m_140f107f0 {
// ProcessLists_GetActorsWithinRangeOfReference: releases the referenced objects held by an array wrapper,
// then forwards the remaining state to ProcessLists_GetActorsWithinRangeOfPoint.

struct SubObj {
    void** vtable;
    volatile long refCount;
};

struct Elem {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    SubObj sub;
};

struct ArrayWrap {
    void* unk00;
    Elem** data;
    void* unk10;
    unsigned int count;
};

static inline bool HasItems(const ArrayWrap& a) { return a.count != 0; }

void ProcessLists_GetActorsWithinRangeOfPoint(void* a1, char* a2, float a3, ArrayWrap** a4);

void ProcessLists_GetActorsWithinRangeOfReference(void* pThis, char* a2, float a3, ArrayWrap& a4)
{
    if (!a2)
        return;

    Elem** arr = a4.data;
    if (arr) {
        unsigned int count = a4.count;
        for (unsigned int i = 0; i < count; ++i) {
            Elem* node = *arr;
            if (node) {
                SubObj* s = &node->sub;
                if ((_InterlockedDecrement(&s->refCount) & 0x3FF) == 0)
                    ((void (**)(SubObj*))s->vtable)[1](s);
            }
            ++arr;
        }
        a4.count = 0;
    }

    ArrayWrap* wrap = &a4;
    ProcessLists_GetActorsWithinRangeOfPoint(pThis, a2 + 0xd0, a3, &wrap);
}
}   // namespace f4m_140f107f0

// @f4 0x140f10890
// ProcessLists::GetActorsWithinRangeOfPointFilter   processlists.cpp:6321
namespace f4m_140f108a0 {
// ProcessLists_GetActorsWithinRangeOfPointFilter: empties a scrap array of counted reference pointers (each element destroyed, releasing its
// reference; the buffer is kept) and hands it, together with the fifth argument, to ProcessLists_GetActorsWithinRangeOfPoint_2 along with the
// first three arguments. References keep their BSHandleRefObject part at +0x20 (CommonLibF4 TESObjectREFRs.h: the
// count in the low 10 bits); the array follows CommonLibF4 BSTArray.h (BSScrapArrayAllocator by RTTI); the pointer,
// the array, the pair and the remaining arguments are private stand-ins in own words.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class Reference : public FormPart, public BSHandleRefObject
{
};

class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

struct ReferenceArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ArrayAndValue
{
    ReferenceArray* array;
    void* value;
};

void ProcessLists_GetActorsWithinRangeOfPoint_2(void* first, void* second, float third, ArrayAndValue* arrayAndValue);

void ProcessLists_GetActorsWithinRangeOfPointFilter(void* first, void* second, float third, ReferenceArray& array, void* value)
{
    if (array.allocator._data)
    {
        ReferencePointer* elements = static_cast<ReferencePointer*>(array.allocator._data);
        uint32_t size = array.base.size;
        for (uint32_t i = 0; i < size; ++i)
            elements[i].~ReferencePointer();
        array.base.size = 0;
    }
    ArrayAndValue arrayAndValue = { &array, value };
    ProcessLists_GetActorsWithinRangeOfPoint_2(first, second, third, &arrayAndValue);
}
}   // namespace f4m_140f108a0

// @f4 0x140f10950
// ProcessLists::GetActorsWithinRangeOfPointFilter   processlists.cpp:6333
namespace f4m_140f10960 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    long count;

    void Release()
    {
        if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    void* dispatch;
    uint64_t objectFlags;
    void* owner;
    void* extraData;
    ReferenceCount referenceCount;
};

struct ReferencePointer
{
    ObjectReference* object;

    ~ReferencePointer()
    {
        if (object)
        {
            object->referenceCount.Release();
        }
    }
};

struct ReferenceArray
{
    void* allocator;
    ReferencePointer* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    __forceinline void Clear()
    {
        ReferencePointer* entry = entries;
        if (entry)
        {
            const uint32_t size = count;
            if (size)
            {
                size_t remaining = size;
                do
                {
                    entry->~ReferencePointer();
                    ++entry;
                } while (--remaining);
            }
            count = 0;
        }
    }
};

struct ReferenceSearch;
struct Point3;
struct ReferenceFilter;
struct CollectReferences
{
    ReferenceArray* results;
    ReferenceFilter* filter;
};

void ProcessLists_GetActorsWithinRangeOfPoint_3(ReferenceSearch* search, const Point3& center, float radius,
                  const CollectReferences& visitor);

void ProcessLists_GetActorsWithinRangeOfPointFilter_2(ReferenceSearch* search, const Point3& center, float radius,
                  ReferenceArray* results, ReferenceFilter* filter)
{
    results->Clear();
    const CollectReferences visitor = { results, filter };
    ProcessLists_GetActorsWithinRangeOfPoint_3(search, center, radius, visitor);
}
}   // namespace f4m_140f10960

// @f4 0x140f10a10
// ProcessLists::GetClosestActorWithinRangeOfPoint   processlists.cpp:6347
namespace f4m_140f10a20 {
uint64_t ProcessLists_GetActorsWithinRangeOfPoint_4(float, uint64_t, uint64_t, uint64_t);

extern float DAT_142c48d68;

uint64_t ProcessLists_GetClosestActorWithinRangeOfPoint(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
    };
    LocalHelperState1 localState1;
    const float value1 = DAT_142c48d68;
    localState1.value1 = arg4;
    localState1.value2 = value1;
    const uint64_t callResult1 = ProcessLists_GetActorsWithinRangeOfPoint_4(value1, arg2, arg3, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_140f10a20

// @f4 0x140f10a40
// ProcessLists::GetActorsWithinRangeOfPoint   processlists.cpp:6358
namespace f4m_140f10a50 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiPoint3;
class ScrapHeap;

template <class T> class NiPointer {
public:
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace {
template <class Allocator> struct GetActorsbyPtrFunctor;
template <> struct GetActorsbyPtrFunctor<BSScrapArrayAllocator> {
    BSScrapArray<NiPointer<Actor> >& actors;
};
}

class ProcessLists {
public:
    void GetActorsWithinRangeOfPoint(const NiPoint3& center, float radius, BSScrapArray<NiPointer<Actor> >& actors) const;

private:
    void ProcessLists_GetActorsWithinRangeOfPoint(const NiPoint3& center, float radius, GetActorsbyPtrFunctor<BSScrapArrayAllocator>& functor) const;
};

// src: PC_PDB_2019 0x140f10a50
void ProcessLists::GetActorsWithinRangeOfPoint(const NiPoint3& center, float radius, BSScrapArray<NiPointer<Actor> >& actors) const
{
    NiPointer<Actor>* actor = actors.GetData();
    if (actor) {
        if (uint32_t count = actors.size) {
            size_t remaining = count;
            do {
                actor->~NiPointer<Actor>();
                ++actor;
            } while (--remaining);
        }
        actors.size = 0;
    }
    GetActorsbyPtrFunctor<BSScrapArrayAllocator> functor = { actors };
    ProcessLists_GetActorsWithinRangeOfPoint(center, radius, functor);
}
}   // namespace f4m_140f10a50

// @f4 0x140f10ae0
// ProcessLists::GetMovementState   processlists.cpp:6375
namespace f4m_140f10af0 {
class RefBase_140f10af0
{
public:
	virtual void v0();
	virtual void Destroy();

	volatile long refCount;     // 0x08
};

struct Object_140f10af0
{
	char pad00[0x1a];
	uint8_t type;               // 0x1a
	char pad1b[0x20 - 0x1b];
	RefBase_140f10af0 ref;      // 0x20
	char pad30[0x128 - 0x30];
	char payload[1];            // 0x128
};

Object_140f10af0* TESForm_GetFormByNumericID(uint32_t id) throw();

void* ProcessLists_GetMovementState(void* self, uint32_t id)
{
	void* result = 0;
	Object_140f10af0* object = TESForm_GetFormByNumericID(id);
	if (object && object->type == 0x41)
	{
		_InterlockedIncrement((long*)&object->ref.refCount);
		result = object->payload;
		RefBase_140f10af0* ref = &object->ref;
		if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
			ref->Destroy();
	}
	return result;
}
}   // namespace f4m_140f10af0

// @f4 0x140f10b40
// ProcessLists::ForOneMovementController   processlists.cpp:6398
namespace f4m_140f10b50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


Object* TESForm_GetFormByNumericID(int, int, void*);
Object2* Actor_QMovementControllerNPC(Object*);

void ProcessLists_ForOneMovementController(void* apArg1, int apArg2, Object4* apArg3)
{
    Object* result = (Object*)(TESForm_GetFormByNumericID(apArg2, apArg2, apArg3));
    if (result != 0 && result->m1a == 0x41)
    {
        _InterlockedIncrement((long*)&result->m28);
        Object2* result2 = (Object2*)Actor_QMovementControllerNPC(result);
        Object3* value4 = result2->m0;
        if (result2->m0 != 0)
        {
            void* value3 = result2->m0;
            _InterlockedIncrement((long*)&result2->m0->m8);
            value4 = (Object3*)value3;
        }
        if (value4 != 0)
        {
            apArg3->vf1(value4);
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->vf0(-1 + 2);
            }
        }
        Object5* sub = (Object5*)&result->m20;
        long result5 = _InterlockedDecrement((long*)&sub->m8);
        if (((result5) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_140f10b50

// @f4 0x140f10be0
// ProcessLists::ForEachMovementController   processlists.cpp:6450
namespace f4m_140f10bf0 {
extern const void* const DAT_142d46b10[];
struct MovementControllerAIAdapter_140f10bf0 { const void* const* vtable; void* controller; };
void ProcessLists_ForEachMovementController(void* self, MovementControllerAIAdapter_140f10bf0* adapter);
void RunWithAIAdapter_140f10bf0(void* self, void* controller) { MovementControllerAIAdapter_140f10bf0 a; a.vtable = DAT_142d46b10; a.controller = controller; ProcessLists_ForEachMovementController(self, &a); }
}   // namespace f4m_140f10bf0

// @f4 0x140f10c10
// ProcessLists::ForEachMovementController   processlists.cpp:6460
namespace f4m_140f10c20 {
struct MovementControllerNPC;

struct IMovementControllerNPCFunctor
{
    virtual void unknown();
    virtual void operator()(MovementControllerNPC* controller);
};

struct MovementControllerNPC
{
    virtual void Destroy(int flag);
    long refCount;
};

struct HandleRefObject
{
    virtual void unknown();
    virtual void DeleteThis();
    long refCount;
};

struct Actor
{
    char pad[0x20];
    HandleRefObject handleRef;
};

struct MovementControllerResult
{
    MovementControllerNPC* pPtr;
};

struct ActorHandle
{
    uint32_t bits;
};

struct ActorSmartPointer
{
    Actor* object;
};

ActorSmartPointer* BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle* handle, ActorSmartPointer* out);
MovementControllerResult* Actor_QMovementControllerNPC(Actor* actor);

struct HandleCursor
{
    uint32_t* ptr;
};

struct ActorHandleArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    uint32_t* begin() const { return empty() ? 0 : static_cast<uint32_t*>(allocator.data); }
    uint32_t* end() const { return empty() ? 0 : static_cast<uint32_t*>(allocator.data) + base.size; }
};

struct ProcessLists
{
    char pad[0x40];
    ActorHandleArray HighActorHandleArray;

    void ForEachMovementController(IMovementControllerNPCFunctor& arFunctor) const; // src: PC_PDB_2019 0x140f10c20
};

void ProcessLists::ForEachMovementController(IMovementControllerNPCFunctor& arFunctor) const
{
    HandleCursor cursor;
    cursor.ptr = HighActorHandleArray.begin();
    uint32_t* v6 = HighActorHandleArray.end();
    for (; cursor.ptr != v6; ++cursor.ptr)
    {
        ActorHandle hactor;
        ActorSmartPointer spotherActor;
        hactor.bits = *cursor.ptr;
        spotherActor.object = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(&hactor, &spotherActor);
        if (spotherActor.object != nullptr)
        {
            MovementControllerResult* result = Actor_QMovementControllerNPC(spotherActor.object);
            MovementControllerNPC* pPtr = result->pPtr;
            if (result->pPtr != nullptr)
                _InterlockedIncrement(&pPtr->refCount);
            if (pPtr != nullptr)
            {
                arFunctor.operator()(pPtr);
                if (_InterlockedDecrement(&pPtr->refCount) == 0)
                    pPtr->Destroy(1);
            }
            HandleRefObject* ref = &spotherActor.object->handleRef;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace f4m_140f10c20

// @f4 0x140f11010
// ProcessLists::QInInitPackageLocationQueue   processlists.cpp:6515
namespace f4m_140f11020 {
struct IntList_140f11020
{
    uint8_t unk00[0x1b0];      
    uint32_t* data;            
    uint8_t unk1b8[8];         
    uint32_t size;             
};

bool ProcessLists_QInInitPackageLocationQueue(const IntList_140f11020* list, const uint32_t* value)
{
    uint32_t count = list->size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i)
    {
        if (list->data[i] == *value)
            index = i;
    }
    return index != ~0u;
}
}   // namespace f4m_140f11020

// @f4 0x140f11080
// ProcessLists::QInInitAnimationPositionQueue   processlists.cpp:6520
namespace f4m_140f11090 {
struct IntList_140f11090
{
    uint8_t unk000[0x1d0];   
    uint32_t* data;          
    uint8_t unk1d8[8];       
    uint32_t size;           
};

bool ProcessLists_QInInitAnimationPositionQueue(const IntList_140f11090* list, const uint32_t* value)
{
    uint32_t count = list->size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i)
    {
        if (list->data[i] == *value)
            index = i;
    }
    return index != ~0u;
}
}   // namespace f4m_140f11090

// @f4 0x140f112b0
// ProcessLists::ActorAndProcess::ActorAndProcess   processlists.cpp:2425
namespace f4m_140f112c0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(void* self, void* obj);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_140f112c0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
};

extern "C" Cls_140f112c0* ProcessLists_ActorAndProcess_ctor(Cls_140f112c0* self)
{
    uint32_t v = BSUntypedPointerHandle_hNull;
    self->unk00 = nullptr;
    uint32_t local = v;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&local, self);
    self->unk08 = nullptr;
    self->unk10 = 0;
    return self;
}
}   // namespace f4m_140f112c0

// @f4 0x140f11380
// ProcessLists::AddTempEffectNow   processlists.cpp:4413
namespace f4m_140f11390 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

// Holds a spin lock for the scope; the release clears the owner on the last level.
struct SpinLockGuard
{
    explicit SpinLockGuard(BSSpinLock* l) : lock(l)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// Reference whose kind and flag come from virtual calls.
class Reference
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual int GetKind();      // slot 47
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual bool IsPrimary();   // slot 51
};

// Locked list of references.
struct ReferenceList
{
    Reference** data;
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10
    uint32_t pad14;
};

void BSTArray_Clear(ReferenceList* list, bool force) throw();
void BSTArray_Add(ReferenceList* list, Reference* reference) throw();

// Tracks references in three lists, each with its own lock.
struct ReferenceTracker
{
    uint8_t unk000[0xf8];
    ReferenceList others;          // 0x0f8
    BSSpinLock othersLock;         // 0x110
    ReferenceList secondary;       // 0x118
    BSSpinLock secondaryLock;      // 0x130
    ReferenceList primary;         // 0x138
    BSSpinLock primaryLock;        // 0x150

    void ProcessLists_AddTempEffectNow(Reference* reference);
};

void ProcessLists_ForEachMagicTempEffect(ReferenceTracker* tracker, Reference** reference) throw();

// Adds the reference to the list matching its kind.
void ReferenceTracker::ProcessLists_AddTempEffectNow(Reference* reference)
{
    if (!reference)
        return;
    int kind = reference->GetKind();
    if (kind >= 8 && kind <= 11)
    {
        if (reference->IsPrimary())
        {
            SpinLockGuard guard(&primaryLock);
            if (primary.size)
                BSTArray_Clear(&primary, true);
            BSTArray_Add(&primary, reference);
        }
        else
        {
            SpinLockGuard guard(&secondaryLock);
            Reference* added = reference;
            ProcessLists_ForEachMagicTempEffect(this, &added);
            BSTArray_Add(&secondary, reference);
        }
    }
    else
    {
        SpinLockGuard guard(&othersLock);
        BSTArray_Add(&others, reference);
    }
}
}   // namespace f4m_140f11390

// @f4 0x140f11490
// ProcessLists::RemoveTempEffectNow   processlists.cpp:4470
namespace f4m_140f114a0 {
// src: PC_PDB_2019 0x140f114a0

namespace {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct BSTempEffect {
    virtual void V00();
    uint32_t GetType() {
        void** vtbl = *reinterpret_cast<void***>(this);
        typedef uint32_t (*Fn)(BSTempEffect*);
        return reinterpret_cast<Fn>(vtbl[0x178 / 8])(this);
    }
    bool V198() {
        void** vtbl = *reinterpret_cast<void***>(this);
        typedef bool (*Fn)(BSTempEffect*);
        return reinterpret_cast<Fn>(vtbl[0x198 / 8])(this);
    }
};

struct EffectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    int32_t Find(BSTempEffect* p) const {
        int32_t found = -1;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && found == -1; ++i) {
            if (static_cast<BSTempEffect**>(data)[i] == p) {
                found = static_cast<int32_t>(i);
            }
        }
        return found;
    }
};
}  // namespace

extern "C" {
void BSTArray_Remove(EffectArray*, int32_t, uint32_t);
void ProcessLists_ForEachMagicTempEffect_2(void*, BSTempEffect**);
}

class ProcessLists {
public:
    uint8_t u00[0xF8];
    EffectArray GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    EffectArray MagicEffectA;
    BSSpinLock MagicEffectsLock;
    EffectArray InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;

    void RemoveTempEffect(BSTempEffect* apEffect);
};

void ProcessLists::RemoveTempEffect(BSTempEffect* apEffect) {
    if (!apEffect) {
        return;
    }
    uint32_t t = apEffect->GetType();
    if (t >= 8 && t <= 11) {
        if (apEffect->V198()) {
            LockGuard guard(&InterfaceEffectsLock);
            EffectArray* arr = &InterfaceEffectA;
            int32_t idx = -1;
            uint32_t count = arr->size;
            for (uint32_t i = 0; i < count && idx == -1; ++i) {
                if (static_cast<BSTempEffect**>(arr->data)[i] == apEffect) {
                    idx = static_cast<int32_t>(i);
                }
            }
            if (idx != -1) {
                BSTArray_Remove(arr, idx, 1);
            }
        } else {
            LockGuard guard(&MagicEffectsLock);
            EffectArray* arr = &MagicEffectA;
            int32_t idx = -1;
            uint32_t count = arr->size;
            for (uint32_t i = 0; i < count && idx == -1; ++i) {
                if (static_cast<BSTempEffect**>(arr->data)[i] == apEffect) {
                    idx = static_cast<int32_t>(i);
                }
            }
            if (idx != -1) {
                BSTArray_Remove(arr, idx, 1);
                BSTempEffect* tmp = apEffect;
                ProcessLists_ForEachMagicTempEffect_2(this, &tmp);
            }
        }
    } else {
        LockGuard guard(&GlobalEffectsLock);
        EffectArray* arr = &GlobalTempEffectA;
        int32_t idx = -1;
        uint32_t count = arr->size;
        for (uint32_t i = 0; i < count && idx == -1; ++i) {
            if (static_cast<BSTempEffect**>(arr->data)[i] == apEffect) {
                idx = static_cast<int32_t>(i);
            }
        }
        if (idx != -1) {
            BSTArray_Remove(arr, idx, 1);
        }
    }
}
}   // namespace f4m_140f114a0

// @f4 0x140f118a0
// ProcessLists::CountFullyEnabledHighProcessActors   processlists.cpp:4755
namespace f4m_140f118b0 {
// Counts the fully enabled high-process actors held by a process list.

class HandleManager;

// The raw bits of a pointer handle.  src: PDB 1.10.155 (BSUntypedPointerHandle<0x15, 5>)
template <uint32_t HandleBits, uint32_t HandleCount>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

// A handle to an object of type T.  src: PDB 1.10.155
template <class T, class HandleType>
class BSPointerHandle {
public:
    HandleType handle;
};

// A counted pointer.  src: PDB 1.10.155
template <class T>
class NiPointer {
public:
    NiPointer() : p(0) {}

    T* p;
};

// Resolves a handle to a counted pointer.  src: PDB 1.10.155
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<0x15, 5>>& handle, NiPointer<T>& out);
};

// The reference count of a handle-referenced object.  src: PDB 1.10.155 (NiRefObject)
class RefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

// The polymorphic part of the actor class whose virtual slot 0xC0 is tested below.
class ActorBaseVtbl {
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003();
    virtual void Unk004(); virtual void Unk005(); virtual void Unk006(); virtual void Unk007();
    virtual void Unk008(); virtual void Unk009(); virtual void Unk010(); virtual void Unk011();
    virtual void Unk012(); virtual void Unk013(); virtual void Unk014(); virtual void Unk015();
    virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023();
    virtual void Unk024(); virtual void Unk025(); virtual void Unk026(); virtual void Unk027();
    virtual void Unk028(); virtual void Unk029(); virtual void Unk030(); virtual void Unk031();
    virtual void Unk032(); virtual void Unk033(); virtual void Unk034(); virtual void Unk035();
    virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043();
    virtual void Unk044(); virtual void Unk045(); virtual void Unk046(); virtual void Unk047();
    virtual void Unk048(); virtual void Unk049(); virtual void Unk050(); virtual void Unk051();
    virtual void Unk052(); virtual void Unk053(); virtual void Unk054(); virtual void Unk055();
    virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063();
    virtual void Unk064(); virtual void Unk065(); virtual void Unk066(); virtual void Unk067();
    virtual void Unk068(); virtual void Unk069(); virtual void Unk070(); virtual void Unk071();
    virtual void Unk072(); virtual void Unk073(); virtual void Unk074(); virtual void Unk075();
    virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083();
    virtual void Unk084(); virtual void Unk085(); virtual void Unk086(); virtual void Unk087();
    virtual void Unk088(); virtual void Unk089(); virtual void Unk090(); virtual void Unk091();
    virtual void Unk092(); virtual void Unk093(); virtual void Unk094(); virtual void Unk095();
    virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103();
    virtual void Unk104(); virtual void Unk105(); virtual void Unk106(); virtual void Unk107();
    virtual void Unk108(); virtual void Unk109(); virtual void Unk110(); virtual void Unk111();
    virtual void Unk112(); virtual void Unk113(); virtual void Unk114(); virtual void Unk115();
    virtual void Unk116(); virtual void Unk117(); virtual void Unk118(); virtual void Unk119();
    virtual void Unk120(); virtual void Unk121(); virtual void Unk122(); virtual void Unk123();
    virtual void Unk124(); virtual void Unk125(); virtual void Unk126(); virtual void Unk127();
    virtual void Unk128(); virtual void Unk129(); virtual void Unk130(); virtual void Unk131();
    virtual void Unk132(); virtual void Unk133(); virtual void Unk134(); virtual void Unk135();
    virtual void Unk136(); virtual void Unk137(); virtual void Unk138(); virtual void Unk139();
    virtual void Unk140(); virtual void Unk141(); virtual void Unk142(); virtual void Unk143();
    virtual void Unk144(); virtual void Unk145(); virtual void Unk146(); virtual void Unk147();
    virtual void Unk148(); virtual void Unk149(); virtual void Unk150(); virtual void Unk151();
    virtual void Unk152(); virtual void Unk153(); virtual void Unk154(); virtual void Unk155();
    virtual void Unk156(); virtual void Unk157(); virtual void Unk158(); virtual void Unk159();
    virtual void Unk160(); virtual void Unk161(); virtual void Unk162(); virtual void Unk163();
    virtual void Unk164(); virtual void Unk165(); virtual void Unk166(); virtual void Unk167();
    virtual void Unk168(); virtual void Unk169(); virtual void Unk170(); virtual void Unk171();
    virtual void Unk172(); virtual void Unk173(); virtual void Unk174(); virtual void Unk175();
    virtual void Unk176(); virtual void Unk177(); virtual void Unk178(); virtual void Unk179();
    virtual void Unk180(); virtual void Unk181(); virtual void Unk182(); virtual void Unk183();
    virtual void Unk184(); virtual void Unk185(); virtual void Unk186(); virtual void Unk187();
    virtual void Unk188(); virtual void Unk189(); virtual void Unk190(); virtual void Unk191();
};

// The actor's AI process, embedded at actor + 0x128.
class ActorProcess {
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003();
    virtual void Unk004(); virtual void Unk005(); virtual void Unk006(); virtual void Unk007();
    virtual void Unk008(); virtual void Unk009(); virtual void Unk010(); virtual void Unk011();
    virtual void Unk012(); virtual void Unk013(); virtual void Unk014(); virtual void Unk015();
    virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023();
    virtual void Unk024(); virtual void Unk025(); virtual void Unk026(); virtual void Unk027();
    virtual void Unk028(); virtual void Unk029(); virtual void Unk030(); virtual void Unk031();
    virtual void Unk032(); virtual void Unk033(); virtual void Unk034(); virtual void Unk035();

    virtual int GetState();
};

class Actor : public ActorBaseVtbl {
public:
    // Slot 0xC0 of the actor vtable.
    virtual bool IsDead(bool notify);

    bool IsDisabled() const { return ((flags10 >> 11) & 1) != 0; }
    bool IsHighProcess() const { return ((flags2d0 >> 1) & 1) != 0; }
    bool IsFullyEnabled() const { return ((flags43c >> 8) & 1) != 0; }

    uint8_t pad08[8];       // 0x08
    uint32_t flags10;       // 0x10
    uint8_t pad14[0xC];     // 0x14
    RefObject refObject;    // 0x20
    uint8_t pad30[0xF8];    // 0x30
    ActorProcess process;   // 0x128
    uint32_t flags130;      // 0x130
    uint8_t pad134[0x19C];  // 0x134
    uint32_t flags2d0;      // 0x2D0
    uint8_t pad2d4[0x168];  // 0x2D4
    uint32_t flags43c;      // 0x43C
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<0x15, 5>> ActorHandle;

// The handle array of a process list; data at + 0x00 and size at + 0x10.
struct ProcessHandleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ActorHandle* begin() const { return base.size == 0 ? 0 : static_cast<ActorHandle*>(allocator.data); }
    ActorHandle* end() const { return base.size == 0 ? 0 : static_cast<ActorHandle*>(allocator.data) + base.size; }
};

struct ProcessLists {
    uint8_t pad00[0x24];                  // 0x00
    uint32_t fullyEnabledHighActorCount;  // 0x24
    uint8_t pad28[0x18];                  // 0x28
    ProcessHandleArray highActorHandles;  // 0x40
};

void ProcessLists_CountFullyEnabledHighProcessActors(ProcessLists* list)
{
    list->fullyEnabledHighActorCount = 0;

    ActorHandle* it = list->highActorHandles.begin();
    ActorHandle* end = list->highActorHandles.end();
    while (it != end) {
        ActorHandle handle = *it;
        NiPointer<Actor> smart;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, smart);
        Actor* actor = smart.p;
        if (actor) {
            if (!actor->IsDisabled()
                && !actor->IsDead(false)
                && (actor->flags130 & 0x1E0000) != 0x60000
                && actor->process.GetState() != 7
                && actor->IsHighProcess()
                && actor->IsFullyEnabled())
            {
                ++list->fullyEnabledHighActorCount;
            }
            actor->refObject.DecRefCount();
        }
        ++it;
    }
}
}   // namespace f4m_140f118b0

// @f4 0x140f119d0
// <lambda_f5655330ecb8bf373823d8325a96e9ef>::operator()   aiprocess.h:1380
namespace f4m_140f119e0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f5655330_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f119e0

// @f4 0x140f11a00
// <lambda_f2daada6dd8c35e01c4aa71aba0a7797>::operator()   aiprocess.h:1395
namespace f4m_140f11a10 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f2daada6_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_140f11a10

// @f4 0x140f121f0
// ActorRelativeToPlayer::Find   processlists.cpp:598
namespace f4m_140f12200 {
struct Entry_140f12200
{
    uint32_t id;
    float distSq;
};

extern uint32_t ActorRelativeToPlayer_uiFront;
extern uint32_t ActorRelativeToPlayer_uiCount[];
extern Entry_140f12200 ActorRelativeToPlayer_ActorsA[][64];

bool ActorRelativeToPlayer_Find(const uint32_t* id, uint32_t limit, float radius, bool (*pred)(uint32_t*))
{
    uint32_t buf = ActorRelativeToPlayer_uiFront;
    float r2 = radius * radius;
    Entry_140f12200* e = ActorRelativeToPlayer_ActorsA[buf];
    uint32_t count = ActorRelativeToPlayer_uiCount[buf];
    uint32_t i = 0;
    while (count != 0) {
        --count;
        if (i >= limit || !(r2 >= e->distSq)) break;
        bool ok = true;
        if (pred) {
            uint32_t tmp = e->id;
            ok = pred(&tmp);
        }
        if (ok) {
            if (e->id == *id) return true;
            ++i;
        }
        ++e;
    }
    return false;
}
}   // namespace f4m_140f12200

// @f4 0x140f123a0
// `anonymous namespace'::TestVisibility   processlists.cpp:1287
namespace f4m_140f123b0 {
// src: PC_PDB_2019 0x140f123b0

// The node classes this visibility test walks are not part of the shared headers, so the part
// of them it needs is declared here.

class NiNode;

// The room-visibility service the test falls back to.
extern void* appMain;

// A global switch that turns the fade check off while the game is loading.
extern bool BSFadeNode_bFadeEnabled;

class Main
{
public:
    bool IsRoomVisible(NiNode* apNode);

    static Main* GetSingleton()
    {
        return (Main*)appMain;
    }
};

// A scene object: the virtual table, the parent link, the transforms and the flag word.
class NiAVObject
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();

    // The object this one belongs to, or null for the root of the scene.
    virtual NiAVObject* GetOwner();

    unsigned __int64 m_reserved[4];       // 0x08, the name and property block
    NiNode* m_pkParent;                   // 0x28
    unsigned char m_transform[0xd8];      // 0x30, the transforms and the world bound
    unsigned __int64 m_uFlags;            // 0x108
    unsigned char m_tail[0x90];           // 0x110, the render state of derived objects
    float m_fFadeAmount;                  // 0x1a0
};

// An object is visible when it is not switched off, when the object owning it is not fading in
// and when the owning object's fade has not finished; otherwise the room test decides.
bool TestVisibility(NiAVObject* apObject)
{
    if (apObject)
    {
        bool isSwitchedOn = ((apObject->m_uFlags >> 14) & 1) == 1;
        if (isSwitchedOn)
        {
            NiAVObject* pOwner = apObject->GetOwner();
            if (pOwner)
            {
                bool ownerIsFadingIn = ((pOwner->m_uFlags >> 15) & 1) == 1;
                if (!ownerIsFadingIn && BSFadeNode_bFadeEnabled && pOwner->m_fFadeAmount <= 0.0f)
                    return false;
            }
        }
        return Main::GetSingleton()->IsRoomVisible(apObject->m_pkParent);
    }
    return false;
}
}   // namespace f4m_140f123b0

// @f4 0x140f12410
// ProcessListJobs::Clear   processlists.cpp:1484
namespace f4m_140f12420 {
namespace ProcessListJobs { void Clear(bool abTF); }

extern uint64_t ProcessListJobs_ActorProcessDataA;
extern uint32_t DAT_145ad2790;
extern uint64_t ProcessListJobs_MFJobDataA;
extern uint32_t DAT_145ad27a8;
extern uint64_t ProcessListJobs_RagdollVelUpdateDataA;
extern uint32_t DAT_145ad27c0;
void BSTArrayHeapAllocator_Deallocate(uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

inline uint32_t decref_38(int64_t * v2, int64_t * v5)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v5 + 8))(v5);
    }
    return count;
}

// src: PC_PDB_2019 0x140f12420
void ProcessListJobs::Clear(bool abTF)
{
    int64_t *v2;
    int64_t v4;
    int64_t *v5;
    int64_t *v6;
    uint64_t v7;

    if (ProcessListJobs_ActorProcessDataA != (uint64_t)((int64_t *)0x0)) {
        if (DAT_145ad2790 != 0) {
            v7 = (uint64_t)DAT_145ad2790;
            v6 = (int64_t *)(ProcessListJobs_ActorProcessDataA);
            do {
                v4 = *v6;
                if (v4 != 0) {
                    DecRefCount((uint8_t *)(v4 + 0x20));
                }
                v6 = v6 + 2;
                v7 = v7 - 1;
            } while (v7 != 0);
        }
        if (abTF) {
            BSTArrayHeapAllocator_Deallocate((uint8_t *)&ProcessListJobs_ActorProcessDataA);
        }
        DAT_145ad2790 = 0;
    }
    if (ProcessListJobs_MFJobDataA != 0) {
        if (abTF) {
            BSTArrayHeapAllocator_Deallocate((uint8_t *)&ProcessListJobs_MFJobDataA);
        }
        DAT_145ad27a8 = 0;
    }
    if (ProcessListJobs_RagdollVelUpdateDataA != (uint64_t)((int64_t *)0x0)) {
        if (DAT_145ad27c0 != 0) {
            v7 = (uint64_t)DAT_145ad27c0;
            v6 = (int64_t *)(ProcessListJobs_RagdollVelUpdateDataA);
            do {
                v5 = (int64_t *)*v6;
                if (v5 != (int64_t *)0x0) {
                    v2 = v5 + 1;
                    decref_38(v2, v5);
                }
                v6 = v6 + 1;
                v7 = v7 - 1;
            } while (v7 != 0);
        }
        if (abTF) {
            BSTArrayHeapAllocator_Deallocate((uint8_t *)&ProcessListJobs_RagdollVelUpdateDataA);
        }
        DAT_145ad27c0 = 0;
    }
    return;
}
}   // namespace f4m_140f12420

// @f4 0x140f12520
// ProcessListJobs::ActorProcessJob   processlists.cpp:1495
namespace f4m_140f12530 {
struct ActorUpdateJob
{
    void* actor;        // 0x00
    float timeStep;     // 0x08
    bool moves;         // 0x0c
};
extern ActorUpdateJob* ProcessListJobs_ActorProcessDataA;       // the job data, one entry per actor
void ProcessListJobs_ActorProcessData_Process(ActorUpdateJob* job);

// Job function: the argument is the index of the job data.
void ProcessListJobs_ActorProcessJob(void* jobIndex)
{
    ProcessListJobs_ActorProcessData_Process(&ProcessListJobs_ActorProcessDataA[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(jobIndex))]);
}
}   // namespace f4m_140f12530

// @f4 0x140f12540
// ProcessListJobs::ActorSGUpdateJob   processlists.cpp:1505
namespace f4m_140f12550 {
class Actor
{
public:
    void IncRefCount();
    void DecRefCount();
};
class ProcessLists
{
public:
    static void UpdateActorAnimScenegraph(const NiPointer<Actor>& actor);
};
struct ActorUpdateJob
{
    NiPointer<Actor> actor;     // 0x00
    float timeStep;             // 0x08
    bool moves;                 // 0x0c
};
extern ActorUpdateJob* ProcessListJobs_ActorProcessDataA;       // the job data, one entry per actor

// Job function: the argument is the index of the job data.
void ProcessListJobs_ActorSGUpdateJob(void* jobIndex)
{
    ProcessLists::UpdateActorAnimScenegraph(ProcessListJobs_ActorProcessDataA[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(jobIndex))].actor);
}
}   // namespace f4m_140f12550

// @f4 0x140f12560
// ProcessListJobs::MuzzleFlashJob   processlists.cpp:1515
namespace f4m_140f12570 {
class MuzzleFlash;
namespace ProcessListJobs {
class MFJobData
{
public:
    void Process();

    MuzzleFlash* muzzleFlash;   // 0x00
    float timeStep;             // 0x08
    bool visible;               // 0x0c
};
}
extern ProcessListJobs::MFJobData* ProcessListJobs_MFJobDataA;       // the job data, one entry per muzzle flash

// Job function of ProcessListJobs::AddMuzzleFlashJob: the argument is the index of the job data.
void ProcessListJobs_MuzzleFlashJob(void* jobIndex)
{
    ProcessListJobs_MFJobDataA[static_cast<unsigned int>(reinterpret_cast<uintptr_t>(jobIndex))].Process();
}
}   // namespace f4m_140f12570

// @f4 0x140f12580
// ProcessListJobs::RagdollVelocityUpdateJob   processlists.cpp:1525
namespace f4m_140f12590 {
uint64_t hknpBSWorld_DeferPhysicsCommands(uint8_t);
uint64_t bhkUtilFunctions_UpdateBodyVelocities(uint64_t, uint32_t);

extern uint64_t ProcessListJobs_RagdollVelUpdateDataA;

uint64_t ProcessListJobs_RagdollVelocityUpdateJob(uint64_t arg1)
{
    hknpBSWorld_DeferPhysicsCommands(1);
    const uint64_t value161 = ProcessListJobs_RagdollVelUpdateDataA;
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value161 + (static_cast<uint64_t>(static_cast<uint32_t>(arg1)) * 8));
    bhkUtilFunctions_UpdateBodyVelocities(value251, 0);
    return hknpBSWorld_DeferPhysicsCommands(static_cast<uint8_t>(0));
}
}   // namespace f4m_140f12590

// @f4 0x140f125c0
// ProcessListJobs::AddMuzzleFlashJob   processlists.cpp:1541
namespace f4m_140f125d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f125d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class MuzzleFlash;

// What a queued muzzle flash job works on.
struct Unknown140f125d0JobData {
    Unknown140f125d0JobData(MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved)
        : pFlash(apFlash), fDeltaTime(afDeltaTime), bRemoved(abRemoved)
    {
    }

    MuzzleFlash* pFlash;
    float fDeltaTime;
    bool bRemoved;
};

// A BSTArray of muzzle flash job data on the heap allocator.
struct Unknown140f125d0Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The muzzle flashes the queued jobs update.
extern Unknown140f125d0Array ProcessListJobs_MFJobDataA;

// Updates the muzzle flash queued at the index it is given.
void ProcessListJobs_MuzzleFlashJob(void* apData);

namespace BSJobs {

// A list of jobs run together.  src: PC_PDB_2019 BSJobs::JobList
class JobList {
public:
    void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
};

} // namespace BSJobs

namespace ProcessListJobs {

void AddMuzzleFlashJob(BSJobs::JobList& arJobList, MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved);

// Queues apFlash and adds a job that updates it.  src: PC_PDB_2019 0x140f125d0
void AddMuzzleFlashJob(BSJobs::JobList& arJobList, MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved)
{
    Unknown140f125d0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &ProcessListJobs_MFJobDataA.allocator;
    uint32_t index = ProcessListJobs_MFJobDataA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                         ProcessListJobs_MFJobDataA.allocator.capacity, sizeof(Unknown140f125d0JobData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown140f125d0JobData*>(ProcessListJobs_MFJobDataA.allocator.data) + index) Unknown140f125d0JobData(apFlash, afDeltaTime, abRemoved);
    }
    arJobList.AddJob(ProcessListJobs_MuzzleFlashJob, reinterpret_cast<void*>(static_cast<uintptr_t>(index)), nullptr);
}

} // namespace ProcessListJobs
}   // namespace f4m_140f125d0

// @f4 0x140f12680
// ProcessListJobs::AddRagdollVelocityUpdateJob   processlists.cpp:1553
namespace f4m_140f12690 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f12690Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A scene graph object; its reference count sits at 0x08.  src: PC_PDB_2019 NiAVObject (NiRefObject base)
class NiAVObject {
public:
    virtual ~NiAVObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    uint32_t m_uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    T* m_pObject;
};

// A BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>.
struct Unknown140f12690Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The objects whose ragdoll velocities the queued jobs update.
extern Unknown140f12690Array ProcessListJobs_RagdollVelUpdateDataA;

namespace BSJobs {

// A list of jobs run together.  src: PC_PDB_2019 BSJobs::JobList
class JobList {
public:
    void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
};

} // namespace BSJobs

namespace ProcessListJobs {

void RagdollVelocityUpdateJob(void* apData);
void AddRagdollVelocityUpdateJob(BSJobs::JobList& arJobList, NiAVObject* apObj);

// Queues apObj and adds a job for it that updates its ragdoll velocity.  src: PC_PDB_2019 0x140f12690
void AddRagdollVelocityUpdateJob(BSJobs::JobList& arJobList, NiAVObject* apObj)
{
    Unknown140f12690Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &ProcessListJobs_RagdollVelUpdateDataA.allocator;
    uint32_t index = ProcessListJobs_RagdollVelUpdateDataA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                         ProcessListJobs_RagdollVelUpdateDataA.allocator.capacity, sizeof(NiPointer<NiAVObject>));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<NiPointer<NiAVObject>*>(ProcessListJobs_RagdollVelUpdateDataA.allocator.data) + index) NiPointer<NiAVObject>(apObj);
    }
    arJobList.AddJob(RagdollVelocityUpdateJob, reinterpret_cast<void*>(static_cast<uintptr_t>(index)), nullptr);
}

} // namespace ProcessListJobs
}   // namespace f4m_140f12690

// @f4 0x140f12770
// <lambda_50f535b06ba189bc575ce805b3e28221>::operator()   processlists.cpp:1594
namespace f4m_140f12780 {
// Vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c4a948[];
// Vtable of BSTArrayBase::IAllocatorFunctor.  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c496c8[];

struct TESObjectREFR;

// Actor: reference-count field at +0x28 (lock inc dword ptr [actor+0x28]).  // src: PDB 1.10.155
struct Actor
{
    char pad[0x28];
    long m_uiRefCount;
};

// BSHandleRefObject embedded at TESObjectREFR+0x20.  // src: CommonLibF4
struct BSHandleRefObject
{
    void* vftable;
    long m_uiRefCount; // +8
};

struct TESObjectREFRWithRef
{
    char pad[0x20];
    BSHandleRefObject refObject;
};

// ProcessListJobs::ActorProcessData  // src: PDB 1.10.155
struct ActorProcessData
{
    TESObjectREFR* spActor;         // +0
    float fDelta;                   // +8
    unsigned char bRunMovement;     // +0xc
};

// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern "C" ActorProcessData* ProcessListJobs_ActorProcessDataA; // pBuffer
extern "C" unsigned DAT_145ad2788;          // iAllocSize
extern "C" BSTArrayBase DAT_145ad2790;      // BSTArrayBase subobject

// Allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    ActorProcessData** owner;
};

struct VATS;
extern "C" VATS* DAT_1458e2a30;         // src: PDB 1.10.155
extern "C" float DAT_145b5b6d0;         // appTimer.fDelta, src: PDB 1.10.155

struct JobListSlot
{
    void* m_pObject;
};

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* base, void* functor, unsigned int allocSize, unsigned int elemSize);
// ProcessListJobs::ActorProcessJob / ActorSGUpdateJob  // src: PDB 1.10.155
extern "C" void ProcessListJobs_ActorProcessJob();
extern "C" void ProcessListJobs_ActorSGUpdateJob();
// VATS::GetUpdateMult  // src: PDB 1.10.155
extern "C" float VATS_GetUpdateMult(VATS* vats, const TESObjectREFR* refr);
// BSJobs::JobList::AddJob  // src: PDB 1.10.155
extern "C" void BSJobs_JobList_AddJob(void* jobList, void* job, uint64_t index, void* arg);

// <lambda>::operator()  // src: PDB 1.10.155
void lambda_50f535b0_op_call(JobListSlot* arActor, const TESObjectREFR** a2)
{
    AllocatorFunctorStorage functor;
    functor.vftable = &DAT_142c4a948;
    functor.owner = &ProcessListJobs_ActorProcessDataA;

    unsigned int index = BSTArrayBase_AddUninitialized(&DAT_145ad2790, &functor, DAT_145ad2788, 0x10u);

    functor.vftable = &DAT_142c496c8;

    if (index != 0xFFFFFFFFu)
    {
        ActorProcessData* fresh = &ProcessListJobs_ActorProcessDataA[index];
        if (fresh != nullptr)
        {
            fresh->spActor = nullptr;
            fresh->fDelta = 0.0f;
            fresh->bRunMovement = 0;
        }
    }

    ActorProcessData* data = &ProcessListJobs_ActorProcessDataA[index];
    TESObjectREFR* newActor = (TESObjectREFR*)*a2;
    TESObjectREFR* oldActor = data->spActor;

    if (oldActor != newActor)
    {
        if (newActor != nullptr)
            _InterlockedIncrement(&((Actor*)newActor)->m_uiRefCount);
        data->spActor = newActor;

        if (oldActor != nullptr)
        {
            BSHandleRefObject* ref = &((TESObjectREFRWithRef*)oldActor)->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            {
                typedef void (*ReleaseFn)(BSHandleRefObject*);
                ((ReleaseFn)((void**)ref->vftable)[1])(ref);
            }
        }
    }

    float scale = DAT_145b5b6d0;
    float result = scale * VATS_GetUpdateMult(DAT_1458e2a30, *a2);
    data->fDelta = result;

    Actor* actor = (Actor*)arActor[0].m_pObject;
    data->bRunMovement = *(unsigned char*)((char*)actor + 0x215);

    BSJobs_JobList_AddJob(arActor[1].m_pObject, (void*)&ProcessListJobs_ActorProcessJob, index, nullptr);
    BSJobs_JobList_AddJob(arActor[2].m_pObject, (void*)&ProcessListJobs_ActorSGUpdateJob, index, nullptr);
}
}   // namespace f4m_140f12780

// @f4 0x140f128e0
// <lambda_8375d86d92962eb67fd0128aaf07661b>::operator()   processlists.cpp:1612
namespace f4m_140f128f0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct TESObjectCELL {
    uint8_t unk00[0x44];
    uint8_t cellState;
};

struct ProcessData {
    uint8_t unk00[0x28];
    void* target;
};

class TESForm {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (flags >> 5) & 1; }
    bool IsDisabled() const { return (flags >> 11) & 1; }
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual ProcessData* GetProcessData();

    BSHandleRefObject handleRefObject;
    uint8_t unk30[0xb8 - 0x30];
    TESObjectCELL* parentCell;
};

class Actor : public TESObjectREFR {
public:
    uint8_t unkC0[0x300 - 0xc0];
    void* currentProcess;
};

struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
};

template <class T> struct NiPointer {
    T* ptr;
};

struct ActorCollector {
    void Collect(Actor* actor);

    void* handleList;
    void* actors;
};

struct FlagSetter {
    bool* result;
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

__declspec(noalias) bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& result);
bool Actor_ShouldAIProcessActor(Actor* actor);
bool TESObjectREFR_GetEditorDead(Actor* actor);
int Actor_GetProcessLevel(Actor* actor);
bool Actor_IsOnMount(Actor* actor);
const uint32_t* AIProcess_GetFollowTarget(void* process, uint32_t* handle);
const uint32_t* Actor_GetActorHandle(Actor* actor, uint32_t* handle);
void BSTObjectArena_Add(void* list, const uint32_t* handle);
void lambda_50f535b0_op_call(void* array, const NiPointer<Actor>& actor);
bool Actor_IsBeingRidden(Actor* actor);
void TESObjectREFR_ForEachInteraction(Actor* actor, void* list);
bool AIProcess_QUpdateEditorDeadActorModel(void* process);
bool AIProcess_QEditorDeadActorActive(void* process);
void* AIProcess_GetClothExtraDataCache(void* process, Actor* actor);
void BSTArray_ForEach_4(void* group, FlagSetter* setter);

__forceinline void ActorCollector::Collect(Actor* actor)
{
    if (!TESObjectREFR_GetEditorDead(actor)) {
        bool handled = false;
        if (Actor_GetProcessLevel(actor) == 0) {
            if (Actor_IsOnMount(actor)) {
                return;
            }
            if (actor->currentProcess) {
                uint32_t handle;
                const uint32_t* processHandle = AIProcess_GetFollowTarget(actor->currentProcess, &handle);
                SmartPtr_14000ac90 ref;
                ref.ptr = 0;
                ResolveHandle_14000ac90(processHandle, ref);
                TESObjectREFR* refr = ref.ptr;
                if (refr) {
                    Actor* other = refr->formType == 0x41 ? static_cast<Actor*>(refr) : 0;
                    if (other && Actor_GetProcessLevel(other) == 0) {
                        handled = true;
                        uint32_t actorHandle;
                        BSTObjectArena_Add(this->handleList, Actor_GetActorHandle(actor, &actorHandle));
                    }
                    refr->handleRefObject.DecRef();
                }
            }
            if (handled) {
                return;
            }
        }
        NiPointer<Actor> pointer;
        pointer.ptr = actor;
        actor->handleRefObject.IncRef();
        lambda_50f535b0_op_call(this->actors, pointer);
        actor->handleRefObject.DecRef();
        if (Actor_IsBeingRidden(actor)) {
            TESObjectREFR_ForEachInteraction(actor, this->handleList);
        }
    } else {
        if (actor->currentProcess) {
            bool add;
            if (AIProcess_QUpdateEditorDeadActorModel(actor->currentProcess) || AIProcess_QEditorDeadActorActive(actor->currentProcess)) {
                add = true;
            } else {
                add = false;
                void* group = AIProcess_GetClothExtraDataCache(actor->currentProcess, actor);
                if (group) {
                    FlagSetter setter;
                    setter.result = &add;
                    BSTArray_ForEach_4(group, &setter);
                }
                if (!add) {
                    return;
                }
            }
            NiPointer<Actor> pointer;
            pointer.ptr = actor;
            actor->handleRefObject.IncRef();
            lambda_50f535b0_op_call(this->actors, pointer);
            actor->handleRefObject.DecRef();
        }
    }
}

uint32_t lambda_8375d86d_op_call(ActorCollector* collector, TESForm* form)
{
    Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
    if (actor->parentCell && actor->parentCell->cellState == 8 && !actor->IsDeleted() &&
        !actor->IsDisabled() && actor != TESObjectREFR_pPlayerRefr && Actor_ShouldAIProcessActor(actor) &&
        actor->GetProcessData() && actor->GetProcessData()->target) {
        collector->Collect(actor);
    }
    return 1;
}
}   // namespace f4m_140f128f0

// @f4 0x140f12bd0
// <lambda_6a25d20a2925b8ac665556d8b073ac79>::operator()   processlists.cpp:1684
namespace f4m_140f12be0 {
uint64_t BSClothExtraData_HasWorld(uint64_t);

bool lambda_6a25d20a_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult171 = BSClothExtraData_HasWorld(arg2);
        if (!(static_cast<uint8_t>(callResult171) == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value261) = 1;
        }
    }
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value371 = *reinterpret_cast<const uint8_t*>(value321);
    return value371 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140f12be0

// @f4 0x140f12ed0
// <lambda_bd804c1ca710f6a96648a58e539dfe2a>::operator()   processlists.cpp:1758
namespace f4m_140f12ee0 {
// Bounding-volume types of the physics library.  src: PDB 1.10.155
struct hkVector4f
{
    __m128 m_quad;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

// Collision filter information of one rigid body.  src: PDB 1.10.155
struct CFilter
{
    unsigned int uiFilter;
};

struct bhkNPCollisionObject;

// bhkNPCollisionObject::GetCollisionFilterInfo / bhkNPCollisionObject::GetAabb
// src: PDB 1.10.155
CFilter* bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject* apCollisionObject, CFilter* apFilter);
void bhkNPCollisionObject_GetAabb(bhkNPCollisionObject* apCollisionObject, hkAabb* apAabb);

// Visitor that merges the bounds of a collision object into an accumulated box.
// src: PDB 1.10.155
struct NPBoundsUnionVisitor
{
    hkAabb* m_pBounds;

    int operator()(bhkNPCollisionObject* apCollisionObject) const;
};

int NPBoundsUnionVisitor::operator()(bhkNPCollisionObject* apCollisionObject) const
{
    CFilter filter;
    if ((bhkNPCollisionObject_GetCollisionFilterInfo(apCollisionObject, &filter)->uiFilter & 0x7F) != 0x1E)
    {
        hkAabb bodyAabb;
        bhkNPCollisionObject_GetAabb(apCollisionObject, &bodyAabb);
        hkAabb* bounds = m_pBounds;
        bounds->m_min.m_quad = _mm_min_ps(bounds->m_min.m_quad, bodyAabb.m_min.m_quad);
        bounds->m_max.m_quad = _mm_max_ps(bounds->m_max.m_quad, bodyAabb.m_max.m_quad);
    }
    return 0;
}
}   // namespace f4m_140f12ee0

// @f4 0x140f12f60
// <lambda_918b3694d51d9d2e85cc022d2bb6f81d>::operator()   processlists.cpp:1883
namespace f4m_140f12f70 {
// src: PC_PDB_2019 0x140f12f70

namespace {

class TESObjectREFR;
class TESObjectCELL;
class AIProcess;
class NiAVObject;
class Actor;

struct NiPoint3
{
	NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	NiPoint3() : x(0), y(0), z(0) {}
	float x;
	float y;
	float z;

	float& operator[](int aiIndex)
	{
		return (&x)[aiIndex];
	}

	const float& operator[](int aiIndex) const
	{
		return (&x)[aiIndex];
	}
};

// src: PDB 1.10.155
struct __declspec(align(16)) NiPoint3A : NiPoint3
{
	NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
	NiPoint3A() : NiPoint3() {}
	NiPoint3A(const NiPoint3& arOther) : NiPoint3(arOther) {}
	float SqrLength() const  // src: PDB 1.10.155 (0x140026950)
	{
		__m128 kLanes = _mm_mul_ps(*reinterpret_cast<const __m128*>(this),
			*reinterpret_cast<const __m128*>(this));
		__m128 kSwapped = _mm_shuffle_ps(kLanes, kLanes, _MM_SHUFFLE(2, 1, 2, 1));
		kLanes = _mm_add_ss(kLanes, kSwapped);
		kSwapped = _mm_shuffle_ps(kSwapped, kSwapped, _MM_SHUFFLE(1, 1, 1, 1));
		return _mm_cvtss_f32(_mm_add_ss(kLanes, kSwapped));
	}
};

class NiAVObject
{
public:
	unsigned char gap_000[0x28];
	NiAVObject* m_pkParent;
};

struct TESObjectREFR_vtbl
{
	void* gap_000[0x8c];
	NiAVObject* (__fastcall* Get3D)(TESObjectREFR* apThis);
};

class BSScrapArrayAllocator
{
public:
	void* scrapHeap;
	void* data;
	uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class TESObjectCELL
{
public:
	unsigned char gap_000[0x44];
	unsigned char cCellState;
};

class TESObjectREFR
{
public:
	TESObjectREFR_vtbl* vftable;
	const void* pSourceFileArray;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;
	unsigned char gap_01b[0xb8 - 0x1b];
	TESObjectCELL* pParentCell;
	unsigned char gap_0c0[0xd0 - 0xc0];
	NiPoint3 Location;

	bool GetEditorDead() const;  // src: PDB 1.10.155

	bool IsDeleted() const  // src: reasoned
	{
		return ((iFormFlags >> 5) & 1) != 0;
	}

	bool IsDisabled() const  // src: reasoned
	{
		return ((iFormFlags >> 11) & 1) != 0;
	}
};

class Actor : public TESObjectREFR
{
public:
	unsigned char gap_0e0[0x300 - 0xe0];
	AIProcess* pCurrentProcess;
};

class BSClothExtraData
{
};

class AIProcess
{
public:
	const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>*
		GetClothExtraDataCache(const Actor& arActor) const;  // src: PDB 1.10.155
};

struct ActorDistance
{
	Actor* pActor;
	float fDistanceSq;
};

struct ActorRangeContext
{
	const NiPoint3* pPoint;
	BSTArray<ActorDistance, BSScrapArrayAllocator>* pList;
};

struct ScrapAllocatorFunctor
{
	const void** vtable;
	BSScrapArrayAllocator* allocator;
};

extern "C" const void* DAT_142c49db8[];
}

extern "C" bool TESObjectREFR_GetEditorDead(void* apObject);
extern "C" const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>* AIProcess_GetClothExtraDataCache(void* apProcess, void* apActor);
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* apBase, void* apFunctor, uint32_t auiCapacity, uint32_t auiElementSize);

int lambda_918b3694_op_call(ActorRangeContext* apContext, TESObjectREFR* arRef)
{
	Actor* pActor = nullptr;
	if (arRef->cFormType == 0x41)
		pActor = static_cast<Actor*>(arRef);

	TESObjectCELL* pParentCell = pActor->pParentCell;
	if (TESObjectREFR_GetEditorDead(pActor) && pParentCell != nullptr && pParentCell->cCellState == 8)
	{
		if (!pActor->IsDeleted() && !pActor->IsDisabled())
		{
			if (pActor->vftable->Get3D(pActor) != nullptr
				&& pActor->vftable->Get3D(pActor)->m_pkParent != nullptr)
			{
				AIProcess* pProcess = pActor->pCurrentProcess;
				if (pProcess != nullptr)
				{
					const BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>* pCache =
						AIProcess_GetClothExtraDataCache(pProcess, pActor);
					if (pCache != nullptr && pCache->size > 0)
					{
						BSTArray<ActorDistance, BSScrapArrayAllocator>* pList = apContext->pList;
						const uint32_t uiCapacity = pList->capacity;
						struct F2 { float x, y; } f;
						f.x = apContext->pPoint->x - pActor->Location.x;
						f.y = apContext->pPoint->y - pActor->Location.y;
						NiPoint3A delta;
						delta.x = f.x;
						delta.z = apContext->pPoint->z - pActor->Location.z;
						delta.y = f.y;
						float fDistanceSq = delta.SqrLength();

						ScrapAllocatorFunctor functor;
						functor.vtable = DAT_142c49db8;
						functor.allocator = pList;
						uint32_t index = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(pList) + 0x18, &functor, uiCapacity, sizeof(ActorDistance));
						ActorDistance* pSlot = static_cast<ActorDistance*>(pList->data) + index;
						if (pSlot != nullptr)
						{
							pSlot->fDistanceSq = fDistanceSq;
							pSlot->pActor = pActor;
						}
					}
				}
			}
		}
	}

	return 1;
}
}   // namespace f4m_140f12f70

// @f4 0x140f13b70
// <lambda_2cd66446094c8a36bc0cd8b98b346f18>::operator()   processlists.cpp:3611
namespace f4m_140f13b80 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& handle, TESObjectREFR*& out);
int32_t Actor_InitializeChairBedQuickPosition(TESObjectREFR* ref);

struct AliveCheckFunctor {
    uint32_t lambda_2cd66446_op_call(const uint32_t& handle, uint8_t* alive);
};

// Reports whether the referenced actor is not dead (state 2).
uint32_t AliveCheckFunctor::lambda_2cd66446_op_call(const uint32_t& handle, uint8_t* alive) {
    uint32_t value = 0;
    TESObjectREFR* out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, out);
    TESObjectREFR* ref = out;
    if (!ref || Actor_InitializeChairBedQuickPosition(ref) != 2) {
        value = 1;
    }
    *alive = static_cast<uint8_t>(value);
    if (ref) {
        ref->handleRef.DecRefHandle();
    }
    return 1;
}
}   // namespace f4m_140f13b80

// @f4 0x140f13c30
// <lambda_060480bd3fcf959ed4f6a4558abf7052>::operator()   processlists.cpp:3627
namespace f4m_140f13c40 {
struct StateObject_140f13c40
{
    virtual void unk00();
    virtual int unk08();
};

int32_t lambda_060480bd_op_call(void* context, StateObject_140f13c40** holder, uint8_t* result)
{
    StateObject_140f13c40* state = *holder;
    if (state != 0)
    {
        if (state->unk08() == 1)
        {
            *result = 0;
            return 1;
        }
    }
    *result = 1;
    return 1;
}
}   // namespace f4m_140f13c40

// @f4 0x140f13c70
// <lambda_060480bd3fcf959ed4f6a4558abf7052>::<helper_func_cdecl>   processlists.cpp:3630
namespace f4m_140f13c80 {
struct VirtualObject {
  virtual void U00();
  virtual int Type();
};

int32_t lambda_060480bd(void *object, uint8_t *output) {
  VirtualObject *nested = *static_cast<VirtualObject **>(object);
  if (nested && nested->Type() == 1) {
    *output = 0;
    return 1;
  }
  *output = 1;
  return 1;
}
}   // namespace f4m_140f13c80

// @f4 0x140f13cd0
// <lambda_298eee528ef8540db76b02e7f18676b7>::operator()   processlists.cpp:4543
namespace f4m_140f13ce0 {
// src: PC_PDB_2019 0x140f13ce0 (declaration types; members are read and written at byte offsets)

void DeferredDeleter_Add(uint8_t*);

uint32_t lambda_298eee52_op_call(uint64_t a0, uint8_t* a1, uint64_t a2)
{
    uint64_t h20;
    uint64_t v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = *(uint64_t*)(a1);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x178))(t0);
    if (((uint32_t)r2 == 4)) {
        t3 = *(uint64_t*)(a1);
        if ((t3 != (uint64_t)0)) {
            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x98) == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0)))) {
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) != (uint64_t)0)) {
                    ((void (*)(uint64_t, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30)) + 0x168))(*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30), (uint8_t)0x1);
                }
                *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x18) = (uint64_t)0;
                h20 = t3;
                _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                DeferredDeleter_Add((uint8_t*)&h20);
                t4 = h20;
                if ((t4 != (uint64_t)0)) {
                    r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                    if ((r5 == 0)) {
                        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
                    }
                }
                *(uint8_t*)((uint8_t*)(uint8_t*)a2) = (uint8_t)0x1;
            }
            v0 = t3;
        } else {
            v0 = (uint64_t)0;
        }
        v1 = (uint8_t*)v0;
    } else {
        v1 = a1;
    }
    return 1;
}
}   // namespace f4m_140f13ce0

// @f4 0x140f13d90
// <lambda_3d53259c0836ce1aa8a52aa3e8d4ae98>::operator()   processlists.cpp:4682
namespace f4m_140f13da0 {
typedef uint64_t (*MemberCallback140f13da0_16)(uint64_t);
typedef uint64_t (*MemberCallback140f13da0_2d)(uint64_t);
uint64_t BSTArray_Add_4(uint64_t, uint64_t);

uint32_t lambda_3d53259c_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value131);
    const uint64_t callResult221 = (*reinterpret_cast<const MemberCallback140f13da0_16*>(value191 + 0x178))(value131);
    if (!(static_cast<uint32_t>(callResult221) != 5)) {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value331 + 0x42);
        if (!(value361 == 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value331);
            const uint64_t callResult451 = (*reinterpret_cast<const MemberCallback140f13da0_2d*>(value421 + 0x160))(value331);
            if (!(callResult451 == 0)) {
                const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1);
                BSTArray_Add_4(value561, callResult451);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f13da0

// @f4 0x140f13f10
// CheckCanComment   processlists.cpp:5715
namespace f4m_140f13f20 {
// Reference-counted part embedded in a game object; the last release destroys it through slot 1.
struct CountedPart
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t refCount;
};

struct ObjectKind
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual int GetKind();
};

struct GameObject
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot4A();
    virtual void Slot4B();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual bool CheckA();
    virtual void Slot4F();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot5A();
    virtual void Slot5B();
    virtual void Slot5C();
    virtual void Slot5D();
    virtual void Slot5E();
    virtual void Slot5F();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot6A();
    virtual void Slot6B();
    virtual void Slot6C();
    virtual void Slot6D();
    virtual void Slot6E();
    virtual void Slot6F();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot7A();
    virtual void Slot7B();
    virtual void Slot7C();
    virtual void Slot7D();
    virtual void Slot7E();
    virtual void Slot7F();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot8A();
    virtual void Slot8B();
    virtual void Slot8C();
    virtual void Slot8D();
    virtual void Slot8E();
    virtual void Slot8F();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot9A();
    virtual void Slot9B();
    virtual void Slot9C();
    virtual void Slot9D();
    virtual void Slot9E();
    virtual void Slot9F();
    virtual void SlotA0();
    virtual void SlotA1();
    virtual void SlotA2();
    virtual void SlotA3();
    virtual void SlotA4();
    virtual void SlotA5();
    virtual void SlotA6();
    virtual void SlotA7();
    virtual void SlotA8();
    virtual void SlotA9();
    virtual void SlotAA();
    virtual void SlotAB();
    virtual void SlotAC();
    virtual void SlotAD();
    virtual void SlotAE();
    virtual void SlotAF();
    virtual void SlotB0();
    virtual void SlotB1();
    virtual void SlotB2();
    virtual void SlotB3();
    virtual void SlotB4();
    virtual void SlotB5();
    virtual void SlotB6();
    virtual void SlotB7();
    virtual void SlotB8();
    virtual void SlotB9();
    virtual void SlotBA();
    virtual void SlotBB();
    virtual void SlotBC();
    virtual void SlotBD();
    virtual void SlotBE();
    virtual void SlotBF();
    virtual bool CheckB(uint32_t flags);
    virtual void SlotC1();
    virtual void SlotC2();
    virtual void SlotC3();
    virtual void SlotC4();
    virtual void SlotC5();
    virtual void SlotC6();
    virtual void SlotC7();
    virtual void SlotC8();
    virtual void SlotC9();
    virtual void SlotCA();
    virtual void SlotCB();
    virtual void SlotCC();
    virtual void SlotCD();
    virtual void SlotCE();
    virtual void SlotCF();
    virtual void SlotD0();
    virtual void SlotD1();
    virtual void SlotD2();
    virtual void SlotD3();
    virtual void SlotD4();
    virtual void SlotD5();
    virtual void SlotD6();
    virtual void SlotD7();
    virtual void SlotD8();
    virtual void SlotD9();
    virtual void SlotDA();
    virtual void SlotDB();
    virtual void SlotDC();
    virtual void SlotDD();
    virtual void SlotDE();
    virtual void SlotDF();
    virtual void SlotE0();
    virtual void SlotE1();
    virtual void SlotE2();
    virtual void SlotE3();
    virtual void SlotE4();
    virtual void SlotE5();
    virtual void SlotE6();
    virtual void SlotE7();
    virtual void SlotE8();
    virtual void SlotE9();
    virtual void SlotEA();
    virtual void SlotEB();
    virtual void SlotEC();
    virtual void SlotED();
    virtual void SlotEE();
    virtual void SlotEF();
    virtual void SlotF0();
    virtual void SlotF1();
    virtual void SlotF2();
    virtual void SlotF3();
    virtual void SlotF4();
    virtual void SlotF5();
    virtual void SlotF6();
    virtual void SlotF7();
    virtual void SlotF8();
    virtual void SlotF9();
    virtual void SlotFA();
    virtual void SlotFB();
    virtual void SlotFC();
    virtual void SlotFD();
    virtual bool CheckC();
    // offset 0x08 .. 0x20
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    CountedPart part;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    ObjectKind kind;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint32_t flagsA;
    uint32_t unk2D4;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    const uint8_t* const* optionalBytes;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint32_t unk438;
    uint32_t flagsB;
};

bool HasOptionalByteAt10Offset570(const uint8_t* const* bytes);
void BSPointerHandleManagerInterface_GetSmartPointer(void* source, GameObject** out);
bool Actor_GetCommandState(GameObject* object);
int Actor_RequestDetectionLevel(GameObject* object, void* key, uint32_t index);
bool Actor_ShouldSkipFallOutBehavior(GameObject* object, uint32_t index);
extern void* pPlayer_f;

bool CheckCanComment_f(void* source)
{
    GameObject* held = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(source, &held);
    GameObject* object = held;
    bool result;
    if (object && object->optionalBytes && !object->CheckB(0) && !object->CheckC() && !Actor_GetCommandState(object)
        && object->kind.GetKind() != 7 && Actor_RequestDetectionLevel(object, pPlayer_f, 3) > 0
        && !(bool)((object->flagsA >> 26) & 1) && !object->CheckA() && !HasOptionalByteAt10Offset570(object->optionalBytes)
        && !Actor_ShouldSkipFallOutBehavior(object, 4) && (bool)((object->flagsB >> 13) & 1))
        result = true;
    else
        result = false;
    if (object)
    {
        CountedPart* part = &object->part;
        if (((uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1 & 0x3ff) == 0)
            part->Destroy();
    }
    return result;
}
}   // namespace f4m_140f13f20

// @f4 0x140f14050
// <lambda_3a66876bfd113c1d1e5c4e12e03b7dc0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f14060 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3a66876b_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f14060

// @f4 0x140f140d0
// <lambda_ec284cac78b5c224e852302f890a8d24>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f140e0 {
struct TargetObject;
// Registry of objects by id (contents opaque here).
struct ObjectRegistry
{
    uint8_t data[8];
};

void BSResource_Streamer_RescheduleEntry_3(ObjectRegistry* registry, TargetObject* object, uint32_t id);

// Global manager that owns the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* DAT_1438ccfd0;

// Visitor that passes each visited object to the registry with a fixed id.
struct RegisterVisitor
{
    uint32_t id;

    bool lambda_ec284cac_op_call(TargetObject** object);
};

// Hands the object (if any) to the registry and keeps visiting.
bool RegisterVisitor::lambda_ec284cac_op_call(TargetObject** object)
{
    if (*object)
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->registry, *object, id);
    return false;
}
}   // namespace f4m_140f140e0

// @f4 0x140f14160
// <lambda_d45bae11224ca1074b8634ff4446061a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f14170 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d45bae11_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f14170

// @f4 0x140f14180
// <lambda_d45bae11224ca1074b8634ff4446061a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f14190 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_d45bae11(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f14190

// @f4 0x140f141d0
// <lambda_b59614effa5f584cf84298ee31f5b5e1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f141e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b59614ef_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f141e0

// @f4 0x140f14220
// <lambda_b59614effa5f584cf84298ee31f5b5e1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f14230 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b59614ef(ManagedObject* const& object)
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
}   // namespace f4m_140f14230

// @f4 0x140f14300
// <lambda_68461e954f501734f3475e396f783ff9>::operator()   aiprocess.h:1441
namespace f4m_140f14310 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_68461e95_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f14310

// @f4 0x140f14340
// <lambda_17872bffddfbee6a8a1caabe696dff67>::operator()   aiprocess.h:1453
namespace f4m_140f14350 {
void BSTArray_Add_3(void* apArg1);

int lambda_17872bff_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_140f14350

// @f4 0x140f14490
// <lambda_d8d3e44b2bc95c132638f1d5ee33569c>::operator()   processlists.cpp:328
namespace f4m_140f144a0 {
// src: reasoned name (unlink/release helper of the referral handle family).

extern "C" int DeferredDeleter_Add(void** slot);

struct ReferralHandle
{
    virtual void Slot000();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void Slot068();
    virtual void Slot070();
    virtual void Slot078();
    virtual void Slot080();
    virtual void Slot088();
    virtual void Slot090();
    virtual void Slot098();
    virtual void Slot0a0();
    virtual void Slot0a8();
    virtual void Slot0b0();
    virtual void Slot0b8();
    virtual void Slot0c0();
    virtual void Slot0c8();
    virtual void Slot0d0();
    virtual void Slot0d8();
    virtual void Slot0e0();
    virtual void Slot0e8();
    virtual void Slot0f0();
    virtual void Slot0f8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual bool Release();  // 0x170

    uint8_t m_auPad08[0x10];  // 0x08
    void* m_pOwnerId;         // 0x18
};

struct OwnerId
{
    void* m_pId;  // 0x00
};

struct ReferralContext
{
    OwnerId* m_pOwnerId;  // 0x00
};

int lambda_d8d3e44b_op_call(ReferralContext* context, ReferralHandle** slot, bool* changed)
{
    bool result = true;
    ReferralHandle* handle = *slot;
    if (handle)
    {
        if (handle->m_pOwnerId == context->m_pOwnerId->m_pId)
        {
            handle->m_pOwnerId = 0;
            result = handle->Release();
        }
        else
        {
            result = false;
        }
    }
    *changed = result;
    if (result && *slot)
        DeferredDeleter_Add((void**)slot);
    return 1;
}
}   // namespace f4m_140f144a0

// @f4 0x140f14510
// <lambda_c12dc4362230e17a2eb4ef4767bcd85b>::operator()   processlists.cpp:328
namespace f4m_140f14520 {
uint64_t UpdateAndRemoveFunctor_op_call(uint64_t, uint64_t);
uint64_t DeferredDeleter_Add(uint64_t);

uint32_t lambda_c12dc436_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = UpdateAndRemoveFunctor_op_call(value1, value2);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(callResult1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value5 == 0) {
        return 1;
    }
    DeferredDeleter_Add(arg2);
    return 1;
}
}   // namespace f4m_140f14520

// @f4 0x140f14580
// <lambda_cd5992cc3518a0e3a7755014752f99e2>::operator()   aiprocess.h:1441
namespace f4m_140f14590 {
struct Form_140f14590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f14590
{
    void* unk00;
};

void BSTArray_Add_3(void* collector, Form_140f14590** form);

struct Functor_140f14590
{
    const uint8_t* formType;
    Collector_140f14590** collector;

    uint32_t operator()(Form_140f14590** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_3((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_cd5992cc_op_call(Functor_140f14590* self, Form_140f14590** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f14590

// @f4 0x140f145c0
// BSTArray<ProcessListJobs::MFJobData,BSTArrayHeapAllocator>::Add<MuzzleFlash *,float,bool>   bstarray.inl:653
namespace f4m_140f145d0 {
struct Entry {
    __forceinline Entry(void* form, float weight, bool flag) : weight(weight), form(form), flag(flag) {}

    void* form;
    float weight;
    bool flag;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_5(void* form, float weight, bool flag);
};

// Appends an entry.
uint32_t EntryArray::BSTArray_Add_5(void* form, float weight, bool flag) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(Entry));
    if (index != 0xffffffff) {
        new (&static_cast<Entry*>(data)[index]) Entry(form, weight, flag);
    }
    return index;
}
}   // namespace f4m_140f145d0

// @f4 0x140f14640
// BSTArray<Actor *,BSScrapArrayAllocator>::Add<NiPointer<Actor> >   bstarray.inl:629
namespace f4m_140f14650 {
class BSScrapArrayAllocator
{
public:
    void* heap;
    void* storage;
    uint32_t capacity;
};

struct ReferenceCount;
struct ReferenceMethods
{
    void (*Destroy)(ReferenceCount*);
    void (*DeleteThis)(ReferenceCount*);
};

struct ReferenceCount
{
    ReferenceMethods* methods;
    long packedCount;

    void Release()
    {
        if (!(_InterlockedDecrement(&packedCount) & 0x3ff))
            methods->DeleteThis(this);
    }
};

struct PreviewObject
{
    uint8_t objectState[0x20];
    ReferenceCount references;
};

struct PreviewPointer
{
    PreviewObject* object;

    explicit PreviewPointer(PreviewObject* target) : object(target) {}
    PreviewPointer(const PreviewPointer& source) : object(source.object) {}

    void AddReference()
    {
        if (object)
            _InterlockedIncrement(&object->references.packedCount);
    }

    void Release()
    {
        if (object)
            object->references.Release();
    }
};

struct PreviewArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase count;
};

uint32_t BSTArray_Add_6(PreviewArray* array, PreviewPointer* item)
{
    const uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    const uint32_t index = array->count.AddUninitialized(allocator, capacity, sizeof(PreviewPointer));
    if (index != uint32_t(-1))
    {
        PreviewObject* object = item->object;
        PreviewPointer value(object);
        value.AddReference();
        PreviewPointer* entries = static_cast<PreviewPointer*>(array->allocator.storage);
        new (entries + index) PreviewPointer(object);
        if (object)
            object->references.Release();
    }
    item->Release();
    return index;
}
}   // namespace f4m_140f14650

// @f4 0x140f14700
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::Add<NiPointer<Actor> >   bstarray.inl:629
namespace f4m_140f14710 {
struct ScrapHeap;

// Array block taken from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    virtual void v00();    // +0x00 vtable
    void** data;           // +0x08
    uint32_t capacity;     // +0x10
};

// Handle-counted part of a tracked object: reference count in the low ten bits of a flags word.
class HandleRefObject
{
public:
    virtual ~HandleRefObject();    // vtable slot 0
    virtual void DeleteThis();     // vtable slot 1

    volatile long refCountAndFlags;    // +0x08

    void IncRef() { _InterlockedIncrement(&refCountAndFlags); }
    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Tracked object: the counted part sits behind 0x20 bytes of object data.
class TrackedObject
{
public:
    void* unknown00;             // +0x00
    void* unknown08;             // +0x08
    void* unknown10;             // +0x10
    void* unknown18;             // +0x18
    HandleRefObject counted;     // +0x20
};

// BSTArray<TrackedObject*, BSScrapArrayAllocator>: allocator at +0, element count at +0x18.
class TrackedArray : BSScrapArrayAllocator
{
public:
    BSTArrayBase base;    // +0x18

    uint32_t BSTArray_Add_7(TrackedObject** value);
};

// Stores the counted pointer in a new element and hands its reference over to the array.
uint32_t TrackedArray::BSTArray_Add_7(TrackedObject** value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(TrackedObject*));
    if (index != (uint32_t)-1) {
        TrackedObject* object = *value;
        if (object)
            object->counted.IncRef();
        TrackedObject** slot = reinterpret_cast<TrackedObject**>(data) + index;
        if (slot != nullptr) {
            *slot = object;
            if (object)
                object->counted.IncRef();
        }
        if (object)
            object->counted.DecRef();
    }
    if (*value)
        (*value)->counted.DecRef();
    return index;
}
}   // namespace f4m_140f14710

// @f4 0x140f147d0
// AddUnique<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_140f147e0 {
// src: PC_PDB_2019 0x140f147e0

class Actor;

template <int ID, int Version>
class BSUntypedPointerHandle
{
public:
    uint32_t m_value;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
    bool operator==(BSPointerHandle const& arOther) const
    {
        return m_value == arOther.m_value;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> ActorHandleArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
            *pEntry = arValue;
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<ActorHandle, BSTArrayHeapAllocator>(
    ActorHandleArray& arArray, ActorHandle const& arValue);
}   // namespace f4m_140f147e0

// @f4 0x140f14880
// AddUnique<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_140f14890 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

class Element_140f14890;

// A BSTArray of NiPointer<Element_140f14890>: data, capacity, then the array base holding the size.
class PointerArray_140f14890
{
public:
	struct Allocator
	{
		NiPointer<Element_140f14890>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<Element_140f14890>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int BSTArray_Add_8(const NiPointer<Element_140f14890>& a_object);
	unsigned int AddUnique_f(const NiPointer<Element_140f14890>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int PointerArray_140f14890::AddUnique_f(const NiPointer<Element_140f14890>& a_object)
{
	unsigned int index = Find(a_object);
	if (index == 0xFFFFFFFF) {
		index = BSTArray_Add_8(a_object);
	}
	return index;
}
}   // namespace f4m_140f14890

// @f4 0x140f149f0
// ArrayPartitionRecursive<BSTTuple<Actor *,float>,<lambda_0877561ce3a6d6097482195f7bde4627>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_140f14a00 {
// src: PC_PDB_2019 0x140f14a00

class Actor;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct ActorScoreFunctor {
	int operator()(const BSTTuple<Actor*, float>& arLeft, const BSTTuple<Actor*, float>& arRight) const
	{
		if (arLeft.second > arRight.second)
			return 1;
		return arLeft.second < arRight.second ? -1 : 0;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<Actor*, float>, ActorScoreFunctor, BSScrapArrayAllocator>(BSTArray<BSTTuple<Actor*, float>, BSScrapArrayAllocator>&, const ActorScoreFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140f14a00

// @f4 0x140f14bd0
// ArrayQuickSortRecursive<BSTTuple<Actor *,float>,<lambda_0877561ce3a6d6097482195f7bde4627>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_140f14be0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140f14be0

// @f4 0x140f14c80
// `anonymous namespace'::ClearEffectsIf<`anonymous namespace'::RemoveMatchingCellFunctor>   processlists.cpp:326
namespace f4m_140f14c90 {
extern const void* const DAT_142c4a948[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, uint32_t, uint32_t, uint32_t);
extern void BSTArray_ConditionalRemove_5(uint8_t*, void* const*, bool);
// src: REASONED from the removal call and half-full capacity test.
void RemoveEntryAndShrink_140f14c90(uint8_t* fields, void* item) {
    void* selected = item;
    BSTArray_ConditionalRemove_5(fields, &selected, true);
    auto* storage = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    auto* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    const uint32_t count = entries->size;
    const uint32_t capacity = storage->capacity;
    if (capacity >= count * 2) {
        const void* callback[] = {DAT_142c4a948, fields};
        BSTArrayBase_SetAllocSize(entries, callback, capacity, count, 8);
    }
}
}   // namespace f4m_140f14c90

// @f4 0x140f14ce0
// `anonymous namespace'::ClearEffectsIf<`anonymous namespace'::UpdateAndRemoveFunctor>   processlists.cpp:326
namespace f4m_140f14cf0 {
extern const void* const DAT_142c4a948[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, uint32_t, uint32_t, uint32_t);
extern void BSTArray_ConditionalRemove_4(uint8_t*, void* const*, bool);
// src: REASONED from the removal call and half-full capacity test.
void RemoveEntryAndShrink_140f14cf0(uint8_t* fields, void* item) {
    void* selected = item;
    BSTArray_ConditionalRemove_4(fields, &selected, true);
    auto* storage = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    auto* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    const uint32_t count = entries->size;
    const uint32_t capacity = storage->capacity;
    if (capacity >= count * 2) {
        const void* callback[] = {DAT_142c4a948, fields};
        BSTArrayBase_SetAllocSize(entries, callback, capacity, count, 8);
    }
}
}   // namespace f4m_140f14cf0

// @f4 0x140f153e0
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_461d7bad8322c7c51e9bcb07ab552659> >   bstarray.h:614
namespace f4m_140f153f0 {
namespace
{
// src: PC_PDB_2019, with element size inferred from the iterator stride.
struct PackageLocationsAwaitingPaths
{
    std::aligned_storage<24, 8>::type storage;
};
}

// src: PC_PDB_2019
namespace BSContainer
{
enum ForEachResult
{
    Continue = 1
};
}

// src: PC_PDB_2019, with the iterator operations inferred from the array traversal.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    BSTArrayIterator(void* const& buffer, uint32_t count)
        : item(count == 0 ? 0 : static_cast<T*>(buffer) + count) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T& operator*() const { return *item; }
    void operator++() { ++item; }
    T* GetPointer() const { return item; }
    void Reset(T* next) { item = next; }

private:
    T* item;
};

// src: PC_PDB_2019, anonymous predicate with inferred arguments.
struct PackageLocationPredicate;
BSContainer::ForEachResult lambda_461d7bad_op_call(const PackageLocationPredicate&, PackageLocationsAwaitingPaths&, bool&);

// src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);

private:
    void DestructItems(uint32_t index, uint32_t count);
    T* GetBuffer() const { return static_cast<T*>(this->data); }
};

// src: PC_PDB_2019 0x140f153f0
template <>
template <>
void BSTArray<PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>::ConditionalRemove(
    const PackageLocationPredicate& aFunctor, bool abRemoveFast)
{
    typedef PackageLocationsAwaitingPaths Item;
    BSTArrayIterator<Item> item(size == 0 ? 0 : GetBuffer());
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (item != BSTArrayIterator<Item>(this->data, size)
        && result == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        result = lambda_461d7bad_op_call(aFunctor, *item, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
            {
                const uint32_t index = static_cast<uint32_t>(item.GetPointer() - GetBuffer());
                const uint32_t remaining = size - index - 1;
                const uint32_t count = remaining < 1 ? remaining : 1;
                DestructItems(index, 1);
                MoveItems(GetBuffer(), index, size - count, count, sizeof(Item));
                --size;
                item.Reset(size == 0 ? 0 : GetBuffer() + index);
            }
            else
            {
                const uint32_t index = static_cast<uint32_t>(item.GetPointer() - GetBuffer());
                if (size == 1)
                {
                    if (GetBuffer())
                    {
                        DestructItems(0, 1);
                        size = 0;
                    }
                }
                else
                {
                    DestructItems(index, 1);
                    MoveItems(GetBuffer(), index, index + 1, size - index - 1, sizeof(Item));
                    --size;
                }
                item.Reset(size == 0 ? 0 : GetBuffer() + index);
            }
        }
        else
        {
            ++item;
        }
    }
}
}   // namespace f4m_140f153f0

// @f4 0x140f155e0
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_af77669a1150b59012f88097e8934466> >   bstarray.h:614
namespace f4m_140f15770 {
typedef uint32_t ReferenceHandle;
struct ActorUpdateVisitor;

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

VisitResult lambda_af77669a_op_call(ActorUpdateVisitor* visitor, const ReferenceHandle* handle, bool* erase);
void BSTArrayBase_MoveItems(uint32_t* count, ReferenceHandle* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

struct HandleIterator
{
    ReferenceHandle* current;

    explicit HandleIterator(ReferenceHandle* entry) throw() : current(entry) {}
    ~HandleIterator() throw() {}

    bool operator!=(const HandleIterator& other) const throw()
    {
        return current != other.current;
    }
};

struct ActorHandleArray
{
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    ReferenceHandle* At(uint32_t index)
    {
        if (!count)
            return 0;
        return entries + index;
    }

    bool EraseUnordered(uint32_t index)
    {
        const uint32_t tail = count - index - 1;
        const uint32_t moved = tail < 1 ? tail : 1;
        BSTArrayBase_MoveItems(&count, entries, index, count - moved, moved, sizeof(*entries));
        return --count != 0;
    }

    bool EraseOrdered(uint32_t index)
    {
        if (count == 1)
        {
            if (entries)
                count = 0;
        }
        else
        {
            BSTArrayBase_MoveItems(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
            --count;
        }
        return count != 0;
    }

    void BSTArray_ConditionalRemove_6(ActorUpdateVisitor* visitor, bool unordered);
};

void ActorHandleArray::BSTArray_ConditionalRemove_6(ActorUpdateVisitor* visitor, bool unordered)
{
    bool erase;
    HandleIterator iterator(At(0));
    VisitResult result = Continue;

    while (iterator != HandleIterator(At(count)) && result == Continue)
    {
        erase = false;
        result = lambda_af77669a_op_call(visitor, iterator.current, &erase);
        if (erase)
        {
            const uint32_t index = static_cast<uint32_t>(iterator.current - entries);
            if (unordered)
            {
                if (!EraseUnordered(index))
                {
                    iterator.current = 0;
                    continue;
                }
            }
            else if (!EraseOrdered(index))
            {
                iterator.current = 0;
                continue;
            }
            iterator.current = entries + index;
        }
        else
        {
            ++iterator.current;
        }
    }
}
}   // namespace f4m_140f15770

// @f4 0x140f15750
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_c12dc4362230e17a2eb4ef4767bcd85b> >   bstarray.h:614
namespace f4m_140f155f0 {
// src: PC_PDB_2019 0x140f155f0
class BSTempEffect : public NiRefObject {};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    T* pointer; // src: reasoned from the smart pointer's single stored reference
};

// src: PC_PDB_2019 0x140f155f0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned from the element pointer returned by the array
    class Iterator
    {
    public:
        Iterator() : item(0) {}
        explicit Iterator(T* item) : item(item) {}

        bool operator!=(const Iterator& other) const { return item != other.item; }
        T& operator*() const { return *item; }
        void operator++() { ++item; }

        T* item;
    };

    class IteratorRange
    {
    public:
        IteratorRange(const BSTArray& array, const Iterator& curr)
            : current(curr.item),
              end(array.size == 0 ? 0 : static_cast<T*>(array.data) + array.size)
        {}
        ~IteratorRange() {}

        bool HasMore() const { return current != end; }

        T* current;
        T* end;
    };

    Iterator GetIterator(uint32_t index, const Iterator* position = 0)
    {
        if (position)
            return *position;
        if (size == 0)
            return Iterator();
        return Iterator(static_cast<T*>(this->data) + index);
    }

    // src: PC_PDB_2019 0x140188550
    void Remove(uint32_t index, uint32_t count);

};

typedef BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> EffectArray;

struct UpdateAndRemoveFunctor; // src: PC_PDB_2019 0x140f196a0
bool UpdateAndRemoveFunctor_op_call(const UpdateAndRemoveFunctor* functor, BSTempEffect* effect);
void DeferredDeleter_Add(NiPointer<BSTempEffect>& effect);

struct EffectRemovalPredicate // src: reasoned from the captured predicate
{
    const UpdateAndRemoveFunctor* functor;

    bool operator()(const NiPointer<BSTempEffect>& effect) const
    {
        return UpdateAndRemoveFunctor_op_call(functor, effect.pointer);
    }
};

// src: PC_PDB_2019 0x140f155f0
void BSTArray_ConditionalRemove_4(EffectArray* effects, const EffectRemovalPredicate& aFunctor, bool abRemoveFast)
{
    EffectArray::Iterator curr = effects->GetIterator(0);
    while (true && EffectArray::IteratorRange(*effects, effects->GetIterator(0, &curr)).HasMore())
    {
        if (aFunctor(*curr))
        {
            if ((*curr).pointer)
                DeferredDeleter_Add(*curr);

            if (abRemoveFast)
            {
                NiPointer<BSTempEffect>* items = static_cast<NiPointer<BSTempEffect>*>(effects->data);
                uint32_t index = static_cast<uint32_t>(curr.item - items);
                uint32_t countFromEnd = effects->size - index - 1;
                countFromEnd = countFromEnd < 1 ? countFromEnd : 1;
                items[index].~NiPointer();
                effects->MoveItems(effects->data, index, effects->size - countFromEnd,
                    countFromEnd, sizeof(*items));
                --effects->size;
                curr = effects->GetIterator(index);
            }
            else
            {
                uint32_t index = static_cast<uint32_t>(
                    curr.item - static_cast<NiPointer<BSTempEffect>*>(effects->data));
                effects->Remove(index, 1);
                curr = effects->GetIterator(index);
            }
        }
        else
        {
            ++curr;
        }
    }
}
}   // namespace f4m_140f155f0

// @f4 0x140f15a70
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_fb8262510c1940b070c5af82ee2c080f> >   bstarray.h:614
namespace f4m_140f15a80 {
extern "C" int lambda_fb826251_op_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_140f15a80 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_140f15a80 {
    uint32_t* ptr;
    UInt32EndIter_140f15a80(const UInt32Array_140f15a80* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_140f15a80() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_140f15a80::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_140f15a80(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_fb826251_op_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140f15a80

// @f4 0x140f15db0
// Find<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:220
namespace f4m_140f15dc0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4_140f15dc0(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140f15dc0

// @f4 0x140f15e00
// Find<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >,ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >,BSPointerHa   bstarrayalg.h:197
namespace f4m_140f15e10 {
int32_t Find_f(const void* self, const uint64_t* val, uint32_t startIdx) {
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
}   // namespace f4m_140f15e10

// @f4 0x140f15e50
// Find<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusi   bstarrayalg.h:197
namespace f4m_140f15e60 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_2(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f15e60

// @f4 0x140f15ea0
// Find<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_140f15eb0 {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_3(SearchArray* array, SearchValue* target)
{
    int found = -1;
    for (uint32_t i = 0; i < array->count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140f15eb0

// @f4 0x140f15ef0
// Find<NiPointer<BSTempEffect>,ArrayEqualFunctor<NiPointer<BSTempEffect>,BSTempEffect *>,BSTArrayHeapAllocator,BSTempEffect *>   bstarrayalg.h:197
namespace f4m_140f15f00 {
// A searchable registry: an array of tracked pointers plus the entry count.
struct Registry {
    void** entries;         // +0x00
    void* pad08;            // +0x08
    unsigned int count;     // +0x10
};

// Finds the first entry equal to *keyPtr, searching from start; returns its index or -1.
int Find_4(Registry* self, void** keyPtr, unsigned int start) {
    int result = -1;
    for (unsigned int i = start; i < self->count && result == -1; i++) {
        if (self->entries[i] == *keyPtr) {
            result = (int)i;
        }
    }
    return result;
}
}   // namespace f4m_140f15f00

// @f4 0x140f15f40
// Find<NiPointer<BSTempEffect>,BSTArrayHeapAllocator,BSTempEffect *>   bstarrayalg.h:220
namespace f4m_140f15f50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_5(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f15f50

// @f4 0x140f15f90
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::DetachTempEffectFunctor>   bstarray.h:700
namespace f4m_140f15fa0 {
struct Item_FUN_140f15fa0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Update();  // +0x150
};

extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueDetachTempEffect(void* manager, Item_FUN_140f15fa0* item);

struct ItemIterator_FUN_140f15fa0 {
    ItemIterator_FUN_140f15fa0(Item_FUN_140f15fa0** item) : item(item) {}
    bool operator!=(const ItemIterator_FUN_140f15fa0& other) const { return item != other.item; }
    void operator++() { ++item; }
    Item_FUN_140f15fa0* operator*() const { return *item; }

    Item_FUN_140f15fa0** item;
};

struct ItemArray_FUN_140f15fa0 : BSTArrayHeapAllocator, BSTArrayBase {
    ItemIterator_FUN_140f15fa0 begin() { return size == 0 ? 0 : (Item_FUN_140f15fa0**)data; }
    ItemIterator_FUN_140f15fa0 end() { return size == 0 ? 0 : (Item_FUN_140f15fa0**)data + size; }
};

uint32_t BSTArray_ForEach_5(ItemArray_FUN_140f15fa0* items, bool* direct)
{
    ItemIterator_FUN_140f15fa0 it = items->begin();
    ItemIterator_FUN_140f15fa0 last = items->end();
    for (; it != last; ++it) {
        Item_FUN_140f15fa0* item = *it;
        if (item) {
            if (*direct) {
                item->Update();
            } else {
                TaskQueueInterface_QueueDetachTempEffect(TaskQueueInterface_pInstance, item);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f15fa0

// @f4 0x140f16010
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::FindTempEffectFunctor>   bstarray.h:676
namespace f4m_140f16020 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum TEMP_EFFECT_TYPE { };

// Only the fields and the virtual slot used by this function are named.
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void UnknownVirtual8();   // placeholder slot
    virtual const void* GetRTTI() const;
    virtual void UnknownVirtual18();   // placeholder slot
    virtual void UnknownVirtual20();   // placeholder slot
    virtual void UnknownVirtual28();   // placeholder slot
    virtual void UnknownVirtual30();   // placeholder slot
    virtual void UnknownVirtual38();   // placeholder slot
    virtual void UnknownVirtual40();   // placeholder slot
    virtual void UnknownVirtual48();   // placeholder slot
    virtual void UnknownVirtual50();   // placeholder slot
    virtual void UnknownVirtual58();   // placeholder slot
    virtual void UnknownVirtual60();   // placeholder slot
    virtual void UnknownVirtual68();   // placeholder slot
    virtual void UnknownVirtual70();   // placeholder slot
    virtual void UnknownVirtual78();   // placeholder slot
    virtual void UnknownVirtual80();   // placeholder slot
    virtual void UnknownVirtual88();   // placeholder slot
    virtual void UnknownVirtual90();   // placeholder slot
    virtual void UnknownVirtual98();   // placeholder slot
    virtual void UnknownVirtualA0();   // placeholder slot
    virtual void UnknownVirtualA8();   // placeholder slot
    virtual void UnknownVirtualB0();   // placeholder slot
    virtual void UnknownVirtualB8();   // placeholder slot
    virtual void UnknownVirtualC0();   // placeholder slot
    virtual void UnknownVirtualC8();   // placeholder slot
    virtual void UnknownVirtualD0();   // placeholder slot
    virtual void UnknownVirtualD8();   // placeholder slot
    virtual void UnknownVirtualE0();   // placeholder slot
    virtual void UnknownVirtualE8();   // placeholder slot
    virtual void UnknownVirtualF0();   // placeholder slot
    virtual void UnknownVirtualF8();   // placeholder slot
    virtual void UnknownVirtual100();   // placeholder slot
    virtual void UnknownVirtual108();   // placeholder slot
    virtual void UnknownVirtual110();   // placeholder slot
    virtual void UnknownVirtual118();   // placeholder slot
    virtual void UnknownVirtual120();   // placeholder slot
    virtual void UnknownVirtual128();   // placeholder slot
    virtual void UnknownVirtual130();   // placeholder slot
    virtual void UnknownVirtual138();   // placeholder slot
    virtual void UnknownVirtual140();   // placeholder slot
    virtual void UnknownVirtual148();   // placeholder slot
    virtual void UnknownVirtual150();   // placeholder slot
    virtual bool Update(float afTime);
    virtual void UnknownVirtual160();   // placeholder slot
    virtual void UnknownVirtual168();   // placeholder slot
    virtual void UnknownVirtual170();   // placeholder slot
    virtual TEMP_EFFECT_TYPE GetType() const;   // slot 0x178; name guessed (BSTempEffect returns 7, this code tests 9)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint32_t uiEffectID;    // name guessed: the id the functor looks for
    uint32_t uiUnknown2C;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    void* pUnknownB8;       // meaning unknown
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace {
struct FindTempEffectFunctor {
    uint32_t uiEffectID;
    uint32_t uiUnknown04;        // compared with BSTempEffect +0x38; meaning unknown
    void* pUnknown08;            // compared with BSTempEffect +0xB8; meaning unknown
    BSTempEffect* pFound;

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (apEffect) {
            if (apEffect->uiEffectID == uiEffectID
                || (apEffect->GetType() == 9 && apEffect->uiUnknown38 == uiUnknown04 && apEffect->pUnknownB8 == pUnknown08))
                pFound = apEffect;
        }
        return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};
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
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x140f16020
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<FindTempEffectFunctor>(FindTempEffectFunctor& functor);
}   // namespace f4m_140f16020

// @f4 0x140f160d0
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::FindTempEffectFunctor>   bstarray.h:688
namespace f4m_140f160e0 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum TEMP_EFFECT_TYPE { };

// Only the fields and the virtual slot used by this function are named.
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void UnknownVirtual8();   // placeholder slot
    virtual const void* GetRTTI() const;
    virtual void UnknownVirtual18();   // placeholder slot
    virtual void UnknownVirtual20();   // placeholder slot
    virtual void UnknownVirtual28();   // placeholder slot
    virtual void UnknownVirtual30();   // placeholder slot
    virtual void UnknownVirtual38();   // placeholder slot
    virtual void UnknownVirtual40();   // placeholder slot
    virtual void UnknownVirtual48();   // placeholder slot
    virtual void UnknownVirtual50();   // placeholder slot
    virtual void UnknownVirtual58();   // placeholder slot
    virtual void UnknownVirtual60();   // placeholder slot
    virtual void UnknownVirtual68();   // placeholder slot
    virtual void UnknownVirtual70();   // placeholder slot
    virtual void UnknownVirtual78();   // placeholder slot
    virtual void UnknownVirtual80();   // placeholder slot
    virtual void UnknownVirtual88();   // placeholder slot
    virtual void UnknownVirtual90();   // placeholder slot
    virtual void UnknownVirtual98();   // placeholder slot
    virtual void UnknownVirtualA0();   // placeholder slot
    virtual void UnknownVirtualA8();   // placeholder slot
    virtual void UnknownVirtualB0();   // placeholder slot
    virtual void UnknownVirtualB8();   // placeholder slot
    virtual void UnknownVirtualC0();   // placeholder slot
    virtual void UnknownVirtualC8();   // placeholder slot
    virtual void UnknownVirtualD0();   // placeholder slot
    virtual void UnknownVirtualD8();   // placeholder slot
    virtual void UnknownVirtualE0();   // placeholder slot
    virtual void UnknownVirtualE8();   // placeholder slot
    virtual void UnknownVirtualF0();   // placeholder slot
    virtual void UnknownVirtualF8();   // placeholder slot
    virtual void UnknownVirtual100();   // placeholder slot
    virtual void UnknownVirtual108();   // placeholder slot
    virtual void UnknownVirtual110();   // placeholder slot
    virtual void UnknownVirtual118();   // placeholder slot
    virtual void UnknownVirtual120();   // placeholder slot
    virtual void UnknownVirtual128();   // placeholder slot
    virtual void UnknownVirtual130();   // placeholder slot
    virtual void UnknownVirtual138();   // placeholder slot
    virtual void UnknownVirtual140();   // placeholder slot
    virtual void UnknownVirtual148();   // placeholder slot
    virtual void UnknownVirtual150();   // placeholder slot
    virtual bool Update(float afTime);
    virtual void UnknownVirtual160();   // placeholder slot
    virtual void UnknownVirtual168();   // placeholder slot
    virtual void UnknownVirtual170();   // placeholder slot
    virtual TEMP_EFFECT_TYPE GetType() const;   // slot 0x178; name guessed (BSTempEffect returns 7, this code tests 9)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint32_t uiEffectID;    // name guessed: the id the functor looks for
    uint32_t uiUnknown2C;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    void* pUnknownB8;       // meaning unknown
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace {
struct FindTempEffectFunctor {
    uint32_t uiEffectID;
    uint32_t uiUnknown04;        // compared with BSTempEffect +0x38; meaning unknown
    void* pUnknown08;            // compared with BSTempEffect +0xB8; meaning unknown
    BSTempEffect* pFound;

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (apEffect) {
            if (apEffect->uiEffectID == uiEffectID
                || (apEffect->GetType() == 9 && apEffect->uiUnknown38 == uiUnknown04 && apEffect->pUnknownB8 == pUnknown08))
                pFound = apEffect;
        }
        return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};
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
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x140f160e0
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<FindTempEffectFunctor>(FindTempEffectFunctor& functor) const;
}   // namespace f4m_140f160e0

// @f4 0x140f16190
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::PopMatchingEffectsFunctor>   bstarray.h:688
namespace f4m_140f161a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual bool CanPop();                          // 53
    virtual bool MatchesTarget(const void* target); // 54
    virtual void Unk55();
    virtual void Pop();                             // 56
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace
{
    // Pops every effect that matches the functor's target.
    struct PopMatchingEffectsFunctor
    {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& entry)
        {
            BSTempEffect* effect = entry.m_pObject;
            if (effect && effect->CanPop() && effect->MatchesTarget(target))
            {
                effect->Pop();
            }
            return BSContainer::kContinue;
        }

        const void* target;
    };
}

class TempEffectArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef NiPointer<BSTempEffect> value_type;

    struct const_iterator
    {
        const_iterator(const value_type* p) : ptr(p) {}
        const value_type& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }

        const value_type* ptr;
    };

    const_iterator begin() const
    {
        const value_type* first = 0;
        if (size)
            first = static_cast<const value_type*>(data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const value_type* last = 0;
        if (size)
            last = static_cast<const value_type*>(data) + size;
        return const_iterator(last);
    }

    BSContainer::ForEachResult BSTArray_ForEach_6(PopMatchingEffectsFunctor& functor) const;
};
// Visits every effect in the array until the functor asks to stop.
BSContainer::ForEachResult TempEffectArray::BSTArray_ForEach_6(PopMatchingEffectsFunctor& functor) const
{
    for (const NiPointer<BSTempEffect>& entry : *this)
    {
        if (functor(entry) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140f161a0

// @f4 0x140f16220
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::PushMatchingEffectsFunctor>   bstarray.h:688
namespace f4m_140f16230 {
// A temporary effect attached to the process lists.  src: PDB 1.10.155
struct BSTempEffect {
    void** vtable;  // +0x00
};

// The closure that pushes the effects matching one effect.  src: PDB 1.10.155
struct PushMatchingEffectsFunctor {
    BSTempEffect* pEffect;  // +0x00
};

// BSTArray<T, Allocator>: the allocator's block first, the element count second.
// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

typedef bool(__fastcall* IsActiveFn)(BSTempEffect*);
typedef bool(__fastcall* MatchesFn)(BSTempEffect*, BSTempEffect*);
typedef void(__fastcall* PushFn)(BSTempEffect*);

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::PushMatchingEffectsFunctor>
// src: PC_PDB_2019 0x140f16230
__int64 BSTArray_ForEach_7(BSTArray<BSTempEffect*, BSTArrayHeapAllocator>* pArray,
                      PushMatchingEffectsFunctor* pFunctor)
{
    BSTempEffect** pBuffer = pArray->begin();
    BSTempEffect** pEnd = pArray->end();
    for (; pBuffer != pEnd; ++pBuffer) {
        BSTempEffect* pEffect = *pBuffer;
        if (pEffect != nullptr
            && ((IsActiveFn)pEffect->vtable[0x1a8 / 8])(pEffect)
            && ((MatchesFn)pEffect->vtable[0x1b0 / 8])(pEffect, pFunctor->pEffect)) {
            // The matching effect adds itself to the list the functor collects.
            BSTempEffect*& rPushedEffect = pEffect;
            ((PushFn)rPushedEffect->vtable[0x1b8 / 8])(rPushedEffect);
        }
    }
    return 1;
}
}   // namespace f4m_140f16230

// @f4 0x140f162b0
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SuspendReferenceTempEffectFunctor>   bstarray.h:688
namespace f4m_140f162c0 {
// An object held by pointer in the array; the class is not identified yet.
class Unknown140f162c0Object {
public:
    virtual void Unk00();  // src: reasoned name
    virtual void Unk01();  // src: reasoned name
    virtual void Unk02();  // src: reasoned name
    virtual void Unk03();  // src: reasoned name
    virtual void Unk04();  // src: reasoned name
    virtual void Unk05();  // src: reasoned name
    virtual void Unk06();  // src: reasoned name
    virtual void Unk07();  // src: reasoned name
    virtual void Unk08();  // src: reasoned name
    virtual void Unk09();  // src: reasoned name
    virtual void Unk0A();  // src: reasoned name
    virtual void Unk0B();  // src: reasoned name
    virtual void Unk0C();  // src: reasoned name
    virtual void Unk0D();  // src: reasoned name
    virtual void Unk0E();  // src: reasoned name
    virtual void Unk0F();  // src: reasoned name
    virtual void Unk10();  // src: reasoned name
    virtual void Unk11();  // src: reasoned name
    virtual void Unk12();  // src: reasoned name
    virtual void Unk13();  // src: reasoned name
    virtual void Unk14();  // src: reasoned name
    virtual void Unk15();  // src: reasoned name
    virtual void Unk16();  // src: reasoned name
    virtual void Unk17();  // src: reasoned name
    virtual void Unk18();  // src: reasoned name
    virtual void Unk19();  // src: reasoned name
    virtual void Unk1A();  // src: reasoned name
    virtual void Unk1B();  // src: reasoned name
    virtual void Unk1C();  // src: reasoned name
    virtual void Unk1D();  // src: reasoned name
    virtual void Unk1E();  // src: reasoned name
    virtual void Unk1F();  // src: reasoned name
    virtual void Unk20();  // src: reasoned name
    virtual void Unk21();  // src: reasoned name
    virtual void Unk22();  // src: reasoned name
    virtual void Unk23();  // src: reasoned name
    virtual void Unk24();  // src: reasoned name
    virtual void Unk25();  // src: reasoned name
    virtual void Unk26();  // src: reasoned name
    virtual void Unk27();  // src: reasoned name
    virtual void Unk28();  // src: reasoned name
    virtual void Unk29();  // src: reasoned name
    virtual void Unk2A();  // src: reasoned name
    virtual void Unk2B();  // src: reasoned name
    virtual void Unk2C();  // src: reasoned name
    virtual void Unk2D();  // src: reasoned name
    virtual void Unk2E();  // src: reasoned name
    virtual int GetKind();  // src: reasoned name
    virtual void Unk30();  // src: reasoned name
    virtual void Unk31();  // src: reasoned name
    virtual void Unk32();  // src: reasoned name
    virtual void Unk33();  // src: reasoned name
    virtual void Unk34();  // src: reasoned name
    virtual void Unk35();  // src: reasoned name
    virtual void Unk36();  // src: reasoned name
    virtual void Unk37();  // src: reasoned name
    virtual void Unk38();  // src: reasoned name
    virtual void Unk39();  // src: reasoned name
    virtual void Unk3A();  // src: reasoned name
    virtual void Stop();  // src: reasoned name

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t ownerID;  // src: reasoned name
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}

    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return ptr != other.ptr; }

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last = 0;
        if (size) {
            last = static_cast<T*>(this->data) + size;
        }
        return BSTArrayIterator<T>(last);
    }
};

// Stops every object of kind 9 or 10 in the array whose owner matches.
int BSTArray_ForEach_8(BSTArray<Unknown140f162c0Object*, BSTArrayHeapAllocator>* objects, const uint32_t* ownerID)
{
    for (BSTArrayIterator<Unknown140f162c0Object*> it = objects->begin(), last = objects->end(); it != last; ++it) {
        Unknown140f162c0Object* object = *it;
        if (object && (object->GetKind() == 9 || object->GetKind() == 10) && object->ownerID == *ownerID) {
            object->Stop();
        }
    }
    return 1;
}
}   // namespace f4m_140f162c0

// @f4 0x140f16350
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<<lambda_3d53259c0836ce1aa8a52aa3e8d4ae98> >   bstarray.h:712
namespace f4m_140f16360 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f16360Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted object returned by a temporary effect; its count sits at 0x08.  src: RTTI (NiRefObject)
class Unknown140f16360Object {
public:
    virtual ~Unknown140f16360Object();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;
};

// A NiPointer<Unknown140f16360Object>.
class Unknown140f16360ObjectPtr {
public:
    Unknown140f16360ObjectPtr(Unknown140f16360Object* object) : object(object)
    {
        if (object) {
            object->IncRefCount();
        }
    }

    Unknown140f16360Object* object;
};

// A temporary visual effect.  src: RTTI (BSTempEffect)
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual Unknown140f16360Object* Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual int GetType();

    uint32_t refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
    bool unk42;
};

// A NiPointer<BSTempEffect>.
class Unknown140f16360EffectPtr {
public:
    BSTempEffect* operator->() const { return object; }

    BSTempEffect* object;
};

// A position in the array.
class Unknown140f16360Iterator {
public:
    explicit Unknown140f16360Iterator(Unknown140f16360EffectPtr* item) : item(item) {}
    Unknown140f16360EffectPtr& operator*() const { return *item; }
    Unknown140f16360Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140f16360Iterator& other) const { return item != other.item; }

    Unknown140f16360EffectPtr* item;
};

// A BSTArray<NiPointer<Unknown140f16360Object>> on the heap allocator.
class Unknown140f16360ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(Unknown140f16360Object* const& item)
    {
        Unknown140f16360Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140f16360ObjectPtr));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown140f16360ObjectPtr*>(data) + index) Unknown140f16360ObjectPtr(item);
        }
    }
};

// The lambda's capture: the array, by reference.
struct Unknown140f16360Lambda {
    Unknown140f16360ObjectArray* objects;
};

// BSContainer::ForEachResult
enum Unknown140f16360Result {
    kStop = 0,
    kContinue = 1
};

// A BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140f16360
class Unknown140f16360Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f16360Iterator begin() const
    {
        Unknown140f16360EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140f16360EffectPtr*>(data);
        }
        return Unknown140f16360Iterator(first);
    }
    Unknown140f16360Iterator end() const
    {
        Unknown140f16360EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140f16360EffectPtr*>(data) + size;
        }
        return Unknown140f16360Iterator(last);
    }

    // BSTArray<NiPointer<BSTempEffect>>::ForEach<lambda>  src: PC_PDB_2019 0x140f16360
    Unknown140f16360Result BSTArray_ForEach_3(const Unknown140f16360Lambda& functor) const;
};

// Collects the objects of the effects of type 5 that have the flag at 0x42 set.
Unknown140f16360Result Unknown140f16360Array::BSTArray_ForEach_3(const Unknown140f16360Lambda& functor) const
{
    for (auto& effect : *this) {
        if (effect->GetType() == 5 && effect->unk42) {
            Unknown140f16360Object* object = effect->Unk2c();
            if (object) {
                functor.objects->Add(object);
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_140f16360

// @f4 0x140f164f0
// ExtraInteraction::ForEach<<lambda_4ce17ca0045126f182223c5ee4a39615> >   extradataobjects.h:3379
namespace f4m_140f16500 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_9(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_9(owner->part, argument);
}
}   // namespace f4m_140f16500

// @f4 0x140f16560
// BSTArray<BSClothExtraData *,BSTArrayHeapAllocator>::ForEach<<lambda_6a25d20a2925b8ac665556d8b073ac79> >   bstarray.h:712
namespace f4m_140f16570 {
struct CollisionObject;

struct CollisionObjectArray
{
    CollisionObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    CollisionObject** Begin() const { return !size ? 0 : entries; }
    CollisionObject** End() const { return !size ? 0 : entries + size; }
};

bool BSClothExtraData_HasWorld(CollisionObject* object);

enum VisitResult { Stop, Continue };

struct CollisionVisitor
{
    bool* found;

    VisitResult Visit(CollisionObject* object) const
    {
        if (object && BSClothExtraData_HasWorld(object))
            *found = true;
        return *found ? Stop : Continue;
    }
};

VisitResult BSTArray_ForEach_4(const CollisionObjectArray* objects, const CollisionVisitor& visitor)
{
    CollisionObject** current = objects->Begin();
    CollisionObject** end = objects->End();
    VisitResult result = Continue;
    for (; current != end; ++current)
    {
        result = visitor.Visit(*current);
        if (result != Continue)
            break;
    }
    return result;
}
}   // namespace f4m_140f16570

// @f4 0x140f16610
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::CountSavedTempEffectsVisitor>   bstarray.h:676
namespace f4m_140f16620 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual bool unknown168();
};

class Object
{
public:
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_10(Object* object, uint32_t* count)
{
    Element** current = object->count == 0 ? 0 : object->items;
    Element** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        if ((*current)->unknown168())
            ++*count;
    }
    return 1;
}
}   // namespace f4m_140f16620

// @f4 0x140f16670
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::FinishLoadTempEffectVisitor>   bstarray.h:676
namespace f4m_140f16680 {
struct Slot;
struct Effect;
struct Functor;

struct Slot
{
    Effect* m0; // +0x0
};

struct Effect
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
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual unsigned char vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50(void*);
};

struct Functor
{
    void* m0; // +0x0
};

struct Array
{
    Slot** data;       // +0x0
    uint32_t capacity; // +0x8
    uint32_t reserved; // +0xc
    uint32_t size;     // +0x10
    bool empty() const { return size == 0; }
    Slot** begin() const { return empty() ? 0 : data; }
    Slot** end() const { return empty() ? 0 : data + size; }
};

int BSTArray_ForEach_11(Array* apArg1, Functor* apArg2)
{
    Slot* begin = (Slot*)apArg1->begin();
    Slot* end = (Slot*)apArg1->end();
    if (begin != end)
    {
        do
        {
            if (begin->m0->vf45() != 0)
            {
                begin->m0->vf50(apArg2->m0);
            }
            begin = (Slot*)((uint8_t*)begin + 8);
        } while (begin != end);
    }
    return 1;
}
}   // namespace f4m_140f16680

// @f4 0x140f166e0
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SaveTempEffectVisitor>   bstarray.h:676
namespace f4m_140f166f0 {
class BGSSaveGameBuffer {
public:
    void SaveDataEndian(const void* pData, unsigned int uiSize, unsigned int uiEndianSize, unsigned int uiFlags);
};

// BSTempEffect: only the virtual slots this function uses are named (0x168, 0x178, 0x180).
class BSTempEffect {
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk0A(); virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E();
    virtual void Unk0F(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
    virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18();
    virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D();
    virtual void Unk1E(); virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22();
    virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
    virtual void Initialize();                         // 28
    virtual void Attach();                             // 29
    virtual void Detach();                             // 2A
    virtual bool Update(float fTime);                  // 2B
    virtual void* Get3D() const;                       // 2C
    virtual bool GetManagerHandlesSaveLoad() const;    // 2D (0x168)
    virtual bool GetClearWhenCellIsUnloaded() const;   // 2E
    virtual unsigned int GetType() const;              // 2F (0x178)
    virtual void SaveGame(BGSSaveGameBuffer* pBuffer); // 30 (0x180)
};

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;

    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return IsEmpty() ? 0 : (T*)this->data; }
    iterator end() { return IsEmpty() ? 0 : (T*)this->data + QSize(); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace {
    struct SaveTempEffectVisitor {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& spEffect)
        {
            if (spEffect->GetManagerHandlesSaveLoad()) {
                unsigned int uiType = spEffect->GetType();
                pBuffer->SaveDataEndian(&uiType, 4, 4, 0);
                spEffect->SaveGame(pBuffer);
            }
            return BSContainer::Continue;
        }

        BGSSaveGameBuffer* pBuffer;
    };
}

// src: PC_PDB_2019 0x140f166f0
template <>
template <>
BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<SaveTempEffectVisitor>(SaveTempEffectVisitor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    iterator pIter = begin();
    iterator pEnd = end();
    for (; pIter != pEnd; ++pIter) {
        eResult = functor(*pIter);
        if (eResult == BSContainer::Stop) {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_140f166f0

// @f4 0x140f16790
// ProcessLists::ForEachGlobalEffect<<lambda_3d53259c0836ce1aa8a52aa3e8d4ae98> >   processlists.h:504
namespace f4m_140f167a0 {
// The guarded body of the owner, immediately before its spin lock.
// src: reasoned name
struct LockedOwner {
    unsigned char unknown000[0xf8];
    unsigned char body[0x18];  // 0xf8
    BSSpinLock lock;           // 0x110
};

// Takes the lock.  src: traced callee
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
// Reloads the body from the new argument.  src: traced callee
extern "C" void BSTArray_ForEach_3(void* body, void* argument);

// Releases the lock, handing the owning-thread field to the last holder.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedLock()
    {
        if (m_pLock)
            Unlock(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// Reloads the owner's body under its lock.  src: reasoned name
void ProcessLists_ForEachGlobalEffect(LockedOwner* self, void* argument)
{
    ScopedLock guard(&self->lock);
    BSTArray_ForEach_3(&self->body, argument);
}
}   // namespace f4m_140f167a0

// @f4 0x140f169f0
// TESObjectREFR::ForEachInteraction<<lambda_4ce17ca0045126f182223c5ee4a39615> >   tesobjectrefr.h:709
namespace f4m_140f16a00 {
struct Registry;
struct RegistryEntry;

struct RecordOwner
{
    void* dispatch;
    void* recordManager;
    uint64_t recordFlags;
    Registry* registry;
};

struct RegistryKey
{
    uint64_t value;
};

extern uint32_t ExtraInteraction_Lock;
extern long DAT_1458d065c;

RecordOwner* TESObjectREFR_GetInteractionExtra(uint32_t ownerId);
void BSSpinLock_Lock(uint32_t* ownerThread, int32_t spinCount);
void BSTArray_ForEach_9(Registry** registry, const RegistryKey* key);

void TESObjectREFR_ForEachInteraction(uint32_t ownerId, RegistryKey key)
{
    RecordOwner* owner = TESObjectREFR_GetInteractionExtra(ownerId);
    if (owner)
    {
        BSSpinLock_Lock(&ExtraInteraction_Lock, 0);
        BSTArray_ForEach_9(&owner->registry, &key);
        const long depth = DAT_1458d065c;
        const long remaining = depth - 1;
        if (remaining == 0)
        {
            ExtraInteraction_Lock = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&DAT_1458d065c, remaining, depth);
        }
        else
        {
            _InterlockedDecrement(&DAT_1458d065c);
        }
    }
}
}   // namespace f4m_140f16a00

// @f4 0x140f16a60
// ProcessLists::ForEachMagicTempEffect<`anonymous namespace'::FindTempEffectFunctor>   processlists.h:486
namespace f4m_140f16a70 {
struct RecursiveLock
{
    volatile long ownerThread;
    volatile long depth;
};

void BSSpinLock_Lock(RecursiveLock* lock, uint32_t spins);

struct Record;

struct RecordList
{
    Record* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

void BSTArray_ForEach(RecordList* list, const Record& record);

struct LockedRecords
{
    uint8_t recordState[0x118];
    RecordList records;
    RecursiveLock lock;
};

struct LockScope
{
    RecursiveLock* lock;

    void Enter(RecursiveLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            const long remaining = depth - 1;
            if (!remaining)
            {
                lock->ownerThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

void ProcessLists_ForEachMagicTempEffect_3(LockedRecords* owner, const Record& record)
{
    LockScope scope;
    scope.Enter(owner->lock);
    BSTArray_ForEach(&owner->records, record);
    scope.Leave();
}
}   // namespace f4m_140f16a70

// @f4 0x140f16c60
// LoadedReferenceMap::ForEachRef<<lambda_8375d86d92962eb67fd0128aaf07661b> >   bgsloadedreferencecollection.h:59
namespace f4m_140f16c70 {
struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct EntryVisitor;
struct EntryMap;

struct SynchronizedEntries
{
    ReadWriteLock lock;
    uint64_t version;

    EntryMap* Entries() { return reinterpret_cast<EntryMap*>(this + 1); }

    void LoadedReferenceMap_ForEachRef(EntryVisitor* visitor);
};

void BSTScatterTableBase_ForEachImpl(EntryMap* entries, EntryVisitor* const& visitor);

void SynchronizedEntries::LoadedReferenceMap_ForEachRef(EntryVisitor* visitor)
{
    ReadScope scope;
    scope.Enter(lock);
    EntryVisitor* callback = visitor;
    BSTScatterTableBase_ForEachImpl(Entries(), callback);
    scope.Leave();
}
}   // namespace f4m_140f16c70

// @f4 0x140f16ca0
// LoadedReferenceMap::ForEachRef<<lambda_918b3694d51d9d2e85cc022d2bb6f81d> >   bgsloadedreferencecollection.h:59
namespace f4m_140f16cb0 {
class LockedKeyCollection;
class KeyTable140f16cb0;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_2(KeyTable140f16cb0* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140f16cb0(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable140f16cb0* table = reinterpret_cast<KeyTable140f16cb0*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_2(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace f4m_140f16cb0

// @f4 0x140f16ce0
// TESObjectCELL::ForEachReference<`anonymous namespace'::ChangeProcessLevelFunctor>   tesobjectcell.h:798
namespace f4m_140f16cf0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int ChangeProcessLevelFunctor_op_call(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int TESObjectCELL_ForEachReference(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = ChangeProcessLevelFunctor_op_call(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f16cf0

// @f4 0x140f16d80
// TESObjectCELL::ForEachReference<`anonymous namespace'::ProcessActorsAnimationPoseFunctor>   tesobjectcell.h:798
namespace f4m_140f16d90 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int ProcessActorsAnimationPoseFunctor_op_call(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int TESObjectCELL_ForEachReference_2(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = ProcessActorsAnimationPoseFunctor_op_call(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f16d90

// @f4 0x140f16e20
// ProcessLists::GetActorsWithinRangeOfPoint<`anonymous namespace'::GetActorsAsREFRsbyPtrFunctorFilter<BSScrapArrayAllocator> >   processlists.cpp:6143
namespace f4m_140f16e30 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long references;
  void release() throw() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};
struct TESForm {
  virtual ~TESForm();
  char formData[0x18];
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
  char referenceState[0x90];
  NiPoint3A angle, position;
};
struct Actor : TESObjectREFR {};
struct ActorPtr {
  Actor *ptr;
  ActorPtr(Actor *actor) : ptr(actor) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~ActorPtr() throw() {
    if (ptr)
      ptr->release();
  }

private:
  ActorPtr(const ActorPtr &);
  ActorPtr &operator=(const ActorPtr &);
};
struct ActorHandle {
  unsigned value;
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle &, Actor *&) throw();
extern Actor *pPlayer_f;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  const ActorHandle *begin() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data);
  }
  const ActorHandle *end() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data) + size;
  }
};
struct ProcessLists {
  char processTimersAndFlags[0x40];
  ActorHandles highActors;
};
struct ActorPredicate {
  virtual ~ActorPredicate();
  virtual bool accepts(Actor *) const throw();
};
struct CollectedActors;
struct RetainedActor {
  Actor *ptr;
};
// The collection consumes the retained argument on both success and failure.
extern unsigned int BSTArray_Add_7(CollectedActors *,
                                  RetainedActor *actor) throw();
struct ActorSearch {
  CollectedActors *output;
  const ActorPredicate *predicate;
  void consider(Actor *const &actor) const throw() {
    Actor *tested = actor;
    if (predicate->accepts(tested)) {
      RetainedActor owned;
      if (tested)
        _InterlockedIncrement(&tested->references);
      owned.ptr = actor;
      BSTArray_Add_7(output, &owned);
    }
  }
};
void ProcessLists_GetActorsWithinRangeOfPoint_3(ProcessLists &lists, const NiPoint3 &center, float radius,
                   ActorSearch &search) {
  for (ActorHandle handle : lists.highActors) {
    Actor *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, resolved);
    Actor *current = resolved;
    if (current) {
      float distance = (current->position - NiPoint3A(center)).lengthSquared();
      if (!(distance >= radius * radius) &&
          search.predicate->accepts(current)) {
        _InterlockedIncrement(&current->references);
        RetainedActor selected;
        current = resolved;
        selected.ptr = current;
        BSTArray_Add_7(search.output, &selected);
      }
      current->release();
    }
  }
  Actor *player = pPlayer_f;
  float distance = (player->position - NiPoint3A(center)).lengthSquared();
  if (!(distance >= radius * radius)) {
    ActorPtr selected(player);
    search.consider(selected.ptr);
  }
}
}   // namespace f4m_140f16e30

// @f4 0x140f17040
// ProcessLists::GetActorsWithinRangeOfPoint<`anonymous namespace'::GetActorsbyPtrFunctor<BSScrapArrayAllocator> >   processlists.cpp:6143
namespace f4m_140f17050 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long references;
  void release() throw() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};
struct TESForm {
  virtual ~TESForm();
  char formData[0x18];
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
  char referenceState[0x90];
  NiPoint3A angle, position;
};
struct Actor : TESObjectREFR {};
struct ActorPtr {
  Actor *ptr;
  ActorPtr(Actor *actor) : ptr(actor) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~ActorPtr() throw() {
    if (ptr)
      ptr->release();
  }

private:
  ActorPtr(const ActorPtr &);
  ActorPtr &operator=(const ActorPtr &);
};
struct ActorHandle {
  unsigned value;
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle &, Actor *&) throw();
extern Actor *pPlayer_f;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  const ActorHandle *begin() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data);
  }
  const ActorHandle *end() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data) + size;
  }
};

extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];
struct BSScrapArrayAllocator {
  void* scrapHeap;
  ActorPtr* data;
  unsigned capacity;
};
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase*, void*, unsigned, unsigned) throw();
struct ScrapFunctor {
  const void* const* vtable;
  BSScrapArrayAllocator* allocator;
};
template<class Allocator>
struct CollectedActors : Allocator {
  BSTArrayBase arrayBase;
  ActorPtr* appendSlot() {
    ScrapFunctor functor = { DAT_142c49db8, this };
    unsigned index = BSTArrayBase_AddUninitialized(&arrayBase, &functor, this->capacity, sizeof(ActorPtr));
    functor.vtable = DAT_142c496c8;
    return index == unsigned(-1) ? 0 : &this->data[index];
  }
};
namespace {
template<class Allocator>
struct GetActorsbyPtrFunctor {
  CollectedActors<Allocator>& output;
};
}
struct ProcessLists {
  char processTimersAndFlags[0x40];
  ActorHandles highActors;
  template<class Visitor> void GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius, Visitor& aVisitor) const;
};
template<>
// src: PC_PDB_2019 0x140f17050
void ProcessLists::GetActorsWithinRangeOfPoint(const NiPoint3& arCenter, float afRadius,
                      GetActorsbyPtrFunctor<BSScrapArrayAllocator>& aVisitor) const {
  for (ActorHandle hactor : highActors) {
    Actor* spotherActor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(hactor, spotherActor);
    Actor* current = spotherActor;
    if (current) {
      const NiPoint3A delta = current->position - NiPoint3A(arCenter);
      const float xSquared = delta.x * delta.x;
      float distance = xSquared + delta.y * delta.y + delta.z * delta.z;
      if (!(distance >= afRadius * afRadius)) {
        ActorPtr* slot = aVisitor.output.appendSlot();
        if (slot) {
          new (slot) ActorPtr(current);
          current = spotherActor;
          slot->ptr = current;
        }
      }
      current->release();
    }
  }
  Actor* player = pPlayer_f;
  float distance = (player->position - NiPoint3A(arCenter)).lengthSquared();
  if (!(distance >= afRadius * afRadius)) {
    ActorPtr selected(player);
    ActorPtr* slot = aVisitor.output.appendSlot();
    if (slot) {
      new (slot) ActorPtr(selected.ptr);
      slot->ptr = selected.ptr;
    }
  }
}
}   // namespace f4m_140f17050

// @f4 0x140f17810
// IsInArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >,ArrayEqualFunctor<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >,BSPoin   bstarrayalg.h:305
namespace f4m_140f17820 {
// A flat table of pointers with its element count at +0x18.  src: reasoned name
struct PointerTable {
    uint8_t pad00[0x08];   // +0x00
    void** items;          // +0x08
    uint8_t pad10[0x08];   // +0x10
    uint32_t count;        // +0x18
};

// Reports whether the table holds an entry equal to *key.  src: reasoned name
bool PointerTable_Contains(PointerTable* self, void** key)
{
    uint32_t count = self->count;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (self->items[i] == *key)
            index = i;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140f17820

// @f4 0x140f17870
// IsInArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >,BSScrapArrayAllocator,BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> > >   bstarrayalg.h:310
namespace f4m_140f17880 {
// Fixed-size pointer table with an inline element count.
struct SearchTable {
    void* unk00;
    const void** entries;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
};

// Returns whether the table holds the given value.
bool SearchTableContains(const SearchTable* table, const void* value)  // src: reasoned name
{
    int found = -1;
    uint32_t i;
    for (i = 0; i < table->count && found == -1; ++i) {
        if (table->entries[i] == *reinterpret_cast<const void* const*>(value)) {
            found = static_cast<int>(i);
        }
    }
    return found != -1;
}
}   // namespace f4m_140f17880

// @f4 0x140f178d0
// QuickSort<BSTTuple<Actor *,float>,<lambda_0877561ce3a6d6097482195f7bde4627>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_140f178e0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140f178e0

// @f4 0x140f17950
// BSVisit::TraverseScenegraphNPCollision<<lambda_bd804c1ca710f6a96648a58e539dfe2a> >   bsnodevisitation.h:241
namespace f4m_140f17960 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_bd804c1c_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_bd804c1c_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140f17960

// @f4 0x140f17a60
// BSScrapArray<BSTTuple<Actor *,float> >::BSScrapArray<BSTTuple<Actor *,float> >   bsscraparray.inl:35
namespace f4m_140f17a70 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<Actor*,float>>: a BSTArray<BSTTuple<Actor*,float>, BSScrapArrayAllocator>.
class BSTTupleActorFloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorFloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorFloatScrapArray* BSTTupleActorFloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<Actor*,float>) */);
    return this;
}
}   // namespace f4m_140f17a70

// @f4 0x140f17ad0
// BSScrapArray<BSTTuple<Actor *,bhkNPCollisionObject *> >::BSScrapArray<BSTTuple<Actor *,bhkNPCollisionObject *> >   bsscraparray.inl:35
namespace f4m_140f17ae0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<Actor*,bhkNPCollisionObject*>>: a BSTArray<BSTTuple<Actor*,bhkNPCollisionObject*>, BSScrapArrayAllocator>.
class BSTTupleActorBhkNPCollisionObjectScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorBhkNPCollisionObjectScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorBhkNPCollisionObjectScrapArray* BSTTupleActorBhkNPCollisionObjectScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<Actor*,bhkNPCollisionObject*>) */);
    return this;
}
}   // namespace f4m_140f17ae0

// @f4 0x140f17bc0
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140f17bd0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<Actor*,float>, BSScrapArrayAllocator>
class BSTTupleActorFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorFloatScrapBSTArray* BSTTupleActorFloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<Actor*,float>) */);
    return this;
}
}   // namespace f4m_140f17bd0

// @f4 0x140f17c30
// BSTArray<BSTTuple<Actor *,bhkNPCollisionObject *>,BSScrapArrayAllocator>::BSTArray<BSTTuple<Actor *,bhkNPCollisionObject *>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140f17c40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<Actor*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
class BSTTupleActorBhkNPCollisionObjectScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleActorBhkNPCollisionObjectScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleActorBhkNPCollisionObjectScrapBSTArray* BSTTupleActorBhkNPCollisionObjectScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<Actor*,bhkNPCollisionObject*>) */);
    return this;
}
}   // namespace f4m_140f17c40

// @f4 0x140f17ca0
// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>::BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140f17cb0 {
// One element of the array: two words.  src: reasoned name
struct ArrayEntry
{
    void* key;
    void* value;
};

// BSTArray<ArrayEntry, BSTArrayHeapAllocator>
struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for capacity elements.
EntryArray* BSTArray_ctor(EntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(ArrayEntry));
    return array;
}
}   // namespace f4m_140f17cb0

// @f4 0x140f17d00
// BSTArray<ProcessListJobs::MFJobData,BSTArrayHeapAllocator>::BSTArray<ProcessListJobs::MFJobData,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140f17d10 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_140f17d10(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_140f17d10

// @f4 0x140f17d60
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f17d70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f17d70

// @f4 0x140f17d80
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f17d90 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f17d90

// @f4 0x140f17e60
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScra   bstobjectarena.h:145
namespace f4m_140f17e70 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140f17e70

// @f4 0x140f18060
// BSTLocklessQueue::ObjMultiProdCons<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,1024,0>::ObjMultiProdCons<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,1024,0>
namespace f4m_140f18070 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140f18070

// @f4 0x140f18250
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,2048,0>::PtrMultiProdCons<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,2048,0>   bstlocklessqueue.h:193
namespace f4m_140f18260 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}
}   // namespace f4m_140f18260

// @f4 0x140f182a0
// `anonymous namespace'::ChangeProcessLevelFunctor::ChangeProcessLevelFunctor   processlists.cpp:2540
namespace f4m_140f182b0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	unsigned char u20;
	unsigned char u21;
	unsigned char u22;
};

void BSTArrayBase_ctor(void*);

Object* ChangeProcessLevelFunctor_ctor(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	BSTArrayBase_ctor(&apThis->k18);
	apThis->u21 = (unsigned char)((unsigned char)auiArg2);
	apThis->u20 = 0;
	apThis->u22 = (unsigned char)((unsigned char)auiArg1);
	return apThis;
}
}   // namespace f4m_140f182b0

// @f4 0x140f183f0
// LowListIndex::LowListIndex   processlists.cpp:696
namespace f4m_140f18400 {
// BSPrecisionTimer::fFrequencyMS  // src: PDB 1.10.155
extern float BSPrecisionTimer_fFrequencyMS;

// LowListIndex static state  // src: PDB 1.10.155
extern float LowListIndex_Hour;         // Hour
extern float LowListIndex_Delta;         // Delta
extern unsigned char LowListIndex_bSleeping; // bSleeping
extern unsigned char LowListIndex_bTimeout; // bTimeout
extern long LowListIndex_Active;          // Active
extern unsigned __int64 LowListIndex_Timer; // Timer.iStartTime
extern unsigned __int64 DAT_145ac92f8; // Timer.iTargetTime
extern unsigned DAT_145ac9300;      // Timer.uiUpdateCount
extern unsigned char DAT_145ac9304; // Timer.bStopped
extern unsigned LowListIndex_Wrapper;      // Wrapper.Index.Value
extern unsigned DAT_145ac930c;      // Wrapper.Start
extern unsigned DAT_145ac9310;      // Wrapper.Count
extern unsigned __int64 LowListIndex_StartEvent; // StartEvent.hEvent

// BSPrecisionTimer::GetTimer  // src: PDB 1.10.155
unsigned __int64 BSPrecisionTimer_GetTimer(void);

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

// LowListIndex::LowListIndex  // src: PDB 1.10.155
char* LowListIndex_ctor(char* thisPtr, float aTimeout, float aHour, bool aSleeping, float aDelta, unsigned int aCount)
{
    DAT_145ac9300 = 0;
    DAT_145ac9304 = 0;
    LowListIndex_Timer = BSPrecisionTimer_GetTimer();
    DAT_145ac92f8 = (__int64)(float)(BSPrecisionTimer_fFrequencyMS * aTimeout);
    _InterlockedIncrement(&LowListIndex_Active);

    unsigned int start = DAT_145ac930c;
    LowListIndex_Hour = aHour;
    LowListIndex_Delta = aDelta;
    if (DAT_145ac930c >= aCount)
        start = 0;
    DAT_145ac9310 = aCount;
    LowListIndex_Wrapper = 0;
    LowListIndex_bSleeping = aSleeping;
    LowListIndex_bTimeout = 0;
    DAT_145ac930c = start;
    SetEvent((void*)LowListIndex_StartEvent);
    return thisPtr;
}
}   // namespace f4m_140f18400

// @f4 0x140f184c0
// LowListIndex::LowListIndex   processlists.cpp:682
namespace f4m_140f184d0 {
extern long LowListIndex_Active;
extern HANDLE LowListIndex_StartEvent;

void* LowListIndex_ctor_2(void* object)
{
    InterlockedIncrement(&LowListIndex_Active);
    WaitForSingleObjectEx(LowListIndex_StartEvent, 0xffffffff, FALSE);
    return object;
}
}   // namespace f4m_140f184d0

// @f4 0x140f18630
// BSScrapArray<BSTTuple<Actor *,float> >::~BSScrapArray<BSTTuple<Actor *,float> >
namespace f4m_140f18640 {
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

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140f18640

// @f4 0x140f18660
// BSScrapArray<BSTTuple<Actor *,bhkNPCollisionObject *> >::~BSScrapArray<BSTTuple<Actor *,bhkNPCollisionObject *> >
namespace f4m_140f18670 {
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

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140f18670

// @f4 0x140f18690
// BSSimpleList<Actor *>::~BSSimpleList<Actor *>   bssimplelist.inl:40
namespace f4m_140f186a0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor_4(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor_4(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140f186a0

// @f4 0x140f18730
// BSSimpleList<MuzzleFlash *>::~BSSimpleList<MuzzleFlash *>   bssimplelist.inl:40
namespace f4m_140f18740 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor_3(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor_3(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140f18740

// @f4 0x140f187d0
// BSSimpleList<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::~BSSimpleList<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bssimplelist.inl:40
namespace f4m_140f187e0 {
// Memory manager state used by the block deallocator.
extern unsigned char DAT_1438cc980[];  // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;     // allocator initialization fence

void MemoryManager_UpdateInitState(void* apManager, unsigned int* apInitFence);
void MemoryManager_Deallocate(void* apManager, void* apBlock, bool abFree);

// BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> stored in each node.  // src: PDB 1.10.155
struct BSSimpleListItem  // src: PDB 1.10.155
{
    unsigned int iBits;
};

// Singly linked list node holding one pointer handle.  // src: PDB 1.10.155
struct BSSimpleList  // src: PDB 1.10.155
{
    BSSimpleListItem m_item;
    BSSimpleList* m_pkNext;
};

// Destroys the chain hanging off the head node and clears the head's item.
void BSSimpleList_dtor_2(BSSimpleList* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = nullptr;

        BSSimpleList* pNode = apList->m_pkNext;
        if (pNode)
        {
            BSSimpleList_dtor_2(pNode);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pNode, false);
        }

        apList->m_pkNext = pNext;
    }

    apList->m_item.iBits = 0;
}
}   // namespace f4m_140f187e0

// @f4 0x140f18870
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140f18880 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140f18880

// @f4 0x140f188a0
// BSTArray<BSTTuple<Actor *,bhkNPCollisionObject *>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<Actor *,bhkNPCollisionObject *>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140f188b0 {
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
}   // namespace f4m_140f188b0

// @f4 0x140f188d0
// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>::~BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f188e0 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct Reference_140f188e0
{
    uint8_t           unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

struct Item_140f188e0
{
    Reference_140f188e0* reference; // 0x00
    uint64_t             unk08;
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

struct Array_140f188e0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor_3();
};

// Destructor: releases every item's reference and frees the storage.
void Array_140f188e0::BSTArray_dtor_3()
{
    if (data)
    {
        Item_140f188e0* item = static_cast<Item_140f188e0*>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (item->reference)
                {
                    BSHandleRefObject* counted = &item->reference->handleRef;
                    if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
                    {
                        counted->DeleteThis();
                    }
                }
                ++item;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140f188e0

// @f4 0x140f18950
// BSTArray<ProcessListJobs::MFJobData,BSTArrayHeapAllocator>::~BSTArray<ProcessListJobs::MFJobData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f18960 {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ProcessListJobs_MFJobDataArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140f18960

// @f4 0x140f18990
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f189a0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_5(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace f4m_140f189a0

// @f4 0x140f189d0
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f189e0 {
struct Counted_140f189e0
{
    virtual ~Counted_140f189e0();

    volatile long refCount; // 0x08
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// An array of counted pointers.
struct Array_140f189e0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor_6();
};

// Destructor: releases every element and frees the storage.
void Array_140f189e0::BSTArray_dtor_6()
{
    if (data)
    {
        Counted_140f189e0** element = static_cast<Counted_140f189e0**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
            Counted_140f189e0* object = *element;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
            {
                delete object;
            }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140f189e0

// @f4 0x140f18ad0
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScr   bstobjectarena.h:149
namespace f4m_140f18ae0 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140f18ae0

// @f4 0x140f18c60
// `anonymous namespace'::ChangeProcessLevelFunctor::~ChangeProcessLevelFunctor
namespace f4m_140f18c70 {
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

    void ChangeProcessLevelFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::ChangeProcessLevelFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140f18c70

// @f4 0x140f18ce0
// `anonymous namespace'::PackageLocationsAwaitingPaths::~PackageLocationsAwaitingPaths
namespace f4m_140f18cf0 {
struct StringEntry140f18cf0 {
    volatile long refCount;
};

struct RefCounted140f18cf0 {
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

struct Holder140f18cf0 {
    void* unk00;
    RefCounted140f18cf0* object;
    StringEntry140f18cf0* entry;
};

void BSActorPathingMessageQueue_scalar_deleting_destructor(StringEntry140f18cf0* entry, uint32_t flags);

// Drops the holder's references to its string entry and its object.
void PackageLocationsAwaitingPaths_dtor(Holder140f18cf0* holder)
{
    StringEntry140f18cf0* entry = holder->entry;
    if (entry && _InterlockedDecrement(&entry->refCount) == 0)
        BSActorPathingMessageQueue_scalar_deleting_destructor(entry, 1);
    RefCounted140f18cf0* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
}
}   // namespace f4m_140f18cf0

// @f4 0x140f18d70
// BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>::operator=   bsautolock.h:118
namespace f4m_140f18d80 {
// Holds a locked BSSpinLock pointer; assigning a different lock locks the new one and releases the old one.
struct LockRef_140f18d80
{
    LockRef_140f18d80* BSAutoLock_op_assign(BSSpinLock* newLock);

    BSSpinLock* lock;
};

LockRef_140f18d80* LockRef_140f18d80::BSAutoLock_op_assign(BSSpinLock* newLock)
{
    if (newLock != lock)
    {
        newLock->Lock();
        if (lock)
            lock->Unlock();
        lock = newLock;
    }
    return this;
}
}   // namespace f4m_140f18d80

// @f4 0x140f19080
// `anonymous namespace'::GetActorsAsREFRsbyPtrFunctorFilter<BSScrapArrayAllocator>::operator()   processlists.cpp:6265
namespace f4m_140f19090 {
class DispatchInterface140f19090_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t BSTArray_Add_7(uint64_t, uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint64_t GetActorsAsREFRsbyPtrFunctorFilter_op_call(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult261 = reinterpret_cast<DispatchInterface140f19090_1a*>(value131)->Invoke(value231);
    if (static_cast<uint8_t>(callResult261) == 0) {
        return callResult261;
    } else {
        const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value331 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value331)->value);
        }
        const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1);
        outputValue1 = value331;
        const uint64_t callResult581 = BSTArray_Add_7(value451, reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult581;
    }
}
}   // namespace f4m_140f19090

// @f4 0x140f190e0
// `anonymous namespace'::GetActorsbyPtrFunctorFilter<BSScrapArrayAllocator>::operator()   processlists.cpp:6245
namespace f4m_140f190f0 {
extern "C" void BSTArray_Add_9(void* self, void* arg);

struct Obj_140f190f0 {
    void* unk00;
    void* unk08;
};

struct Vtbl_140f190f0 {
    void* unk00;
    bool (*fn08)(void* self, void* arg);
};

extern "C" void GetActorsbyPtrFunctorFilter_op_call(Obj_140f190f0* self, void* arg)
{
    void* inner = self->unk08;
    Vtbl_140f190f0* vtbl = *reinterpret_cast<Vtbl_140f190f0**>(inner);
    void* a = *reinterpret_cast<void**>(arg);
    if (vtbl->fn08(inner, a)) {
        BSTArray_Add_9(self->unk00, arg);
    }
}
}   // namespace f4m_140f190f0

// @f4 0x140f19120
// `anonymous namespace'::ChangeProcessLevelFunctor::operator()   processlists.cpp:2543
namespace f4m_140f19130 {
// src: PC_PDB_2019 0x140f19130

namespace
{
struct TopicRefCounted { void** vtable; long refCount; };
struct Topic {
    void* vtable;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t marker;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    TopicRefCounted ref;
    uint64_t pad[0x5a];
    void* unk300;
};
struct Context { uint64_t unk00, unk08, unk10, unk18; uint8_t flag20, flag21, flag22; };
struct CheckResult { uint8_t unk00; };
struct QueryResult { uint8_t unk00; };
struct FoundRef { Topic* topic; };
struct Sink;

extern Topic* pPlayer_f;
extern Topic* TESObjectREFR_pPlayerRefr;
extern Sink* DAT_1458cee98;

void Actor_SetLastSeenTime(Topic*, unsigned int);
bool Actor_ChangeProcessLevel(Topic*, CheckResult*, bool, uint32_t);
void Actor_MovetoLow(Topic*, int);
int Actor_GetCurrentProcessType(Topic*);
void* Actor_GetActorHandle(Topic*, QueryResult*);
void ProcessLists_RemoveReference(Sink*, void*, int);
void Actor_DeleteCurrentProcess(Topic*);
void BSTArray_Add_6(Context*, FoundRef*);
}

int ChangeProcessLevelFunctor_op_call(Context* context, Topic** handle)
{
    int result = 1;
    CheckResult checkResult;
    QueryResult queryResult;
    FoundRef foundRef;

    Topic* candidate = *handle;
    if (candidate != 0)
    {
        Topic* found = candidate->marker == 0x41 ? candidate : 0;
        if (found != 0)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&found->ref.refCount));
            if (context->flag21)
                Actor_SetLastSeenTime(found, 0xffffffffu);

            if (context->flag22)
            {
                uint32_t flags = found->flags;
                uint8_t bits = (uint8_t)(flags >> 5);
                if ((bits & result) != 0 || ((uint8_t)(flags >> 11) & result) != 0)
                {
                    if (found->unk300 != 0)
                    {
                        Actor_MovetoLow(found, 0);
                        Sink* sink = DAT_1458cee98;
                        int code = Actor_GetCurrentProcessType(found);
                        void* data = Actor_GetActorHandle(found, &queryResult);
                        ProcessLists_RemoveReference(sink, data, code);
                        Actor_DeleteCurrentProcess(found);
                    }
                }
                else
                {
                    if (found != pPlayer_f && found->unk300 != 0)
                    {
                        if (!Actor_ChangeProcessLevel(found, &checkResult, result != 0, 0))
                        {
                            result = 0;
                            context->flag20 = true;
                        }
                    }
                }
            }
            else
            {
                if (found != TESObjectREFR_pPlayerRefr)
                {
                    _InterlockedIncrement(reinterpret_cast<long*>(&found->ref.refCount));
                    foundRef.topic = found;
                    BSTArray_Add_6(context, &foundRef);
                }
            }

            TopicRefCounted* ref = &found->ref;
            uint32_t previous = _InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1) - 1;
            if ((previous & 0x3ff) == 0)
                ((void (*)(TopicRefCounted*))ref->vtable[1])(ref);
        }
    }
    return result;
}
}   // namespace f4m_140f19130

// @f4 0x140f19270
// `anonymous namespace'::CountSavedTempEffectsVisitor::operator()   processlists.cpp:5021
namespace f4m_140f19280 {
struct Arg1;
class Type1_0;
struct Object;

struct Arg1
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual unsigned char V45();
};

struct Object
{
	unsigned int u0;
};



unsigned int CountSavedTempEffectsVisitor_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = apArg1->p0->V45();
	if ((unsigned char)r0)
	{
	++apThis->u0;
	}
	return 1;
}
}   // namespace f4m_140f19280

// @f4 0x140f192a0
// `anonymous namespace'::DetachTempEffectFunctor::operator()   processlists.cpp:434
namespace f4m_140f192b0 {
extern "C" void TaskQueueInterface_QueueDetachTempEffect(void* self);
extern "C" void* TaskQueueInterface_pInstance;

struct Vtbl_140f192b0 {
    uint8_t unk00[0x150];
    void* (__fastcall* fn150)(void* self);
};

struct Obj_140f192b0 {
    Vtbl_140f192b0* vtable;
};

extern "C" int DetachTempEffectFunctor_op_call(uint8_t* self, Obj_140f192b0* obj)
{
    if (obj != nullptr) {
        if (*self != 0) {
            obj->vtable->fn150(obj);
            return 1;
        }
        TaskQueueInterface_QueueDetachTempEffect(TaskQueueInterface_pInstance);
    }
    return 1;
}
}   // namespace f4m_140f192b0

// @f4 0x140f192e0
// `anonymous namespace'::FindTempEffectFunctor::operator()   processlists.cpp:363
namespace f4m_140f192f0 {
typedef uint64_t (*MemberCallback140f192f0_28)(uint64_t);

uint64_t FindTempEffectFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint32_t value211 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
        if (!(value231 != value211)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        } else {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t callResult401 = (*reinterpret_cast<const MemberCallback140f192f0_28*>(value341 + 0x178))(arg2);
            if (!(static_cast<uint32_t>(callResult401) != 9)) {
                const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
                const uint32_t value541 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
                if (!(value541 != value511)) {
                    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg2 + 0xb8);
                    if (!(value631 != value591)) {
                        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
                    }
                }
            }
        }
    }
    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return static_cast<uint8_t>(value831 == static_cast<uint64_t>(0));
}
}   // namespace f4m_140f192f0

// @f4 0x140f19340
// `anonymous namespace'::FinishLoadTempEffectVisitor::operator()   processlists.cpp:5072
namespace f4m_140f19350 {
struct Cls_140f19350_rdi {
    void* ptr;
};

struct Cls_140f19350_rbx {
    void* ptr;
};

extern "C" int FinishLoadTempEffectVisitor_op_call(Cls_140f19350_rdi* a, Cls_140f19350_rbx* b)
{
    void* obj = b->ptr;
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef bool (*Fn168)(void*);
    bool result = reinterpret_cast<Fn168>(vtbl[0x168 / 8])(obj);
    if (result) {
        void* obj2 = b->ptr;
        void* arg = a->ptr;
        void** vtbl2 = *reinterpret_cast<void***>(obj2);
        typedef void (*Fn190)(void*, void*);
        reinterpret_cast<Fn190>(vtbl2[0x190 / 8])(obj2, arg);
    }
    return 1;
}
}   // namespace f4m_140f19350

// @f4 0x140f193d0
// `anonymous namespace'::MovementControllerAIAdapter::operator()   processlists.cpp:6432
namespace f4m_140f193e0 {
// MovementControllerAIAdapter_op_call: calls virtual function 1 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner_140f193e0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object_140f193e0 {
    uint64_t unk00;  // 00
    Inner_140f193e0* inner;  // 08

    void MovementControllerAIAdapter_op_call();
};

void Object_140f193e0::MovementControllerAIAdapter_op_call()
{
    inner->Unk01();
}
}   // namespace f4m_140f193e0

// @f4 0x140f193e0
// `anonymous namespace'::PopMatchingEffectsFunctor::operator()   processlists.cpp:264
namespace f4m_140f193f0 {
struct Cls_140f193f0 {
    void* vtable;
};

extern "C" int PopMatchingEffectsFunctor_op_call(Cls_140f193f0* self, Cls_140f193f0* other)
{
    if (other != nullptr) {
        typedef bool (*Fn1a8)(void*);
        if (reinterpret_cast<Fn1a8>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other->vtable) + 0x1a8))(other)) {
            typedef bool (*Fn1b0)(void*, void*);
            if (reinterpret_cast<Fn1b0>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other->vtable) + 0x1b0))(other, self->vtable)) {
                typedef void (*Fn1c0)(void*);
                reinterpret_cast<Fn1c0>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other->vtable) + 0x1c0))(other);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f193f0

// @f4 0x140f19530
// `anonymous namespace'::PushMatchingEffectsFunctor::operator()   processlists.cpp:242
namespace f4m_140f19540 {
typedef uint64_t (*MemberCallback140f19540_1b)(uint64_t);
typedef uint64_t (*MemberCallback140f19540_2e)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback140f19540_3e)(uint64_t);

uint32_t PushMatchingEffectsFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult271 = (*reinterpret_cast<const MemberCallback140f19540_1b*>(value211 + 0x1a8))(arg2);
        if (!(static_cast<uint8_t>(callResult271) == 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t callResult461 = (*reinterpret_cast<const MemberCallback140f19540_2e*>(value371 + 0x1b0))(arg2, value401);
            if (!(static_cast<uint8_t>(callResult461) == 0)) {
                const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg2);
                (*reinterpret_cast<const MemberCallback140f19540_3e*>(value561 + 0x1b8))(arg2);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f19540

// @f4 0x140f195c0
// `anonymous namespace'::SaveTempEffectVisitor::operator()   processlists.cpp:5045
namespace f4m_140f195d0 {
typedef uint64_t (*MemberCallback140f195d0_16)(uint64_t);
typedef uint64_t (*MemberCallback140f195d0_26)(uint64_t);
uint64_t BGSSaveGameBuffer_SaveDataEndian(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
typedef uint64_t (*MemberCallback140f195d0_57)(uint64_t, uint64_t);

uint32_t SaveTempEffectVisitor_op_call(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value131);
    const uint64_t callResult221 = (*reinterpret_cast<const MemberCallback140f195d0_16*>(value191 + 0x168))(value131);
    if (!(static_cast<uint8_t>(callResult221) == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value321);
        const uint64_t callResult381 = (*reinterpret_cast<const MemberCallback140f195d0_26*>(value351 + 0x178))(value321);
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1);
        outputValue1 = static_cast<uint32_t>(callResult381);
        BGSSaveGameBuffer_SaveDataEndian(value441, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4, 0);
        const uint64_t value781 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value781);
        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1);
        (*reinterpret_cast<const MemberCallback140f195d0_57*>(value811 + 0x180))(value781, value841);
    }
    return 1;
}
}   // namespace f4m_140f195d0

// @f4 0x140f19630
// `anonymous namespace'::SuspendReferenceTempEffectFunctor::operator()   processlists.cpp:410
namespace f4m_140f19640 {
struct Obj_140f19640
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46();
    virtual int GetType();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58();
    virtual void Action();
    char pad[0x38 - 8];
    int id;
};

struct Closure_140f19640
{
    int target;
};

int SuspendReferenceTempEffectFunctor_op_call(Closure_140f19640* c, Obj_140f19640* o)
{
    if (o && (o->GetType() == 9 || o->GetType() == 10) && o->id == c->target)
        o->Action();
    return 1;
}
}   // namespace f4m_140f19640

// @f4 0x140f197d0
// BSSimpleList<Actor *>::`scalar deleting destructor'
namespace f4m_140f197e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSimpleList_RemoveAll_2(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSimpleList_RemoveAll_2(apArg1, 0, 0);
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
}   // namespace f4m_140f197e0

// @f4 0x140f19830
// BSSimpleList<MuzzleFlash *>::`scalar deleting destructor'
namespace f4m_140f19840 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSimpleList_RemoveAll_3(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSSimpleList_RemoveAll_3(apArg1, 0, 0);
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
}   // namespace f4m_140f19840

// @f4 0x140f19890
// BSSimpleList<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::`scalar deleting destructor'
namespace f4m_140f198a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSimpleList_RemoveAll(void*, int, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSimpleList_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSSimpleList_RemoveAll(apArg1, 0, 0);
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
}   // namespace f4m_140f198a0

// @f4 0x140f198f0
// BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140f19900 {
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

void* BSTSmartPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f19900

// @f4 0x140f19960
// ProcessListJobs::ActorProcessData::`scalar deleting destructor'
namespace f4m_140f19970 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* ProcessListJobs_ActorProcessData_scalar_deleting_destructor(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140f19970

// @f4 0x140f199e0
// IMovementFormIDManager::`scalar deleting destructor'
namespace f4m_140f199f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d46848[];
extern char* DAT_145ad27f8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* IMovementFormIDManager_scalar_deleting_destructor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d46848;
    DAT_145ad27f8 = 0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_140f199f0

// @f4 0x140f19a40
// `anonymous namespace'::MovementControllerAIAdapter::`scalar deleting destructor'
namespace f4m_140f19a50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class IMovementControllerNPCFunctor
{
public:
    virtual ~IMovementControllerNPCFunctor() {}
    virtual void Invoke() = 0;
};

class MovementControllerAIAdapter : public IMovementControllerNPCFunctor
{
public:
    virtual ~MovementControllerAIAdapter() {}
    virtual void Invoke() {}
};

MovementControllerAIAdapter* MovementControllerAIAdapter_scalar_deleting_destructor(MovementControllerAIAdapter* adapter, unsigned int flags)
{
    adapter->IMovementControllerNPCFunctor::~IMovementControllerNPCFunctor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, adapter, false);
    }
    return adapter;
}
}   // namespace f4m_140f19a50

// @f4 0x140f19a90
// `anonymous namespace'::PackageLocationsAwaitingPaths::`scalar deleting destructor'
namespace f4m_140f19aa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSActorPathingMessageQueue_scalar_deleting_destructor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PackageLocationsAwaitingPaths_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m0) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_destructor(value, 1);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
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
}   // namespace f4m_140f19aa0

// @f4 0x140f19b20
// ProcessListMovementInterface::`scalar deleting destructor'
namespace f4m_140f19b30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class IMovementFormIDManager;
extern IMovementFormIDManager* DAT_145ad27f8;

class IMovementFormIDManager
{
public:
    virtual ~IMovementFormIDManager() throw()
    {
        DAT_145ad27f8 = 0;
    }

    IMovementFormIDManager* ProcessListMovementInterface_scalar_deleting_destructor(uint32_t flags);
};

IMovementFormIDManager* IMovementFormIDManager::ProcessListMovementInterface_scalar_deleting_destructor(uint32_t flags)
{
    this->IMovementFormIDManager::~IMovementFormIDManager();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140f19b30

// @f4 0x140f19b80
// ProcessLists::`scalar deleting destructor'
namespace f4m_140f19b90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ProcessLists;

void ProcessLists_dtor(ProcessLists* object);  // ProcessLists's destructor

// src: RTTI (slot 0 of ProcessLists's vtable, .?AVProcessLists@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ProcessLists* object, unsigned int flags)
{
    ProcessLists_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f19b90

// @f4 0x140f19bf0
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140f19c00 {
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
	unsigned int u8;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
};



unsigned int BSTArray_Add_10(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x10);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u8 = apArg1->u8;
	}
	return r0;
}
}   // namespace f4m_140f19c00

// @f4 0x140f19c50
// BSTArray<BSTTuple<Actor *,bhkNPCollisionObject *>,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140f19c60 {
// The same machine code as BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData,BSScrapArrayAllocator>::Add(`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData&&) (0x1403d7ac0); the declarations below are named after that copy's types.

// `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData {
    TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(const TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_11(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::BSTArray_Add_11(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData));
    new (&static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData*>(data)[index]) TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&&>(item));
    return index;
}
}   // namespace f4m_140f19c60

// @f4 0x140f19cb0
// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>::Add   bstarray.inl:616
namespace f4m_140f19cc0 {
class Actor;  // src: PDB 1.10.155

// NiPointer<Actor>: one raw pointer member; its default constructor clears it.
// src: PDB 1.10.155
struct NiPointer
{
    Actor* pObject;
};

// ProcessListJobs::ActorProcessData  src: PDB 1.10.155
struct ActorProcessData
{
    NiPointer spActor;
    float fDelta;
    bool bRunMovement;
};

// BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>: the heap block, then the element count.
// src: PDB 1.10.155
struct ActorProcessArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
uint32_t BSTArray_Add_12(ActorProcessArray* this_)
{
    uint32_t allocSize = this_->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&this_->allocator);
    uint32_t index = this_->base.AddUninitialized(functor, allocSize, sizeof(ActorProcessData));
    if (index != 0xFFFFFFFFu)
    {
        ActorProcessData* element = &((ActorProcessData*)this_->allocator.data)[index];
        if (element)
        {
            element->spActor.pObject = 0;
            element->fDelta = 0.0f;
            element->bRunMovement = false;
        }
    }
    return index;
}
}   // namespace f4m_140f19cc0

// @f4 0x140f19d10
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140f19d20 {
struct RefCountedA_140f19d20
{
    void* pad00;
    uint32_t refCount;      // 0x08
};

struct RefCountedB_140f19d20
{
    uint32_t refCount;      // 0x00
};

struct PtrA_140f19d20
{
    PtrA_140f19d20(const PtrA_140f19d20& other) : ptr(other.ptr)
    {
        if (other.ptr)
            _InterlockedIncrement((long*)&other.ptr->refCount);
    }
    RefCountedA_140f19d20* ptr;
};

struct PtrB_140f19d20
{
    PtrB_140f19d20(const PtrB_140f19d20& other) : ptr(other.ptr)
    {
        if (other.ptr)
            _InterlockedIncrement((long*)&other.ptr->refCount);
    }
    RefCountedB_140f19d20* ptr;
};

struct Element_140f19d20
{
    Element_140f19d20(const Element_140f19d20& other) : id(other.id), first(other.first), second(other.second) {}

    uint32_t id;                        // 0x00
    PtrA_140f19d20 first;               // 0x08
    PtrB_140f19d20 second;              // 0x10
};

struct Array_140f19d20 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t BSTArray_Add_13(Array_140f19d20* array, const Element_140f19d20* element)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Element_140f19d20));
    if (index != 0xffffffff)
        new ((Element_140f19d20*)array->data + index) Element_140f19d20(*element);
    return index;
}
}   // namespace f4m_140f19d20

// @f4 0x140f19da0
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140f19db0 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_8(CountedArray* array, Counted** value) {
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
}   // namespace f4m_140f19db0

// @f4 0x140f19e10
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140f19e20 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class BSTempEffect : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct BSTempEffectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSTempEffect>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTempEffectNiPtrArray::Add(const NiPointer<BSTempEffect>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSTempEffect>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSTempEffect>*>(data)[index]) NiPointer<BSTempEffect>(item);
    }
    return index;
}
}   // namespace f4m_140f19e20

// @f4 0x140f19e80
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_140f19e90 {
void* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add_2(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140f19e90

// @f4 0x140f19eb0
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,2048,0>::Add   bstlocklessqueue.h:218
namespace f4m_140f19ec0 {
struct LockFreeQueue_140f19ec0 {
    void* items[0x800];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140f19ec0::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7ff] = item;
    long tail = writeTail;
    if (items[tail & 0x7ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7ff]);
    }
}
}   // namespace f4m_140f19ec0

// @f4 0x140f19f80
// BSSimpleList<MuzzleFlash *>::AddHead   bssimplelist.inl:93
namespace f4m_140f19f90 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140f19f90

// @f4 0x140f1a020
// BSSimpleList<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::AddHead   bssimplelist.inl:93
namespace f4m_140f1a030 {
extern "C" uint64_t DAT_1438cc980;
extern "C" int DAT_1438cce00;

extern "C" void* MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

struct Node_140f1a030
{
    uint32_t value;                      
    uint32_t unk04;                      
    Node_140f1a030* next;                
};

struct SourceValue_140f1a030
{
    uint32_t value;                      
};

typedef Node_140f1a030* (*Callback_140f1a030)(uint32_t* value, void* arg);

void BSSimpleList_AddHead_2(Node_140f1a030* object, SourceValue_140f1a030* source, Callback_140f1a030 callback, void* arg)
{
    uint32_t initial = source->value;

    if (initial == 0)
        return;

    uint32_t currentValue = object->value;
    if (currentValue == 0)
    {
        object->value = source->value;
        return;
    }

    Node_140f1a030* node;
    if (callback != 0)
    {
        uint32_t local = currentValue;
        node = callback(&local, arg);
    }
    else
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        node = (Node_140f1a030*)MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, 0);
        if (node != 0)
        {
            node->value = object->value;
            (&node->next)[0] = 0;
        }
        else
            node = 0;
    }

    node->next = object->next;
    object->next = node;
    object->value = source->value;
}
}   // namespace f4m_140f1a030

// @f4 0x140f1a0c0
// BSSimpleList<Actor *>::AddTail   bssimplelist.inl:237
namespace f4m_140f1a0d0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140f1a0d0 {
    explicit ListNode140f1a0d0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140f1a0d0* next;  // 08

    void BSSimpleList_AddTail(void* const& value, ListNode140f1a0d0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140f1a0d0::BSSimpleList_AddTail(void* const& value, ListNode140f1a0d0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140f1a0d0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode140f1a0d0), 0, false);
        node->next = memory ? new (memory) ListNode140f1a0d0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140f1a0d0

// @f4 0x140f1a190
// BSSimpleList<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::AddTail   bssimplelist.inl:237
namespace f4m_140f1a1a0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// A handle to an actor (BSPointerHandle<Actor>).  src: PC_PDB_2019 (class name)
class ActorHandle {
public:
    ActorHandle() {}
    ActorHandle(const ActorHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

typedef BSSimpleList<ActorHandle> ActorHandleList;
typedef ActorHandleList* (*ActorHandleListCreateFunc)(ActorHandle aItem, void* apArg);

// A list node made here for a new tail item: BSSimpleList<BSPointerHandle<Actor>>'s layout with its item constructor.
struct ActorHandleNode {
    explicit ActorHandleNode(const ActorHandle& arItem) : m_item(arItem), m_pkNext(nullptr) {}

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    ActorHandle m_item;
    ActorHandleList* m_pkNext;
};

// BSSimpleList<BSPointerHandle<Actor>>::AddTail
// src: PC_PDB_2019 0x140f1a1a0
void BSSimpleList_AddTail_2(ActorHandleList* apList, const ActorHandle& arItem, ActorHandleListCreateFunc apCreate, void* apArg)
{
    if (!arItem) {
        return;
    }

    ActorHandleList* pTail = apList;
    while (pTail->m_pkNext) {
        pTail = pTail->m_pkNext;
    }

    if (pTail->m_item) {
        if (apCreate) {
            pTail->m_pkNext = apCreate(arItem, apArg);
        } else {
            pTail->m_pkNext = reinterpret_cast<ActorHandleList*>(new ActorHandleNode(arItem));
        }
    } else {
        pTail->m_item = arItem;
    }
}
}   // namespace f4m_140f1a1a0

// @f4 0x140f1a270
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f1a280 {
struct BSTTupleActorFloat;  // BSTTuple<Actor*,float>
class ScrapHeap;

// BSTArray<BSTTuple<Actor*,float>, BSScrapArrayAllocator>
struct BSTTupleActorFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleActorFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<Actor*,float>) */);
}
}   // namespace f4m_140f1a280

// @f4 0x140f1a2b0
// BSTArray<BSTTuple<Actor *,bhkNPCollisionObject *>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f1a2c0 {
struct BSTTupleActorBhkNPCollisionObject;  // BSTTuple<Actor*,bhkNPCollisionObject*>
class ScrapHeap;

// BSTArray<BSTTuple<Actor*,bhkNPCollisionObject*>, BSScrapArrayAllocator>
struct BSTTupleActorBhkNPCollisionObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleActorBhkNPCollisionObjectArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<Actor*,bhkNPCollisionObject*>) */);
}
}   // namespace f4m_140f1a2c0

// @f4 0x140f1a2f0
// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f1a300 {
struct ProcessListJobs_ActorProcessData;  // ProcessListJobs::ActorProcessData

// BSTArray<ProcessListJobs::ActorProcessData, BSTArrayHeapAllocator>
struct ProcessListJobs_ActorProcessDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ProcessListJobs_ActorProcessDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ProcessListJobs::ActorProcessData) */);
}
}   // namespace f4m_140f1a300

// @f4 0x140f1a330
// BSTArray<ProcessListJobs::MFJobData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f1a340 {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ProcessListJobs_MFJobDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ProcessListJobs::MFJobData) */);
}
}   // namespace f4m_140f1a340

// @f4 0x140f1a370
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f1a380 {
struct Anonymous_namespace_PackageLocationsAwaitingPaths;  // `anonymous_namespace'::PackageLocationsAwaitingPaths

// BSTArray<`anonymous_namespace'::PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>
struct Anonymous_namespace_PackageLocationsAwaitingPathsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_PackageLocationsAwaitingPathsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(`anonymous_namespace'::PackageLocationsAwaitingPaths) */);
}
}   // namespace f4m_140f1a380

// @f4 0x140f1a3b0
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f1a3c0 {
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140f1a3c0

// @f4 0x140f1a3f0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,2048,0>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,1024,0>::AllocAndPro   bstlocklessqueue.h:358
namespace f4m_140f1a400 {
struct Message
{
    uint32_t value;
};

struct __declspec(align(128)) QueueCursor
{
    uint32_t position;
};

struct MessageQueue
{
    Message* slots[2048];
    QueueCursor reservedRead;
    QueueCursor completedRead;
    QueueCursor publishedWrite;
    QueueCursor reservedWrite;
};

struct Dispatcher
{
    std::aligned_storage<0x1000, 128>::type dispatcherState;
    MessageQueue pendingMessages;
    MessageQueue freeMessages;
};

Message* BSTLocklessQueue_PtrMultiProdCons_Next(MessageQueue* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add(MessageQueue* queue, Message* message);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce(Dispatcher* dispatcher, const Message& message)
{
    Message* slot = BSTLocklessQueue_PtrMultiProdCons_Next(&dispatcher->freeMessages);
    if (!slot)
        return false;

    *slot = message;
    BSTLocklessQueue_PtrMultiProdCons_Add(&dispatcher->pendingMessages, slot);
    return true;
}
}   // namespace f4m_140f1a400

// @f4 0x140f1a450
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140f1a460 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140f1a460(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140f1a460

// @f4 0x140f1a4c0
// LowListIndex::CheckTime   processlists.cpp:769
namespace f4m_140f1a4d0 {
extern "C" uint64_t BSPrecisionTimer_GetTimer();
extern "C" uint64_t LowListIndex_Timer;
extern "C" uint64_t DAT_145ac92f8;
extern "C" uint8_t LowListIndex_bTimeout;

extern "C" uint8_t LowListIndex_CheckTime(uint8_t flag)
{
    if (flag) {
        int64_t delta = (int64_t)(BSPrecisionTimer_GetTimer() - LowListIndex_Timer);
        LowListIndex_bTimeout = (delta > (int64_t)DAT_145ac92f8) ? 1 : 0;
    }
    return LowListIndex_bTimeout;
}
}   // namespace f4m_140f1a4d0

// @f4 0x140f1a500
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f1a510 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140f1a510

// @f4 0x140f1a530
// BSTArray<BSTTuple<Actor *,bhkNPCollisionObject *>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f1a540 {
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
}   // namespace f4m_140f1a540

// @f4 0x140f1a560
// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f1a570 {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct HandleRefObject
{
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, HandleRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// A 16-byte entry: a counted pointer to a reference and an 8-byte value.
struct ReferenceEntry
{
	ReferencePtr object;
	uint64_t value;
};

// An array of 16-byte entries led by a counted pointer (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray_140f1a570
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void BSTArray_Clear_4(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray_140f1a570::BSTArray_Clear_4(bool a_freeMemory)
{
	ReferenceEntry* items = static_cast<ReferenceEntry*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferenceEntry();
		if (a_freeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace f4m_140f1a570

// @f4 0x140f1a5f0
// BSTArray<ProcessListJobs::MFJobData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f1a600 {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ProcessListJobs_MFJobDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f1a600

// @f4 0x140f1a620
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f1a630 {
// BSTArray_Clear_5: empties a heap array: when it has a buffer, destroys its elements (BSTArray_DestructItems over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void BSTArray_Clear_5(bool release);
    void BSTArray_DestructItems(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::BSTArray_Clear_5(bool release)
{
    if (allocator.data)
    {
        BSTArray_DestructItems(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140f1a630

// @f4 0x140f1a660
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f1a670 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_6(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140f1a670

// @f4 0x140f1a6e0
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140f1a6f0 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140f1a6f0

// @f4 0x140f1a830
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,2048,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140f1a840 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140f1a840 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140f1a840 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x800];  // 0
    Bucket_140f1a840 buckets[4];    // 4000
};

void Object_140f1a840::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140f1a840

// @f4 0x140f1a870
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140f1a880 {
struct Page_140f1a880 {
    uint32_t items[32];
    Page_140f1a880* next;
};

struct ChunkQueue_140f1a880 {
    uint64_t unk00;
    Page_140f1a880* head;
    Page_140f1a880** tailNext;
    Page_140f1a880* tail;
    Page_140f1a880* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_140f1a880(ChunkQueue_140f1a880* q, bool freePages)
{
    q->curItem += 1;
    Page_140f1a880* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page_140f1a880* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_140f1a880

// @f4 0x140f1a990
// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f1a9a0 {
class Iface_140f1a9a0 {
public:
    virtual void Unk00();
    virtual void Destroy();
    volatile long refs;     // 0x08
    void Release() { if ((_InterlockedExchangeAdd(&refs, -1) - 1 & 0x3ff) == 0) Destroy(); }
};

struct Holder_140f1a9a0 {
    char pad[0x20];
    Iface_140f1a9a0 iface;
};

struct Slot_140f1a9a0 {
    Holder_140f1a9a0* holder;
    void* extra;
    ~Slot_140f1a9a0() { if (holder) holder->iface.Release(); }
};

struct Arr_140f1a9a0 {
    Slot_140f1a9a0* data;
};

void BSTArray_DestructItems_2(Arr_140f1a9a0* arr, uint32_t index, uint32_t count) {
    Slot_140f1a9a0* it = arr->data + index;
    for (uint32_t i = 0; i < count; ++i, ++it)
        it->~Slot_140f1a9a0();
}
}   // namespace f4m_140f1a9a0

// @f4 0x140f1a9f0
// BSTArray<ProcessListJobs::MFJobData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f1aa00 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140f1aa00

// @f4 0x140f1ab00
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f1ab10 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140f1ab10
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_4(RefObjectPtrArray_140f1ab10* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140f1ab10

// @f4 0x140f1aba0
// ProcessListMovementInterface::ForEachMovementController   processlists.cpp:6121
namespace f4m_140f1abb0 {
// The movement controller global.  src: reasoned name
extern "C" void* DAT_1458cee98;

// The adapter's virtual table.  src: symbol map
extern "C" char DAT_142d46b10[];

// Applies the adapter to the controller.  src: reasoned name
extern "C" void ProcessLists_ForEachMovementController(void* aController, void* aAdapter);

// The AI adapter record.  src: reasoned name
struct Adapter
{
    void* m_pVtbl;  // 0x00
    void* m_pArg;   // 0x08
};

// Applies the movement controller adapter.
// src: reasoned name
void ProcessListMovementInterface_ForEachMovementController(void* a1, void* a2)
{
    Adapter adapter;
    adapter.m_pVtbl = DAT_142d46b10;
    adapter.m_pArg = a2;
    ProcessLists_ForEachMovementController(DAT_1458cee98, &adapter);
}
}   // namespace f4m_140f1abb0

// @f4 0x140f1abd0
// ProcessListMovementInterface::ForOneMovementController   processlists.cpp:6117
namespace f4m_140f1abe0 {
extern void* DAT_1458cee98;
void ProcessLists_ForOneMovementController(void*);

void ProcessListMovementInterface_ForOneMovementController()
{
    ProcessLists_ForOneMovementController(DAT_1458cee98);
}
}   // namespace f4m_140f1abe0

// @f4 0x140f1abe0
// Actor::ForceLastSeenTime   actor.h:1890
namespace f4m_140f1abf0 {
struct Obj {
    char m_pad[0x478];
    int m_value;
};

void Actor_ForceLastSeenTime(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140f1abf0

// @f4 0x140f1abf0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,2048,0>,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,1024,0>::FreeObject   bstlocklessqueue.h:352
namespace f4m_140f1ac00 {
struct Object;

struct Object
{
    uint8_t pad0[0x5200];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add(void*);

void BSTLocklessQueue_ObjQueueBase_FreeObject(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add(&apArg1->m8);
}
}   // namespace f4m_140f1ac00

// @f4 0x140f1ac00
// Crime::GetCrimeStamp   alarmpackage.h:90
namespace f4m_140f1ac10 {
uint32_t *Crime_GetCrimeStamp(const void *object, uint32_t *destination) {
  const char *bytes = static_cast<const char *>(object);
  *destination = *reinterpret_cast<const uint32_t *>(bytes + 0x54);
  return destination;
}
}   // namespace f4m_140f1ac10

// @f4 0x140f1ac10
// BSTempEffectParticle::GetFollowObject   bstempeffectparticle.h:79
namespace f4m_140f1ac20 {
// src: reasoned - read qword at offset 0x98
long long BSTempEffectParticle_GetFollowObject(void* self)
{
    return *(long long*)((char*)self + 0x98);
}
}   // namespace f4m_140f1ac20

// @f4 0x140f1ac20
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140f1ac30 {
typedef uint8_t Entry[24];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count18ByteEntriesFrom0To0_140f1ac30(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[0];
}
}   // namespace f4m_140f1ac30

// @f4 0x140f1ac50
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140f1ac60 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140f1ac60

// @f4 0x140f1ac60
// BSSimpleList<Actor *>::GetItem   bssimplelist.inl:80
namespace f4m_140f1ac70 {
void* BSSimpleList_GetItem(void* value)
{
    return value;
}
}   // namespace f4m_140f1ac70

// @f4 0x140f1ac70
// BSSimpleList<MuzzleFlash *>::GetItem   bssimplelist.inl:80
namespace f4m_140f1ac80 {
void* BSSimpleList_GetItem_2(void* value)
{
    return value;
}
}   // namespace f4m_140f1ac80

// @f4 0x140f1ac80
// ProcessListMovementInterface::GetMovementState   processlists.cpp:6113
namespace f4m_140f1ac90 {
class RefBase_140f1ac90
{
public:
	virtual void v0();
	virtual void Destroy();

	volatile long refCount;     // 0x08
};

struct Object_140f1ac90
{
	char pad00[0x1a];
	uint8_t type;               // 0x1a
	char pad1b[0x20 - 0x1b];
	RefBase_140f1ac90 ref;      // 0x20
	char pad30[0x128 - 0x30];
	char payload[1];            // 0x128
};

Object_140f1ac90* TESForm_GetFormByNumericID(uint32_t id) throw();

void* ProcessListMovementInterface_GetMovementState(void* self, uint32_t id)
{
	void* result = 0;
	Object_140f1ac90* object = TESForm_GetFormByNumericID(id);
	if (object && object->type == 0x41)
	{
		_InterlockedIncrement((long*)&object->ref.refCount);
		result = object->payload;
		RefBase_140f1ac90* ref = &object->ref;
		if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
			ref->Destroy();
	}
	return result;
}
}   // namespace f4m_140f1ac90

// @f4 0x140f1ad60
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140f1ad70 {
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
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140f1ad70

// @f4 0x140f1ada0
// BSTArray<BSTTuple<Actor *,bhkNPCollisionObject *>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140f1adb0 {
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

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140f1adb0

// @f4 0x140f1ade0
// BSTArray<ProcessListJobs::ActorProcessData,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140f1adf0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140f1adf0

// @f4 0x140f1ae20
// BSTArray<ProcessListJobs::MFJobData,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140f1ae30 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_4(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_4(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140f1ae30

// @f4 0x140f1aec0
// ProcessListMovementInterface::IsPlayerWaiting   processlists.cpp:6127
namespace f4m_140f1aed0 {
extern void* pPlayer_f;
void PlayerCharacter_IsSleepingorResting(void*);

void ProcessListMovementInterface_IsPlayerWaiting()
{
    PlayerCharacter_IsSleepingorResting(pPlayer_f);
}
}   // namespace f4m_140f1aed0

// @f4 0x140f1aed0
// BSSimpleList<Crime *>::ItemsInList   bssimplelist.inl:218
namespace f4m_140f1aee0 {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_ItemsInList(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace f4m_140f1aee0

// @f4 0x140f1aef0
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f1af00 {
struct Anonymous_namespace_PackageLocationsAwaitingPaths;  // `anonymous_namespace'::PackageLocationsAwaitingPaths

// BSTArray<`anonymous_namespace'::PackageLocationsAwaitingPaths, BSTArrayHeapAllocator>
struct Anonymous_namespace_PackageLocationsAwaitingPathsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_PackageLocationsAwaitingPathsArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(`anonymous_namespace'::PackageLocationsAwaitingPaths) */);
}
}   // namespace f4m_140f1af00

// @f4 0x140f1af20
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f1af30 {
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerSyncQueueObjBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140f1af30

// @f4 0x140f1af90
// BSTLocklessQueue::PtrMultiProdCons<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,2048,0>::Next   bstlocklessqueue.h:289
namespace f4m_140f1afa0 {
struct RingQueueCursor140f1afa0 {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue140f1afa0 {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor140f1afa0 readClaimed;
    RingQueueCursor140f1afa0 readCompleted;
    RingQueueCursor140f1afa0 writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue_140f1afa0(PointerRingQueue140f1afa0* queue)
{
    const uint32_t slotMask = PointerRingQueue140f1afa0::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace f4m_140f1afa0

// @f4 0x140f1b050
// LowListIndex::Next   processlists.cpp:719
namespace f4m_140f1b060 {
extern bool LowListIndex_bTimeout;
extern long LowListIndex_Wrapper;
extern uint32_t DAT_145ac930c;
extern uint32_t DAT_145ac9310;

bool LowListIndex_Next(uint32_t& index)
{
    if (LowListIndex_bTimeout)
        return false;

    const uint32_t reservedCount = static_cast<uint32_t>(_InterlockedIncrement(&LowListIndex_Wrapper));
    const uint32_t capacity = DAT_145ac9310;
    const bool reserved = reservedCount <= capacity;
    if (reserved)
        index = (DAT_145ac930c - 1 + reservedCount) % capacity;
    else
        _InterlockedDecrement(&LowListIndex_Wrapper);
    return reserved;
}
}   // namespace f4m_140f1b060

// @f4 0x140f1b0b0
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_140f1b0c0 {
// src: reasoned - address of subobject at 0x80
void* BSTObjectArena_PageEnd(void* self)
{
    return (char*)self + 0x80;
}
}   // namespace f4m_140f1b0c0

// @f4 0x140f1b0c0
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_140f1b0d0 {
// src: reasoned - address of subobject at 0x80
void* BSTObjectArena_PageEndT(void* self)
{
    return (char*)self + 0x80;
}
}   // namespace f4m_140f1b0d0

// @f4 0x140f1b0d0
// ProcessListJobs::ActorProcessData::Process   processlists.cpp:1412
namespace f4m_140f1b0e0 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
	float f8;
	unsigned char uc;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159(float);
	char pad08[0x2f8];
	unsigned __int64 u300;
};

extern unsigned __int64 DAT_1458cee98;
void AIProcess_SetBumped(unsigned __int64, unsigned int);
void Actor_UpdateMovement(Type1_0*, float);
void Actor_UpdatePickNodes(Type1_0*);
void ProcessLists_RunActorUpdate(unsigned __int64, Type1_0*, unsigned int, float);
Type1_0* Actor_UpdateMagic(Type1_0*, float);

Type1_0* ProcessListJobs_ActorProcessData_Process(Object* apThis, unsigned int auiArg1)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	unsigned __int64 v1 = v0->u300;
	if (v1)
	{
	if (apThis->uc)
	{
	AIProcess_SetBumped(v1, (unsigned int)auiArg1 | 0xffffffff);
	Actor_UpdateMovement(apThis->p0, apThis->f8);
	}
	apThis->p0->V159(apThis->f8);
	Actor_UpdatePickNodes(apThis->p0);
	ProcessLists_RunActorUpdate(DAT_1458cee98, apThis->p0, 0, 0.0f);
	return Actor_UpdateMagic(apThis->p0, 0.0f);

	}
	}
	return v0;
}
}   // namespace f4m_140f1b0e0

// @f4 0x140f1b150
// ProcessListJobs::MFJobData::Process   processlists.cpp:1461
namespace f4m_140f1b160 {
struct vc0 {
    virtual void s0();
    virtual __int64 s1();
};

void BSPointerHandleManagerInterface_GetSmartPointer_3(__int64, __int64);
__int64 DeferredDeleter_Add_2(__int64);
__int64 MuzzleFlash_Update(__int64, float, __int64);
static __forceinline void Help_1(unsigned int& v1052, __int64& t9, __int64& v1051, __int64& v1029)
{
    v1052 = (unsigned int)((int)(-1));
    t9 = (__int64)((__int64)&*(int*)((char*)(v1051) + 8));
    v1029 = (unsigned int)_InterlockedDecrement((long*)(t9));
}

__int64 ProcessListJobs_MFJobData_Process(__int64 a0)
{
    __int64 v1003;
    
    __int64 v1005;
    unsigned int v1006;
    
    int v_lh0;
    __int64 v1007;
    __int64 v1021;
    __int64 v1022;
    
    __int64 v1024;
    __int64 v1029;
    __int64 v1038;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1054;
    
    unsigned int t11;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    __int64 v1004;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)&v_lh0);
    v1006 = (unsigned int)(*(int*)(56 + (char*)(v1003)));
    {
      __int64 v_lh1;
    v_lh1 = (__int64)((__int64)0);
    v_lh0 = (int)(v1006);
    v1007 = (__int64)((__int64)&v_lh1);
    BSPointerHandleManagerInterface_GetSmartPointer_3((__int64)(v1005), (__int64)(v1007));
    v1021 = (__int64)(v_lh1);
    }
    v1022 = (__int64)(*(__int64*)((char*)(v1004)));
    float v1023;
    v1023 = (float)(*(float*)((char*)(v1004) + 8));
    v1024 = (__int64)(v1021);
    v1029 = (__int64)MuzzleFlash_Update((__int64)(v1022), (float)(v1023), (__int64)(v1024));
    if ((unsigned char)*(unsigned char*)((char*)(v1004) + 12) != (unsigned char)0) {
        v1038 = (__int64)(*(__int64*)((char*)(v1004)));
        v1029 = (__int64)DeferredDeleter_Add_2((__int64)(v1038));
    }
    if (v1021 != (__int64)0) {
        __int64 t9;
        v1051 = (__int64)(v1021 + (__int64)32);
        Help_1(v1052, t9, v1051, v1029);
        t11 = (unsigned int)((int)(v1029) & (unsigned int)1023);
        if (t11 == (unsigned int)0) {
            v1054 = (__int64)(*(__int64*)((char*)(v1051)));
            v1029 = (__int64)((vc0*)(v1051))->s1();
        }
    }
    return (__int64)(v1029);
}
}   // namespace f4m_140f1b160

// @f4 0x140f1b380
// BSSimpleList<MuzzleFlash *>::Remove   bssimplelist.inl:125
namespace f4m_140f1b390 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll_3(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove_3(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll_3(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll_3(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140f1b390

// @f4 0x140f1b4b0
// BSSimpleList<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::Remove   bssimplelist.inl:125
namespace f4m_140f1b4c0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// A handle to an actor (BSPointerHandle<Actor>).  src: PC_PDB_2019 (class name)
class ActorHandle {
public:
    ActorHandle() : uiHandle(0) {}

    bool operator==(const ActorHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    bool operator!=(const ActorHandle& arRhs) const { return uiHandle != arRhs.uiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

typedef BSSimpleList<ActorHandle> ActorHandleList;
typedef void (*ActorHandleListFunc)(ActorHandleList* apNode, void* apArg);

// BSSimpleList<BSPointerHandle<Actor>>::RemoveAll (bound in the shared symbol map)
void BSSimpleList_RemoveAll(ActorHandleList* apList, ActorHandleListFunc apFunc, void* apArg);

// BSSimpleList<BSPointerHandle<Actor>>::RemoveAll (bound in the shared symbol map)
void BSSimpleList_RemoveAll(ActorHandleList* apList, ActorHandleListFunc apFunc, void* apArg);

// Frees a node taken out of the list: through the caller's function, or by emptying and deleting it.
static inline void FreeNode(ActorHandleList* apNode, ActorHandleListFunc apFunc, void* apArg)
{
    if (apFunc) {
        apFunc(apNode, apArg);
    } else {
        BSSimpleList_RemoveAll(apNode, nullptr, nullptr);
        MemoryManager::GetSingleton().Deallocate(apNode, false);
    }
}

// BSSimpleList<BSPointerHandle<Actor>>::Remove
// src: PC_PDB_2019 0x140f1b4c0
void BSSimpleList_Remove(ActorHandleList* apList, const ActorHandle& arItem, ActorHandleListFunc apFunc, void* apArg)
{
    if (!arItem) {
        return;
    }
    if (!apList->m_pkNext && !apList->m_item) {
        return;
    }

    ActorHandleList* pPrev = apList;
    ActorHandleList* pNode = apList;
    for (; pNode; pPrev = pNode, pNode = pNode->m_pkNext) {
        if (pNode->m_item == arItem) {
            break;
        }
    }
    if (!pNode) {
        return;
    }

    if (pNode == apList) {
        ActorHandleList* pNext = apList->m_pkNext;
        if (pNext) {
            apList->m_pkNext = pNext->m_pkNext;
            apList->m_item = pNext->m_item;
            pNext->m_pkNext = nullptr;
            if (apFunc) {
                apFunc(pNext, apArg);
            } else {
                BSSimpleList_RemoveAll(pNext, nullptr, nullptr);
                MemoryManager::GetSingleton().Deallocate(pNext, false);
            }
        } else {
            apList->m_item = ActorHandle();
        }
    } else {
        pPrev->m_pkNext = pNode->m_pkNext;
        pNode->m_pkNext = nullptr;
        if (apFunc) {
            apFunc(pNode, apArg);
        } else {
            BSSimpleList_RemoveAll(pNode, nullptr, nullptr);
            MemoryManager::GetSingleton().Deallocate(pNode, false);
        }
    }
}
}   // namespace f4m_140f1b4c0

// @f4 0x140f1b5e0
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140f1b5f0 {
extern void BSTArray_DestructItems(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSize18(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (count == entries->size) {
        if (heap->data) {
            BSTArray_DestructItems(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    BSTArray_DestructItems(fields, first, count);
    uint32_t remaining = entries->size - first - count;
    entries->MoveItems(heap->data, first, first + count, remaining, 0x18);
    entries->size -= count;
}
}   // namespace f4m_140f1b5f0

// @f4 0x140f1b670
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140f1b680 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove_2(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_140f1b680

// @f4 0x140f1b760
// BSSimpleList<Actor *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140f1b770 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Singly linked list node: the head node is embedded, the rest are heap nodes.
struct SimpleList
{
    typedef void (*DisposeFunc)(SimpleList* node, void* context);

    void* item;
    SimpleList* next;

    void BSSimpleList_RemoveAll_2(DisposeFunc dispose, void* context);
};

// Unlinks every node after the head, handing each to the dispose callback or freeing it, then clears the head item.
void SimpleList::BSSimpleList_RemoveAll_2(DisposeFunc dispose, void* context)
{
    while (next)
    {
        SimpleList* following = next->next;
        next->next = 0;
        if (dispose)
        {
            dispose(next, context);
        }
        else
        {
            SimpleList* node = next;
            if (node)
            {
                node->BSSimpleList_RemoveAll_2(0, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, node, false);
            }
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_140f1b770

// @f4 0x140f1b830
// BSSimpleList<MuzzleFlash *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140f1b840 {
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

void BSSimpleList_RemoveAll_3(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll_3(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140f1b840

// @f4 0x140f1b900
// BSSimpleList<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::RemoveAll   bssimplelist.inl:19
namespace f4m_140f1b910 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct ListNode;
typedef void (*NodeCallback)(ListNode* node, void* context);

struct ListNode {
    void BSSimpleList_RemoveAll(NodeCallback callback, void* context);

    uint32_t count;
    ListNode* next;
};

// Detaches every node, handing each to the callback or destroying it.
void ListNode::BSSimpleList_RemoveAll(NodeCallback callback, void* context) {
    while (next) {
        ListNode* after = next->next;
        next->next = 0;
        if (callback) {
            callback(next, context);
        } else {
            ListNode* node = next;
            if (node) {
                node->BSSimpleList_RemoveAll(0, 0);
                GetMemoryManager().Deallocate(node, false);
            }
        }
        next = after;
    }
    count = 0;
}
}   // namespace f4m_140f1b910

// @f4 0x140f1b9c0
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140f1b9d0 {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray_140f1b9d0 : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_Remove_3(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_RemoveAt(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray_140f1b9d0::BSTArray_RemoveAt(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry18*)data);
	BSTArray_Remove_3(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace f4m_140f1b9d0

// @f4 0x140f1ba50
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140f1ba60 {
class SyncQueueObj;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140f1ba60
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_140f1ba60

// @f4 0x140f1bac0
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140f1bad0 {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray_140f1bad0 : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_RemoveFast_3(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray_140f1bad0::BSTArray_RemoveFast_3(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry18*)data);
	BSTArray_RemoveFast_2(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace f4m_140f1bad0

// @f4 0x140f1bb50
// BSTArray<`anonymous namespace'::PackageLocationsAwaitingPaths,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140f1bb60 {
extern void BSTArray_DestructItems(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x18);
    base->size -= count;
}
}   // namespace f4m_140f1bb60

// @f4 0x140f1bbd0
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140f1bbe0 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast_4(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_5(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_5(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_4(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140f1bbe0

// @f4 0x140f1bc40
// BSTArray<BSTSmartPointer<SyncQueueObj,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140f1bc50 {
struct _140f1bc50_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _140f1bc50_Ptr {
    _140f1bc50_Ref* p;
    ~_140f1bc50_Ptr() {
        _140f1bc50_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _140f1bc50_Arr {
    _140f1bc50_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _140f1bc50_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _140f1bc50_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_140f1bc50_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_140f1bc50

// @f4 0x140f1bd00
// BSSimpleList<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::RemoveHead   bssimplelist.inl:190
namespace f4m_140f1bd10 {
// Removes the first item of a simple list of actor handles whose head node is kept in place: the second node's link
// and item move into the head, and that node goes to the given deallocation function (with its argument) or, without
// one, is destroyed and its memory returned to the heap. An empty list just clears the head's item.
// Names from the PDB (src: PDB 1.10.155): BSSimpleList with m_item, m_pkNext, RemoveHead and RemoveAll,
// BSPointerHandle and BSUntypedPointerHandle with iBits, MemoryManager::UpdateInitState (in a comment).
// MemoryManager::Deallocate is bound by name from the shared symbol map. The list and handle are private stand-ins
// until include/ has them.

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);   // MemoryManager::UpdateInitState (src: PDB 1.10.155)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Actor;   // src: RTTI

// src: PDB 1.10.155 (member and special members)
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    uint32_t iBits;
};

// src: PDB 1.10.155 (the typed handle declares its own assignment)
template <class T>
class BSPointerHandle : public BSUntypedPointerHandle
{
public:
    const BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        iBits = other.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (members and methods)
template <class T>
class BSSimpleList
{
public:
    typedef void (*DeallocateFunction)(BSSimpleList* node, void* argument);

    ~BSSimpleList() { BSSimpleList_RemoveAll(0, 0); }

    void BSSimpleList_RemoveAll(DeallocateFunction deallocate, void* argument);   // RemoveAll (src: PDB 1.10.155)
    void RemoveHead(DeallocateFunction deallocate, void* argument);

    T             m_item;
    BSSimpleList* m_pkNext;
};

template <>
void BSSimpleList<BSPointerHandle<Actor> >::RemoveHead(DeallocateFunction deallocate, void* argument)
{
    BSSimpleList* second = m_pkNext;
    if (second)
    {
        m_pkNext = second->m_pkNext;
        m_item = second->m_item;
        second->m_pkNext = 0;
        if (deallocate)
        {
            deallocate(second, argument);
        }
        else
        {
            second->~BSSimpleList();
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        m_item = BSPointerHandle<Actor>();
    }
}
}   // namespace f4m_140f1bd10

// @f4 0x140f1bd90
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140f1bda0 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140f1bda0

// @f4 0x140f1be10
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140f1be20 {
// One 32-entry block of a ChunkedQueue140f1be20.
struct ChunkedQueueBlock140f1be20 {
    uint32_t items[32];
    ChunkedQueueBlock140f1be20* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator140f1be20 {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue140f1be20 {
    ChunkedQueueAllocator140f1be20 allocator;
    ChunkedQueueBlock140f1be20** tailLink;
    ChunkedQueueBlock140f1be20* writeBlock;
    ChunkedQueueBlock140f1be20* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock140f1be20* headBlock;
    uint32_t count;

    uint32_t* AddEntry_140f1be20();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue140f1be20::AddEntry_140f1be20()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock140f1be20* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock140f1be20*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock140f1be20)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace f4m_140f1be20

// @f4 0x140f1bec0
// LowListIndex::Reset   processlists.cpp:728
namespace f4m_140f1bed0 {
extern "C" __declspec(dllimport) void __stdcall ResetEvent(void* event);

extern uint8_t LowListIndex_bTimeout;
extern uint32_t LowListIndex_Wrapper;
extern uint32_t DAT_145ac930c;
extern uint32_t DAT_145ac9310;
extern void* LowListIndex_StartEvent;
extern void* LowListIndex_EndEvent;
__forceinline void Help_1()
{
    LowListIndex_Wrapper = 0;
}

static inline void Help_2()
{
    ResetEvent(LowListIndex_StartEvent);
    ResetEvent(LowListIndex_EndEvent);
}

static inline void Help_3()
{
    LowListIndex_Wrapper = 0;
}

void LowListIndex_Reset()
{
    if (LowListIndex_bTimeout == 0) {
        {
            Help_3();
        }
    } else {
        if (DAT_145ac9310 != 0) {
            DAT_145ac930c = (LowListIndex_Wrapper + DAT_145ac930c) % DAT_145ac9310;
        } else {
            DAT_145ac930c = 0;
        }
    }

    ResetEvent(LowListIndex_StartEvent);
    ResetEvent(LowListIndex_EndEvent);
    LowListIndex_bTimeout = 0;
}
}   // namespace f4m_140f1bed0

// @f4 0x140f1c020
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140f1c030 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BSTempEffect : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x140f1c030
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<BSTempEffect> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_140f1c030

// @f4 0x140f1c170
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_140f1c180 {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* out, uint32_t itemSize);

struct FUN_1402de8e0_Struct {
    uint64_t unk00;
    uint8_t* data;
};

extern "C" void BSTArray_Swap(FUN_1402de8e0_Struct* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = self->data;
    void* dest = base + (static_cast<uint64_t>(destIndex) << 4);
    void* src = base + (static_cast<uint64_t>(srcIndex) << 4);
    uint8_t out[16];
    BSTArrayInternal_SwapElements(dest, src, out, 0x10);
}
}   // namespace f4m_140f1c180

// @f4 0x140f1c1b0
// BSTArrayInternal::SwapItems<BSTTuple<Actor *,float>,16>::Swap   bstarray.inl:1231
namespace f4m_140f1c1c0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_140f1c1c0

// @f4 0x140f1c2a0
// BSTObjectArena<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140f1c2b0 {
struct ChunkedQueueOwner;

// Position in a chunked queue; a position without an owner is a raw chunk cursor.
struct ChunkedQueueCursor {
    explicit ChunkedQueueCursor(uint8_t* position) : position(position), owner(nullptr) {}
    ChunkedQueueCursor(uint8_t* position, ChunkedQueueOwner* owner) : position(owner ? position : nullptr), owner(owner) {}
    ChunkedQueueCursor(const ChunkedQueueCursor& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    ChunkedQueueOwner* owner;
};

struct ChunkedQueue {
    ChunkedQueueCursor Begin();

    // The read position; at the end of the first chunk it moves on to the linked chunk.
    uint8_t* HeadPosition() const
    {
        uint8_t* position = head;
        if (firstChunk) {
            uint8_t** link = reinterpret_cast<uint8_t**>(firstChunk + 0x80);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link) {
                position = *link;
            }
        }
        return position;
    }

    uint8_t unknown00[0x8];
    ChunkedQueueOwner* owner;
    uint8_t unknown10[0x8];
    uint8_t* firstChunk;
    uint8_t unknown20[0x8];
    uint8_t* head;
    uint8_t* tail;
};

// src: reasoned name (cursor at the queue's current position; when empty, steps past a full first chunk)
ChunkedQueueCursor ChunkedQueue::Begin()
{
    return tail == head ? ChunkedQueueCursor(HeadPosition()) : ChunkedQueueCursor(tail, owner);
}
}   // namespace f4m_140f1c2b0

// @f4 0x140f1c310
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140f1c320 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140f1c320(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140f1c320

// @f4 0x142aad110
// `dynamic initializer for 'LowListIndex::EndEvent''   processlists.cpp:803
namespace f4m_142aad120 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

int atexit_f(void* destructor);

extern unsigned char destroy_EndEvent[];
extern void* LowListIndex_EndEvent;

void init_EndEvent()
{
    HANDLE event = CreateEventA(NULL, FALSE, FALSE, NULL);
    LowListIndex_EndEvent = event;
    atexit_f(destroy_EndEvent);
}
}   // namespace f4m_142aad120

// @f4 0x142aad1e0
// `dynamic initializer for 'LowListIndex::StartEvent''   processlists.cpp:802
namespace f4m_142aad1f0 {
extern void* LowListIndex_StartEvent;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void atexit_f(void (*)());
void destroy_StartEvent();

void init_StartEvent()
{
    LowListIndex_StartEvent = CreateEventA(0, 0 + 1, 0, 0);
    atexit_f(destroy_StartEvent);
}
}   // namespace f4m_142aad1f0

// @f4 0x142aad210
// ProcessListJobs::`dynamic initializer for 'ActorProcessDataA''   processlists.cpp:1479
namespace f4m_142aad220 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char ProcessListJobs_ActorProcessDataA[];
extern unsigned char DAT_145ad2790[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ProcessListJobs_destroy_ActorProcessDataA();

void ProcessListJobs_init_ActorProcessDataA()
{
    BSTArrayHeapAllocator_ctor(ProcessListJobs_ActorProcessDataA);
    BSTArrayBase_ctor(DAT_145ad2790);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = ProcessListJobs_ActorProcessDataA;
        BSTArrayBase_InitialReserve(DAT_145ad2790, &tmp, 0x10 + 0x30, 0x10);
    }
    atexit_f(ProcessListJobs_destroy_ActorProcessDataA);
}
}   // namespace f4m_142aad220

// @f4 0x142aad270
// ActorRelativeToPlayer::`dynamic initializer for 'ActorsA''   processlists.cpp:517
namespace f4m_142aad280 {
struct FUN_142aad280_Entry
{
    uint32_t value;
    uint32_t unk04;
};

extern FUN_142aad280_Entry ActorRelativeToPlayer_ActorsA[128];

// Static initialiser: clears the 128 entries.
void ActorRelativeToPlayer_init_ActorsA()
{
    FUN_142aad280_Entry* entry = ActorRelativeToPlayer_ActorsA;
    for (int32_t i = 0x7f; i >= 0; --i)
    {
        entry->value = 0;
        ++entry;
    }
}
}   // namespace f4m_142aad280

// @f4 0x142aad290
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142aad2a0 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142aad2a0

// @f4 0x142aad2a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aad2b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aad2b0

// @f4 0x142aad2c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aad2d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aad2d0

// @f4 0x142aad2e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aad2f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aad2f0

// @f4 0x142aad2f0
// ProcessListJobs::`dynamic initializer for 'MFJobDataA''   processlists.cpp:1480
namespace f4m_142aad300 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char ProcessListJobs_MFJobDataA[];
extern unsigned char DAT_145ad27a8[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void ProcessListJobs_destroy_MFJobDataA();

void ProcessListJobs_init_MFJobDataA()
{
    BSTArrayHeapAllocator_ctor(ProcessListJobs_MFJobDataA);
    BSTArrayBase_ctor(DAT_145ad27a8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = ProcessListJobs_MFJobDataA;
        BSTArrayBase_InitialReserve(DAT_145ad27a8, &tmp, 0x10 + 0x10, 0x10);
    }
    atexit_f(ProcessListJobs_destroy_MFJobDataA);
}
}   // namespace f4m_142aad300

// @f4 0x142aad350
// `anonymous namespace'::`dynamic initializer for 'MovementMessageQueue''   processlists.cpp:819
namespace f4m_142aad360 {
extern unsigned char MovementMessageQueue_f[];
void BSTLocklessQueue_ObjQueueBase_ctor(void*);

void init_MovementMessageQueue()
{
    BSTLocklessQueue_ObjQueueBase_ctor(MovementMessageQueue_f);
}
}   // namespace f4m_142aad360

// @f4 0x142aad360
// `anonymous namespace'::`dynamic initializer for 'PackageLocationsAwaitingPathsA''   processlists.cpp:469
namespace f4m_142aad370 {
extern unsigned char DAT_145ac8ed8[];
extern unsigned char DAT_145ac8ee8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_PackageLocationsAwaitingPathsA();

void init_PackageLocationsAwaitingPathsA()
{
    BSTArrayHeapAllocator_ctor(DAT_145ac8ed8);
    BSTArrayBase_ctor(DAT_145ac8ee8);
    atexit_f(destroy_PackageLocationsAwaitingPathsA);
}
}   // namespace f4m_142aad370

// @f4 0x142aad390
// `anonymous namespace'::`dynamic initializer for 'ProcessArraysLock''   processlists.cpp:453
namespace f4m_142aad3a0 {
extern int DAT_145ac8ed4;

void init_ProcessArraysLock()
{
    DAT_145ac8ed4 = 0;
}
}   // namespace f4m_142aad3a0

// @f4 0x142aad3a0
// ProcessListJobs::`dynamic initializer for 'RagdollVelUpdateDataA''   processlists.cpp:1481
namespace f4m_142aad3b0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

extern BSTArrayHeapAllocator_FUN_141b10fd0 ProcessListJobs_RagdollVelUpdateDataA;
extern BSTArrayBase_FUN_141b10d00 DAT_145ad27c0;

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void ProcessListJobs_destroy_RagdollVelUpdateDataA();
void atexit_f(void (*function)());

struct Array_142aad3b0
{
    void Reserve(uint32_t count, uint32_t itemSize)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&ProcessListJobs_RagdollVelUpdateDataA);
        BSTArrayBase_InitialReserve(&DAT_145ad27c0, functor, count, itemSize);
    }
};

void ProcessListJobs_init_RagdollVelUpdateDataA()
{
    new (&ProcessListJobs_RagdollVelUpdateDataA) BSTArrayHeapAllocator_FUN_141b10fd0();
    new (&DAT_145ad27c0) BSTArrayBase_FUN_141b10d00();
    ((Array_142aad3b0*)&ProcessListJobs_RagdollVelUpdateDataA)->Reserve(0x40, 8);
    atexit_f(ProcessListJobs_destroy_RagdollVelUpdateDataA);
}
}   // namespace f4m_142aad3b0

// @f4 0x142aad400
// `anonymous namespace'::`dynamic initializer for 'TempChangeListLock''   processlists.cpp:450
namespace f4m_142aad410 {
extern int DAT_145ac8ecc;

void init_TempChangeListLock()
{
    DAT_145ac8ecc = 0;
}
}   // namespace f4m_142aad410

// @f4 0x142aad710
// `dynamic initializer for 'bTaskletActorSceneGraphUpdates''   processlists.cpp:173
namespace f4m_142aad720 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bTaskletActorSceneGraphUpdates_f;   // INISetting "bTaskletActorSceneGraphUpdates:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bTaskletActorSceneGraphUpdates();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bTaskletActorSceneGraphUpdates:General": registers it with the INISettingCollection.
// src: STRING "bTaskletActorSceneGraphUpdates:General" (the key of the setting at bTaskletActorSceneGraphUpdates_f)
void InitINISetting_bTaskletActorSceneGraphUpdates_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bTaskletActorSceneGraphUpdates_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bTaskletActorSceneGraphUpdates);
}
}   // namespace f4m_142aad720

// @f4 0x142aad770
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aad780 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aad780

// @f4 0x142aad870
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aad880 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aad880

// @f4 0x142aad890
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aad8a0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aad8a0

// @f4 0x142aada70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aada80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aada80

// @f4 0x142aada90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aadaa0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aadaa0

// @f4 0x142aadb10
// `dynamic initializer for 'processListMovementInterfaceSingleton''   processlists.cpp:6134
namespace f4m_142aadb20 {
extern unsigned char processListMovementInterfaceSingleton_f[];
extern void* DAT_145ad27f8;
void atexit_f(void (*)());
void destroy_processListMovementInterfaceSingleton();

void init_processListMovementInterfaceSingleton()
{
    DAT_145ad27f8 = processListMovementInterfaceSingleton_f;
    atexit_f(destroy_processListMovementInterfaceSingleton);
}
}   // namespace f4m_142aadb20

// @f4 0x142aadb30
// `anonymous namespace'::`dynamic initializer for 'uMaxAnimatedClothCount''   processlists.cpp:1811
namespace f4m_142aadb40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143797b50;   // INISetting "uMaxClothCount:Cloth"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uMaxAnimatedClothCount();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxClothCount:Cloth": registers it with the INISettingCollection.
// src: STRING "uMaxClothCount:Cloth" (the key of the setting at DAT_143797b50)
void InitINISetting_uMaxClothCount_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143797b50);
    etMemContextS = uiSaved;
    atexit_f(destroy_uMaxAnimatedClothCount);
}
}   // namespace f4m_142aadb40

// @f4 0x142aadb90
// `anonymous namespace'::`dynamic initializer for 'uMaxSimulatedClothCount''   processlists.cpp:1810
namespace f4m_142aadba0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_143797b38;   // INISetting "uMaxClothCount:Cloth"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_uMaxSimulatedClothCount();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxClothCount:Cloth": registers it with the INISettingCollection.
// src: STRING "uMaxClothCount:Cloth" (the key of the setting at DAT_143797b38)
void init_uMaxSimulatedClothCount()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143797b38);
    etMemContextS = uiSaved;
    atexit_f(destroy_uMaxSimulatedClothCount);
}
}   // namespace f4m_142aadba0

// @f4 0x142aadbf0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aadc00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad27e4;
extern float DAT_145ad27e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad27e4 = fBS2HkScaleSC_f;
	DAT_145ad27e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aadc00

// @f4 0x142aadc20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aadc30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad27d4;
extern float DAT_145ad27d8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad27d4 = fHk2BSScaleSC;
	DAT_145ad27d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aadc30

// @f4 0x142be44a0
// `dynamic atexit destructor for 'LowListIndex::EndEvent''
namespace f4m_142be44b0 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* object);
extern void* LowListIndex_EndEvent;

// Exit-time destructor of a global event object: closes its handle.
void destroy_EndEvent_2()
{
    CloseHandle(LowListIndex_EndEvent);
}
}   // namespace f4m_142be44b0

// @f4 0x142be44b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be44c0 {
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
void DestroyNiPtrArray_142be44c0() {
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
}   // namespace f4m_142be44c0

// @f4 0x142be4570
// `dynamic atexit destructor for 'LowListIndex::StartEvent''
namespace f4m_142be4580 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* LowListIndex_StartEvent;

void destroy_StartEvent()
{
    CloseHandle(LowListIndex_StartEvent);
}
}   // namespace f4m_142be4580

// @f4 0x142be4580
// ProcessListJobs::`dynamic atexit destructor for 'ActorProcessDataA''
namespace f4m_142be4590 {
struct ProcessHandleRef
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ProcessHandleOwner
{
    unsigned char precedingBases[0x20];
    ProcessHandleRef handleRef;
};

struct ActorProcessEntry
{
    ProcessHandleOwner* actor;
    uint64_t processData;
};

extern BSTArrayHeapAllocator ProcessListJobs_ActorProcessDataA;
extern uint32_t DAT_145ad2790;

void BSTArrayBase_dtor(uint32_t* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x142be4590
void DestroyActorProcessDataA()
{
    ActorProcessEntry* entry = static_cast<ActorProcessEntry*>(ProcessListJobs_ActorProcessDataA.data);
    if (entry != nullptr)
    {
        const uint32_t count = DAT_145ad2790;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                ProcessHandleOwner* actor = entry->actor;
                if (actor != nullptr)
                {
                    ProcessHandleRef* handle = &actor->handleRef;
                    if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                        handle->DeleteThis();
                }
                ++entry;
            } while (--remaining != 0);
        }
        ProcessListJobs_ActorProcessDataA.Deallocate();
        DAT_145ad2790 = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad2790);
    BSTArrayHeapAllocator_dtor(&ProcessListJobs_ActorProcessDataA);
}
}   // namespace f4m_142be4590

// @f4 0x142be4610
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142be4620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143797988;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_143797988); }
}   // namespace f4m_142be4620

// @f4 0x142be4620
// ProcessListJobs::`dynamic atexit destructor for 'MFJobDataA''
namespace f4m_142be4630 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ProcessListJobs_MFJobDataA;
void BSTArray_DestructItems_3(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void ProcessListJobs_destroy_MFJobDataA()
{
    if (ProcessListJobs_MFJobDataA.heap.data) {
        BSTArray_DestructItems_3(&ProcessListJobs_MFJobDataA, 0, ProcessListJobs_MFJobDataA.base.size);
        ProcessListJobs_MFJobDataA.heap.Deallocate();
        ProcessListJobs_MFJobDataA.base.size = 0;
    }
    BSTArrayBase_dtor(&ProcessListJobs_MFJobDataA.base);
    BSTArrayHeapAllocator_dtor(&ProcessListJobs_MFJobDataA.heap);
}
}   // namespace f4m_142be4630

// @f4 0x142be4680
// `anonymous namespace'::`dynamic atexit destructor for 'PackageLocationsAwaitingPathsA''
namespace f4m_142be4690 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ac8ed8;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_PackageLocationsAwaitingPathsA()
{
    if (DAT_145ac8ed8.heap.data) {
        BSTArray_DestructItems(&DAT_145ac8ed8, 0, DAT_145ac8ed8.base.size);
        DAT_145ac8ed8.heap.Deallocate();
        DAT_145ac8ed8.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ac8ed8.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ac8ed8.heap);
}
}   // namespace f4m_142be4690

// @f4 0x142be46e0
// ProcessListJobs::`dynamic atexit destructor for 'RagdollVelUpdateDataA''
namespace f4m_142be46f0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_145ad27c0;
extern void* ProcessListJobs_RagdollVelUpdateDataA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void ProcessListJobs_destroy_RagdollVelUpdateDataA()
{
    Object* value7 = (Object*)ProcessListJobs_RagdollVelUpdateDataA;
    if (ProcessListJobs_RagdollVelUpdateDataA != 0)
    {
        Object* value6 = (Object*)ProcessListJobs_RagdollVelUpdateDataA;
        if (DAT_145ad27c0 != 0)
        {
            void* value = ProcessListJobs_RagdollVelUpdateDataA;
            int value2 = DAT_145ad27c0;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&ProcessListJobs_RagdollVelUpdateDataA);
        DAT_145ad27c0 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_145ad27c0);
    BSTArrayHeapAllocator_dtor(&ProcessListJobs_RagdollVelUpdateDataA);
}
}   // namespace f4m_142be46f0

// @f4 0x142be4960
// `dynamic atexit destructor for 'bTaskletActorSceneGraphUpdates''
namespace f4m_142be4970 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bTaskletActorSceneGraphUpdates:General".
extern SettingT<INISettingCollection> bTaskletActorSceneGraphUpdates_f;

// Exit-time destructor of the INI setting "bTaskletActorSceneGraphUpdates:General".  src: STRING "bTaskletActorSceneGraphUpdates:General" (the setting's key)
void DestroyINISetting_bTaskletActorSceneGraphUpdates_General()
{
    bTaskletActorSceneGraphUpdates_f.~SettingT();
}
}   // namespace f4m_142be4970

// @f4 0x142be49a0
// `anonymous namespace'::`dynamic atexit destructor for 'fClothLODDistanceSqr''
namespace f4m_142be49b0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fClothLODDistanceSqr:Cloth".
extern SettingT<INISettingCollection> DAT_143797b08;

// Exit-time destructor of the INI setting "fClothLODDistanceSqr:Cloth".  src: STRING "fClothLODDistanceSqr:Cloth" (the setting's key)
void DestroyINISetting_fClothLODDistanceSqr_Cloth()
{
    DAT_143797b08.~SettingT();
}
}   // namespace f4m_142be49b0

// @f4 0x142be49e0
// `anonymous namespace'::`dynamic atexit destructor for 'fClothTimingBudget''
namespace f4m_142be49f0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fClothTimingBudget:Cloth".
extern SettingT<INISettingCollection> DAT_143797b20;

// Exit-time destructor of the INI setting "fClothTimingBudget:Cloth".  src: STRING "fClothTimingBudget:Cloth" (the setting's key)
void DestroyINISetting_fClothTimingBudget_Cloth()
{
    DAT_143797b20.~SettingT();
}
}   // namespace f4m_142be49f0

// @f4 0x142be4b60
// `dynamic atexit destructor for 'processListMovementInterfaceSingleton''
namespace f4m_142be4b70 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d46848[];
extern void* processListMovementInterfaceSingleton_f;
extern void* DAT_145ad27f8;

void* destroy_processListMovementInterfaceSingleton()
{
    DAT_145ad27f8 = 0;
    processListMovementInterfaceSingleton_f = DAT_142d46848;
    return DAT_142d46848;
}
}   // namespace f4m_142be4b70

// @f4 0x142be4b80
// `anonymous namespace'::`dynamic atexit destructor for 'uMaxAnimatedClothCount''
namespace f4m_142be4b90 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143797b50;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

void destroy_uMaxAnimatedClothCount()
{
	DAT_143797b50 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143797b50));
	Setting_dtor(&DAT_143797b50);
}
}   // namespace f4m_142be4b90

// @f4 0x142be4bc0
// `anonymous namespace'::`dynamic atexit destructor for 'uMaxSimulatedClothCount''
namespace f4m_142be4bd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_143797b38;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

void destroy_uMaxSimulatedClothCount()
{
	DAT_143797b38 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_143797b38));
	Setting_dtor(&DAT_143797b38);
}
}   // namespace f4m_142be4bd0
