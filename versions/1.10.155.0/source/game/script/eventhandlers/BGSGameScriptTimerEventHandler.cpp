#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"

// @f4 0x14146c760
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14146c770 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14146c770

// @f4 0x14146c7b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14146c7c0 {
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
}   // namespace f4m_14146c7c0

// @f4 0x14146c800
// GameScript::TimerEventHandler::TimerEventHandler   bgsgamescripttimereventhandler.cpp:197
namespace f4m_14146c810 {
namespace GameScript { class TimerEventHandler; }
extern GameScript::TimerEventHandler* DAT_1459da230;
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned auiReserveSize, unsigned auiElemSize) throw();

template <class T>
struct BSTSingletonSDM {
    BSTSingletonSDM() throw() { DAT_1459da230 = static_cast<T*>(this); }
    char bState;
};

struct RefCounted {
    virtual ~RefCounted();
    long refCount;
};

class GameVM {
public:
    char pad[0xb0];
    RefCounted* spVM;
};
extern GameVM* DAT_1458d3308;

struct SmartVM {
    RefCounted* ptr;
    SmartVM() throw() : ptr(0) {}
};

struct ReserveFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

struct ArrayBlock {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    explicit ArrayBlock(unsigned itemSize) throw() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        ReserveFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), 0, itemSize);
        functor.vtable = DAT_142c496c8;
    }
};

struct TimerLockInit : BSSpinLock {
    TimerLockInit() throw() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace GameScript {
class TimerEventHandler : public BSTSingletonSDM<TimerEventHandler> {
public:
    TimerEventHandler(GameVM* apGameVM) throw();
    virtual ~TimerEventHandler();

    GameVM& rGameVM;
    SmartVM pVM;
    TimerLockInit WaitTimerLock;
    ArrayBlock WaitingTimers;
    ArrayBlock MenuModeWaitingTimers;
    ArrayBlock GameTimeWaitingTimers;
    TimerLockInit TimerLock;
    ArrayBlock TimerQueue;
    ArrayBlock TimerGameTimeQueue;
};

// src: PC_PDB_2019 0x14146c810
TimerEventHandler::TimerEventHandler(GameVM* apGameVM) throw()
    : rGameVM(*apGameVM), WaitingTimers(16), MenuModeWaitingTimers(16), GameTimeWaitingTimers(16),
      TimerQueue(8), TimerGameTimeQueue(8)
{
    RefCounted* vm = DAT_1458d3308->spVM;
    RefCounted* old = pVM.ptr;
    if (vm != old) {
        if (vm)
            _InterlockedIncrement(&vm->refCount);
        pVM.ptr = vm;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
}
}
}   // namespace f4m_14146c810

// @f4 0x14146c9f0
// GameScript::TimerEventHandler::~TimerEventHandler   bgsgamescripttimereventhandler.cpp:203
namespace f4m_14146ca00 {
uint64_t BSTArray_dtor(uint64_t);
uint64_t BSTArray_dtor_2(uint64_t);
class DispatchInterface14146ca00_5e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142db5548[];
extern uint64_t DAT_1459da230;

uint64_t GameScript_TimerEventHandler_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x90) - 0x90) = reinterpret_cast<uintptr_t>(DAT_142db5548);
    BSTArray_dtor((arg1 + 0x90));
    BSTArray_dtor(arg1 + 0x78);
    BSTArray_dtor_2(arg1 + 0x58);
    BSTArray_dtor_2(arg1 + 0x40);
    const uint64_t callResult5 = BSTArray_dtor_2(arg1 + 0x28);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value7 == 0) {
        DAT_1459da230 = 0;
        return callResult5;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        DAT_1459da230 = 0;
        return callResult5;
    }
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface14146ca00_5e*>(value7)->Invoke(1);
    DAT_1459da230 = 0;
    return callResult6;
}
}   // namespace f4m_14146ca00

// @f4 0x14146ca70
// GameScript::TimerEventHandler::Update   bgsgamescripttimereventhandler.cpp:210
namespace f4m_14146ca80 {
// Sums the counts of four sub-lists of a holder under memory context 0x12.

extern __declspec(thread) uint32_t etMemContextS;
extern void* sOnTimerEventC_f;
extern void* sOnTimerGameTimeEventC_f;
extern void* pPlayer;

int GameVM_GetCurrentVMTime(void* p);
int GameVM_GetCurrentVMMenuModeTime(void* p);
int GameVM_GetCurrentVMGameTime(void* p);
void lambda_f46d4e0c_op_call(void* ctx, void* list, int n);
void lambda_e6f77bd0_op_call(void* ctx, void* list, int n, int* out, void* tag);
bool PlayerCharacter_IsSleepingorResting(void* p);

struct ContextSave_FUN_14146ca80
{
    explicit ContextSave_FUN_14146ca80(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct List18_FUN_14146ca80 { uint64_t unk00, unk08, unk10; };
struct List20_FUN_14146ca80 { uint64_t unk00, unk08, unk10, unk18; };

struct Counter_FUN_14146ca80
{
    uint64_t unk00;
    uint64_t unk08;
    void* source;
    uint64_t unk18;
    uint64_t unk20;
    List18_FUN_14146ca80 listA;
    List18_FUN_14146ca80 listB;
    List20_FUN_14146ca80 listC;
    List18_FUN_14146ca80 listD;
    List18_FUN_14146ca80 listE;
};

void GameScript_TimerEventHandler_Update(Counter_FUN_14146ca80* self, uint32_t* out)
{
    ContextSave_FUN_14146ca80 save(0x12);
    int a = GameVM_GetCurrentVMTime(self->source);
    int b = GameVM_GetCurrentVMMenuModeTime(self->source);
    int c = GameVM_GetCurrentVMGameTime(self->source);
    {
        Counter_FUN_14146ca80* r = self;
        lambda_f46d4e0c_op_call(&r, &self->listA, a);
        lambda_f46d4e0c_op_call(&r, &self->listB, b);
        lambda_f46d4e0c_op_call(&r, &self->listC, c);
    }
    {
        Counter_FUN_14146ca80* r2 = self;
        int first = 0;
        lambda_e6f77bd0_op_call(&r2, &self->listD, a, &first, &sOnTimerEventC_f);
        int second = 0;
        int count = 0;
        if (!PlayerCharacter_IsSleepingorResting(pPlayer))
        {
            lambda_e6f77bd0_op_call(&r2, &self->listE, c, &count, &sOnTimerGameTimeEventC_f);
            second = count;
        }
        *out = first + second;
    }
    save.Restore();
}
}   // namespace f4m_14146ca80

// @f4 0x14146cba0
// GameScript::TimerEventHandler::DropAllRunningData   bgsgamescripttimereventhandler.cpp:283
namespace f4m_14146cbb0 {
inline void unlock(BSSpinLock &lock) {
  long *count = (long*)&lock.lockCount;
  long previous = *count;
  if (previous - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else {
    _InterlockedDecrement(count);
  }
}
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  QueueLock(BSSpinLock &lock) : mutex(&lock) { BSSpinLock_Lock(mutex, 0); }
  void release() {
    if (mutex)
      unlock(*mutex);
  }
};

struct Listener {
  virtual ~Listener();
  long references;
};
struct ListenerEntry {
  void *event;
  Listener *listener;
  void release() const {
    Listener *object = listener;
    if (object && !_InterlockedDecrement(&object->references))
      delete object;
  }
};
struct Registration {
  long references;
};
void Internal_ScriptTimer_scalar_deleting_destructor(Registration *, unsigned);
struct RegistrationEntry {
  Registration *record;
  void release() const {
    Registration *object = record;
    if (object && !_InterlockedDecrement(&object->references))
      Internal_ScriptTimer_scalar_deleting_destructor(object, 1);
  }
};
template <class T> void releaseEntries(T *current, unsigned count) {
  for (unsigned i = 0; i < count; ++i)
    current[i].release();
}
template <class T> struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct EventRegistry {
  char registryBase[0x20];
  BSSpinLock listenersLock;
  EntryArray<ListenerEntry> listeners, pendingAdds, pendingRemoves;
  BSSpinLock registrationsLock;
  EntryArray<RegistrationEntry> registrations, pendingRegistrations;
};
extern __declspec(thread) unsigned etMemContextS;
struct Context {
  unsigned previous;
  Context() : previous(etMemContextS) { etMemContextS = 18; }
  void restore() { etMemContextS = previous; }
};
void GameScript_TimerEventHandler_DropAllRunningData(EventRegistry &registry) {
  Context context;
  QueueLock listeners(registry.listenersLock);
  {
    EntryArray<ListenerEntry> &entries = registry.listeners;
    if (entries.data) {
      releaseEntries(static_cast<ListenerEntry *>(entries.data), entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  {
    EntryArray<ListenerEntry> &entries = registry.pendingAdds;
    if (entries.data) {
      releaseEntries(static_cast<ListenerEntry *>(entries.data), entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  {
    EntryArray<ListenerEntry> &entries = registry.pendingRemoves;
    if (entries.data) {
      releaseEntries(static_cast<ListenerEntry *>(entries.data), entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  listeners.release();
  QueueLock registrations(registry.registrationsLock);
  {
    EntryArray<RegistrationEntry> &entries = registry.registrations;
    if (entries.data) {
      releaseEntries(static_cast<RegistrationEntry *>(entries.data),
                     entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  {
    EntryArray<RegistrationEntry> &entries = registry.pendingRegistrations;
    if (entries.data) {
      releaseEntries(static_cast<RegistrationEntry *>(entries.data),
                     entries.size);
      entries.Deallocate();
      entries.size = 0;
    }
  }
  registrations.release();
  context.restore();
}
}   // namespace f4m_14146cbb0

// @f4 0x14146de40
// GameScript::TimerEventHandler::CancelTimer   bgsgamescripttimereventhandler.cpp:616
namespace f4m_14146de50 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14146de50
{
    explicit ScopedMemoryContext_14146de50(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14146de50() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_14146de50
{
    explicit BSAutoLock_14146de50(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_14146de50() throw()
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

struct Request_14146de50
{
    void* object;               // 0x00
    uint32_t id;                // 0x08
    uint8_t flag;               // 0x0c
};

struct Table_14146de50
{
    void BSTBinaryHeap_RemoveAtImpl(Request_14146de50* request) throw();
};

struct Owner_14146de50
{
    char pad00[0x70];
    BSSpinLock lock;            // 0x70
    Table_14146de50 table;      // 0x78

    void GameScript_TimerEventHandler_CancelTimer(uint32_t id, void** object);
};

void Owner_14146de50::GameScript_TimerEventHandler_CancelTimer(uint32_t id, void** object)
{
    if (*object)
    {
        ScopedMemoryContext_14146de50 memoryContext(0x12);
        BSAutoLock_14146de50 guard(&lock);
        Request_14146de50 request;
        request.object = *object;
        request.id = id;
        request.flag = 0;
        table.BSTBinaryHeap_RemoveAtImpl(&request);
    }
}
}   // namespace f4m_14146de50

// @f4 0x14146e280
// GameScript::TimerEventHandler::CancelGameTimeTimer   bgsgamescripttimereventhandler.cpp:675
namespace f4m_14146e290 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14146e290
{
	explicit ScopedMemoryContext_14146e290(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
	~ScopedMemoryContext_14146e290() throw() { etMemContextS = saved; }

	uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_14146e290
{
	explicit BSAutoLock_14146e290(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
	~BSAutoLock_14146e290() throw()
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

struct Request_14146e290
{
	void* source;
	uint32_t value;
	uint8_t flag;
};

struct Handle_14146e290
{
	void* object;
};

struct Owner_14146e290
{
	char pad[0x70];
	BSSpinLock lock;        // 0x70
	char pad78[0x90 - 0x78];
	char table[1];          // 0x90

	void GameScript_TimerEventHandler_CancelGameTimeTimer(uint32_t value, Handle_14146e290* source);
};

void BSTBinaryHeap_RemoveAtImpl(void* table, Request_14146e290* request) throw();

void Owner_14146e290::GameScript_TimerEventHandler_CancelGameTimeTimer(uint32_t value, Handle_14146e290* source)
{
	if (source->object) {
		ScopedMemoryContext_14146e290 memoryContext(0x12);
		BSAutoLock_14146e290 guard(&lock);
		Request_14146e290 request;
		request.source = source->object;
		request.value = value;
		request.flag = 0;
		BSTBinaryHeap_RemoveAtImpl(table, &request);
	}
}
}   // namespace f4m_14146e290

// @f4 0x14146e980
// GameScript::TimerEventHandler::LoadWaitingTimer   bgsgamescripttimereventhandler.cpp:828
namespace f4m_14146e990 {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual int Seek(size_t, int) const;
    virtual int Read(size_t, void*) const;
    template<class T> int Read(T& value) const {
        __declspec(align(8)) T stored;
        int result = Read(sizeof(T), &stored);
        if (!result) value = stored;
        return result;
    }
};

struct TimerErrorContext {
    unsigned& stackID;
    int& timeOffset;
    unsigned& currentTime;
};
struct CachedErrorMessage {
    const void* vftable;
    const TimerErrorContext* Functor;
    BSFixedString sCachedValue;
};
extern void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage*);
extern void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage*);
extern void BSFixedString_ctor(BSFixedString*);
extern void BSFixedString_dtor(BSFixedString*);
extern const void* DAT_142db59c8;
extern const void* DAT_142db59e0;
namespace BSScript {
    class IVirtualMachine;
    struct VMOps {
        void (*destroy)(IVirtualMachine*, unsigned);
        void* otherMethods[60];
        void (*PostCachedErrorToLogger)(IVirtualMachine*, const CachedErrorMessage&, unsigned);
    };
    class IVirtualMachine {
    public:
        const VMOps* vtable;
        long refCount;
        void post(const TimerErrorContext& context, const void* type) {
            CachedErrorMessage message;
            BSScript_ICachedErrorMessage_ctor(&message);
            message.vftable = type;
            message.Functor = &context;
            BSFixedString_ctor(&message.sCachedValue);
            vtable->PostCachedErrorToLogger(this, message, 1);
            BSFixedString_dtor(&message.sCachedValue);
            BSScript_ICachedErrorMessage_dtor(&message);
        }
    };
}
class VMPointer {
public:
    BSScript::IVirtualMachine* pData;
    VMPointer(BSScript::IVirtualMachine* p) : pData(p) {
        if (p) _InterlockedIncrement(&p->refCount);
    }
    VMPointer(const VMPointer& rhs) : pData(rhs.pData) {
        if (pData) _InterlockedIncrement(&pData->refCount);
    }
};
template<class T> class GreaterThanOperator {};
class BSTDefaultBinaryHeap;
extern unsigned BSTBinaryHeap_MoveUp(void*, unsigned);
extern const void* DAT_142c4a948;
extern const void* DAT_142c496c8;
template<class T, class C, class H> class BSTPriorityQueue : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Push(const T& timer) {
        struct ArrayFunctor {
            const void* vftable;
            BSTArrayHeapAllocator* allocator;
        } functor = {&DAT_142c4a948, this};
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vftable = &DAT_142c496c8;
        if (index != ~0u) {
            new (static_cast<T*>(data) + index) T(timer);
            BSTBinaryHeap_MoveUp(this, index);
        }
    }
};

namespace GameScript {
class TimerEventHandler {
    void* eventHandlerVtable;
    void* singletonBase;
    class GameVM* rGameVM;
    VMPointer pVM;
    struct WaitingTimer {
        unsigned uiTargetTime;
        unsigned uiStackID;
        VMPointer pVM;
    };
    typedef BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> WaitingQueue;
    bool LoadWaitingTimer(const BSStorage&, unsigned, unsigned, WaitingQueue&);
};

// src: PC_PDB_2019 0x14146e990
bool TimerEventHandler::LoadWaitingTimer(const BSStorage& aStorage, unsigned auiCurTime, unsigned auiMaxTime, WaitingQueue& arTargetQueue)
{
    int itimeOffset = 0;
    unsigned uistackID = 0;
    bool loaded = aStorage.Read(itimeOffset) == 0 && aStorage.Read(uistackID) == 0;
    if (loaded) {
        if (auiMaxTime && static_cast<unsigned>(abs(itimeOffset)) > auiMaxTime) {
            TimerErrorContext context = {uistackID, itimeOffset, auiCurTime};
            pVM.pData->post(context, &DAT_142db59c8);
            itimeOffset = 1000;
        } else if (itimeOffset < 0 && static_cast<unsigned>(-itimeOffset) > auiCurTime) {
            TimerErrorContext context = {uistackID, itimeOffset, auiCurTime};
            pVM.pData->post(context, &DAT_142db59e0);
            itimeOffset = 1000;
        }
        BSScript::IVirtualMachine* vm = pVM.pData;
        WaitingTimer timer = {auiCurTime + itimeOffset, uistackID, vm};
        arTargetQueue.Push(timer);
        if (vm && !_InterlockedDecrement(&vm->refCount))
            vm->vtable->destroy(vm, 1);
    }
    return loaded;
}
}
}   // namespace f4m_14146e990

// @f4 0x14146ebe0
// GameScript::TimerEventHandler::LoadTimer   bgsgamescripttimereventhandler.cpp:874
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14146ebf0 {
#define BSTARRAY_SPECIAL_MEMBERS

// MemoryManager's shared buffer and its initialisation fence.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// The four class vtables the code stores.
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c4a948[];
extern const unsigned char DAT_142db59f8[];
extern const unsigned char DAT_142db5a10[];
extern const unsigned char DAT_142db5a28[];

extern void MemoryManager_UpdateInitState(void * apBuffer, unsigned int * apFence);          // MemoryManager::UpdateInitState  src: PDB 1.10.155
extern void * MemoryManager_Allocate(void * apPool, size_t auiSize, unsigned int auiAlign, bool abAligned);  // MemoryManager::Allocate  src: PDB 1.10.155
extern void MemoryManager_Deallocate(void * apPool, void * apMemory, bool abAligned);   // MemoryManager::Deallocate  src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_ctor(void * apError);                                  // BSScript::ICachedErrorMessage::ICachedErrorMessage  src: PDB 1.10.155
extern void BSScript_ICachedErrorMessage_dtor(void * apError);                                  // BSScript::ICachedErrorMessage::~ICachedErrorMessage  src: PDB 1.10.155
extern void BSFixedString_ctor(void * apString);                                 // BSFixedString::BSFixedString  src: PDB 1.10.155
extern void BSFixedString_dtor(void * apString);                                 // BSFixedString::~BSFixedString  src: PDB 1.10.155
extern void * Internal_ScriptTimer_scalar_deleting_destructor(void * apTimer, unsigned int auiFlags);         // GameScript::Internal::ScriptTimer::`scalar deleting destructor'  src: PDB 1.10.155
extern void BSTBinaryHeap_MoveUp_2(void * apHeap, unsigned int auiIndex);            // BSTBinaryHeap<...ScriptTimer...>::MoveUp  src: PDB 1.10.155

// Reference-count policy tag of the engine's smart pointer.  src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>: one raw pointer, reference counted.  src: PDB 1.10.155
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T * pPtr;
};

// BSTArray<T,BSTArrayHeapAllocator>: the heap block, the element count, then the size.  src: PDB 1.10.155
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
};

// BSTBinaryHeap<T,TCompare,TAllocator>: a comparer and the heap's array.  src: PDB 1.10.155
template <class T, class TCompare, class TAllocator>
class BSTBinaryHeap : public TCompare
{
public:
    BSTArray<T, TAllocator> HeapArray;
};

// BSTDefaultBinaryHeap<T,TCompare>  src: PDB 1.10.155
template <class T, class TCompare>
class BSTDefaultBinaryHeap : public BSTBinaryHeap<T, TCompare, BSTArrayHeapAllocator>
{
};

// BSTPriorityQueue<T,TCompare,THheap>  src: PDB 1.10.155
template <class T, class TCompare, template <class, class> class THeap>
class BSTPriorityQueue : public THeap<T, TCompare>
{
};

namespace BSScript
{
    class Object;

    // BSScript::Object: a Papyrus object. Only the reference counting is needed here.  src: PDB 1.10.155
    class Object
    {
    public:
        void IncRef();              // src: PDB 1.10.155
        unsigned int DecRef();      // src: PDB 1.10.155
        ~Object();                  // src: PDB 1.10.155
    };

    // A cached error message: the vtable, then the captured values its message is built from.  src: PDB 1.10.155
    class ICachedErrorMessage
    {
    public:
        void * __vftable;
        void * pCaptures;
    };

    // BSScript::ErrorLogger::Severity  src: PDB 1.10.155
    enum ErrorSeverity
    {
        ERR_WARNING = 1,
        ERR_ERROR = 2
    };
}

// BSStorage: the save-game byte stream.  src: PDB 1.10.155
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize();
    virtual unsigned __int64 GetPosition();
    virtual int Seek(__int64 aiOffset, int aeSeekMode);
    virtual int Read(unsigned __int64 auiSize, unsigned __int8 * apBuffer) const;
    virtual int Write(unsigned __int64 auiSize, const unsigned __int8 * apBuffer);
};

// BSScript::IVirtualMachine: the Papyrus virtual machine.  src: PDB 1.10.155
namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(void * apLoader);
        virtual void SetLinkedCallback(void * apCallback);
        virtual void Update(float afInterval);
        virtual void UpdateTasklets(float afInterval);
        virtual void SetOverstressed(bool abOverstressed);
        virtual bool IsCompletelyFrozen();
        virtual bool RegisterObjectType(unsigned int auiType, const char * apName);
        virtual bool GetScriptObjectType(const void * apName, void * apResult);
        virtual bool GetScriptObjectType_2(unsigned int auiType, void * apResult);
        virtual bool GetScriptObjectTypeNoLoad(const void * apName, void * apResult);
        virtual bool GetScriptObjectTypeNoLoad_2(unsigned int auiType, void * apResult);
        virtual bool GetTypeIDForScriptObject(const void * apName, unsigned int * apuiType);
        virtual void GetScriptObjectsWithATypeID(void * apTypes);
        virtual bool GetParentNativeType(const void * apName, void * apResult);
        virtual bool TypeIsValid(const void * apName);
        virtual bool ReloadType(const char * apName);
        virtual void TasksToJobs(void * apJobs);
        virtual void CalculateFullReloadList(const void * apTypes, void * apReloadList);
        virtual bool GetScriptStructType(const void * apName, void * apResult);
        virtual bool GetScriptStructTypeNoLoad(const void * apName, void * apResult);
        virtual bool GetChildStructTypes(const void * apName, void * apTypes);
        virtual bool CreateObject(const void * apName, const void * apInitialValues, void * apResult);
        virtual bool CreateObject_2(const void * apName, void * apResult);
        virtual bool CreateStruct(const void * apName, void * apResult);
        virtual bool CreateArray(const void * apElementType, unsigned int auiSize, void * apResult);
        virtual bool CreateArray_2(int aeElementType, const void * apStructName, unsigned int auiSize, void * apResult);
        virtual bool BindNativeMethod(void * apFunction);
        virtual void SetCallableFromTasklets(const char * apClass, const char * apFunction, const char * apParams, bool abAllowed);
        virtual void SetCallableFromTasklets_2(const char * apClass, const char * apFunction, bool abAllowed);
        virtual void ForEachBoundObject(unsigned __int64 auiHandle, const void * apFunction);
        virtual bool FindBoundObject(unsigned __int64 auiHandle, const char * apName, bool abExpected, void * apResult, bool abWait);
        virtual void MoveBoundObjects(unsigned __int64 auiFrom, unsigned __int64 auiTo);
        virtual void ResetAllBoundObjects(unsigned __int64 auiHandle);
        virtual bool CastObject(const void * apObject, const void * apTargetType, void * apResult);
        virtual void SetPropertyValue(const void * apObject, const char * apName, const void * apValue, const void * apCallback);
        virtual void GetPropertyValue(const void * apObject, const char * apName, const void * apCallback);
        virtual bool GetVariableValue(const void * apObject, unsigned int auiIndex, void * apValue);
        virtual bool GetVariableValue_2(unsigned __int64 auiHandle, const void * apName, unsigned int auiIndex, void * apValue);
        virtual bool HandleImplementsEvent(unsigned __int64 auiHandle, const void * apName);
        virtual void AddEventRelay(unsigned __int64 auiHandle, const void * apName, const void * apCallback);
        virtual void RemoveEventRelay(unsigned __int64 auiHandle, const void * apName, const void * apCallback);
        virtual void RemoveAllEventRelays(const void * apCallback);
        virtual void SendEvent(unsigned __int64 auiHandle, const void * apName, const void * apGetArgs, const void * apGetResult, const void * apCallback);
        virtual void DispatchStaticCall(const void * apClass, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual void DispatchMethodCall(const void * apObject, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual void DispatchMethodCall_2(unsigned __int64 auiHandle, const void * apClass, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual void DispatchUnboundMethodCall(unsigned __int64 auiHandle, const void * apBound, const void * apFunction, const void * apGetArgs, const void * apCallback);
        virtual bool IsWaitingOnLatent(unsigned int auiTasklet);
        virtual void ReturnFromLatent(unsigned int auiTasklet, const void * apValue);
        virtual void * GetErrorLogger();
        virtual void * GetObjectHandlePolicy();
        virtual const void * GetObjectHandlePolicy_2();
        virtual void * GetObjectBindPolicy();
        virtual const void * GetObjectBindPolicy_2();
        virtual void * GetSavePatcherInterface();
        virtual void RegisterForLogEvent(void * apSink);
        virtual void UnregisterForLogEvent(void * apSink);
        virtual void RegisterForStatsEvent(void * apSink);
        virtual void UnregisterForStatsEvent(void * apSink);
        virtual void PostCachedErrorToLogger(ICachedErrorMessage * apError, unsigned int auiType, unsigned int auiSeverity);
        virtual void PostCachedErrorToLogger_2(ICachedErrorMessage * apError, unsigned int auiSeverity);
    };

    // BSScript::IVMSaveLoadInterface: object save handles.  src: PDB 1.10.155
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual bool SaveGame(BSStorage * apStorage, const void * apReaderWriter, bool abClean);
        virtual bool LoadGame(const BSStorage * apStorage, const void * apReaderWriter, bool * apbValid, bool * apbDataValid);
        virtual void MarkSaveInvalid(BSStorage * apStorage);
        virtual unsigned short GetSaveGameVersion();
        virtual void CleanupSave();
        virtual void CleanupLoad();
        virtual void DropAllRunningData();
        virtual unsigned __int64 GetSaveHandleForObject(const Object * apObject);
        virtual void SetSaveHandleForObject(const Object * apObject, unsigned __int64 auiHandle);
        virtual bool GetObjectBySaveHandle(unsigned __int64 auiHandle, const void * apType, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> * apResult);
        virtual bool GetObjectBySaveHandle_2(unsigned __int64 auiHandle, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> * apResult) const;
    };
}

namespace GameScript
{
    namespace Internal
    {
        // GameScript::Internal::ScriptTimer: one queued timer.  src: PC_PDB_2019 0x14146ebf0
        class ScriptTimer
        {
        public:
            ~ScriptTimer();

            volatile long uiRefCount;
            unsigned int uiTargetTime;
            unsigned int uiTimerID;
            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pObject;
        };
    }
}

// GameScript::TimerEventHandler  src: PC_PDB_2019 0x14146ebf0
namespace GameScript
{
    class GameVM;

    class TimerEventHandler
    {
    public:
        // Orders the queued timers by their target time.  src: PC_PDB_2019 0x14146ebf0
        struct ScriptTimerCompare
        {
        };

        typedef BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>,
                                 ScriptTimerCompare, BSTDefaultBinaryHeap> ScriptTimerQueue;

        void * __vftable;                                                       // 0x00
        void * pUnk08;                                                          // 0x08
        GameVM * rGameVM;                                                       // 0x10
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;   // 0x18

    private:
        bool LoadTimer(BSStorage const & aStorage, BSScript::IVMSaveLoadInterface const & aSaveLoadInterface,
                       unsigned int auiCurTime, unsigned int auiMaxTime, ScriptTimerQueue & arTargetQueue,
                       bool & arDataValid);
    };
}

// The stack image the function builds: the read buffers and the three cached error messages it posts.
struct LoadTimerLocals
{
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pscriptObject;  // +0x00
    unsigned int uiTimerID;                                                            // +0x08
    int iPad0c;                                                                        // +0x0c
    int iTimeOffsetRead;                                                               // +0x10
    unsigned __int64 uiobjectSaveID;                                                   // +0x18
    BSScript::ICachedErrorMessage maxTimeError;                                        // +0x20
    BSFixedString maxTimeErrorText;                                                    // +0x30
    BSScript::ICachedErrorMessage lookupError;                                         // +0x38
    BSFixedString lookupErrorText;                                                     // +0x48
    BSScript::ICachedErrorMessage expiredError;                                        // +0x50
    BSFixedString expiredErrorText;                                                    // +0x60
    void * apLookupCaptures[1];                                                        // +0x68
    unsigned __int64 uiSaveIDRead;                                                     // +0x70
    // The allocator functor handed to BSTArrayBase::AddUninitialized, as the array builds it.
    struct
    {
        const void * pVftable;                                                         // +0x78
        void * pAllocator;                                                             // +0x80
    } arrayFunctor;
    void * apMaxTimeCaptures[3];                                                       // +0x88
    void * apExpiredCaptures[3];                                                       // +0xa0
};

// src: PC_PDB_2019 0x14146ebf0
bool GameScript::TimerEventHandler::LoadTimer(BSStorage const & aStorage,
                                              BSScript::IVMSaveLoadInterface const & aSaveLoadInterface,
                                              unsigned int auiCurTime, unsigned int auiMaxTime,
                                              GameScript::TimerEventHandler::ScriptTimerQueue & arTargetQueue,
                                              bool & arDataValid)
{
    int itimeOffset = 0;
    LoadTimerLocals locals;

    locals.uiobjectSaveID = 0;
    if (aStorage.Read(4, (unsigned __int8 *)&locals.iTimeOffsetRead) == 0)
    {
        itimeOffset = locals.iTimeOffsetRead;
        if (aStorage.Read(4, (unsigned __int8 *)&locals.uiTimerID) == 0)
        {
            if (aStorage.Read(8, (unsigned __int8 *)&locals.uiSaveIDRead) == 0)
            {
                locals.uiobjectSaveID = locals.uiSaveIDRead;
                locals.pscriptObject.pPtr = nullptr;

                if (aSaveLoadInterface.GetObjectBySaveHandle_2(locals.uiobjectSaveID, &locals.pscriptObject))
                {
                    if (auiMaxTime != 0 && (unsigned int)abs(itimeOffset) > auiMaxTime)
                    {
                        BSScript::IVirtualMachine * pVM = this->pVM.pPtr;
                        locals.apMaxTimeCaptures[0] = &locals.pscriptObject;
                        locals.apMaxTimeCaptures[1] = &itimeOffset;
                        locals.apMaxTimeCaptures[2] = &auiCurTime;
                        BSScript_ICachedErrorMessage_ctor(&locals.maxTimeError);
                        locals.maxTimeError.__vftable = (void *)DAT_142db59f8;
                        locals.maxTimeError.pCaptures = locals.apMaxTimeCaptures;
                        BSFixedString_ctor(&locals.maxTimeErrorText);
                        pVM->PostCachedErrorToLogger_2(&locals.maxTimeError, BSScript::ERR_WARNING);
                        BSFixedString_dtor(&locals.maxTimeErrorText);
                        BSScript_ICachedErrorMessage_dtor(&locals.maxTimeError);
                        itimeOffset = 1000;
                    }
                    else if (itimeOffset < 0 && (unsigned int)-itimeOffset > auiCurTime)
                    {
                        BSScript::IVirtualMachine * pVM = this->pVM.pPtr;
                        locals.apExpiredCaptures[0] = &locals.pscriptObject;
                        locals.apExpiredCaptures[1] = &itimeOffset;
                        locals.apExpiredCaptures[2] = &auiCurTime;
                        BSScript_ICachedErrorMessage_ctor(&locals.expiredError);
                        locals.expiredError.__vftable = (void *)DAT_142db5a10;
                        locals.expiredError.pCaptures = locals.apExpiredCaptures;
                        BSFixedString_ctor(&locals.expiredErrorText);
                        pVM->PostCachedErrorToLogger_2(&locals.expiredError, BSScript::ERR_WARNING);
                        BSFixedString_dtor(&locals.expiredErrorText);
                        BSScript_ICachedErrorMessage_dtor(&locals.expiredError);
                        itimeOffset = 1000;
                    }

                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    GameScript::Internal::ScriptTimer * pNewTimer = (GameScript::Internal::ScriptTimer *)
                        MemoryManager_Allocate(DAT_1438cc980, sizeof(GameScript::Internal::ScriptTimer), 0, false);
                    GameScript::Internal::ScriptTimer * pTimer;
                    if (pNewTimer != nullptr)
                    {
                        unsigned int uiTargetTime = itimeOffset + auiCurTime;
                        pNewTimer->uiRefCount = 0;
                        pNewTimer->uiTargetTime = uiTargetTime;
                        pNewTimer->uiTimerID = locals.uiTimerID;
                        pNewTimer->pObject.pPtr = locals.pscriptObject.pPtr;
                        if (locals.pscriptObject.pPtr != nullptr)
                            locals.pscriptObject.pPtr->IncRef();
                        _InterlockedIncrement(&pNewTimer->uiRefCount);
                        pTimer = pNewTimer;
                    }
                    else
                    {
                        pTimer = nullptr;
                    }

                    locals.arrayFunctor.pVftable = (const void *)DAT_142c4a948;
                    locals.arrayFunctor.pAllocator = &arTargetQueue.HeapArray;
                    unsigned int uiNewIndex = arTargetQueue.HeapArray.AddUninitialized(
                        *(BSTArrayBase::IAllocatorFunctor *)&locals.arrayFunctor,
                        arTargetQueue.HeapArray.capacity, 8);
                    locals.arrayFunctor.pVftable = (const void *)DAT_142c496c8;
                    if (uiNewIndex != 0xFFFFFFFF)
                    {
                        BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> * pSlot =
                            (BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> *)
                            arTargetQueue.HeapArray.data + uiNewIndex;
                        if (pSlot != nullptr)
                        {
                            pSlot->pPtr = pTimer;
                            if (pTimer != nullptr)
                                _InterlockedIncrement(&pTimer->uiRefCount);
                        }
                        BSTBinaryHeap_MoveUp_2(&arTargetQueue, uiNewIndex);
                    }

                    if (pTimer != nullptr)
                    {
                        if (_InterlockedDecrement(&pTimer->uiRefCount) == 0)
                            Internal_ScriptTimer_scalar_deleting_destructor(pTimer, 1);   // ScriptTimer::`scalar deleting destructor'  src: PDB 1.10.155
                    }
                }
                else
                {
                    arDataValid = false;
                    BSScript::IVirtualMachine * pVM = this->pVM.pPtr;
                    locals.apLookupCaptures[0] = &locals.uiobjectSaveID;
                    BSScript_ICachedErrorMessage_ctor(&locals.lookupError);
                    locals.lookupError.__vftable = (void *)DAT_142db5a28;
                    locals.lookupError.pCaptures = locals.apLookupCaptures;
                    BSFixedString_ctor(&locals.lookupErrorText);
                    pVM->PostCachedErrorToLogger_2(&locals.lookupError, BSScript::ERR_ERROR);
                    BSFixedString_dtor(&locals.lookupErrorText);
                    BSScript_ICachedErrorMessage_dtor(&locals.lookupError);
                }

                BSScript::Object * pScriptObject = locals.pscriptObject.pPtr;
                if (pScriptObject != nullptr)
                {
                    if (pScriptObject->DecRef() == 0)
                    {
                        pScriptObject->~Object();
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(DAT_1438cc980, pScriptObject, false);
                    }
                }
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14146ebf0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14146ef40
// GameScript::`anonymous namespace'::ScriptTimerRelayFunctor::operator()   bgsgamescripttimereventhandler.cpp:171
namespace f4m_14146ef50 {
class GameVM;
uint32_t GameScript_ScriptTimerRelayFunctor_op_call(int64_t *a1,int64_t *a2);
class GameVM {
public:
    unsigned int GetCurrentVMTime() const;
    unsigned int GetCurrentVMGameTime() const;
};

extern uint8_t * DAT_1458d3308;

uint32_t GameScript_ScriptTimerRelayFunctor_op_call(int64_t *a1,int64_t *a2)
{
    int64_t v1;
    int64_t *v2;
    uint32_t v3;
    uint32_t v4;
    float home_10;
    uint32_t home_18;

    v1 = *a2;
    v4 = 1;
    if ((v1 != 0) && (*(int64_t *)(v1 + 0x10) == *a1)) {
        if ((char)a1[2] != '\0') {
            v3 = ((GameVM *)(DAT_1458d3308))->GetCurrentVMGameTime();
            home_10 = (float)(*(int *)(v1 + 4) - v3) * 0.001f * 24.0f;
        }
        else {
            v3 = ((GameVM *)(DAT_1458d3308))->GetCurrentVMTime();
            home_10 = (float)(*(int *)(v1 + 4) - v3) * 0.001f;
        }
        home_18 = *(uint32_t *)(*a2 + 8);
        v2 = *(int64_t **)(a1[1] + 0x18);
        if (v2 == (int64_t *)0x0) {

            std::_Xbad_function_call();
        }
        v4 = (*(uint32_t (**)(int64_t *, uint32_t *, float *))(*v2 + 0x10))(v2,&home_18,&home_10);
    }
    return v4;
}
}   // namespace f4m_14146ef50

// @f4 0x14146f020
// <lambda_f46d4e0cd0fbea403f8485ff2166b3a0>::operator()   bgsgamescripttimereventhandler.cpp:220
namespace f4m_14146f030 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The engine's spin-lock acquire, written out where the compiler inlined it.
template <class T>
struct BSAutoLockInlinePolicy
{
    static __forceinline void Lock(T& arLock)
    {
        uint32_t uiThreadID = GetCurrentThreadId();
        if (arLock.owningThread == uiThreadID) {
            _InterlockedIncrement((long*)&arLock.lockCount);
        } else {
            uint32_t uiSpins = 0;
            if (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0) {
                do {
                    if (uiSpins < 10000) {
                        ++uiSpins;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) != 0);
            }
            arLock.owningThread = uiThreadID;
            _mm_mfence();
        }
    }
    static void Unlock(T& arLock) { arLock.Unlock(); }
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Variable, 0x10 bytes)
    class Variable
    {
    public:
        Variable() : uiRawType(0) { uiType = 0; pValue = 0; }
        ~Variable() { Cleanup(); }

    private:
        void Cleanup();

        union {
            uint64_t uiRawType;   // 00
            uint32_t uiType;
        };
        void* pValue;             // 08
    };
}

// the timer's script receiver (intrusively ref-counted)
class TimerTarget
{
public:
    virtual ~TimerTarget();
    virtual void VirtualSlot01(); virtual void VirtualSlot02(); virtual void VirtualSlot03(); virtual void VirtualSlot04();
    virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07(); virtual void VirtualSlot08();
    virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11(); virtual void VirtualSlot12();
    virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15(); virtual void VirtualSlot16();
    virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27(); virtual void VirtualSlot28();
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37(); virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41(); virtual void VirtualSlot42(); virtual void VirtualSlot43(); virtual void VirtualSlot44();
    virtual void VirtualSlot45(); virtual void VirtualSlot46(); virtual void VirtualSlot47(); virtual void VirtualSlot48();
    virtual void FireTimer(uint32_t auiTimerID, BSScript::Variable& arResult);   // 49

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef() { if (_InterlockedDecrement(&iRefCount) == 0) delete this; }

    long iRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { if (pObject) pObject->DecRef(); }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            if (pNew) pNew->IncRef();
            pObject = pNew;
            if (pOld) pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace TimerEventHandler
    {
        // src: PC_PDB_2019 (GameScript::TimerEventHandler::WaitingTimer, 0x10 bytes)
        struct WaitingTimer
        {
            WaitingTimer() : uiTimerID(0) {}

            uint32_t uiFireTime;                  // 00
            uint32_t uiTimerID;                   // 04
            BSTSmartPointer<TimerTarget> spTarget;   // 08
        };
    }
}

// src: PC_PDB_2019 (BSTBinaryHeap<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTArrayHeapAllocator>, reduced)
class WaitingTimerHeap : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTBinaryHeap_PopImpl();   // PopImpl

    GameScript::TimerEventHandler::WaitingTimer& Top() const { return *(GameScript::TimerEventHandler::WaitingTimer*)data; }
};

// the timer queue's shared data (its lock at 20)
struct TimerQueueData
{
    char kHeader[0x20];
    BSSpinLock kLock;   // 20
};

// Fires every waiting timer whose time has come, each outside the queue lock.
void lambda_f46d4e0c_op_call(TimerQueueData* const& arpData, WaitingTimerHeap& arTimers, uint32_t auiNow) throw()
{
    BSScript::Variable kResult;
    GameScript::TimerEventHandler::WaitingTimer kTimer;
    bool bFire;
    do {
        BSSpinLock& kLock = arpData->kLock;
        BSAutoLockInlinePolicy<BSSpinLock>::Lock(kLock);
        bFire = arTimers.size != 0 && (kTimer = arTimers.Top(), kTimer.uiFireTime <= auiNow);
        if (bFire) {
            arTimers.BSTBinaryHeap_PopImpl();
        }
        kLock.Unlock();
        if (bFire) {
            kTimer.spTarget->FireTimer(kTimer.uiTimerID, kResult);
        }
    } while (bFire);
}
}   // namespace f4m_14146f030

// @f4 0x14146f480
// <lambda_a06b4dd02a6c87285d33125163d95084>::operator()   bgsgamescripttimereventhandler.cpp:316
namespace f4m_14146f490 {
struct Source_14146f490 {
    uint32_t count;                          
    uint32_t secondary;                      
};

struct BSFixedString {
    ~BSFixedString();
    void* data;                              
};

struct Capture_14146f490 {
    Source_14146f490* source;                
    uint32_t* argument;                      
    int32_t* difference;                     
};

struct CachedErrorMessage_14146f490 {
    void** vtbl;                             
    Capture_14146f490* capture;              
    uint8_t textStorage[8];                  
};

struct MessageStream_14146f490 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(CachedErrorMessage_14146f490* message, uint32_t code);
};

struct Provider_14146f490 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    MessageStream_14146f490* stream;         
};

struct Buffer_14146f490 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint32_t* writePointer;                  
};

struct Storage_14146f490 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint32_t unk28(uint32_t size, uint32_t* value);

    uint64_t unk08Field;                     
    Buffer_14146f490* buffer;                
    uint8_t useBuffer;                       
};

struct State_14146f490 {
    uint8_t* valid;                          
    Provider_14146f490* provider;            
    Storage_14146f490* storage;              
    int32_t operator()(Source_14146f490* source, uint32_t argument, uint32_t maxDifference) const;
};

extern "C" {
extern void* DAT_142db5950[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage_14146f490* message);
void BSFixedString_ctor(BSFixedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage_14146f490* message);
uint32_t BSStorage_PrepareStreamBuffer(Storage_14146f490* storage, uint32_t size);
uint32_t BSStorage_Write(Storage_14146f490* storage, uint32_t value);
}

// src: PC_PDB_2019 0x14146f490 (<lambda_a06b4dd02a6c87285d33125163d95084>::operator(); closure type modeled as State_14146f490)
int32_t State_14146f490::operator()(Source_14146f490* source, uint32_t argument, uint32_t maxDifference) const
{
    const State_14146f490* state = this;
    if (*state->valid != 0) {
        int32_t difference = (int32_t)(source->count - argument);
        int32_t success = 1;

        if (maxDifference != 0) {
            if ((uint32_t)(difference < 0 ? -difference : difference) > maxDifference) {
                CachedErrorMessage_14146f490 message;
                Capture_14146f490 capture;

                capture.source = source;
                capture.argument = &argument;
                capture.difference = &difference;

                MessageStream_14146f490* stream = state->provider->stream;

                BSScript_ICachedErrorMessage_ctor(&message);
                message.vtbl = DAT_142db5950;
                message.capture = &capture;
                BSFixedString_ctor(reinterpret_cast<BSFixedString*>(message.textStorage));
                stream->unk1e8(&message, success);
                reinterpret_cast<BSFixedString*>(message.textStorage)->~BSFixedString();
                BSScript_ICachedErrorMessage_dtor(&message);

                difference = 1000;
            }
        }

        Storage_14146f490* storage = state->storage;
        uint32_t valueToWrite = (uint32_t)difference;

        uint32_t result;
        if (storage->useBuffer != 0 && storage->buffer != 0) {
            result = BSStorage_PrepareStreamBuffer(storage, 4);
            if (result == 0) {
                Buffer_14146f490* buffer = storage->buffer;
                uint32_t value = valueToWrite;
                uint32_t* write = buffer->writePointer;
                *write = value;
                ++buffer->writePointer;
            }
        } else {
            result = storage->unk28(4, &valueToWrite);
        }

        *state->valid = (result == 0);

        if (*state->valid != 0) {
            if (BSStorage_Write(state->storage, source->secondary) != 0)
                success = 0;
        } else {
            success = 0;
        }
        *state->valid = success;
    }
    return *state->valid != 0;
}
}   // namespace f4m_14146f490

// @f4 0x14146f6d0
// <lambda_90e938780bafed49de8dd63ebb27823a>::operator()   bgsgamescripttimereventhandler.cpp:382
namespace f4m_14146f6e0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSScript
{
    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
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
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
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
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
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
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void Unk3C();
        virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);    // 0x3d
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual uint64_t GetSaveHandle(uint64_t aHandle) const;    // 0x08
    };
}

namespace GameScript
{
    namespace Internal
    {
        // a script timer waiting to fire
        class ScriptTimer
        {
        public:
            uint32_t uiRefCount;        // +0x00
            uint32_t uiExpireTime;      // +0x04
            uint32_t uiTimerID;         // +0x08
            uint64_t hObject;           // +0x10

            uint64_t QHandle() const { return hObject; }
        };
    }

    typedef BSTSmartPointer<Internal::ScriptTimer> ScriptTimerPtr;

    class TimerEventHandler
    {
    public:
        uint64_t uiUnk00[3];                                    // +0x00
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;         // +0x18
    };
}

// the warning about a timer too far from the current time: captures the timer, the time and the difference
struct TimerDeltaLambda
{
    TimerDeltaLambda(const GameScript::ScriptTimerPtr& arspTimer, const uint32_t& aruiTime, const int32_t& ariDelta) : rspTimer(arspTimer), ruiTime(aruiTime), riDelta(ariDelta) {}

    const GameScript::ScriptTimerPtr& rspTimer;
    const uint32_t& ruiTime;
    const int32_t& riDelta;
};

// vftable of the CachedErrorMessageImpl holding the timer delta lambda
extern const void* const DAT_142db5968[];

namespace BSScript
{
    namespace Internal
    {
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        class __declspec(novtable) TimerDeltaMessage : public CachedErrorMessageBase
        {
        public:
            explicit TimerDeltaMessage(const TimerDeltaLambda& arFunctor) : CachedErrorMessageBase(DAT_142db5968), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const TimerDeltaLambda& rFunctor;   // +0x08
            BSFixedString sMessage;             // +0x10
        };
    }
}

// TimerEventHandler::SaveGame's lambda: writes one timer
struct SaveTimerLambda
{
    BSContainer::ForEachResult lambda_90e93878_op_call(const GameScript::ScriptTimerPtr& arspTimer, uint32_t auiCurrentTime, uint32_t auiMaxDelta) const throw();

    bool& rbResult;
    const GameScript::TimerEventHandler* pThis;
    BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoad;
};

// src: PC_PDB_2019 0x14146f6e0
BSContainer::ForEachResult SaveTimerLambda::lambda_90e93878_op_call(const GameScript::ScriptTimerPtr& arspTimer, uint32_t auiCurrentTime, uint32_t auiMaxDelta) const throw()
{
    rbResult = rbResult && arspTimer.pObject != 0;
    if (rbResult)
    {
        int32_t iDelta = arspTimer->uiExpireTime - auiCurrentTime;
        if (auiMaxDelta && (uint32_t)abs(iDelta) > auiMaxDelta)
        {
            TimerDeltaLambda kLambda(arspTimer, auiCurrentTime, iDelta);
            pThis->pVM->PostError(BSScript::Internal::TimerDeltaMessage(kLambda), BSScript::ErrorLogger::kWarning);
            iDelta = 1000;
        }
        rbResult = rbResult && rStorage.Write(iDelta) == BSStorageDefs::kSuccess;
        rbResult = rbResult && rStorage.Write(arspTimer->uiTimerID) == BSStorageDefs::kSuccess;
        rbResult = rbResult && rStorage.Write(rSaveLoad.GetSaveHandle(arspTimer->QHandle())) == BSStorageDefs::kSuccess;
    }
    return rbResult ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_14146f6e0

// @f4 0x14146f900
// <lambda_9bb0063a395270cebfdcc140d6668582>::operator()   bgsgamescripttimereventhandler.cpp:330
namespace f4m_14146f910 {
// A pooled, shared string.  src: shared symbol map (class name and assignment), modding community
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    void* data;
};

// A string that formats into a buffer of its own.
struct FormattedText {
    FormattedText() : text(0), length(0) {}

    void BSStringT_SPrintF(const char* format, ...);
    const char* c_str() const { return text ? text : ""; }

    char buffer[0x400];
    char* text;
    uint32_t length;
};

// The stack a wait offset was computed for.
struct StackWaitTarget {
    uint32_t target;
    uint32_t stackID;
};

// What the warning needs, each by reference.
struct WaitOffsetWarning {
    void lambda_9bb0063a_op_call(BSFixedString& message) const;

    const StackWaitTarget* stack;
    const uint32_t* current;
    const int32_t* offset;
};

// Writes the warning about a wait offset that is over the maximum.
void WaitOffsetWarning::lambda_9bb0063a_op_call(BSFixedString& message) const
{
    FormattedText text;
    text.BSStringT_SPrintF("Wait offset for stack ID %u is over the maximum - forcing to 1 second before save. (Target: %u, "
                       "Current: %u, Offset: %d)",
                       stack->stackID, stack->target, *current, *offset);
    message = text.c_str();
}
}   // namespace f4m_14146f910

// @f4 0x14146f9a0
// <lambda_f81463f1c50d4e119d7d72eac2011a9f>::operator()   bgsgamescripttimereventhandler.cpp:393
namespace f4m_14146f9b0 {
extern const char DAT_142db55f0[];
extern const char DAT_142c4bb83[];

namespace BSScript {
class Object {
public:
    void CastToString(char* apBuffer, uint32_t auiSize, bool abIncludeType) const;
};
}

class BSFixedString {
public:
    BSFixedString& operator=(const char* apData);
    const char* data;
};

template <class T>
class FixedLengthMemoryManagementPol {
public:
    T m_cBuffer[1024];
};

template <class T, int N, template <class> class AllocPol>
class BSStringT : public AllocPol<T> {
public:
    BSStringT() : pData(0), sLen(0), sMaxLen(0) {}

    int32_t SPrintF(const char* apFormat, ...);

    const char* c_str() const {
        return pData ? pData : DAT_142c4bb83;
    }

    char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad40C;
};

struct TimerEvent {
    uint32_t unk00;
    uint32_t timerId;
    uint64_t unk08;
    BSScript::Object* object;
};

struct TimerErrorFunctor {
    TimerEvent** ppEvent;
    uint32_t* pArg1;
    uint32_t* pArg2;

    void lambda_f81463f1_op_call(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x14146f9b0
void TimerErrorFunctor::lambda_f81463f1_op_call(BSFixedString& arsError) const {
    char sobjectName[1024];
    (*ppEvent)->object->CastToString(sobjectName, 1024, false);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> serrorBuffer;
    serrorBuffer.SPrintF(DAT_142db55f0, sobjectName, (*ppEvent)->timerId, *pArg1, *pArg2);
    arsError = serrorBuffer.c_str();
}
}   // namespace f4m_14146f9b0

// @f4 0x14146fa60
// <lambda_0319b62d0a329e44e2823957ccdb66c4>::operator()   bgsgamescripttimereventhandler.cpp:704
namespace f4m_14146fa70 {
struct Object_46fa70;
struct Object2_46fa70;
struct Object3_46fa70;
struct Object4_46fa70;

struct Object_46fa70
{
    void* m0;
};

struct Object2_46fa70
{
    Object3_46fa70* m0;
};

struct Object3_46fa70
{
    uint8_t pad0[0x18];
    Object4_46fa70* m18;
};

struct Object4_46fa70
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
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*, int);
};

struct StackObj20_46fa70
{
    void* m0;
    void* m8;
};

extern "C" unsigned char DAT_142db5980[1];
extern "C" void BSFixedString_ctor(void*);
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSScript_ICachedErrorMessage_ctor(void*, Object_46fa70*);
extern "C" void BSScript_ICachedErrorMessage_dtor(void*);

// src: PC_PDB_2019 0x14146fa70
int lambda_0319b62d_op_call(Object2_46fa70* apArg1, Object_46fa70* apArg2)
{
    void* tmp;
    StackObj20_46fa70 tmp2;
    unsigned char tmp3[16];
    if (apArg2->m0 != 0)
    {
        Object3_46fa70* value = apArg1->m0;
        tmp = apArg2;
        Object4_46fa70* value2 = value->m18;
        BSScript_ICachedErrorMessage_ctor(&tmp2, apArg2);
        tmp2.m0 = DAT_142db5980;
        tmp2.m8 = &tmp;
        BSFixedString_ctor(tmp3);
        value2->vf61(&tmp2, 0);
        BSFixedString_dtor(tmp3);
        BSScript_ICachedErrorMessage_dtor(&tmp2);
    }
    return 1;
}
}   // namespace f4m_14146fa70

// @f4 0x14146fb00
// <lambda_be1fd3beaa4178c037f5ad1d4bb78c74>::operator()   bgsgamescripttimereventhandler.cpp:724
namespace f4m_14146fb10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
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
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*, int);
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142db5998[];
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_ctor(void*, Object*);
void BSScript_ICachedErrorMessage_dtor(void*);

int lambda_be1fd3be_op_call(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    StackObj20 tmp2;
    unsigned char tmp3[16];
    if (apArg2->m0 != 0)
    {
        Object3* value = apArg1->m0;
        tmp = apArg2;
        Object4* value2 = value->m18;
        BSScript_ICachedErrorMessage_ctor(&tmp2, apArg2);
        tmp2.m0 = DAT_142db5998;
        tmp2.m8 = &tmp;
        BSFixedString_ctor(tmp3);
        value2->vf61(&tmp2, 0);
        BSFixedString_dtor(tmp3);
        BSScript_ICachedErrorMessage_dtor(&tmp2);
    }
    return 1;
}
}   // namespace f4m_14146fb10

// @f4 0x14146fba0
// <lambda_7b9ecf76b461d4bb6c9f88a0bb07c2e6>::operator()   bgsgamescripttimereventhandler.cpp:708
namespace f4m_14146fbb0 {
struct String_14146fbb0 {
    const char* data;
};

void BSFixedString_op_shift_left(String_14146fbb0* string, const char* str);

struct Node_14146fbb0 {
    uint32_t unk00;                   
    uint32_t unk04;                   
    uint32_t unk08;                   
    uint32_t unk0c;                   
    void* unk10;                      
};

struct Holder_14146fbb0 {
    Node_14146fbb0* node;             
};

struct Context_14146fbb0 {
    Holder_14146fbb0* holder;         
};

struct FormatState_14146fbb0 {
    char unk00[0x400];                
    const char* text;                 
    uint32_t unk404;                  
};

extern void* DAT_1458d3308;
extern float DAT_142c4b194;
extern const char DAT_142db56a0[];
extern const char DAT_142c4bb83[];

uint32_t GameVM_GetCurrentVMTime(void* value);
void BSScript_Object_CastToString(void* object, char* buffer, uint32_t size, uint32_t flags);
void BSStringT_SPrintF(FormatState_14146fbb0* state, const char* format, char* buffer, uint32_t count, ...);

void lambda_7b9ecf76_op_call(Context_14146fbb0* context, String_14146fbb0* out)
{
    FormatState_14146fbb0 state;
    char buffer[0x400];

    Node_14146fbb0* node = context->holder->node;
    int64_t delta = node->unk04 - GameVM_GetCurrentVMTime(DAT_1458d3308);
    float elapsed = (float)delta * DAT_142c4b194;

    BSScript_Object_CastToString(context->holder->node->unk10, buffer, 0x400, 0);

    state.text = 0;
    state.unk404 = 0;

    BSStringT_SPrintF(&state, DAT_142db56a0, buffer, context->holder->node->unk08, (double)elapsed);

    BSFixedString_op_shift_left(out, state.text != 0 ? state.text : DAT_142c4bb83);
}
}   // namespace f4m_14146fbb0

// @f4 0x14146fca0
// <lambda_2f99d02b5d6324ec9ca1dc646cc3ad62>::operator()   bgsgamescripttimereventhandler.cpp:728
namespace f4m_14146fcb0 {
class ScriptObject;

class BSFixedString {
public:
    BSFixedString& operator=(const char* text);
    const char* data;
};

// Game-side script virtual machine; GameVM_GetCurrentVMGameTime reads its current timer clock.
class GameScriptVM {
public:
    uint32_t GameVM_GetCurrentVMGameTime();
};

extern GameScriptVM* DAT_1458d3308;
extern const char DAT_142c4bb83[];  // ""

// Writes the object's display name into buffer.
void BSScript_Object_CastToString(ScriptObject* object, char* buffer, uint32_t bufferSize, uint32_t flags);

// String with 1024 characters of inline storage.
struct FixedString1024 {
    char buffer[1024];
    char* data;      // +0x400
    uint16_t size;   // +0x408
    uint16_t maxSize;

    FixedString1024() : data(0), size(0), maxSize(0) {}
    int BSStringT_SPrintF(const char* format, ...);
    const char* c_str() const { return data ? data : DAT_142c4bb83; }
};

// Registered script timer.
struct ScriptTimer {
    uint32_t unk00;
    uint32_t expireTime;  // +0x04
    uint32_t timerID;     // +0x08
    uint32_t unk0C;
    ScriptObject* object;  // +0x10
};

// Describes one timer for a listing: object name, id and hours left.
struct TimerDescriber {
    ScriptTimer* const* timer;

    void lambda_2f99d02b_op_call(BSFixedString& text);
};

void TimerDescriber::lambda_2f99d02b_op_call(BSFixedString& text) {
    ScriptTimer* current = *timer;
    float hoursLeft = static_cast<float>(current->expireTime - DAT_1458d3308->GameVM_GetCurrentVMGameTime()) * 0.001f * 24.0f;
    char name[1024];
    BSScript_Object_CastToString((*timer)->object, name, sizeof(name), 0);
    FixedString1024 line;
    line.BSStringT_SPrintF("\t%s ID: %u - %.2f hours left", name, (*timer)->timerID, static_cast<double>(hoursLeft));
    text = line.c_str();
}
}   // namespace f4m_14146fcb0

// @f4 0x14146fda0
// <lambda_be00e65bd0d4d0520ac6b10f3ee9f384>::operator()   bgsgamescripttimereventhandler.cpp:776
namespace f4m_14146fdb0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_be00e65b_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF(&buffer, "%sTimers:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14146fdb0

// @f4 0x14146fe30
// <lambda_94ff71a31b8f54ca562cb422e1728d90>::operator()   bgsgamescripttimereventhandler.cpp:788
namespace f4m_14146fe40 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142db56f0[];
extern unsigned char DAT_142db56f8[];
extern unsigned char DAT_142db5a68[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
int BSFixedString_QLength(__int64);
__int64 BSScript_Object_GetHandle(__int64, __int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError(__int64, __int64, int);
unsigned char BSScript_IsTypeOrParentType(__int64, __int64);

int lambda_94ff71a3_op_call(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
    } locals;
    unsigned int value;
    __int64 value2;
    int value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 value11;
    unsigned int result;
    __int64 ptr = *(__int64*)obj2;
    if (ptr != 0) {
        value = *(int*)((char*)obj + 0x20);
        value2 = *(__int64*)obj;
        value3 = value;
        value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x18) + 0x40);
        value5 = *(__int64*)((char*)obj + 8);
        value6 = *(__int64*)((char*)obj + 0x10);
        value7 = *(__int64*)((char*)ptr + 0x10);
        value8 = value4 != 0 ? value4 : (__int64)DAT_142c4bb83;
        if (value7 != 0) {
            if (BSScript_Object_GetHandle(value7, value4) == value2) {
                if ((unsigned int)BSFixedString_QLength(value5) != 0) {
                    if (BSScript_IsTypeOrParentType(value5, *(__int64*)((char*)ptr + 0x10)) == 0) {
                        result = 1;
                        return result;
                    }
                }
                value9 = (__int64)&locals;
                locals.fourth = value8;
                locals.fifth = (__int64)DAT_142db56f8;
                locals.eighth = ptr;
                locals.sixth = (__int64)DAT_142db56f0;
                locals.seventh = (__int64)&value3;
                BSScript_ICachedErrorMessage_ctor(value9);
                locals.first = (__int64)DAT_142db5a68;
                value10 = (__int64)&locals.fourth;
                value11 = (__int64)&locals.third;
                locals.second = value10;
                BSFixedString_ctor(value11);
                BSScript_ErrorLogger_PostCachedError(value6, (__int64)&locals, 0);
                BSFixedString_dtor((__int64)&locals.third);
                BSScript_ICachedErrorMessage_dtor((__int64)&locals);
            }
        }
        result = 1;
        return result;
    }
    return 1;
}
}   // namespace f4m_14146fe40

// @f4 0x14146ffa0
// <lambda_bab574268cb800198f98d1b3880b9e46>::operator()   bgsgamescripttimereventhandler.cpp:803
namespace f4m_14146ffb0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142ce0258[];
extern unsigned char DAT_142db5708[];
extern unsigned char DAT_142db5a80[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
int BSFixedString_QLength(__int64);
__int64 BSScript_Object_GetHandle(__int64, __int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError(__int64, __int64, int);
unsigned char BSScript_IsTypeOrParentType(__int64, __int64);

int lambda_bab57426_op_call(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
    } locals;
    unsigned int value;
    __int64 value2;
    int value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 value11;
    unsigned int result;
    __int64 ptr = *(__int64*)obj2;
    if (ptr != 0) {
        value = *(int*)((char*)obj + 0x20);
        value2 = *(__int64*)obj;
        value3 = value;
        value4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x18) + 0x40);
        value5 = *(__int64*)((char*)obj + 8);
        value6 = *(__int64*)((char*)obj + 0x10);
        value7 = *(__int64*)((char*)ptr + 0x10);
        value8 = value4 != 0 ? value4 : (__int64)DAT_142c4bb83;
        if (value7 != 0) {
            if (BSScript_Object_GetHandle(value7, value4) == value2) {
                if ((unsigned int)BSFixedString_QLength(value5) != 0) {
                    if (BSScript_IsTypeOrParentType(value5, *(__int64*)((char*)ptr + 0x10)) == 0) {
                        result = 1;
                        return result;
                    }
                }
                value9 = (__int64)&locals;
                locals.fourth = value8;
                locals.fifth = (__int64)DAT_142db5708;
                locals.eighth = ptr;
                locals.sixth = (__int64)DAT_142ce0258;
                locals.seventh = (__int64)&value3;
                BSScript_ICachedErrorMessage_ctor(value9);
                locals.first = (__int64)DAT_142db5a80;
                value10 = (__int64)&locals.fourth;
                value11 = (__int64)&locals.third;
                locals.second = value10;
                BSFixedString_ctor(value11);
                BSScript_ErrorLogger_PostCachedError(value6, (__int64)&locals, 0);
                BSFixedString_dtor((__int64)&locals.third);
                BSScript_ICachedErrorMessage_dtor((__int64)&locals);
            }
        }
        result = 1;
        return result;
    }
    return 1;
}
}   // namespace f4m_14146ffb0

// @f4 0x141470170
// <lambda_7e5af3061aa52fb97c445fc26b0193f4>::operator()   bgsgamescripttimereventhandler.cpp:838
namespace f4m_141470180 {
extern const char DAT_142db5720[];
extern const char DAT_142c4bb83[];

struct StringFormatter
{
    char buffer[0x400];
    const char* result;
    uint32_t unknown408;
};

void BSStringT_SPrintF(StringFormatter* formatter, const char* format, uint32_t first, uint32_t second, uint32_t third);

class BSFixedString
{
public:
    BSFixedString& operator=(const char* source);
    const char* data;
};

struct Params
{
    const uint32_t* first;
    const uint32_t* second;
    const uint32_t* third;
};

void lambda_7e5af306_op_call(Params* object, BSFixedString* output)
{
    StringFormatter formatter;
    formatter.result = nullptr;
    formatter.unknown408 = 0;

    BSStringT_SPrintF(&formatter, DAT_142db5720, *object->first, *object->second, *object->third);

    *output = formatter.result ? formatter.result : DAT_142c4bb83;
}
}   // namespace f4m_141470180

// @f4 0x141470200
// <lambda_2a1f1212fcf0357e9924e7804aa85ce9>::operator()   bgsgamescripttimereventhandler.cpp:850
namespace f4m_141470210 {
extern const char DAT_142db5790[];
extern const char DAT_142c4bb83[];

struct StringFormatter
{
    char buffer[0x400];
    const char* result;
    uint32_t unknown408;
};

void BSStringT_SPrintF(StringFormatter* formatter, const char* format, uint32_t first, uint32_t second, uint32_t third);

class BSFixedString
{
public:
    BSFixedString& operator=(const char* source);
    const char* data;
};

struct Params
{
    const uint32_t* first;
    const uint32_t* second;
    const uint32_t* third;
};

void lambda_2a1f1212_op_call(Params* object, BSFixedString* output)
{
    StringFormatter formatter;
    formatter.result = nullptr;
    formatter.unknown408 = 0;

    BSStringT_SPrintF(&formatter, DAT_142db5790, *object->first, *object->second, *object->third);

    *output = formatter.result ? formatter.result : DAT_142c4bb83;
}
}   // namespace f4m_141470210

// @f4 0x141470290
// <lambda_92d8ddaf25214a20908aab7e314e4c1e>::operator()   bgsgamescripttimereventhandler.cpp:889
namespace f4m_1414702a0 {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

extern const char DAT_142c4bb83[];

// A formatted string built in a fixed 1 KB buffer.
struct ScratchString {
    ScratchString() : data(0), length(0) {}
    const char* c_str() const;

    char buffer[0x400];
    const char* data;
    uint32_t length;
};

inline const char* ScratchString::c_str() const { return data ? data : DAT_142c4bb83; }

extern const char DAT_142db5810[];
void BSScript_Object_CastToString(void* source, char* buffer, uint32_t size, uint32_t flags);
void BSStringT_SPrintF(ScratchString* string, const char* format, const char* text, uint32_t first, uint32_t second);

struct LabelSource {
    void** owner;
    uint32_t* first;
    uint32_t* second;
};

// Formats the owner's text with the two numbers into label.
void lambda_92d8ddaf_op_call(LabelSource* source, BSFixedString* label) {
    char text[0x400];
    BSScript_Object_CastToString(*source->owner, text, sizeof(text), 0);
    ScratchString formatted;
    BSStringT_SPrintF(&formatted, DAT_142db5810, text, *source->first, *source->second);
    *label = formatted.c_str();
}
}   // namespace f4m_1414702a0

// @f4 0x141470350
// <lambda_ad594db728bdf1959169d84e8940b2d9>::operator()   bgsgamescripttimereventhandler.cpp:903
namespace f4m_141470360 {
extern const char DAT_142db5880[];
extern const char DAT_142c4bb83[];

class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    void* data;
};

struct FormName;
void BSScript_Object_CastToString(FormName* form, char* buffer, uint32_t size, uint32_t flags);

struct StackString {
    __forceinline StackString() : heap(0), length(0) {}

    __forceinline const char* c_str() const {
        return heap ? heap : DAT_142c4bb83;
    }

    char buffer[0x400];
    char* heap;
    uint32_t length;
};

void BSStringT_SPrintF(StackString* out, const char* format, ...);

struct NameFormatter {
    void lambda_ad594db7_op_call(BSFixedString& out);

    FormName** form;
    const uint32_t* first;
    const uint32_t* second;
};

// Builds the display name into out.
void NameFormatter::lambda_ad594db7_op_call(BSFixedString& out) {
    char name[0x400];
    BSScript_Object_CastToString(*form, name, 0x400, 0);
    StackString text;
    BSStringT_SPrintF(&text, DAT_142db5880, name, *first, *second);
    out = text.c_str();
}
}   // namespace f4m_141470360

// @f4 0x141470400
// <lambda_914ba33a265437568f0efb69f8922606>::operator()   bgsgamescripttimereventhandler.cpp:922
namespace f4m_141470410 {
extern "C" {
    extern const char DAT_142db5900[];
    extern const char DAT_142c4bb83[];
    void BSStringT_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_op_shift_left(void* dst, const char* s);
}

struct _FmtBuf_141470410 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141470410() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141470410(void*** a, void* dst) {
    _FmtBuf_141470410 b;
    BSStringT_SPrintF(&b, DAT_142db5900, **a);
    BSFixedString_op_shift_left(dst, b.CStr());
}
}   // namespace f4m_141470410

// @f4 0x141470470
// <lambda_8c9895225a90d73e74c274a2ba5db1bd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141470480 {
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
bool lambda_8c989522_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141470480

// @f4 0x1414704f0
// <lambda_b3c7e5b4b40c46a37639e50c1b4b29a4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141470500 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b3c7e5b4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141470500

// @f4 0x141470580
// <lambda_7878732c7a75ec2a31b0b78fafbd0180>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141470590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7878732c_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141470590

// @f4 0x1414705a0
// <lambda_7878732c7a75ec2a31b0b78fafbd0180>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1414705b0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_7878732c(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1414705b0

// @f4 0x1414705f0
// <lambda_e3e7217ee4c5a4321ad0684cbd886a7d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141470600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e3e7217e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141470600

// @f4 0x141470640
// <lambda_e3e7217ee4c5a4321ad0684cbd886a7d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141470650 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e3e7217e(ManagedObject* const& object)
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
}   // namespace f4m_141470650

// @f4 0x1414706d0
// <lambda_a066242f84b30c708d1a072e17408fc6>::operator()   bgsgamescripttimereventhandler.cpp:71
namespace f4m_1414706e0 {
// lambda_a066242f_op_call: builds the description of a script timer ("<prefix><kind> <name> timer (ID n)
// with x.xx <unit> left") into a fixed string.

struct ScriptTimer
{
    unsigned char pad00[0x4];
    unsigned int expiry;
    unsigned int id;
    unsigned char pad0c[0x4];
    void* owner;
};

struct TimerFormatBuffer
{
    char inlineText[0x400];
    char* text;
    unsigned int length;
};

void BSScript_Object_CastToString(void* a_owner, char* a_out, unsigned int a_size, int a_unk);
void BSStringT_SPrintF(TimerFormatBuffer* a_buffer, const char* a_format, ...);
void BSFixedString_op_shift_left(void* a_out, const char* a_text);

extern float DAT_142c4b194;

struct TimerMessageCapture
{
    void lambda_a066242f_op_call(void* a_out);

    const char* prefix;
    const char* kind;
    const char* unit;
    unsigned int* now;
    ScriptTimer* timer;
};

void TimerMessageCapture::lambda_a066242f_op_call(void* a_out)
{
    unsigned int remaining = timer->expiry - *now;
    char ownerName[0x400];
    BSScript_Object_CastToString(timer->owner, ownerName, 0x400, 0);
    TimerFormatBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF(&buffer, "%s%s %s timer (ID %u) with %.2f %s left", prefix, ownerName, kind, timer->id,
                  static_cast<double>(static_cast<float>(remaining) * DAT_142c4b194), unit);
    BSFixedString_op_shift_left(a_out, buffer.text ? buffer.text : "");
}
}   // namespace f4m_1414706e0

// @f4 0x1414707e0
// <lambda_5ae28fa059d9cdc200eef8150ccfbbd7>::operator()   bgsgamescripttimereventhandler.cpp:71
namespace f4m_1414707f0 {
class BSFixedString {
 const char* pData;
public:BSFixedString& operator=(const char*);
};
template<class T,int Length>class FixedLengthMemoryManagementPol {
protected:T pMemberString[Length];
};
template<class T,int Length,template<class,int>class Policy>class BSStringT:public Policy<T,Length> {
public:T* pString;unsigned short sLen,sMaxLen;
 BSStringT():pString(0),sLen(0),sMaxLen(0){}
 int SPrintF(const char*,...);
 const T* c_str()const;
};
extern const char DAT_142c4bb83[];
template<class T,int Length,template<class,int>class Policy>
const T* BSStringT<T,Length,Policy>::c_str()const{return pString?pString:DAT_142c4bb83;}
namespace BSScript {class Object {public:void CastToString(char*,unsigned int,bool)const;};}
struct TimerRecord {
 unsigned int timerState,expiryTime,timerID;
 BSScript::Object* object;
};
struct TimerDescription {
 const char* prefix;const char* kind;const char* units;
 const unsigned int& currentTime;const TimerRecord& timer;
 void operator()(BSFixedString&)const;
};
// src: PC_PDB_2019 0x1414707f0
// src: reasoned TimerDescription name for the timer-formatting closure
void TimerDescription::operator()(BSFixedString& arMessage)const {
 unsigned int remainingTicks=timer.expiryTime-currentTime;
 float remaining=static_cast<float>(remainingTicks)*0.001f;
 char objectName[1024];
 timer.object->CastToString(objectName,sizeof(objectName),false);
 BSStringT<char,1024,FixedLengthMemoryManagementPol> buffer;
 buffer.SPrintF("%s%s %s timer (ID %u) with %.2f %s left",prefix,objectName,kind,timer.timerID,static_cast<double>(remaining*24.0f),units);
 arMessage=buffer.c_str();
}
}   // namespace f4m_1414707f0

// @f4 0x1414708f0
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::ConditionalRemoveImpl<GameSc   bstbinaryheap.inl:204
namespace f4m_141470900 {
namespace GameScript {
namespace Internal {
class ScriptTimer {
public:
    volatile long uiRefCount;
    uint32_t uiTimerId;
    uint64_t uiFireTime;
    const void* pObject;
};
}
namespace TimerEventHandler {
struct ScriptTimerCompare {};
}
namespace {
struct RemoveTimerItemWithObjectFunctor {
    const void* pObject;
    bool operator()(const GameScript::Internal::ScriptTimer* apTimer) const {
        return apTimer->pObject == pObject;
    }
};
}
}

extern "C" void* Internal_ScriptTimer_scalar_deleting_destructor(GameScript::Internal::ScriptTimer* apTimer, uint32_t auiFlags);
uint32_t BSTBinaryHeap_MoveDown(void* apHeap, uint32_t auiIndex);

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            Internal_ScriptTimer_scalar_deleting_destructor(apPtr, 1);
        }
    }
};

template <class T, template <class> class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (pPtr) {
            RM<T>::Release(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    void Swap(BSTSmartPointer& arOther) {
        T* pTemp = pPtr;
        pPtr = arOther.pPtr;
        arOther.pPtr = pTemp;
    }
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
    uint32_t QSize() const { return size; }
    bool IsValidIndex(uint32_t auiIndex) const {
        if (auiIndex < size) {
            return true;
        }
        return false;
    }
    void PopBack() {
        (*this)[size - 1].~T();
        --size;
    }
};

template <class T, class Compare, class Allocator = BSTArrayHeapAllocator>
class BSTBinaryHeap : public Compare {
public:
    BSTArray<T, Allocator> HeapArray;

    template <class Functor>
    uint32_t ConditionalRemoveImpl(const Functor& arFunctor);
};

// src: PC_PDB_2019 0x141470900
template <class T, class Compare, class Allocator>
template <class Functor>
uint32_t BSTBinaryHeap<T, Compare, Allocator>::ConditionalRemoveImpl(const Functor& arFunctor)
{
    uint32_t uiRemoved = 0;
    for (uint32_t uiIndex = 0; HeapArray.IsValidIndex(uiIndex); ++uiIndex) {
        if (arFunctor(HeapArray[uiIndex])) {
            uint32_t uiLast = HeapArray.QSize() - 1;
            if (uiIndex == uiLast) {
                HeapArray.PopBack();
                ++uiRemoved;
                continue;
            }
            HeapArray[uiIndex].Swap(HeapArray[uiLast]);
            HeapArray.PopBack();
            BSTBinaryHeap_MoveDown(this, uiIndex);
            ++uiRemoved;
        }
    }
    return uiRemoved;
}

template uint32_t BSTBinaryHeap<
    BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>,
    GameScript::TimerEventHandler::ScriptTimerCompare,
    BSTArrayHeapAllocator>::ConditionalRemoveImpl<GameScript::RemoveTimerItemWithObjectFunctor>(
        const GameScript::RemoveTimerItemWithObjectFunctor& arFunctor);
}   // namespace f4m_141470900

// @f4 0x141470a50
// GameScript::Internal::ScriptTimer::DumpToLogIfMatches<<lambda_5d47a03d0bf09411532b7a5dc050b63b> >   bgsgamescripttimereventhandler.cpp:65
namespace f4m_141470a60 {
extern "C" {
void BSFixedString_ctor(void*) throw();
void BSFixedString_dtor(void*) throw();
uint32_t BSFixedString_QLength(void*) throw();
uint64_t BSScript_Object_GetHandle(void*) throw();
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSScript_ErrorLogger_PostCachedError(void*, void*, int) throw();
bool BSScript_IsTypeOrParentType(void*, void*) throw();
}

extern "C" const void* DAT_142db5a80[];

struct Object
{
    uint8_t pad0[0x10];
    void* owner;
};

struct Capture
{
    void* arg2;
    void* arg3;
    void* arg4;
    void* arg8;
    void* arg1;
};

struct Locals
{
    uint8_t message[0x10];
    uint8_t name[0x8];
    Capture capture;
};

extern "C" void Internal_ScriptTimer_DumpToLogIfMatches(Object* arg1, void* arg2, void* arg3, void* arg4, uint64_t arg5, void* arg6, void* arg7, void* arg8)
{
    if (arg1->owner != 0 && BSScript_Object_GetHandle(arg1->owner) == arg5)
    {
        if (BSFixedString_QLength(arg6) == 0 || BSScript_IsTypeOrParentType(arg6, arg1->owner) != 0)
        {
            Locals locals;
            void* arg8Value = arg8;

            locals.capture.arg2 = arg2;
            locals.capture.arg3 = arg3;
            locals.capture.arg4 = arg4;
            locals.capture.arg1 = arg1;
            locals.capture.arg8 = arg8Value;

            BSScript_ICachedErrorMessage_ctor(locals.message);
            *(const void**)(locals.message) = DAT_142db5a80;
            *(void**)(locals.message + 8) = &locals.capture;
            BSFixedString_ctor(locals.name);
            BSScript_ErrorLogger_PostCachedError(arg7, locals.message, 0);
            BSFixedString_dtor(locals.name);
            BSScript_ICachedErrorMessage_dtor(locals.message);
        }
    }
}
}   // namespace f4m_141470a60

// @f4 0x141470b50
// GameScript::Internal::ScriptTimer::DumpToLogIfMatches<<lambda_db3fb6662bc33d4f2a8cc0b0f0fcee44> >   bgsgamescripttimereventhandler.cpp:65
namespace f4m_141470b60 {
extern "C" {
void BSFixedString_ctor(void*) throw();
void BSFixedString_dtor(void*) throw();
uint32_t BSFixedString_QLength(void*) throw();
uint64_t BSScript_Object_GetHandle(void*) throw();
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSScript_ErrorLogger_PostCachedError(void*, void*, int) throw();
bool BSScript_IsTypeOrParentType(void*, void*) throw();
}

extern "C" const void* DAT_142db5a68[];

struct Object
{
    uint8_t pad0[0x10];
    void* owner;
};

struct Capture
{
    void* arg2;
    void* arg3;
    void* arg4;
    void* arg8;
    void* arg1;
};

struct Locals
{
    uint8_t message[0x10];
    uint8_t name[0x8];
    Capture capture;
};

extern "C" void Internal_ScriptTimer_DumpToLogIfMatches_2(Object* arg1, void* arg2, void* arg3, void* arg4, uint64_t arg5, void* arg6, void* arg7, void* arg8)
{
    if (arg1->owner != 0 && BSScript_Object_GetHandle(arg1->owner) == arg5)
    {
        if (BSFixedString_QLength(arg6) == 0 || BSScript_IsTypeOrParentType(arg6, arg1->owner) != 0)
        {
            Locals locals;
            void* arg8Value = arg8;

            locals.capture.arg2 = arg2;
            locals.capture.arg3 = arg3;
            locals.capture.arg4 = arg4;
            locals.capture.arg1 = arg1;
            locals.capture.arg8 = arg8Value;

            BSScript_ICachedErrorMessage_ctor(locals.message);
            *(const void**)(locals.message) = DAT_142db5a68;
            *(void**)(locals.message + 8) = &locals.capture;
            BSFixedString_ctor(locals.name);
            BSScript_ErrorLogger_PostCachedError(arg7, locals.message, 0);
            BSFixedString_dtor(locals.name);
            BSScript_ICachedErrorMessage_dtor(locals.message);
        }
    }
}
}   // namespace f4m_141470b60

// @f4 0x141470c50
// Find<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTSmartP   bstarrayalg.h:197
namespace f4m_141470c60 {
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
}   // namespace f4m_141470c60

// @f4 0x141470ca0
// Find<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_141470cb0 {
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
}   // namespace f4m_141470cb0

// @f4 0x141470d00
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::FindImpl<GameScript::`anonym   bstbinaryheap.inl:239
namespace f4m_141470d10 {
namespace BSScript {
    struct Object;
}

extern "C" void Internal_ScriptTimer_scalar_deleting_destructor(void* pTimer, unsigned int flags);

namespace GameScript {
    namespace Internal {
        struct ScriptTimer { // src: PDB 1.10.155
            volatile long refCount;
            uint32_t uiTargetTime;
            uint32_t uiTimerID;
            const BSScript::Object* pObject;
        };
    }
}

template <class T>
struct BSTSmartPointer { // src: PDB 1.10.155
    T* pPtr;

    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* newPtr = other.pPtr;
        T* oldPtr = pPtr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                _InterlockedIncrement(&newPtr->refCount);
            }
            pPtr = newPtr;
            if (oldPtr) {
                if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                    Internal_ScriptTimer_scalar_deleting_destructor(oldPtr, 1);
                }
            }
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
};

namespace GameScript {
    struct FindTimerItemWithObjectAndIDFunctor { // src: PDB 1.10.155
        const BSScript::Object* TargetObj;
        uint32_t uiTimerID;
        bool bFound;

        bool operator()(const BSTSmartPointer<Internal::ScriptTimer>& timer) {
            bool match = (timer->pObject == TargetObj && timer->uiTimerID == uiTimerID);
            bFound = bFound || match;
            return match;
        }
    };
}

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* entries() const { return static_cast<T*>(data); }
    T& operator[](uint32_t i) const { return entries()[i]; }
};

struct BSTBinaryHeap { // src: PDB 1.10.155
    BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer>> HeapArray;

    bool FindImpl(
        GameScript::FindTimerItemWithObjectAndIDFunctor& arFunctor,
        BSTSmartPointer<GameScript::Internal::ScriptTimer>* arElement);
};

// BSTBinaryHeap::FindImpl // src: PDB 1.10.155
bool BSTBinaryHeap::FindImpl(
    GameScript::FindTimerItemWithObjectAndIDFunctor& arFunctor,
    BSTSmartPointer<GameScript::Internal::ScriptTimer>* arElement)
{
    uint32_t foundIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < HeapArray.size && foundIndex == (uint32_t)-1; ++i) {
        if (arFunctor(HeapArray[i])) {
            foundIndex = i;
        }
    }

    bool found = (foundIndex != (uint32_t)-1);
    if (found) {
        *arElement = HeapArray[foundIndex];
    }
    return found;
}
}   // namespace f4m_141470d10

// @f4 0x141470e20
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_0319b62d0a329e44e2823957ccdb66c4> >   bstarray.h:712
namespace f4m_141470e30 {
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSFixedString_ctor(void*) throw();
void BSFixedString_dtor(void*) throw();
extern uint8_t DAT_142db5980;

class ErrorLogger {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void pad17();
    virtual void pad18();
    virtual void pad19();
    virtual void pad20();
    virtual void pad21();
    virtual void pad22();
    virtual void pad23();
    virtual void pad24();
    virtual void pad25();
    virtual void pad26();
    virtual void pad27();
    virtual void pad28();
    virtual void pad29();
    virtual void pad30();
    virtual void pad31();
    virtual void pad32();
    virtual void pad33();
    virtual void pad34();
    virtual void pad35();
    virtual void pad36();
    virtual void pad37();
    virtual void pad38();
    virtual void pad39();
    virtual void pad40();
    virtual void pad41();
    virtual void pad42();
    virtual void pad43();
    virtual void pad44();
    virtual void pad45();
    virtual void pad46();
    virtual void pad47();
    virtual void pad48();
    virtual void pad49();
    virtual void pad50();
    virtual void pad51();
    virtual void pad52();
    virtual void pad53();
    virtual void pad54();
    virtual void pad55();
    virtual void pad56();
    virtual void pad57();
    virtual void pad58();
    virtual void pad59();
    virtual void pad60();
    virtual void Log(void* msg, uint32_t sev) throw();
};

struct Holder {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    ErrorLogger* logger;
};

struct Param2 {
    Holder* holder;
};

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct CachedErrorMessage {
    void* vtbl;
    void* func;
    const char* str;
};

int BSTArray_ForEach(PtrArray* arr, Param2* p2)
{
    for (void*& item : *arr) {
        if (item) {
            void* lam = &item;
            ErrorLogger* logger = p2->holder->logger;
            CachedErrorMessage msg;
            BSScript_ICachedErrorMessage_ctor(&msg);
            msg.vtbl = &DAT_142db5980;
            msg.func = &lam;
            BSFixedString_ctor(&msg.str);
            logger->Log(&msg, 0);
            BSFixedString_dtor(&msg.str);
            BSScript_ICachedErrorMessage_dtor(&msg);
        }
    }
    return 1;
}
}   // namespace f4m_141470e30

// @f4 0x141470ef0
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::ForEach<<lambda_4a5d0a47ca42ce0d4052daa9813fe014> >   bstarray.h:712
namespace f4m_141470f00 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Visitor
{
    void* unknown000;
    uint32_t* unknown008;
};

uint32_t lambda_a06b4dd0_op_call(void* context, Element* element, uint32_t value, int milliseconds);

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_2(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_2(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = lambda_a06b4dd0_op_call(visitor->unknown000, element, *visitor->unknown008, 0x5265c00);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141470f00

// @f4 0x141470f80
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_69e0c315c12a9c15760a091692c26377> >   bstarray.h:712
namespace f4m_141470f90 {
struct Item;
struct VisitContext;

struct Visitor
{
    VisitContext* context;
    const uint32_t* mode;
};

uint32_t lambda_90e93878_op_call(VisitContext* context, Item* const* item, uint32_t mode, void* output);

struct ItemArray
{
    Item** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Item** GetIterator(uint32_t index)
    {
        Item** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    uint32_t BSTArray_ForEach_3(Visitor* visitor);
};

uint32_t ItemArray::BSTArray_ForEach_3(Visitor* visitor)
{
    Item** current = GetIterator(0);
    Item** end = GetIterator(count);
    uint32_t result = 1;
    while (current != end)
    {
        result = lambda_90e93878_op_call(visitor->context, current, *visitor->mode, 0);
        if (result != 1)
            break;
        ++current;
    }
    return result;
}
}   // namespace f4m_141470f90

// @f4 0x141471010
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_94ff71a31b8f54ca562cb422e1728d90> >   bstarray.h:712
namespace f4m_141471020 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_94ff71a3_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_4(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_94ff71a3_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141471020

// @f4 0x141471090
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_a8c9ec5aa50a2fd70739e714a31e2ba6> >   bstarray.h:712
namespace f4m_1414710a0 {
struct Visitor_1414710a0
{
    void* context;
    int* value;
};

int lambda_90e93878_op_call(void* context, void** item, int value, uint32_t flags);

struct ItemList_1414710a0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_5(Visitor_1414710a0* visitor);
};

int ItemList_1414710a0::BSTArray_ForEach_5(Visitor_1414710a0* visitor)
{
    void** it = begin();
    void** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = lambda_90e93878_op_call(visitor->context, it, *visitor->value, 0x5265c00);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1414710a0

// @f4 0x141471120
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::ForEach<<lambda_b55d5a492fe96d25e7fdd11101dbedad> >   bstarray.h:712
namespace f4m_141471130 {
struct Element_141471130
{
    char bytes[0x10];
};

struct Context_141471130
{
    void* owner;                // 0x00
    uint32_t* key;             // 0x08
};

int lambda_a06b4dd0_op_call(void* owner, Element_141471130* element, uint32_t key, void* extra);

struct ElementList_141471130
{
    Element_141471130* data;    // 0x00
    char pad08[8];
    uint32_t size;              // 0x10

    Element_141471130* begin() { return size == 0 ? 0 : data; }
    Element_141471130* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_6(Context_141471130* context);
};

// Visits every element; stops at the first result other than 1 and returns it.
int ElementList_141471130::BSTArray_ForEach_6(Context_141471130* context)
{
    Element_141471130* it = begin();
    Element_141471130* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = lambda_a06b4dd0_op_call(context->owner, it, *context->key, 0);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141471130

// @f4 0x1414711b0
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_bab574268cb800198f98d1b3880b9e46> >   bstarray.h:712
namespace f4m_1414711c0 {
struct ArrayItem;

struct ItemVisitor {
    int lambda_bab57426_op_call(ArrayItem* const& item);
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    ArrayItem** begin() {
        ArrayItem** first = 0;
        if (size)
            first = static_cast<ArrayItem**>(data);
        return first;
    }
    ArrayItem** end() {
        ArrayItem** last = 0;
        if (size)
            last = static_cast<ArrayItem**>(data) + size;
        return last;
    }

    int BSTArray_ForEach_7(ItemVisitor& visitor);
};

// Visits every item until the visitor returns something other than 1.
int ItemArray::BSTArray_ForEach_7(ItemVisitor& visitor) {
    int result = 1;
    for (ArrayItem*& item : *this) {
        result = visitor.lambda_bab57426_op_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1414711c0

// @f4 0x141471230
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_be1fd3beaa4178c037f5ad1d4bb78c74> >   bstarray.h:712
namespace f4m_141471240 {
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSFixedString_ctor(void*) throw();
void BSFixedString_dtor(void*) throw();
extern unsigned char DAT_142db5998[];

class ErrorLogger {
public:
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
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void Log(void*, int) throw();
};

struct Holder {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    ErrorLogger* logger;
};

struct Functor {
    Holder* holder;
};

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct CachedErrorMessage {
    void* vtbl;
    void* lambda;
    const char* text;
};

int BSTArray_ForEach_8(PtrArray* arr, Functor* functor)
{
    void** item = arr->begin();
    void** end = arr->end();
    void* vt = DAT_142db5998;
    for (; item != end; ++item) {
        if (*item) {
            void** savedItem = item;
            ErrorLogger* logger = functor->holder->logger;
            CachedErrorMessage msg;
            BSScript_ICachedErrorMessage_ctor(&msg);
            msg.vtbl = vt;
            msg.lambda = &savedItem;
            BSFixedString_ctor(&msg.text);
            logger->Log(&msg, 0);
            BSFixedString_dtor(&msg.text);
            BSScript_ICachedErrorMessage_dtor(&msg);
        }
    }
    return 1;
}
}   // namespace f4m_141471240

// @f4 0x141471300
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::ForEach<<lambda_e1dcbef60860ad1caa479208f3913bf3> >   bstarray.h:712
namespace f4m_141471310 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Visitor
{
    void* unknown000;
    uint32_t* unknown008;
};

uint32_t lambda_a06b4dd0_op_call(void* context, Element* element, uint32_t value, int milliseconds);

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_9(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_9(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = lambda_a06b4dd0_op_call(visitor->unknown000, element, *visitor->unknown008, 0x5265c00);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141471310

// @f4 0x141471390
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::ScriptTimerRelayFunctor>   bstarray.h:688
namespace f4m_1414713a0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int GameScript_ScriptTimerRelayFunctor_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_10(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = GameScript_ScriptTimerRelayFunctor_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1414713a0

// @f4 0x1414714b0
// BSScript::ErrorLogger::PostError<<lambda_5ae28fa059d9cdc200eef8150ccfbbd7> >   bsscripterrorlogger.h:236
namespace f4m_1414714c0 {
extern char DAT_142db5a80;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5a80;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1414714c0

// @f4 0x141471530
// BSScript::ErrorLogger::PostError<<lambda_a066242f84b30c708d1a072e17408fc6> >   bsscripterrorlogger.h:236
namespace f4m_141471540 {
extern char DAT_142db5a68;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_2(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5a68;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141471540

// @f4 0x1414715b0
// BSScript::ErrorLogger::PostError<<lambda_be00e65bd0d4d0520ac6b10f3ee9f384> >   bsscripterrorlogger.h:236
namespace f4m_1414715c0 {
extern char DAT_142db59b0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_3(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db59b0;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1414715c0

// @f4 0x141471630
// BSScript::IVirtualMachine::PostErrorToLogger<char const [18]>   bsscriptivirtualmachine.h:537
namespace f4m_141471640 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dce0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141471640

// @f4 0x1414716b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_2a1f1212fcf0357e9924e7804aa85ce9> >   bsscriptivirtualmachine.h:537
namespace f4m_1414716c0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db59e0;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db59e0;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1414716c0

// @f4 0x141471730
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_2f99d02b5d6324ec9ca1dc646cc3ad62> >   bsscriptivirtualmachine.h:537
namespace f4m_141471740 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5998;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5998;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141471740

// @f4 0x1414717b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_7b9ecf76b461d4bb6c9f88a0bb07c2e6> >   bsscriptivirtualmachine.h:537
namespace f4m_1414717c0 {
// The engine's cached error message: a base error object, the script value the
// message was built from, and a reference-counted payload.  src: RTTI
// (BSScript::Internal::CachedErrorMessageImpl<lambda> vtable at 0x142db5980)
struct CachedErrorMessageImpl {
    void* vtable;     // 0x00
    void* payload;    // 0x08
    void* reference;  // 0x10
};

// The receiver of the message: its vtable pointer, with the reporting entry at
// +0x1e8.  src: reasoned name (BSScript error sink)
struct BSReportTargetVtbl {
    uint8_t pad000[0x1E8];                                            // 0x000
    void (__fastcall* report)(void* self, void* message, uint32_t code);  // 0x1E8
};

struct BSReportTarget {
    BSReportTargetVtbl* vtbl;  // 0x00
};

// The derived vtable of CachedErrorMessageImpl for this call site.
extern unsigned char DAT_142db5980[];

extern "C" void BSScript_ICachedErrorMessage_ctor(void* message);  // ICachedErrorMessage ctor
extern "C" void BSScript_ICachedErrorMessage_dtor(void* message);  // ICachedErrorMessage dtor
extern "C" void BSFixedString_ctor(void* reference);  // payload ctor
extern "C" void BSFixedString_dtor(void* reference);  // payload dtor

// Builds a cached error message for a script value and reports it through the
// receiver's vtable slot +0x1e8.  src: reasoned name (RTTI:
// BSScript::Internal::CachedErrorMessageImpl at the vtable load)
void BSScript_ReportCachedErrorMessage(BSReportTarget* self, void* payload, uint32_t code)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.payload = payload;
    message.vtable = DAT_142db5980;
    BSFixedString_ctor(&message.reference);

    self->vtbl->report(self, &message, code);

    BSFixedString_dtor(&message.reference);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1414717c0

// @f4 0x141471830
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_7e5af3061aa52fb97c445fc26b0193f4> >   bsscriptivirtualmachine.h:537
namespace f4m_141471840 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db59c8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db59c8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141471840

// @f4 0x1414718b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_914ba33a265437568f0efb69f8922606> >   bsscriptivirtualmachine.h:537
namespace f4m_1414718c0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5a28;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_5(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5a28;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1414718c0

// @f4 0x141471930
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_92d8ddaf25214a20908aab7e314e4c1e> >   bsscriptivirtualmachine.h:537
namespace f4m_141471940 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db59f8;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_6(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db59f8;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141471940

// @f4 0x1414719b0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_9bb0063a395270cebfdcc140d6668582> >   bsscriptivirtualmachine.h:537
namespace f4m_1414719c0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5950;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_7(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5950;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1414719c0

// @f4 0x141471a30
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_ad594db728bdf1959169d84e8940b2d9> >   bsscriptivirtualmachine.h:537
namespace f4m_141471a40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5a10;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_8(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5a10;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141471a40

// @f4 0x141471ab0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >   bsscriptivirtualmachine.h:537
namespace f4m_141471ac0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142db5968;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_9(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142db5968;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141471ac0

// @f4 0x141471b30
// BSStorage::Read<int>   bsstorage.h:177
namespace f4m_141471b40 {
class Stream_141471b40 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual int Slot04(unsigned int size, void* buffer);
};

// src: reasoned; reads a 32-bit value through slot 4 and stores it in *result on success; returns the read status. Name unknown.
int BSStorage_Read(Stream_141471b40* stream, unsigned int* result)
{
    unsigned int value;
    int error = stream->Slot04(4, &value);
    if (error == 0) {
        *result = value;
    }
    return error;
}
}   // namespace f4m_141471b40

// @f4 0x141471b70
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::RemoveAtImpl<GameScript::`an   bstbinaryheap.inl:172
namespace f4m_141471b80 {
// A script timer's intrusive reference count and the two fields the search compares.
namespace GameScript {
namespace Internal {
struct ScriptTimer {
    volatile long refCount;
    uint32_t reserved0;
    uint32_t id;
    uint32_t reserved1;
    void* object;
};
}
}

using GameScript::Internal::ScriptTimer;

struct FindTimerItemWithObjectAndIDFunctor {
    void* object;
    uint32_t id;
    mutable bool found;
};

struct ScriptTimerHeap {
    ScriptTimer** items;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t size;
};

extern "C" void Internal_ScriptTimer_scalar_deleting_destructor(ScriptTimer* timer, int flags);
extern "C" void BSTBinaryHeap_MoveDown(ScriptTimerHeap* heap, uint32_t index);

// Drop one intrusive reference to a timer, destroying it when the count reaches zero.
static inline void ReleaseTimer(ScriptTimer* timer)
{
    if (timer && _InterlockedDecrement(&timer->refCount) == 0)
        Internal_ScriptTimer_scalar_deleting_destructor(timer, 1);
}

bool BSTBinaryHeap_RemoveAtImpl(ScriptTimerHeap* heap, const FindTimerItemWithObjectAndIDFunctor& functor)
{
    bool removed = false;

    for (uint32_t index = 0; index < heap->size; ++index) {
        ScriptTimer* const timer = heap->items[index];
        const bool matches = timer->object == functor.object && timer->id == functor.id;
        functor.found = functor.found || matches;
        if (!matches)
            continue;

        const uint32_t last = heap->size - 1;
        if (index == last) {
            ReleaseTimer(heap->items[last]);
            --heap->size;
        } else {
            ScriptTimer** const slot = &heap->items[index];
            ScriptTimer** const lastSlot = &heap->items[last];
            ScriptTimer* const displaced = *slot;
            ScriptTimer* const moved = *lastSlot;
            *slot = moved;
            *lastSlot = displaced;
            ReleaseTimer(heap->items[heap->size - 1]);
            --heap->size;
            BSTBinaryHeap_MoveDown(heap, index);
        }
        index = heap->size;
        removed = true;
    }
    return removed;
}
}   // namespace f4m_141471b80

// @f4 0x141471c80
// BSStorage::Write<int>   bsstorage.h:244
namespace f4m_141471c90 {
namespace BSStorageDefs {
enum ErrorCode { kNoError = 0 };

struct StreamBuffer {
  char pad_00[0x10];
  char* cursor;
};
}  // namespace BSStorageDefs

// src: PC_PDB_2019 0x141471c90
class BSStorage;
BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* self, unsigned int size);

class BSStorage {
 public:
  virtual ~BSStorage() {}
  virtual void Slot1() {}
  virtual void Slot2() {}
  virtual void Slot3() {}
  virtual void Slot4() {}
  virtual BSStorageDefs::ErrorCode WriteBytes(unsigned int size, const void* data);

  BSStorageDefs::ErrorCode Write(int akValue);

  void* pad_08;
  BSStorageDefs::StreamBuffer* upStreamBuffer;
  bool UseStreamBuffer;
};

BSStorageDefs::ErrorCode BSStorage::Write(int akValue) {
  if (UseStreamBuffer && upStreamBuffer) {
    BSStorageDefs::ErrorCode result = BSStorage_PrepareStreamBuffer(this, sizeof(int));
    if (result == BSStorageDefs::kNoError) {
      BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
      *reinterpret_cast<int*>(buffer->cursor) = akValue;
      buffer->cursor += sizeof(int);
    }
    return result;
  }
  return WriteBytes(sizeof(int), &akValue);
}
}   // namespace f4m_141471c90

// @f4 0x141471cf0
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141471d00 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_141471d00(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_141471d00

// @f4 0x141471d50
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusive   bstarray.inl:56
namespace f4m_141471d60 {
struct FUN_141471d60_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// Constructor: initialises the heap allocator and array base, then reserves room for the requested count of 8-byte items.
FUN_141471d60_Array* BSTArray_ctor(FUN_141471d60_Array* array, uint32_t reserve)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, reserve, 8);
    return array;
}
}   // namespace f4m_141471d60

// @f4 0x141471dd0
// BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTArrayHeapAllocator>::BSTBinaryHeap<GameScript::TimerEventHandler::WaitingT   bstbinaryheap.inl:42
namespace f4m_141471de0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_141471de0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_141471de0

// @f4 0x141471e30
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::BSTBinaryHeap<BSTSmartPointe   bstbinaryheap.inl:42
namespace f4m_141471e40 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_141471e40
{
    void* value;
};

// BSTArray<PointerEntry_141471e40, BSTArrayHeapAllocator>
struct PointerEntryArray_141471e40 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_141471e40* BSTBinaryHeap_ctor(PointerEntryArray_141471e40* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry_141471e40));
    return array;
}
}   // namespace f4m_141471e40

// @f4 0x141471e90
// BSTDefaultBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer> >::BSTDefaultBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,Gr   bstbinaryheap.h:143
namespace f4m_141471ea0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_141471ea0(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_141471ea0

// @f4 0x141471ef0
// BSTDefaultBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare>::BSTDefaultBinaryHeap<BSTSmartPointer<GameSc   bstbinaryheap.h:143
namespace f4m_141471f00 {
// A heap-allocated array of 8-byte elements: the allocator block first, then
// the element count.  src: reasoned name (0x18-byte array object)
struct PointerArray {
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t itemSize);

// Constructs an empty array and reserves room for capacity pointers.
// src: reasoned name (array construction with an initial capacity)
PointerArray* PointerArray_Construct(PointerArray* self, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(&self->alloc);
    BSTArrayBase_ctor(&self->base);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->alloc);
    BSTArrayBase_InitialReserve(&self->base, functor, capacity, sizeof(void*));
    return self;
}
}   // namespace f4m_141471f00

// @f4 0x141471f50
// BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTDefaultBinaryHeap>::BSTPriorityQueue<GameScript::TimerEventHandler::Wai   bstpriorityqueue.h:91
namespace f4m_141471f60 {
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
EntryArray* BSTPriorityQueue_ctor(EntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(ArrayEntry));
    return array;
}
}   // namespace f4m_141471f60

// @f4 0x141471fb0
// BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTDefaultBinaryHeap>::BSTPriorityQueue<BSTSmartP   bstpriorityqueue.h:91
namespace f4m_141471fc0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTPriorityQueue_ctor_2(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141471fc0

// @f4 0x1414720c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a1f1212fcf0357e9924e7804aa85ce9> >::CachedErrorMessageImpl<<lambda_2a1f1212fcf0357e9924e7804aa85ce9> >   bsscripterrorlogger.h:159
namespace f4m_1414720d0 {
extern char DAT_142db59e0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db59e0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1414720d0

// @f4 0x141472100
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2f99d02b5d6324ec9ca1dc646cc3ad62> >::CachedErrorMessageImpl<<lambda_2f99d02b5d6324ec9ca1dc646cc3ad62> >   bsscripterrorlogger.h:159
namespace f4m_141472110 {
extern char DAT_142db5998;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5998;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472110

// @f4 0x141472140
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5ae28fa059d9cdc200eef8150ccfbbd7> >::CachedErrorMessageImpl<<lambda_5ae28fa059d9cdc200eef8150ccfbbd7> >   bsscripterrorlogger.h:159
namespace f4m_141472150 {
extern char DAT_142db5a80;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5a80;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472150

// @f4 0x141472180
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7b9ecf76b461d4bb6c9f88a0bb07c2e6> >::CachedErrorMessageImpl<<lambda_7b9ecf76b461d4bb6c9f88a0bb07c2e6> >   bsscripterrorlogger.h:159
namespace f4m_141472190 {
extern char DAT_142db5980;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_4(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5980;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472190

// @f4 0x1414721c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7e5af3061aa52fb97c445fc26b0193f4> >::CachedErrorMessageImpl<<lambda_7e5af3061aa52fb97c445fc26b0193f4> >   bsscripterrorlogger.h:159
namespace f4m_1414721d0 {
extern char DAT_142db59c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_5(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db59c8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1414721d0

// @f4 0x141472200
// BSScript::Internal::CachedErrorMessageImpl<<lambda_914ba33a265437568f0efb69f8922606> >::CachedErrorMessageImpl<<lambda_914ba33a265437568f0efb69f8922606> >   bsscripterrorlogger.h:159
namespace f4m_141472210 {
extern char DAT_142db5a28;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_6(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5a28;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472210

// @f4 0x141472240
// BSScript::Internal::CachedErrorMessageImpl<<lambda_92d8ddaf25214a20908aab7e314e4c1e> >::CachedErrorMessageImpl<<lambda_92d8ddaf25214a20908aab7e314e4c1e> >   bsscripterrorlogger.h:159
namespace f4m_141472250 {
extern char DAT_142db59f8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_7(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db59f8;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472250

// @f4 0x141472280
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9bb0063a395270cebfdcc140d6668582> >::CachedErrorMessageImpl<<lambda_9bb0063a395270cebfdcc140d6668582> >   bsscripterrorlogger.h:159
namespace f4m_141472290 {
extern char DAT_142db5950;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_8(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5950;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472290

// @f4 0x1414722c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a066242f84b30c708d1a072e17408fc6> >::CachedErrorMessageImpl<<lambda_a066242f84b30c708d1a072e17408fc6> >   bsscripterrorlogger.h:159
namespace f4m_1414722d0 {
extern char DAT_142db5a68;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_9(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5a68;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1414722d0

// @f4 0x141472300
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad594db728bdf1959169d84e8940b2d9> >::CachedErrorMessageImpl<<lambda_ad594db728bdf1959169d84e8940b2d9> >   bsscripterrorlogger.h:159
namespace f4m_141472310 {
extern char DAT_142db5a10;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_10(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5a10;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472310

// @f4 0x141472340
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be00e65bd0d4d0520ac6b10f3ee9f384> >::CachedErrorMessageImpl<<lambda_be00e65bd0d4d0520ac6b10f3ee9f384> >   bsscripterrorlogger.h:159
namespace f4m_141472350 {
extern char DAT_142db59b0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_11(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db59b0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472350

// @f4 0x141472380
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >::CachedErrorMessageImpl<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >   bsscripterrorlogger.h:159
namespace f4m_141472390 {
extern char DAT_142db5968;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_12(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db5968;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141472390

// @f4 0x1414723e0
// GameScript::Internal::ScriptTimer::ScriptTimer   bgsgamescripttimereventhandler.cpp:43
namespace f4m_1414723f0 {
void BSScript_Object_IncRef(void* object);

struct Record_1414723f0 {
    unsigned int state;  // 00
    int a;               // 04
    int b;               // 08
    unsigned int unk0c;  // 0c
    void* object;        // 10
};

// src: reasoned; fills the record and takes a reference on the object (BSScript_Object_IncRef), returning the record. Name unknown.
Record_1414723f0* Internal_ScriptTimer_ctor(Record_1414723f0* record, int a, int b, void* const* object)
{
    record->state = 0;
    record->a = a;
    record->b = b;
    record->object = *object;
    if (*object) {
        BSScript_Object_IncRef(*object);
    }
    return record;
}
}   // namespace f4m_1414723f0

// @f4 0x141472490
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::~BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1414724a0 {
namespace BSScript {

// Script virtual machine: vtable first, then the intrusive reference count.  // src: PDB 1.10.155
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    long uiRefCount;
};

} // namespace BSScript

// Intrusive smart pointer: releases the object when the last reference goes away.  // src: PDB 1.10.155
template <typename T>
struct BSTSmartPointer {
    T* pPtr;

    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p != nullptr && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

// One queued script timer: when it fires, which stack owns it, and the VM it calls back.  // src: PDB 1.10.155
struct WaitingTimer {
    uint32_t uiTargetTime;
    uint32_t uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>.  // src: PDB 1.10.155
struct WaitingTimerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_dtor_2();
};

extern "C" {
void BSTArrayBase_dtor(void* self);  // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_Deallocate(void* self);  // BSTArrayHeapAllocator::Deallocate
void BSTArrayHeapAllocator_dtor(void* self);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
}

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::~BSTArray  // src: PDB 1.10.155
void WaitingTimerArray::BSTArray_dtor_2()
{
    if (allocator.data != nullptr)
    {
        uint32_t iSize = base.size;
        if (iSize != 0)
        {
            WaitingTimer* pTimer = (WaitingTimer*)allocator.data;
            unsigned __int64 i = iSize;
            do
            {
                pTimer->~WaitingTimer();
                ++pTimer;
            } while (--i != 0);
        }
        BSTArrayHeapAllocator_Deallocate(&allocator);
        base.size = 0;
    }

    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace f4m_1414724a0

// @f4 0x141472510
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiv   bstarray.inl:155
namespace f4m_141472520 {
// The reference-counted element type; its count sits in the first dword.  src: reasoned name
struct RefCounted {
    volatile long refCount;  // 0x00
};

// The array: the heap allocator first, the element count behind it.  src: reasoned name
struct RefArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern "C" void Internal_ScriptTimer_scalar_deleting_destructor(RefCounted* object, int flags);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

// Releases every element, frees the block and destroys the base and allocator parts.  src: reasoned name
void RefArray_Destroy(RefArray* self)
{
    if (self->allocator.data != NULL) {
        RefCounted** cursor = (RefCounted**)self->allocator.data;
        uint32_t count = self->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            RefCounted* item = *cursor;
            if (item != NULL && _InterlockedDecrement(&item->refCount) == 0)
                Internal_ScriptTimer_scalar_deleting_destructor(item, 1);
            ++cursor;
        }
        self->allocator.Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_141472520

// @f4 0x141472660
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a1f1212fcf0357e9924e7804aa85ce9> >::~CachedErrorMessageImpl<<lambda_2a1f1212fcf0357e9924e7804aa85ce9> >
namespace f4m_141472670 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141472670

// @f4 0x141472680
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2f99d02b5d6324ec9ca1dc646cc3ad62> >::~CachedErrorMessageImpl<<lambda_2f99d02b5d6324ec9ca1dc646cc3ad62> >
namespace f4m_141472690 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141472690

// @f4 0x1414726a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5ae28fa059d9cdc200eef8150ccfbbd7> >::~CachedErrorMessageImpl<<lambda_5ae28fa059d9cdc200eef8150ccfbbd7> >
namespace f4m_1414726b0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1414726b0

// @f4 0x1414726c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7b9ecf76b461d4bb6c9f88a0bb07c2e6> >::~CachedErrorMessageImpl<<lambda_7b9ecf76b461d4bb6c9f88a0bb07c2e6> >
namespace f4m_1414726d0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_4();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_4()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1414726d0

// @f4 0x1414726e0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7e5af3061aa52fb97c445fc26b0193f4> >::~CachedErrorMessageImpl<<lambda_7e5af3061aa52fb97c445fc26b0193f4> >
namespace f4m_1414726f0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_5();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_5()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1414726f0

// @f4 0x141472700
// BSScript::Internal::CachedErrorMessageImpl<<lambda_914ba33a265437568f0efb69f8922606> >::~CachedErrorMessageImpl<<lambda_914ba33a265437568f0efb69f8922606> >
namespace f4m_141472710 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_6();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_6()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141472710

// @f4 0x141472720
// BSScript::Internal::CachedErrorMessageImpl<<lambda_92d8ddaf25214a20908aab7e314e4c1e> >::~CachedErrorMessageImpl<<lambda_92d8ddaf25214a20908aab7e314e4c1e> >
namespace f4m_141472730 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_7();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_7()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141472730

// @f4 0x141472740
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9bb0063a395270cebfdcc140d6668582> >::~CachedErrorMessageImpl<<lambda_9bb0063a395270cebfdcc140d6668582> >
namespace f4m_141472750 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_8();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_8()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141472750

// @f4 0x141472760
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a066242f84b30c708d1a072e17408fc6> >::~CachedErrorMessageImpl<<lambda_a066242f84b30c708d1a072e17408fc6> >
namespace f4m_141472770 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_9();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_9()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141472770

// @f4 0x141472780
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad594db728bdf1959169d84e8940b2d9> >::~CachedErrorMessageImpl<<lambda_ad594db728bdf1959169d84e8940b2d9> >
namespace f4m_141472790 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_10();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_10()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_141472790

// @f4 0x1414727a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be00e65bd0d4d0520ac6b10f3ee9f384> >::~CachedErrorMessageImpl<<lambda_be00e65bd0d4d0520ac6b10f3ee9f384> >
namespace f4m_1414727b0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_11();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_11()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1414727b0

// @f4 0x1414727c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >::~CachedErrorMessageImpl<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >
namespace f4m_1414727d0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_12();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_12()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1414727d0

// @f4 0x1414727e0
// GameScript::Internal::ScriptTimer::~ScriptTimer
namespace f4m_1414727f0 {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1414727f0 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void Internal_ScriptTimer_dtor(Cls_1414727f0* self)
{
    void* p = self->ptr10;
    if (p == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(p) != 0) {
        return;
    }
    BSScript_Object_dtor(p);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
}
}   // namespace f4m_1414727f0

// @f4 0x141472860
// BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141472870 {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void Internal_ScriptTimer_scalar_deleting_destructor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_op_assign(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                Internal_ScriptTimer_scalar_deleting_destructor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace f4m_141472870

// @f4 0x1414728a0
// BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1414728b0 {
void Internal_ScriptTimer_scalar_deleting_destructor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_op_assign_2(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                Internal_ScriptTimer_scalar_deleting_destructor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_1414728b0

// @f4 0x1414728e0
// GameScript::TimerEventHandler::WaitingTimer::operator=
namespace f4m_1414728f0 {
struct RefCounted_1414728f0 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Obj_1414728f0 {
    uint32_t field0;
    uint32_t field4;
    RefCounted_1414728f0* ptr8;
};

extern "C" Obj_1414728f0* TimerEventHandler_WaitingTimer_op_assign(Obj_1414728f0* self, Obj_1414728f0* src)
{
    self->field0 = src->field0;
    self->field4 = src->field4;
    RefCounted_1414728f0* incoming = src->ptr8;
    RefCounted_1414728f0* current = self->ptr8;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        self->ptr8 = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release(1);
            }
        }
    }
    return self;
}
}   // namespace f4m_1414728f0

// @f4 0x141472a30
// std::_Func_class<enum BSContainer::ForEachResult,unsigned int,float,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::operator()   functional:516
namespace f4m_141472a40 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

class Callable_141472a40 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void* Slot02(int* first, float* second);
};

struct Function_141472a40 {
    char unk00[0x18];
    Callable_141472a40* impl;  // 18
};

// src: reasoned (std::function<R(int, float)> call operator): calls the held callable, or throws bad_function_call. Name unknown.
void* std_Func_class_op_call(const Function_141472a40* function, int first, float second)
{
    Callable_141472a40* impl = function->impl;
    if (!impl) {
        std::_Xbad_function_call();
    }
    return impl->Slot02(&first, &second);
}
}   // namespace f4m_141472a40

// @f4 0x141472ac0
// BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_141472ad0 {
extern "C" void Internal_ScriptTimer_scalar_deleting_destructor(void* self, int flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_141472ad0_Struct
{
    long* refCount;
};

extern "C" FUN_141472ad0_Struct* BSTSmartPointer_scalar_deleting_destructor(FUN_141472ad0_Struct* self, int flags)
{
    long* rc = self->refCount;
    if (rc != nullptr) {
        if (_InterlockedDecrement(rc) == 0) {
            Internal_ScriptTimer_scalar_deleting_destructor(rc, 1);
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
}   // namespace f4m_141472ad0

// @f4 0x141472b30
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a1f1212fcf0357e9924e7804aa85ce9> >::`scalar deleting destructor'
namespace f4m_141472b40 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2a1f1212 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2a1f1212* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2a1f1212* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2a1f1212* CachedErrorMessageImpl_2a1f1212::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472b40

// @f4 0x141472ba0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2f99d02b5d6324ec9ca1dc646cc3ad62> >::`scalar deleting destructor'
namespace f4m_141472bb0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2f99d02b {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2f99d02b* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2f99d02b* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2f99d02b* CachedErrorMessageImpl_2f99d02b::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472bb0

// @f4 0x141472c10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5ae28fa059d9cdc200eef8150ccfbbd7> >::`scalar deleting destructor'
namespace f4m_141472c20 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_5ae28fa0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_5ae28fa0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_5ae28fa0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_5ae28fa0* CachedErrorMessageImpl_5ae28fa0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472c20

// @f4 0x141472c80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7b9ecf76b461d4bb6c9f88a0bb07c2e6> >::`scalar deleting destructor'
namespace f4m_141472c90 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7b9ecf76 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7b9ecf76* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7b9ecf76* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7b9ecf76* CachedErrorMessageImpl_7b9ecf76::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472c90

// @f4 0x141472cf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7e5af3061aa52fb97c445fc26b0193f4> >::`scalar deleting destructor'
namespace f4m_141472d00 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7e5af306 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7e5af306* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7e5af306* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7e5af306* CachedErrorMessageImpl_7e5af306::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472d00

// @f4 0x141472d60
// BSScript::Internal::CachedErrorMessageImpl<<lambda_914ba33a265437568f0efb69f8922606> >::`scalar deleting destructor'
namespace f4m_141472d70 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_914ba33a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_914ba33a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_914ba33a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_914ba33a* CachedErrorMessageImpl_914ba33a::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472d70

// @f4 0x141472dd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_92d8ddaf25214a20908aab7e314e4c1e> >::`scalar deleting destructor'
namespace f4m_141472de0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_92d8ddaf {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_92d8ddaf* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_92d8ddaf* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_92d8ddaf* CachedErrorMessageImpl_92d8ddaf::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472de0

// @f4 0x141472e40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9bb0063a395270cebfdcc140d6668582> >::`scalar deleting destructor'
namespace f4m_141472e50 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_9bb0063a395270cebfdcc140d6668582>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_9bb0063a : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_9bb0063a* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_9bb0063a...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_9bb0063a* CachedErrorMessageImpl_9bb0063a::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_9bb0063a::~CachedErrorMessageImpl_9bb0063a();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141472e50

// @f4 0x141472eb0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a066242f84b30c708d1a072e17408fc6> >::`scalar deleting destructor'
namespace f4m_141472ec0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_a066242f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_a066242f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_a066242f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_a066242f* CachedErrorMessageImpl_a066242f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472ec0

// @f4 0x141472f20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad594db728bdf1959169d84e8940b2d9> >::`scalar deleting destructor'
namespace f4m_141472f30 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ad594db7 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ad594db7* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_ad594db7* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ad594db7* CachedErrorMessageImpl_ad594db7::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472f30

// @f4 0x141472f90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be00e65bd0d4d0520ac6b10f3ee9f384> >::`scalar deleting destructor'
namespace f4m_141472fa0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_be00e65b {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_be00e65b* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_be00e65b* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_be00e65b* CachedErrorMessageImpl_be00e65b::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141472fa0

// @f4 0x141473000
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >::`scalar deleting destructor'
namespace f4m_141473010 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f81463f1 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f81463f1* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_f81463f1* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f81463f1* CachedErrorMessageImpl_f81463f1::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141473010

// @f4 0x141473070
// GameScript::Internal::ScriptTimer::`scalar deleting destructor'
namespace f4m_141473080 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Object_dtor(void*);
int BSScript_Object_DecRef(void*, int);

Object* Internal_ScriptTimer_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value6 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        int result = BSScript_Object_DecRef(apArg1->m10, apArg2);
        if (result == 0)
        {
            BSScript_Object_dtor(value);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
        value6 = value;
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
}   // namespace f4m_141473080

// @f4 0x141473120
// GameScript::TimerEventHandler::`scalar deleting destructor'
namespace f4m_141473130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_TimerEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_TimerEventHandler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_TimerEventHandler_dtor(apArg1, apArg2);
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
}   // namespace f4m_141473130

// @f4 0x141473180
// GameScript::TimerEventHandler::WaitingTimer::`scalar deleting destructor'
namespace f4m_141473190 {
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

RefHolder* TimerEventHandler_WaitingTimer_scalar_deleting_destructor(RefHolder* a_this, unsigned int a_flags)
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
}   // namespace f4m_141473190

// @f4 0x141473200
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141473210 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	Type3_8* p8;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int BSTArray_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->p8 = apArg1->p8;
	Type3_8* v3 = (Type3_8*)apArg1->p8;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	}
	}
	return v1;
}
}   // namespace f4m_141473210

// @f4 0x141473280
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141473290 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class ScriptTimer : public BSIntrusiveRefCounted {
};
}
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> GameScript_Internal_ScriptTimerPtr;

// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct GameScript_Internal_ScriptTimerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Internal_ScriptTimerPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Internal_ScriptTimerPtrArray::Add(const GameScript_Internal_ScriptTimerPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Internal_ScriptTimerPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Internal_ScriptTimerPtr*>(data)[index]) GameScript_Internal_ScriptTimerPtr(item);
    }
    return index;
}
}   // namespace f4m_141473290

// @f4 0x1414732f0
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141473300 {
struct GameScript_TimerEventHandler_WaitingTimer;  // GameScript::TimerEventHandler::WaitingTimer

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>
struct GameScript_TimerEventHandler_WaitingTimerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_TimerEventHandler_WaitingTimerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::TimerEventHandler::WaitingTimer) */);
}
}   // namespace f4m_141473300

// @f4 0x141473330
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141473340 {
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141473340

// @f4 0x141473380
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::AdjustPriorityHelper   bstbinaryheap.inl:411
namespace f4m_141473390 {
struct Container
{
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

uint32_t BSTBinaryHeap_MoveUp_2();
void BSTBinaryHeap_MoveDown(Container* container, uint32_t index);

bool BSTBinaryHeap_AdjustPriorityHelper(Container* container, uint32_t index)
{
    if (index < container->unknown010)
    {
        if (BSTBinaryHeap_MoveUp_2() == index)
            BSTBinaryHeap_MoveDown(container, index);
        return true;
    }
    return false;
}
}   // namespace f4m_141473390

// @f4 0x1414733d0
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::AdjustPriorityImpl   bstbinaryheap.inl:270
namespace f4m_1414733e0 {
struct List_1414733e0
{
    void** data;            // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10
};

uint32_t BSTBinaryHeap_MoveUp_2(List_1414733e0* list, uint32_t index);
void BSTBinaryHeap_MoveDown(List_1414733e0* list, uint32_t index);

bool BSTBinaryHeap_AdjustPriorityImpl(List_1414733e0* list, void** item)
{
    uint32_t index = (uint32_t)-1;
    uint32_t count = list->size;
    for (uint32_t i = 0; i < count && index == (uint32_t)-1; ++i)
    {
        if (list->data[i] == *item)
            index = i;
    }
    if (index < count)
    {
        if (BSTBinaryHeap_MoveUp_2(list, index) == index)
            BSTBinaryHeap_MoveDown(list, index);
        return true;
    }
    return false;
}
}   // namespace f4m_1414733e0

// @f4 0x141473450
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141473460 {
struct ReferencedObject
{
    virtual ~ReferencedObject();
    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            delete this;
    }
};

struct ObjectEntry
{
    uint64_t key;
    ReferencedObject* object;
};

struct ObjectEntries
{
    ObjectEntry* entries;
    uint64_t allocationSize;
    uint32_t count;

    void BSTArray_Clear(bool releaseStorage);
};

void BSTArrayHeapAllocator_Deallocate(ObjectEntries* entries);

void ObjectEntries::BSTArray_Clear(bool releaseStorage)
{
    ObjectEntry* entry = entries;
    if (entry)
    {
        const uint32_t size = count;
        if (size)
        {
            size_t remaining = size;
            do
            {
                ReferencedObject* object = entry->object;
                if (object)
                    object->Release();
                ++entry;
            } while (--remaining);
        }

        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace f4m_141473460

// @f4 0x1414734d0
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1414734e0 {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape, like the bound Clear functions): releases every
// smart pointer in the array, optionally frees the block, and empties it.

struct SharedObject1414734e0;
void Internal_ScriptTimer_scalar_deleting_destructor(SharedObject1414734e0* object, unsigned int flags);   // scalar deleting destructor

struct SharedObject1414734e0
{
    long refCount;   // 00
};

struct SharedPtr1414734e0
{
    ~SharedPtr1414734e0()
    {
        SharedObject1414734e0* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            Internal_ScriptTimer_scalar_deleting_destructor(object, 1);
    }

    SharedObject1414734e0* ptr;
};

class SharedPtr1414734e0Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void SharedPtr1414734e0Array::Clear(bool freeMemory)
{
    SharedPtr1414734e0* items = (SharedPtr1414734e0*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~SharedPtr1414734e0();
            ++items;
        }
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1414734e0

// @f4 0x141473590
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1414735a0 {
// The reference counted base of a stored object.  src: reasoned name
struct RefCounted {
    virtual void Destroy(int aFlags);  // 0x00
    volatile long refCount;  // +0x08
};

// One stored slot: a value and the object it owns.  src: reasoned name
struct Slot {
    unsigned char unknown00[8];
    RefCounted* object;  // +0x08
};

// The array the slots live in.  src: reasoned name
struct SlotArray {
    Slot* items;  // +0x00
};

// Releases a range of stored objects.  src: reasoned name
void SlotArray_Release(SlotArray* self, uint32_t index, uint32_t count)
{
    Slot* slot = &self->items[index];
    for (uint32_t i = 0; i < count; ++i, ++slot)
    {
        RefCounted* object = slot->object;
        if (object)
        {
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->Destroy(1);
        }
    }
}
}   // namespace f4m_1414735a0

// @f4 0x1414735e0
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1414735f0 {
extern "C" long _InterlockedDecrement(long volatile* value);

namespace GameScript {
namespace Internal {
class ScriptTimer {
public:
    long refCount;
};
}
}

extern void Internal_ScriptTimer_scalar_deleting_destructor(GameScript::Internal::ScriptTimer* timer, unsigned int flags);

template <class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* ptr) {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            Internal_ScriptTimer_scalar_deleting_destructor(ptr, 1);
    }
};

template <class T, template <class> class RefCount> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        if (ptr)
            RefCount<T>::Release(ptr);
    }
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1414735f0
void BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        item[i].~Item();
}
}   // namespace f4m_1414735f0

// @f4 0x141473650
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2a1f1212fcf0357e9924e7804aa85ce9> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473660 {
class ScriptErrorArguments;

class BSFixedString {
public:
    explicit BSFixedString(const char* value) throw();

    const char* data;
};

struct CachedScriptErrorMessage {
    const void* dispatch;
    ScriptErrorArguments* arguments;
    BSFixedString text;
};

extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];

void QEmptyString_2_destroy_empty();
int atexit_f(void (*callback)());
void lambda_2a1f1212_op_call(ScriptErrorArguments* arguments, BSFixedString* text);
BSFixedString* BSFixedString_op_assign(BSFixedString* destination, const BSFixedString* source);

// src: RTTI (the cached script error interface) and the lazy text initialization.
BSFixedString* ReadCachedScriptErrorMessage(CachedScriptErrorMessage* message, BSFixedString* output)
{
    const uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        ::new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    if (message->text.data == DAT_1458d4170.data) {
        lambda_2a1f1212_op_call(message->arguments, &message->text);
    }
    return BSFixedString_op_assign(output, &message->text);
}
}   // namespace f4m_141473660

// @f4 0x1414736d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_2f99d02b5d6324ec9ca1dc646cc3ad62> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1414736e0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_2f99d02b_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_2f99d02b_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1414736e0

// @f4 0x141473750
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5ae28fa059d9cdc200eef8150ccfbbd7> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473760 {
// Internal_CachedErrorMessageImpl_GetErrorMsg_2: CachedErrorMessageImpl<lambda>, virtual function slot 1. Builds the cached
// message on first use (while it still equals the shared empty string, which is created once)
// and copies it to a_out.

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;

BSFixedString* BSFixedString_ctor_2(BSFixedString* a_string, const char* a_text);
void QEmptyString_2_destroy_empty();
int atexit_f(void (*a_function)());
void lambda_5ae28fa0_op_call(void* a_capture, BSFixedString* a_message);
void BSFixedString_op_assign(BSFixedString* a_dst, const BSFixedString& a_src);

class CachedLambdaErrorMessage
{
public:
    virtual void Unk_00();

    void Internal_CachedErrorMessageImpl_GetErrorMsg_2(BSFixedString* a_out);

    void* capture;
    BSFixedString message;
};

void CachedLambdaErrorMessage::Internal_CachedErrorMessageImpl_GetErrorMsg_2(BSFixedString* a_out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (message.pData == DAT_1458d4170.pData) {
        lambda_5ae28fa0_op_call(capture, &message);
    }
    BSFixedString_op_assign(a_out, message);
}
}   // namespace f4m_141473760

// @f4 0x1414737d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7b9ecf76b461d4bb6c9f88a0bb07c2e6> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1414737e0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_7b9ecf76_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_3(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_7b9ecf76_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1414737e0

// @f4 0x141473850
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7e5af3061aa52fb97c445fc26b0193f4> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473860 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_7e5af306_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_4(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_7e5af306_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141473860

// @f4 0x1414738d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_914ba33a265437568f0efb69f8922606> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1414738e0 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_142db5900[];

void BSFixedString_ctor_2(BSFixedString* message, const char* text);
void BSFixedString_op_shift_left(BSFixedString* message, const char* text);
void atexit_f(void (*function)());
void QEmptyString_2_destroy_empty();
void* BSStringT_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_op_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_5(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        BSFixedString_ctor_2(&DAT_1458d4170, text);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_SPrintF(&buffer, DAT_142db5900, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_op_shift_left(&self->name, text);
    }
    return BSFixedString_op_assign(name, &self->name);
}
}   // namespace f4m_1414738e0

// @f4 0x1414739a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_92d8ddaf25214a20908aab7e314e4c1e> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1414739b0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_92d8ddaf_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_6(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_92d8ddaf_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1414739b0

// @f4 0x141473a20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_9bb0063a395270cebfdcc140d6668582> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473a30 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_9bb0063a_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_7(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_9bb0063a_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141473a30

// @f4 0x141473aa0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_a066242f84b30c708d1a072e17408fc6> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473ab0 {
// src: RTTI (BSFixedString constructor symbol in the executable)
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    bool operator==(const BSFixedString& other) const { return m_data == other.m_data; }
    void* m_data;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty_2();

void lambda_a066242f_op_call(void* context, BSFixedString* message);
void BSFixedString_op_assign(void* destination, BSFixedString* source);
void atexit_f(void* cleanup);

struct CachedErrorMessage {
    void* unk00;
    void* unk08;
    BSFixedString cachedMessage;
};

void Internal_CachedErrorMessageImpl_GetErrorMsg_8(CachedErrorMessage* self, BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1u)) {
        DAT_1458d4178 |= 1u;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit_f((void*)&QEmptyString_2_destroy_empty_2);
    }
    if (self->cachedMessage == DAT_1458d4170) {
        lambda_a066242f_op_call(self->unk08, &self->cachedMessage);
    }
    BSFixedString_op_assign(out, &self->cachedMessage);
}
}   // namespace f4m_141473ab0

// @f4 0x141473b20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_ad594db728bdf1959169d84e8940b2d9> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473b30 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_ad594db7_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_9(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_ad594db7_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141473b30

// @f4 0x141473ba0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_be00e65bd0d4d0520ac6b10f3ee9f384> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473bb0 {
// src: PC_PDB_2019 0x141473bb0

struct BSFixedString_141473bb0 {
    const char* data;
    bool operator==(const BSFixedString_141473bb0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_141473bb0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142db56e0[];
    void QEmptyString_2_destroy_empty();
    int atexit(void (*fn)());
    BSFixedString_141473bb0* BSFixedString_ctor_2(BSFixedString_141473bb0* self, const char* s);
    void BSStringT_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString_141473bb0* BSFixedString_op_shift_left(BSFixedString_141473bb0* self, const char* s);
    BSFixedString_141473bb0* BSFixedString_op_assign(BSFixedString_141473bb0* self, const BSFixedString_141473bb0& rhs);
}

struct BSStringT_141473bb0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_141473bb0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_141473bb0 {
    void* vtbl;
    const char** pStr;
    BSFixedString_141473bb0 cachedMsg;
    void GetErrorMsg(BSFixedString_141473bb0* arMessage) const;
};

void CachedErrorMessageImpl_141473bb0::GetErrorMsg(BSFixedString_141473bb0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_141473bb0 b;
            BSStringT_SPrintF(&b, DAT_142db56e0, s);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_141473bb0*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_141473bb0

// @f4 0x141473c70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f81463f1c50d4e119d7d72eac2011a9f> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141473c80 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_f81463f1_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_10(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_f81463f1_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141473c80

// @f4 0x141473cf0
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141473d00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_141473d00

// @f4 0x141473d30
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141473d40 {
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
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_141473d40

// @f4 0x141473d70
// BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTArrayHeapAllocator>::MoveDown   bstbinaryheap.inl:353
namespace f4m_141473d80 {
extern "C" __declspec(dllimport) int memcpy_s(void*, size_t, const void*, size_t);

struct Element_141473d80
{
    uint32_t key;
    uint8_t unk04[12];
};

struct Heap_141473d80
{
    Element_141473d80* elements;
    uint64_t unk08;
    uint32_t count;
};

uint32_t BSTBinaryHeap_MoveDown_2(Heap_141473d80* heap, uint32_t index)
{
    uint32_t count = heap->count;
    if (index >= count / 2)
        return index;

    Element_141473d80 saved;
    memcpy_s(&saved, 0x10, &heap->elements[index], 0x10);

    count = heap->count;
    uint32_t original = index;
    if (index >= count / 2)
        return index;

    do
    {
        uint32_t child = index * 2 + 1;
        if (child < count - 1)
        {
            uint32_t right = child + 1;
            if (heap->elements[child].key > heap->elements[right].key)
                child = right;
        }

        if (heap->elements[child].key > saved.key)
            break;

        memcpy_s(&heap->elements[index], 0x10, &heap->elements[child], 0x10);
        index = child;
        count = heap->count;
    } while (index < count / 2);

    if (index != original)
        memcpy_s(&heap->elements[index], 0x10, &saved, 0x10);

    return index;
}
}   // namespace f4m_141473d80

// @f4 0x141473e70
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::MoveDown   bstbinaryheap.inl:353
namespace f4m_141473e80 {
// An intrusive reference count for BSTSmartPointer.  src: RTTI
class BSTSmartPointerIntrusiveRefCount
{
};

// A pending script timer; m_uiFireTime orders it inside the timer heap.  src: PDB 2019-10-20
namespace GameScript
{
    namespace Internal
    {
        class ScriptTimer
        {
        public:
            uint32_t m_uiUnused;   // 0x00
            uint32_t m_uiFireTime; // 0x04
        };
    }

    namespace TimerEventHandler
    {
        // Orders two timers by the time they are due.  src: PDB 2019-10-20
        struct ScriptTimerCompare
        {
            bool operator()(const Internal::ScriptTimer* apLeft, const Internal::ScriptTimer* apRight) const
            {
                return apLeft->m_uiFireTime > apRight->m_uiFireTime;
            }
        };
    }
}

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }
};

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) { return ((T*)data)[aiIndex]; }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    uint32_t MoveDown(uint32_t aiIndex);

public:
    BSTArray<T, Allocator> HeapArray; // 0x00
};

// Moves the element at aiIndex down to where it belongs, copying the elements it passes on its way up.
// src: PC_PDB_2019 0x141473e80
uint32_t BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::MoveDown(uint32_t aiIndex)
{
    if (aiIndex >= (HeapArray.size >> 1))
        return aiIndex;

    BSTSmartPointer<GameScript::Internal::ScriptTimer> tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    uint32_t uiHeapSize = HeapArray.size;
    uint32_t uiFirstIndex = aiIndex;
    if (aiIndex < (uiHeapSize >> 1))
    {
        uint32_t uiChild;
        do
        {
            uiChild = 2 * aiIndex + 1;
            if (uiChild < uiHeapSize - 1)
            {
                BSTSmartPointer<GameScript::Internal::ScriptTimer>* const pRight = &HeapArray[uiChild + 1];
                GameScript::Internal::ScriptTimer* const pLeft = HeapArray[uiChild].m_pObject;
                if (pLeft == nullptr || pRight->m_pObject == nullptr || pLeft->m_uiFireTime > pRight->m_pObject->m_uiFireTime)
                    uiChild = uiChild + 1;
            }

            GameScript::Internal::ScriptTimer* const pChild = HeapArray[uiChild].m_pObject;
            if (pChild == nullptr)
                break;
            if (tempBuffer.m_pObject == nullptr)
                break;
            if (pChild->m_uiFireTime > tempBuffer.m_pObject->m_uiFireTime)
                break;

            memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &HeapArray[uiChild], sizeof(tempBuffer));
            uiHeapSize = HeapArray.size;
            aiIndex = uiChild;
        } while (uiChild < (uiHeapSize >> 1));

        if (aiIndex != uiFirstIndex)
            memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    }

    return aiIndex;
}
}   // namespace f4m_141473e80

// @f4 0x141473f80
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141473f90 {
struct GameScript_TimerEventHandler_WaitingTimer;  // GameScript::TimerEventHandler::WaitingTimer

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>
struct GameScript_TimerEventHandler_WaitingTimerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GameScript_TimerEventHandler_WaitingTimerArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(GameScript::TimerEventHandler::WaitingTimer) */);
}
}   // namespace f4m_141473f90

// @f4 0x141473fb0
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141473fc0 {
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerGameScript_Internal_ScriptTimerBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141473fc0

// @f4 0x141473fe0
// BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTArrayHeapAllocator>::MoveUp   bstbinaryheap.inl:313
namespace f4m_141473ff0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

struct HeapEntry_141473ff0
{
    uint32_t key;
    uint32_t data[3];
};

struct Heap_141473ff0
{
    HeapEntry_141473ff0* entries;
};

uint32_t BSTBinaryHeap_MoveUp(Heap_141473ff0* heap, uint32_t index)
{
    if (index == 0)
        return 0;

    HeapEntry_141473ff0 moving;
    memcpy_s(&moving, sizeof(moving), &heap->entries[index], sizeof(HeapEntry_141473ff0));
    uint32_t start = index;
    while (index > 0)
    {
        uint32_t parent = (index - 1) >> 1;
        if (!(heap->entries[parent].key > moving.key))
            break;
        memcpy_s(&heap->entries[index], sizeof(HeapEntry_141473ff0), &heap->entries[parent], sizeof(HeapEntry_141473ff0));
        index = parent;
    }
    if (index != start)
        memcpy_s(&heap->entries[index], sizeof(HeapEntry_141473ff0), &moving, sizeof(HeapEntry_141473ff0));
    return index;
}
}   // namespace f4m_141473ff0

// @f4 0x1414740a0
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::MoveUp   bstbinaryheap.inl:313
namespace f4m_1414740b0 {
// The engine's array, instantiated for a heap block from BSTArray.h.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }
};

// The CRT element-copy routine the timer code reaches through a pointer.
extern int (*imp_memcpy_s)(void* dst, size_t dstSize, const void* src, size_t count);

namespace GameScript
{
    namespace Internal
    {
        // One queued script timer: its reference count, then the time it runs at.
        class ScriptTimer
        {
        public:
            uint32_t refCount;
            uint32_t time;
        };
    }
}

// The reference-count policy a smart pointer to a script timer uses.
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* ptr;

    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

namespace GameScript
{
    namespace TimerEventHandler
    {
        // Orders queued timers by their run time; a null timer sorts after everything.
        struct ScriptTimerCompare
        {
            bool operator()(const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>& a,
                            const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>& b) const
            {
                return a && b && a->time <= b->time;
            }
        };
    }
}

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare {
protected:
    unsigned int MoveUp(unsigned int aiIndex);

    BSTArray<T, Allocator> HeapArray;
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> TimerPtr;

// src: PC_PDB_2019 0x1414740b0
template <>
unsigned int BSTBinaryHeap<TimerPtr, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    TimerPtr tempBuffer;
    imp_memcpy_s(&tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(tempBuffer));

    unsigned int origIndex = aiIndex;
    while (aiIndex > 0)
    {
        unsigned int parent = (aiIndex - 1) >> 1;
        if ((*this)(HeapArray[parent], tempBuffer))
            break;
        imp_memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &HeapArray[parent], sizeof(tempBuffer));
        aiIndex = parent;
    }
    if (aiIndex != origIndex)
        imp_memcpy_s(&HeapArray[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace f4m_1414740b0

// @f4 0x141474170
// BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTDefaultBinaryHeap>::Peek   bstpriorityqueue.h:105
namespace f4m_141474180 {
struct RefObj_141474180
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
};

struct Elem_141474180
{
    uint32_t a;
    uint32_t b;
    RefObj_141474180* object;
};

struct Array_141474180
{
    Elem_141474180* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

bool BSTPriorityQueue_Peek(Array_141474180* self, Elem_141474180* out)
{
    if (self->size == 0)
        return false;
    Elem_141474180* first = self->data;
    out->a = first->a;
    out->b = first->b;
    RefObj_141474180* newObj = first->object;
    RefObj_141474180* old = out->object;
    if (newObj != old)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        out->object = newObj;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Destroy(1);
    }
    return true;
}
}   // namespace f4m_141474180

// @f4 0x1414741d0
// BSTPriorityQueue<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTDefaultBinaryHeap>::Peek   bstpriorityqueue.h:105
namespace f4m_1414741e0 {
// A reference-counted object (count at +0).
struct Counted_1414741e0
{
    volatile long refCount;     // 0x00
};

// Destroys the object (called with 1 when the last reference goes away).
void Internal_ScriptTimer_scalar_deleting_destructor(Counted_1414741e0* object, int flags);

// A smart pointer to a counted object.
struct CountedPtr_1414741e0
{
    CountedPtr_1414741e0& operator=(const CountedPtr_1414741e0& other)
    {
        Counted_1414741e0* newObject = other.object;
        Counted_1414741e0* oldObject = object;
        if (newObject != oldObject)
        {
            if (newObject)
                _InterlockedIncrement(&newObject->refCount);
            object = newObject;
            if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0)
                Internal_ScriptTimer_scalar_deleting_destructor(oldObject, 1);
        }
        return *this;
    }

    Counted_1414741e0* object;
};

struct PtrArray_1414741e0
{
    CountedPtr_1414741e0* data;     // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

// Copies the first element into out; false when the array is empty.
bool BSTPriorityQueue_Peek_2(PtrArray_1414741e0* array, CountedPtr_1414741e0* out)
{
    if (array->size == 0)
        return false;
    *out = array->data[0];
    return true;
}
}   // namespace f4m_1414741e0

// @f4 0x141474220
// BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTArrayHeapAllocator>::PeekImpl   bstbinaryheap.inl:132
namespace f4m_141474230 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141474230_51 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint8_t BSTBinaryHeap_PeekImpl(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value41 != 0)) {
        return 0;
    } else {
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint32_t value201 = *reinterpret_cast<const uint32_t*>(value171);
        *reinterpret_cast<uint32_t*>(arg2) = value201;
        const uint32_t value241 = *reinterpret_cast<const uint32_t*>(value171 + 0x4);
        *reinterpret_cast<uint32_t*>(arg2 + 0x4) = value241;
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value171 + 0x8);
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        if (!(value301 == value341)) {
            if (!(value301 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value301)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x8) = value301;
            if (!(value341 == 0)) {
                const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedExchangeAdd(&reinterpret_cast<InterlockedWord4At8*>(value341)->value, static_cast<long>((static_cast<uint32_t>(value301) | 0xffffffffu))));
                if (!((atomicValue641 - 1) != 0)) {
                    const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value341);
                    reinterpret_cast<DispatchInterface141474230_51*>(value341)->Invoke(1);
                }
            }
        }
        return 1;
    }
}
}   // namespace f4m_141474230

// @f4 0x141474280
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::PeekImpl   bstbinaryheap.inl:132
namespace f4m_141474290 {
struct ScriptResource
{
    volatile long references;
};

ScriptResource* Internal_ScriptTimer_scalar_deleting_destructor(ScriptResource* resource, uint32_t flags);

struct ResourceRef
{
    ScriptResource* resource;

    void Assign(ScriptResource* replacement)
    {
        ScriptResource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            resource = replacement;
            if (previous)
            {
                const long remaining = _InterlockedExchangeAdd(&previous->references, -1) - 1;
                if (!remaining)
                    Internal_ScriptTimer_scalar_deleting_destructor(previous, 1);
            }
        }
    }
};

struct ResourceArray
{
    ResourceRef* entries;
    size_t capacity;
    uint32_t count;

    bool BSTBinaryHeap_PeekImpl_2(ResourceRef& output) const;
};

bool ResourceArray::BSTBinaryHeap_PeekImpl_2(ResourceRef& output) const
{
    if (count == 0)
        return false;
    output.Assign(entries[0].resource);
    return true;
}
}   // namespace f4m_141474290

// @f4 0x1414742f0
// BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTArrayHeapAllocator>::PopImpl   bstbinaryheap.inl:106
namespace f4m_141474300 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};


void* BSTBinaryHeap_MoveDown_2(Object*, int);
void* BSTArray_RemoveFast(Object*, int, int);
void* BSTArrayInternal_SwapElements(void*, void*, void*, int);

bool BSTBinaryHeap_PopImpl(Object* apArg1)
{
    unsigned char tmp[16];
    if (apArg1->m10 == 0)
    {
        return 0;
    }
    if (apArg1->m10 == 1)
    {
        BSTArray_RemoveFast(apArg1, 0, apArg1->m10);
        return true;
    }
    BSTArrayInternal_SwapElements(apArg1->m0, (uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)(apArg1->m10 - 1)) << 4), tmp, 0x10);
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)(apArg1->m10 - 1)) << 4));
    if (sub->m8 != 0)
    {
        Object3* value4 = sub->m8;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8->m8, -1);
        if ((result3 - 1) == 0)
        {
            value4->vf0(1);
        }
    }
    --apArg1->m10;
    BSTBinaryHeap_MoveDown_2(apArg1, 0);
    return true;
}
}   // namespace f4m_141474300

// @f4 0x141474380
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::PopImpl   bstbinaryheap.inl:106
namespace f4m_141474390 {
// The reference-count policy of BSTSmartPointer: the count lives in the pointed-to object.  src: RTTI
struct BSTSmartPointerIntrusiveRefCount
{
};

namespace GameScript
{
    namespace Internal
    {
        // A timer waiting on the script timer heap.  src: PDB 2019-10-20
        class ScriptTimer
        {
        public:
            volatile long m_lRefCount; // 0x00
            uint32_t m_uiFireTime;     // 0x04

            ~ScriptTimer();
        };
    }

    namespace TimerEventHandler
    {
        // Orders two timers by the time they are due.  src: PDB 2019-10-20
        struct ScriptTimerCompare
        {
            bool operator()(const Internal::ScriptTimer* apLeft, const Internal::ScriptTimer* apRight) const
            {
                return apLeft->m_uiFireTime > apRight->m_uiFireTime;
            }
        };
    }
}

// The deleting destructor of ScriptTimer, bound at the address the game calls.  src: PC_PDB_2019
void Internal_ScriptTimer_scalar_deleting_destructor(GameScript::Internal::ScriptTimer* apTimer, unsigned int auiFlags);

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject; // 0x00

    T* operator->() const { return m_pObject; }

    ~BSTSmartPointer()
    {
        T* const pObject = m_pObject;
        if (pObject == nullptr)
            return;
        if (_InterlockedDecrement(&pObject->m_lRefCount) == 0)
            Internal_ScriptTimer_scalar_deleting_destructor(pObject, 1);
    }
};

typedef BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> ScriptTimerPtr;

// The engine's dynamic array over a heap block: data at 0, capacity at 8, size at 0x10.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

// A binary heap over BSTArray, ordered by its Compare base.  src: PDB 2019-10-20
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare
{
protected:
    uint32_t MoveDown(uint32_t auiIndex);

public:
    BSTArray<T, Allocator> HeapArray; // 0x00

protected:
    bool PopImpl();
};

// Takes the top timer off the heap: the last timer replaces it, the popped timer is released and the replacement sinks
// to where it belongs.  src: PC_PDB_2019 0x141474390
template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PopImpl()
{
    if (HeapArray.size == 0)
        return false;

    if (HeapArray.size == 1)
    {
        HeapArray.RemoveFast(0, 1);
        return true;
    }

    ScriptTimerPtr* const pRoot = &HeapArray[0];
    ScriptTimerPtr* const pLast = &HeapArray[HeapArray.size - 1];

    GameScript::Internal::ScriptTimer* const pFirst = pRoot->m_pObject;
    pRoot->m_pObject = pLast->m_pObject;
    pLast->m_pObject = pFirst;

    HeapArray[HeapArray.size - 1].~ScriptTimerPtr();
    --HeapArray.size;

    MoveDown(0);
    return true;
}

template bool BSTBinaryHeap<ScriptTimerPtr, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::PopImpl();
}   // namespace f4m_141474390

// @f4 0x141474400
// BSTPriorityQueue<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTDefaultBinaryHeap>::Push   bstpriorityqueue.h:109
namespace f4m_141474410 {
// The array the entry is pushed into; only passed through to the helpers here.
struct Array;

int BSTArray_Add(Array* self, const void* value);
void BSTBinaryHeap_MoveUp(Array* self, int index);

// Appends a value to the array and reorders the heap when the insertion landed.
bool BSTPriorityQueue_Push(Array* self, const void* value)
{
    int index = BSTArray_Add(self, value);
    bool inserted = index != -1;
    if (inserted)
        BSTBinaryHeap_MoveUp(self, index);
    return inserted;
}
}   // namespace f4m_141474410

// @f4 0x141474450
// BSTBinaryHeap<GameScript::TimerEventHandler::WaitingTimer,GreaterThanOperator<GameScript::TimerEventHandler::WaitingTimer>,BSTArrayHeapAllocator>::PushImpl   bstbinaryheap.inl:144
namespace f4m_141474460 {
int BSTArray_Add(void* list);
void BSTBinaryHeap_MoveUp(void* list, int index);

// src: reasoned; finds the index (BSTArray_Add) and removes it (BSTBinaryHeap_MoveUp); true when it was found. Name unknown.
bool BSTBinaryHeap_PushImpl(void* list)
{
    int index = BSTArray_Add(list);
    bool found = index != -1;
    if (found) {
        BSTBinaryHeap_MoveUp(list, index);
    }
    return found;
}
}   // namespace f4m_141474460

// @f4 0x141474490
// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,GameScript::TimerEventHandler::ScriptTimerCompare,BSTArrayHeapAllocator>::PushImpl   bstbinaryheap.inl:144
namespace f4m_1414744a0 {
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c4a948[];

// MoveUp restores heap order after an insertion  // src: PDB 1.10.155
extern void BSTBinaryHeap_MoveUp_2(void* heap, uint32_t index);

namespace {

struct ScriptTimerRef {
    void* pPtr;
};

struct TimerHeapArray {
    ScriptTimerRef* pBuffer;
    uint32_t iAllocSize;
    uint32_t reserved;
    BSTArrayBase base;
};

struct TimerHeap {
    TimerHeapArray heapArray;
};

struct AllocatorFunctorStorage {
    const void* vftable;
    TimerHeap* allocator;
};

}  // namespace

// BSTBinaryHeap<BSTSmartPointer<GameScript::Internal::ScriptTimer>, GameScript::TimerEventHandler::ScriptTimerCompare, BSTArrayHeapAllocator>::PushImpl  // src: PDB 1.10.155
bool BSTBinaryHeap_PushImpl_2(TimerHeap* this_, const ScriptTimerRef* arElement)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c4a948;
    arFunctor.allocator = this_;
    uint32_t index = this_->heapArray.base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor),
        this_->heapArray.iAllocSize, 8);
    arFunctor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFFu) {
        ScriptTimerRef* element = &this_->heapArray.pBuffer[index];
        if (element != nullptr) {
            element->pPtr = arElement->pPtr;
            if (arElement->pPtr != nullptr)
                _InterlockedIncrement(reinterpret_cast<long*>(arElement->pPtr));
        }
    }
    bool ok = (index != 0xFFFFFFFFu);
    if (ok)
        BSTBinaryHeap_MoveUp_2(this_, index);
    return ok;
}
}   // namespace f4m_1414744a0

// @f4 0x141474580
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141474590 {
// Reference-counted script VM a waiting timer keeps alive.  src: PDB 1.10.155
struct TimerVMHandle {
    virtual void Release(int releaseKind) = 0;  // vtable slot 0
    volatile long refCount;                     // offset 8
};

// One timer queue entry: target time, stack id and the VM handle.  src: PDB 1.10.155
struct WaitingTimer {
    uint32_t uiTargetTime;
    uint32_t uiStackID;
    TimerVMHandle* pVM;  // offset 8
};

// BSTArray<WaitingTimer, BSTArrayHeapAllocator>: allocator then array base.  src: PDB 1.10.155
struct WaitingTimerArray {
    BSTArrayHeapAllocator allocator;  // offset 0: data, capacity
    BSTArrayBase base;                // offset 0x10: size
};

// BSTArray<GameScript::TimerEventHandler::WaitingTimer, BSTArrayHeapAllocator>::RemoveFast  // src: PDB 1.10.155
void BSTArray_RemoveFast(WaitingTimerArray* arr, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t auiCount = aiHowMany;
    if (arr->base.size - aiIndex - aiHowMany < aiHowMany)
        auiCount = arr->base.size - aiIndex - aiHowMany;

    WaitingTimer* elem = (WaitingTimer*)arr->allocator.data + aiIndex;
    if (aiHowMany != 0) {
        int64_t i = aiHowMany;
        do {
            TimerVMHandle* vm = elem->pVM;
            if (vm && _InterlockedDecrement(&vm->refCount) == 0)
                vm->Release(1);
            ++elem;
        } while (--i != 0);
    }

    arr->base.MoveItems(arr->allocator.data, aiIndex, arr->base.size - auiCount, auiCount, sizeof(WaitingTimer));
    arr->base.size -= aiHowMany;
}
}   // namespace f4m_141474590

// @f4 0x141474640
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141474650 {
struct RefObj_141474650 {
    volatile long refCount;
};

struct Arr_141474650 {
    RefObj_141474650** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void Internal_ScriptTimer_scalar_deleting_destructor(RefObj_141474650* obj, uint32_t flag);

void BSTArray_RemoveFast_2(Arr_141474650* arr, uint32_t index, uint32_t count) {
    uint32_t rem = arr->base.size - index - count;
    uint32_t moveCount = count;
    if (rem < count) {
        moveCount = rem;
    }
    RefObj_141474650** it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            RefObj_141474650* p = *it;
            if (p) {
                if (_InterlockedDecrement(&p->refCount) == 0) {
                    Internal_ScriptTimer_scalar_deleting_destructor(p, 1);
                }
            }
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->data, index, arr->base.size - moveCount, moveCount, sizeof(RefObj_141474650*));
    arr->base.size -= count;
}
}   // namespace f4m_141474650

// @f4 0x141474700
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_141474710 {
struct Object_141474710;
struct Object2_141474710;
struct Object3_141474710;

struct Object_141474710
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2_141474710
{
    uint8_t pad0[0x8];
    Object3_141474710* m8; // +0x8
};

struct Object3_141474710
{
    virtual void unk0(int);
    int m8; // +0x8
};



void BSTArray_RemoveLast(Object_141474710* apArg1)
{
    Object2_141474710* sub = (Object2_141474710*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)(apArg1->m10 - 1)) << 4));
    if (sub->m8 != 0)
    {
        Object3_141474710* value2 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value2->unk0(1);
        }
    }
    --apArg1->m10;
}
}   // namespace f4m_141474710

// @f4 0x141474740
// BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_141474750 {
struct Counted_141474750 {
    volatile long refCount;  // 00
};

void Internal_ScriptTimer_scalar_deleting_destructor(Counted_141474750* object, unsigned int flags);

struct Array_141474750 {
    Counted_141474750** items;  // 00
    void* unk08;                // 08
    unsigned int count;         // 10
};

// src: reasoned; drops the last item (releasing its reference through Internal_ScriptTimer_scalar_deleting_destructor). Name unknown.
void BSTArray_RemoveLast_2(Array_141474750* array)
{
    Counted_141474750* object = array->items[array->count - 1];
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        Internal_ScriptTimer_scalar_deleting_destructor(object, 1);
    }
    --array->count;
}
}   // namespace f4m_141474750

// @f4 0x141474780
// BSTArray<GameScript::TimerEventHandler::WaitingTimer,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_141474790 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_141474790

// @f4 0x1414747e0
// BSTArrayInternal::SwapItems<GameScript::TimerEventHandler::WaitingTimer,16>::Swap   bstarray.inl:1231
namespace f4m_1414747f0 {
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
}   // namespace f4m_1414747f0

// @f4 0x142adeae0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142adeaf0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142adeaf0

// @f4 0x142adeb00
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142adeb10 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142adeb10

// @f4 0x142adeb20
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142adeb30 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142adeb30

// @f4 0x142adeb30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142adeb40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142adeb40

// @f4 0x142adeb50
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142adeb60 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142adeb60

// @f4 0x142adeb70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142adeb80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142adeb80

// @f4 0x142adeb90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142adeba0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142adeba0

// @f4 0x142adebb0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142adebc0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142adebc0

// @f4 0x142adebe0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142adebf0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142adebf0

// @f4 0x142adec10
// `anonymous namespace'::`dynamic initializer for 'sOnTimerEventC''   bgsgamescripttimereventhandler.cpp:25
namespace f4m_142adec20 {
class BSFixedString;
extern BSFixedString sOnTimerEventC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sOnTimerEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTimer" event literal.
void InitializeOnTimerFixedString()
{
    BSFixedString_ctor_2(&sOnTimerEventC_f, "OnTimer");
    atexit_f(destroy_sOnTimerEventC);
}
}   // namespace f4m_142adec20

// @f4 0x142adec40
// `anonymous namespace'::`dynamic initializer for 'sOnTimerGameTimeEventC''   bgsgamescripttimereventhandler.cpp:26
namespace f4m_142adec50 {
class BSFixedString;
extern BSFixedString sOnTimerGameTimeEventC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sOnTimerGameTimeEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTimerGameTime" event literal.
void InitializeOnTimerGameTimeFixedString()
{
    BSFixedString_ctor_2(&sOnTimerGameTimeEventC_f, "OnTimerGameTime");
    atexit_f(destroy_sOnTimerGameTimeEventC);
}
}   // namespace f4m_142adec50

// @f4 0x142adec70
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142adec80 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142adec80

// @f4 0x142adeca0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142adecb0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_2(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142adecb0

// @f4 0x142adecd0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142adece0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142adece0

// @f4 0x142aded00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aded10 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adf644;
extern float DAT_145adf648;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adf644 = fBS2HkScaleSC_f;
	DAT_145adf648 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aded10

// @f4 0x142aded30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aded40 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adf634;
extern float DAT_145adf638;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adf634 = fHk2BSScaleSC;
	DAT_145adf638 = fHk2BSScaleSC;
}
}   // namespace f4m_142aded40

// @f4 0x142bfba50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bfba60 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bfba60

// @f4 0x142bfbae0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfbaf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfbaf0

// @f4 0x142bfbaf0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfbb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfbb00

// @f4 0x142bfbb00
// `anonymous namespace'::`dynamic atexit destructor for 'sOnTimerEventC''
namespace f4m_142bfbb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTimerEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnTimerEventC() { BSFixedString_dtor(&sOnTimerEventC_f); }
}   // namespace f4m_142bfbb10

// @f4 0x142bfbb10
// `anonymous namespace'::`dynamic atexit destructor for 'sOnTimerGameTimeEventC''
namespace f4m_142bfbb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTimerGameTimeEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnTimerGameTimeEventC() { BSFixedString_dtor(&sOnTimerGameTimeEventC_f); }
}   // namespace f4m_142bfbb20

// @f4 0x142bfbb20
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfbb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfbb30

// @f4 0x142bfbb30
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfbb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfbb40

// @f4 0x142bfbb40
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfbb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfbb50
