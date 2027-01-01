#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>
#include <intrin.h>
#include <algorithm>
#include "BSSpinLock.h"

// @f4 0x1425fbb20
// ??$Deleter@VBaseCallback@bnet@@@Memory@_impl@bnet@@SAXPEAVBaseCallback@2@@Z
namespace f4m_1425fbb30 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425fbb30

// @f4 0x1425fbb60
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@bnet@@KA?AV?$UniquePtr@VBaseCallba
namespace f4m_1425fbb70 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class BaseCallback;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::BaseCallback> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::BaseCallback>&& ptr,
    void (*newDeleter)(bnet::BaseCallback*))
{
    return bnet::UniquePtr<bnet::BaseCallback>(bnet::UniquePtr<bnet::BaseCallback>(ptr.Release(), newDeleter));
}
}   // namespace f4m_1425fbb70

// @f4 0x1425fbb90
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Callback@Uvoid_t@b
namespace f4m_1425fbba0 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_1425fbba0

// @f4 0x1425fbc00
// ??0?$Composite@UNonThreadSafe@ta@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425fbc10 {

struct Element {
    Element();
    ~Element();

    void* a;
    void* b;
    void* c;
};

struct QueueInterface {
    QueueInterface() {}
    virtual ~QueueInterface();
};

struct Queue : QueueInterface {
    __forceinline Queue() : state(0) {}
    virtual ~Queue();

    int state;           // +0x8
    Element elems[2];    // +0x10
};

struct Job {
    virtual ~Job();

    char pad08[0x10];
};

struct Collector {
    virtual ~Collector();

    char pad20[0xc0];
};

struct Worker : Job, Collector {
    Worker();
    virtual ~Worker();
};

struct Composite : Worker {
    __forceinline Composite() {}
    virtual ~Composite();

    Queue queue;         // +0xe0
};

// bnet_Composite_ctor: constructor of the non-thread-safe bnet job composite (src: RTTI vftables).
void* bnet_Composite_ctor(Composite* self)
{
    self->Composite::Composite();
    return self;
}

}   // namespace f4m_1425fbc10

// @f4 0x1425fbc80
// ??0?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@QEAA@XZ
namespace f4m_1425fbc90 {
extern void* (*impl_Memory_s_allocator)(unsigned int size);

namespace bnet { enum BNetError { kNoError = 0 }; }

namespace bnet { namespace _impl {

class RefCount
{
public:
    RefCount()
    {
        count = 1;
    }
    virtual ~RefCount();
    std::atomic<long> count;        // 0x08
};

namespace impl_Mutex_ctor { class Mutex { public: Mutex(); char nativeMutex[0x28]; }; }

class SharedMutex : public RefCount
{
public:
    SharedMutex() {}
    virtual ~SharedMutex();
    impl_Mutex_ctor::Mutex mutex;  // 0x10
};

class AsyncOperation;

namespace impl_AsyncOperation_ctor { class ObservableBase { public: ObservableBase(); virtual ~ObservableBase(); void* owner; }; }

template <class T, class E>
class Observable : public impl_AsyncOperation_ctor::ObservableBase
{
public:
    Observable();
    virtual ~Observable() {}
    void* observer;
    SharedMutex* pMutex;        // 0x18
};

// src: RTTI
template<> Observable<AsyncOperation, BNetError>::Observable()
{
    observer = 0;
    void* memory = impl_Memory_s_allocator(sizeof(SharedMutex));
    pMutex = ::new (memory) SharedMutex;
}


}}
}   // namespace f4m_1425fbc90

// @f4 0x1425fbd10
// ??0?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UNonThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425fbd20 {
extern uint8_t ProducerConsumerQueue_QueueInternal_dtor;
extern uint8_t ProducerConsumerQueue_QueueInternal_ctor;

void eh_vector_constructor_iterator(void* lanes, uint64_t itemSize, int count, const void* ctor, const void* dtor);


struct Lane_1425fbd20
{
    void* m0;
    void* m8;
    void* m10;
};


struct QueueBase_1425fbd20
{
    QueueBase_1425fbd20() {}
    virtual ~QueueBase_1425fbd20();
};


// src: RTTI (bnet::ProducerConsumerQueue<UniquePtr<Job>, NonThreadSafe>)
struct Queue_1425fbd20 :QueueBase_1425fbd20
{
    Queue_1425fbd20();
    virtual ~Queue_1425fbd20();

    int m_count;
    Lane_1425fbd20 m_lanes[2];
};

Queue_1425fbd20::Queue_1425fbd20()
    : m_count(0)
{
    eh_vector_constructor_iterator(m_lanes, sizeof(Lane_1425fbd20), 2, &ProducerConsumerQueue_QueueInternal_ctor, &ProducerConsumerQueue_QueueInternal_dtor);
}
}

// @f4 0x1425fbd70
// ??0?$Sequence@UNonThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@QEAA@XZ
namespace f4m_1425fbd80 {
extern void* DAT_14304dbf8[];
extern void* DAT_14304dc48[];
void bnet_Composite_ctor(void* apThis);

void** bnet_Sequence_ctor(void** apThis)
{
	bnet_Composite_ctor(apThis);
	apThis[0] = DAT_14304dbf8;
	apThis[3] = DAT_14304dc48;
	return apThis;
}
}   // namespace f4m_1425fbd80

// @f4 0x1425fbda0
// ??0?$implComposite@UNonThreadSafe@ta@bnet@@@_detail@bnet@@QEAA@XZ
namespace f4m_1425fbdb0 {
extern void* DAT_14304daf8[];
extern void* DAT_14304db48[];
void detail_Composite_ctor(void* apThis);

void** detail_implComposite_ctor(void** apThis)
{
	detail_Composite_ctor(apThis);
	apThis[0] = DAT_14304daf8;
	apThis[3] = DAT_14304db48;
	return apThis;
}
}   // namespace f4m_1425fbdb0

// @f4 0x1425fbdd0
// ??0SuspendFlow@bnet@@QEAA@AEBVGlobalInfo@1@AEBVOnOperationCompleted@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_1425fbde0 {
// src: RTTI — bnet::SuspendFlow constructor (vtable symbols in binary).
extern "C" void bnet_SuspendFlow_PushSuspendSteps(void* self, void* arg1) throw(...);
extern "C" long _InterlockedExchange(volatile long* target, long value);

struct ResultSlot {
    void* pad00;
    void* field_08;
};

struct Result148 {
    ResultSlot* ptr;
    void (*del)(void*);
    ~Result148() throw(...);
};

struct Arg3 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual Result148 f4();
};

namespace bnet {
namespace ta {
    struct NonThreadSafe {};
    struct ErrorPropagation {};
}
struct Job {
    char pad08[0x10];
    virtual void j0() = 0;
};
struct IJobCollection {
    virtual void c0() = 0;
};
namespace _impl {
    class AsyncOperation {
        virtual ~AsyncOperation() throw(...) {}
    };
    template<class T, class E>
    struct Observable {
        Observable() throw(...);
        virtual ~Observable() throw(...);
        void* field_08;
        char pad10[0x18];
    };
}
enum BNetError {};
}

namespace bnet_Composite_ctor {
struct Composite : bnet::Job, bnet::IJobCollection {
    char pad_rest[0x100];
    Composite();
    virtual ~Composite() throw(...);
};
}

namespace bnet {
template<class T, class E>
struct Sequence : bnet_Composite_ctor::Composite {
    virtual ~Sequence() throw(...);
};

struct SuspendFlow
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>
    , _impl::Observable<_impl::AsyncOperation, BNetError>
{
    Result148 result_148;
    void* src_158;
    unsigned long long scale_160;
    long flags_168;
    SuspendFlow(void* arg1, void** arg2, Arg3* arg3);
};

SuspendFlow::SuspendFlow(void* arg1, void** arg2, Arg3* arg3)
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>()
    , _impl::Observable<_impl::AsyncOperation, BNetError>()
    , result_148(arg3->f4())
{
    src_158 = *arg2;
    scale_160 = 0;
    _InterlockedExchange(&flags_168, 0);
    void* srcField = field_08;
    ResultSlot* dst = result_148.ptr;
    dst->field_08 = srcField;
    bnet_SuspendFlow_PushSuspendSteps(this, arg1);
}
}
}   // namespace f4m_1425fbde0

// @f4 0x1425fbeb0
// ??0__QueueInternal@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UNonThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425fbec0 {
// Same code as 0x1418f09f0 (matched). Original name unknown.

struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

Object* ProducerConsumerQueue_QueueInternal_ctor_2(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1425fbec0

// @f4 0x1425fbed0
// ??1?$Composite@UNonThreadSafe@ta@bnet@@@bnet@@UEAA@XZ
namespace f4m_1425fbee0 {
// Bethesda.net client: destructor body of a job holding a two-slot producer/consumer queue of owned jobs
// (queue vtable by RTTI: bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>). Real name unknown.

namespace bnet
{
    class Job;

    template <class T>
    class UniquePtr
    {
    public:
        ~UniquePtr();

        T* pObject;
        void (*pDeleter)(T*);
        void* pContext;
    };

    template <class T>
    class IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue() {}
        virtual bool Push(T& arItem);
    };

    template <class T, class Slot, unsigned int N>
    class __declspec(novtable) FixedProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        unsigned int uiHead;
        unsigned int uiTail;
        Slot kItems[N];
    };

    class JobBase;
}

// One queue slot: an owned job (the slot destructor, at the address below, is not bound to a name yet).
namespace ProducerConsumerQueue_QueueInternal_dtor_2
{
    struct JobSlot
    {
        ~JobSlot();

        bnet::Job* pJob;
        void (*pDeleter)(bnet::Job*);
        void* pContext;
    };
}

void detail_Composite_dtor(bnet::JobBase* apThis);

namespace bnet
{
    class JobBase
    {
    public:
        ~JobBase() { detail_Composite_dtor(this); }

        char unk00[0xe0];
    };

    class QueuedJob : public JobBase
    {
    public:
        FixedProducerConsumerQueue<UniquePtr<Job>, ProducerConsumerQueue_QueueInternal_dtor_2::JobSlot, 2> kQueue;   // e0
    };
}

void bnet_Composite_dtor(bnet::QueuedJob* apThis)
{
    apThis->~QueuedJob();
}
}   // namespace f4m_1425fbee0

// @f4 0x1425fbf30
// ??1?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@MEAA@XZ
namespace f4m_1425fbf40 {
namespace bnet { enum BNetError { kNoError = 0 }; }

namespace bnet { namespace _impl {

class AsyncOperation
{
public:
    virtual ~AsyncOperation() {}
    void* pad08;
};

template <class T, class E>
class Observable;

}}

void impl_Observable_Destroy(void* self);

namespace bnet { namespace _impl {

template <class T, class E>
class Observable : public T
{
public:
    virtual ~Observable() { impl_Observable_Destroy(this); }
    void impl_Observable_dtor();
    void* node;                 // 0x10
    void* shared;               // 0x18
    void* value;                // 0x20
};

template <>
void Observable<AsyncOperation, BNetError>::impl_Observable_dtor()
{
    this->Observable<AsyncOperation, BNetError>::~Observable();
}

}}
}   // namespace f4m_1425fbf40

// @f4 0x1425fbf70
// ??1?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UNonThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425fbf80 {
extern char DAT_143043068[];
extern void ProducerConsumerQueue_QueueInternal_dtor_2(void* element);
extern void eh_vector_destructor_iterator(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement_1425fbf80 { unsigned __int64 fields[3]; };
struct QueueBase_1425fbf80 { void* vtable; unsigned __int64 field08; ~QueueBase_1425fbf80() { vtable = DAT_143043068; } };
class bnet_ProducerConsumerQueue_dtor : public QueueBase_1425fbf80 { public: QueueElement_1425fbf80 elements[2]; ~bnet_ProducerConsumerQueue_dtor(); };
bnet_ProducerConsumerQueue_dtor::~bnet_ProducerConsumerQueue_dtor() {
 eh_vector_destructor_iterator(elements, sizeof(QueueElement_1425fbf80), 2, ProducerConsumerQueue_QueueInternal_dtor_2);
}
}   // namespace f4m_1425fbf80

// @f4 0x1425fc010
// ??1?$implComposite@UNonThreadSafe@ta@bnet@@@_detail@bnet@@UEAA@XZ
namespace f4m_1425fc020 {
namespace bnet { namespace _detail {
struct Composite {
    virtual ~Composite();
};
} }

// src: reasoned tail-call wrapper for bnet::_detail::Composite::~Composite
void __cdecl CompositeDestructorThunk(bnet::_detail::Composite* composite)
{
    composite->bnet::_detail::Composite::~Composite();
}
}   // namespace f4m_1425fc020

// @f4 0x1425fc020
// ??1AsyncOperation@_impl@bnet@@MEAA@XZ
namespace f4m_1425fc030 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304dad0[];
}

void impl_AsyncOperation_dtor(void* self)
{
    *(void**)self = DAT_14304dad0;
}
}   // namespace f4m_1425fc030

// @f4 0x1425fc100
// ??1UserLock@bnet@@QEAA@XZ
namespace f4m_1425fc110 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void bnet_UserLock_dtor(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace f4m_1425fc110

// @f4 0x1425fc140
// ??1__QueueInternal@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UNonThreadSafe@ta@2@@bnet@@QEAA@XZ
namespace f4m_1425fc150 {
// Same code as 0x14019c020 (matched). Original name unknown.
void std_vector_Tidy();

void ProducerConsumerQueue_QueueInternal_dtor_2(void)
{
    std_vector_Tidy();
    return;
}
}   // namespace f4m_1425fc150

// @f4 0x1425fc150
// ??4?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1425fc160 {
extern "C" void detail_FixedString_Append(void* dst, const char* src, void* ptr);

struct _Base_1425fc160 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_1425fc160 : _Base_1425fc160 {
    char buf[8];

    _MoveObj_1425fc160* MoveConstruct_1425fc160(_MoveObj_1425fc160* rhs);
};

// Move-constructs by zeroing destination, transferring payload via detail_FixedString_Append, and clearing source.
// src: reasoned name
_MoveObj_1425fc160* _MoveObj_1425fc160::MoveConstruct_1425fc160(_MoveObj_1425fc160* rhs) {
    ptr = 0;
    buf[0] = 0;
    detail_FixedString_Append(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_1425fc160

// @f4 0x1425fc1a0
// ??4?$FixedString@D$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_1425fc1b0 {
extern "C" void detail_FixedString_Append(void* dst, const char* src, void* ptr);

struct _Base_1425fc1b0 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_1425fc1b0 : _Base_1425fc1b0 {
    char buf[8];

    _MoveObj_1425fc1b0* MoveConstruct_1425fc1b0(_MoveObj_1425fc1b0* rhs);
};

// Move-constructs by zeroing destination, transferring payload via detail_FixedString_Append, and clearing source.
// src: reasoned name
_MoveObj_1425fc1b0* _MoveObj_1425fc1b0::MoveConstruct_1425fc1b0(_MoveObj_1425fc1b0* rhs) {
    ptr = 0;
    buf[0] = 0;
    detail_FixedString_Append(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_1425fc1b0

// @f4 0x1425fc1f0
// ??4HttpResponseInfo@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1425fc200 {
struct Inner {
    uint64_t pad0;
    uint64_t x;
    uint8_t f;
};

struct Src {
    uint32_t a;
    uint32_t b;
};

extern "C" void detail_FixedString_Append(void* dst, void* src, uint64_t v);

struct Thing {
    uint32_t a;
    uint32_t b;
};

static inline void MoveInner(Inner* dst, Inner* s)
{
    dst->x = 0;
    dst->f = 0;
    detail_FixedString_Append(dst, (uint8_t*)s + 0x10, s->x);
    s->x = 0;
    s->f = 0;
}

Thing* bnet_HttpResponseInfo_op_assign(Thing* self, Src* src)
{
    self->a = src->a;
    self->b = src->b;
    MoveInner((Inner*)((uint8_t*)self + 8), (Inner*)((uint8_t*)src + 8));
    MoveInner((Inner*)((uint8_t*)self + 0x218), (Inner*)((uint8_t*)src + 0x218));
    return self;
}
}   // namespace f4m_1425fc200

// @f4 0x1425fc310
// ??_G?$Composite@UNonThreadSafe@ta@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425fc320 {
namespace bnet {
class Job;
template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}
namespace ProducerConsumerQueue_QueueInternal_dtor_2 {
struct QueueBuffer { char storage[24]; ~QueueBuffer(); };
}
struct JobQueue : bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
    uintptr_t activeBuffer;
    ProducerConsumerQueue_QueueInternal_dtor_2::QueueBuffer buffers[2];
};
namespace detail_Composite_dtor {
class WorkerBase {
    char threadState[0xe0];
public:
    ~WorkerBase();
};
}
void FreeDefaultAlignedAllocation(void*);
// the worker with nothing of its own to destroy
struct WorkerThread : detail_Composite_dtor::WorkerBase {
    ~WorkerThread() {}
};

struct JobWorker : WorkerThread {
    JobQueue queue;
    JobWorker* FUN_1425fc310(unsigned flags);
};
JobWorker* JobWorker::FUN_1425fc310(unsigned flags) {
    this->~JobWorker();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_1425fc320

// @f4 0x1425fc390
// ??_G?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@MEAAPEAXI@Z
namespace f4m_1425fc3a0 {
extern void impl_Observable_Destroy(void*);
extern void FreeDefaultAlignedAllocation(void*);
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { impl_Observable_Destroy(this); }
};
// src: RTTI Observable<AsyncOperation,BNetError> deleting destructor, 0x1425fc3a0
void* FUN_1425fc390(ObservableStorage* object,unsigned int flags) { object->ObservableStorage::~ObservableStorage(); if(flags&1) FreeDefaultAlignedAllocation(object); return object; }
}   // namespace f4m_1425fc3a0

// @f4 0x1425fc3f0
// ??_G?$Sequence@UNonThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@UEAAPEAXI@Z
namespace f4m_1425fc400 {
namespace bnet {
class Job;
template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}
namespace ProducerConsumerQueue_QueueInternal_dtor_2 {
struct QueueBuffer { char storage[24]; ~QueueBuffer(); };
}
struct JobQueue : bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
    uintptr_t activeBuffer;
    ProducerConsumerQueue_QueueInternal_dtor_2::QueueBuffer buffers[2];
};
namespace detail_Composite_dtor {
class WorkerBase {
    char threadState[0xe0];
public:
    ~WorkerBase();
};
}
void FreeDefaultAlignedAllocation(void*);
// the worker with nothing of its own to destroy
struct WorkerThread : detail_Composite_dtor::WorkerBase {
    ~WorkerThread() {}
};

struct JobWorker : WorkerThread {
    JobQueue queue;
    JobWorker* FUN_1425fc3f0(unsigned flags);
};
JobWorker* JobWorker::FUN_1425fc3f0(unsigned flags) {
    this->~JobWorker();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_1425fc400

// @f4 0x1425fc470
// ??_G?$implComposite@UNonThreadSafe@ta@bnet@@@_detail@bnet@@UEAAPEAXI@Z
namespace f4m_1425fc480 {
void detail_Composite_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425fc470(void* apArg1, int apArg2)
{
    detail_Composite_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425fc480

// @f4 0x1425fc4a0
// ??_GAsyncOperation@_impl@bnet@@MEAAPEAXI@Z
namespace f4m_1425fc4b0 {
struct DispatchReleaser1425fc4b0 { const void* dispatch; };
extern const char DAT_14304dad0[];
void op_delete(DispatchReleaser1425fc4b0* self);

DispatchReleaser1425fc4b0* FUN_1425fc4a0(DispatchReleaser1425fc4b0* self, uint32_t flags)
{
    self->dispatch = DAT_14304dad0;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425fc4b0

// @f4 0x1425fc4d0
// ??_GSuspendFlow@bnet@@UEAAPEAXI@Z
namespace f4m_1425fc4e0 {
void bnet_SuspendFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425fc4d0(void* apArg1, int apArg2)
{
    bnet_SuspendFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425fc4e0

// @f4 0x1425fc620
// ?Destroy@?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@AEAAXXZ
namespace f4m_1425fc630 {
extern void (*DAT_1465a34c0)(void*);

void impl_Mutex_lock(void* lock);
void impl_Mutex_unlock(void* lock);

struct Shared_1425fc630
{
    virtual void Destroy(int flags);
    int refCount;               // 0x08
    uint8_t pad0c[4];
    uint8_t lock[8];            // 0x10
};

struct Node_1425fc630
{
    void* next;                 // 0x00
    void* value;                // 0x08
    Shared_1425fc630* guard;    // 0x10
};

struct Obj_1425fc630
{
    uint8_t pad00[0x10];
    Node_1425fc630* node;       // 0x10
    Shared_1425fc630* shared;   // 0x18
    void* value;                // 0x20

    void impl_Observable_Destroy();
};

struct Lock_1425fc630
{
    Shared_1425fc630* s;
    explicit Lock_1425fc630(Shared_1425fc630* p) : s(p) { impl_Mutex_lock(s->lock); }
    ~Lock_1425fc630() { impl_Mutex_unlock(s->lock); }
};

void Obj_1425fc630::impl_Observable_Destroy()
{
    if (shared)
    {
        {
            Lock_1425fc630 outer(shared);
            Node_1425fc630* n = node;
            if (n)
            {
                Shared_1425fc630* g = n->guard;
                if (g)
                    impl_Mutex_lock(g->lock);
                n->value = value;
                n->next = 0;
                if (g)
                    impl_Mutex_unlock(g->lock);
            }
        }
        Shared_1425fc630* r = shared;
        if (_InterlockedDecrement((long*)&r->refCount) <= 0 && r)
        {
            r->Destroy(0);
            DAT_1465a34c0(r);
        }
        shared = 0;
    }
}
}   // namespace f4m_1425fc630

// @f4 0x1425fc6e0
// ?DoIsCompleted@SuspendFlow@bnet@@EEBA_NXZ
namespace f4m_1425fc6f0 {
extern "C" {
    bool detail_Composite_DoIsCompleted(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_148;
};

bool bnet_SuspendFlow_DoIsCompleted(TargetObject* self) {
    if (detail_Composite_DoIsCompleted(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425fc6f0

// @f4 0x1425fc710
// ?DoPump@?$Sequence@UNonThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@MEAAXXZ
namespace f4m_1425fc720 {
namespace bnet {
namespace ta { struct NonThreadSafe; struct ErrorPropagation; }

class Job {
public:
    virtual ~Job();
    virtual void UnknownVirtual08();
    virtual void Tick();
    virtual void UnknownVirtual18();
    virtual void SetError(uint64_t error); // inferred from error propagation
    virtual bool IsFinished(); // inferred
    std::atomic<uint64_t> error;
    std::atomic<uint32_t> started;
    std::atomic<uint32_t> errorReported;
};

class IJobCollection {
public:
    virtual void UnknownVirtual00();
};

template<class T> struct UniquePtr {
    T* ptr;
    void (*deleter)(T*);
};

template<class T, size_t N> struct SmallVector { // inferred
    T* first;
    T* last;
    T* limit;
    size_t count;
    T local[N]; // ten jobs fit inline before the vector allocates

    T* begin() { return first != last ? first : local; }
    T* end() { return first != last ? first + count : local + count; }
};

namespace _detail {
class Composite : public Job, public IJobCollection {
public:
    virtual void CollectFinished(); // inferred
    SmallVector<UniquePtr<Job>, 10> jobs;
};
}

template<class ThreadPolicy, class ErrorPolicy> class Sequence;
template<> class Sequence<ta::NonThreadSafe, ta::ErrorPropagation> : public _detail::Composite {
public:
    void Tick();
};
}

typedef bnet::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation> SequenceType;
void detail_Composite_DoPump(bnet::_detail::Composite*); // Composite's own Tick (its vtable slot 2)
bool bnet_Job_Pump(bnet::Job*);

// src: reasoned 0x1425fc720, advances the first job in the sequence
void SequenceType::Tick()
{
    detail_Composite_DoPump(this);
    if (jobs.begin() != jobs.end()) {
        Job* job = jobs.begin()->ptr;
        bnet_Job_Pump(job);
        if (job->error.load())
            SetError(job->error.load());
    }
    CollectFinished();
}
}   // namespace f4m_1425fc720

// @f4 0x1425fc7d0
// ?DoPump@SuspendFlow@bnet@@EEAAXXZ
namespace f4m_1425fc7e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet {

struct LogoutResult {
    virtual void VFunc0();
    virtual void Release();
    virtual void VFunc2();
    virtual uint64_t GetResult();

    uint64_t pad08;
    uint64_t pad10;
    uint64_t m_status;
};

struct LogoutGuard {
    LogoutResult* m_ptr;
    void (*m_dtor)(LogoutResult*);

    ~LogoutGuard() {
        if (m_dtor) {
            m_dtor(m_ptr);
        }
    }
};

struct LogoutHandler {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void OnComplete(const LogoutGuard& guard);
};

extern "C" void bnet_Sequence_DoPump(void* self);
LogoutGuard impl_UniquePtrFactory_StaticCast(LogoutResult** ppResult);

class LogoutFlow {
public:
    virtual ~LogoutFlow();
    virtual void VFunc1();
    virtual void Update_1425fc7e0();

    __forceinline void Dispatch(const LogoutGuard& guard) {
        if (m_handler != nullptr) {
            m_handler->OnComplete(guard);
        } else {
            guard.m_ptr->Release();
        }
    }

    std::atomic<uint64_t> m_state;
    uint8_t pad10[0x130];
    uint64_t m_result;
    LogoutResult* m_logoutResult;
    uint64_t pad150;
    LogoutHandler* m_handler;
    uint64_t pad160;
    std::atomic<uint32_t> m_completed;
};

// src: reasoned name 0x142614f10
void LogoutFlow::Update_1425fc7e0() {
    bnet_Sequence_DoPump(this);
    if (m_completed.load() == 0 && m_logoutResult != nullptr) {
        if (m_state.load() == 0x3000000000008ULL) {
            m_logoutResult->m_status = 0x3000000000008ULL;
        }
        m_result = m_logoutResult->GetResult();
        Dispatch(impl_UniquePtrFactory_StaticCast(&m_logoutResult));
    }
}

} // namespace bnet
}   // namespace f4m_1425fc7e0

// @f4 0x1425fcc00
// ?OnError@?$Sequence@UNonThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@AEAAXPEAVJob@2@UErrorPropagation@ta@2@@Z
namespace f4m_1425fcc10 {
// src: PDB 1.10.155
// bnet::ta::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>::OnError(Job*, ErrorPropagation)
//
// Reads the job's 64-bit state word twice under a full barrier: the first read decides whether the
// error has to be reported at all, the second hands the observed value to the sequence's error handler.
// Reproducing the two hand-written barrier loops (an interlocked OR with an empty mask) is what keeps
// the compare-exchange shape and the handler call's vtable slot.

namespace bnet
{
namespace ta
{

struct NonThreadSafe { };
struct ErrorPropagation { };

class Job
{
public:
    long long pad0;
    volatile __int64 state;     // 0x08
};

class Sequence
{
public:
    virtual void OnJobStarted();
    virtual void OnJobFinished();
    virtual void OnJobCancelled();
    virtual void OnJobSucceeded();
    virtual void OnErrorReported(__int64 state);
};

} // namespace ta
} // namespace bnet

void bnet_Sequence_OnError(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace f4m_1425fcc10

// @f4 0x1425fcc50
// ?OnObservableDestruction@?$Observer@V?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@@_impl@bnet@@AEAAX$$QEAW4BNetError@3@@Z
namespace f4m_1425fcc60 {
extern "C" void impl_Mutex_lock(void* self);
extern "C" void impl_Mutex_unlock(void* self);

struct Cls_1425fcc60 {
    void* unk00;
    void* unk08;
};

extern "C" void impl_Observer_OnObservableDestruction(Cls_1425fcc60* self, void** src)
{
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (rbx != nullptr) {
        impl_Mutex_lock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
    void* rax = *src;
    self->unk00 = nullptr;
    self->unk08 = rax;
    if (rbx != nullptr) {
        impl_Mutex_unlock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
}
}   // namespace f4m_1425fcc60

// @f4 0x1425fcf30
// ?Swap@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UNonThreadSafe@ta@2@@bnet@@UEAAXXZ
namespace f4m_1425fcf40 {
extern "C" {
    struct VTable_1425fcf40 {
        void* unk_0x00;
        void* unk_0x08;
        void (*func_0x10)(void*);
    };
}

void bnet_ProducerConsumerQueue_Swap(void* self) {
    VTable_1425fcf40* vtable = *(VTable_1425fcf40**)self;
    vtable->func_0x10(self);
    int32_t* field_ptr = (int32_t*)((uint8_t*)self + 8);
    *field_ptr ^= 1;
}
}   // namespace f4m_1425fcf40

// @f4 0x1425fcf50
// ?SwapInternal@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UNonThreadSafe@ta@2@@bnet@@AEAAXU?$integral_constant@_N$0A@@std@@@Z
namespace f4m_1425fcf60 {
extern "C" {
    struct VTable_1425fcf40 {
        void* unk_0x00;
        void* unk_0x08;
        void (*func_0x10)(void*);
    };
}

void bnet_ProducerConsumerQueue_SwapInternal(void* self) {
    VTable_1425fcf40* vtable = *(VTable_1425fcf40**)self;
    vtable->func_0x10(self);
    int32_t* field_ptr = (int32_t*)((uint8_t*)self + 8);
    *field_ptr ^= 1;
}
}   // namespace f4m_1425fcf60

// @f4 0x1425fcf70
// ?UpdateSessionSuspendPoint@InternalUser@bnet@@QEAAXXZ
namespace f4m_1425fcf80 {
extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks();

// Stamps the object's time (+0x1628) with the current tick count.
void bnet_InternalUser_UpdateSessionSuspendPoint(char* object)
{
    *reinterpret_cast<long long*>(object + 0x1628) = _Xtime_get_ticks();
}
}   // namespace f4m_1425fcf80
