#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x1425ad8d0
// ??0?$ConstLockedPtr@VAsyncOperation@_impl@bnet@@VSharedMutex@23@@_impl@bnet@@QEAA@PEBVAsyncOperation@12@PEAVSharedMutex@12@@Z
namespace f4m_1425ad8e0 {
// Thunk that enters the critical section at the given address (src: shared symbol map).
void impl_Mutex_lock(void* section);

// Object whose +0x10 field is the critical section guarding it.
struct LockOwner {
    uint8_t reserved[0x10];
    void* criticalSection;
};

// Guard recording an object together with the owner that locks it.  Name unknown (Q9).
struct LockGuard {
    void* object;
    void* owner;
};

LockGuard* impl_ConstLockedPtr_ctor(LockGuard* self, void* object, LockOwner* owner)
{
    self->object = object;
    self->owner = owner;
    if (owner)
        impl_Mutex_lock(&owner->criticalSection);
    return self;
}
}   // namespace f4m_1425ad8e0

// @f4 0x1425ad910
// ??0?$LockedPtr@VAsyncOperation@_impl@bnet@@VSharedMutex@23@@_impl@bnet@@QEAA@PEAVAsyncOperation@12@PEAVSharedMutex@12@@Z
namespace f4m_1425ad920 {
void impl_Mutex_lock(void* counter); // adds a reference

struct Shared_1425ad920
{
    uint8_t unk00[0x10];
    uint8_t counter[1]; // 0x10
};

struct Handle_1425ad920
{
    Handle_1425ad920* impl_LockedPtr_ctor(void* object, Shared_1425ad920* shared);

    void*             object; // 0x00
    Shared_1425ad920* shared; // 0x08
};

// Constructor, written out by hand: stores the pair and takes a reference on the shared part.
Handle_1425ad920* Handle_1425ad920::impl_LockedPtr_ctor(void* object, Shared_1425ad920* shared)
{
    this->object = object;
    this->shared = shared;
    if (shared)
    {
        impl_Mutex_lock(shared->counter);
    }
    return this;
}
}   // namespace f4m_1425ad920

// @f4 0x1425ad950
// ??0?$Observer@V?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@@_impl@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1425ad960 {
struct Mutex
{
	void impl_Mutex_lock();  // lock
	void impl_Mutex_unlock();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

typedef void (*FreeFunc)(void* a_memory);
extern FreeFunc DAT_1465a34c0;

struct ScopedSharedLock
{
	explicit ScopedSharedLock(SharedLock* a_lock) : lock(a_lock)
	{
		if (lock) {
			_InterlockedExchangeAdd(&lock->refCount, 1);
			lock->mutex.impl_Mutex_lock();
		}
	}

	~ScopedSharedLock()
	{
		if (lock) {
			lock->mutex.impl_Mutex_unlock();
			if (_InterlockedDecrement(&lock->refCount) <= 0) {
				lock->Destroy(0);
				DAT_1465a34c0(lock);
			}
		}
	}

	SharedLock* lock;
};

struct NodeList;

struct ListEntry
{
	uint64_t  unk00;  // 00
	uint64_t  unk08;  // 08
	NodeList* list;   // 10
};

struct NodeList
{
	NodeList* impl_Observer_ctor(NodeList& a_rhs);

	ListEntry*  head;  // 00
	ListEntry*  tail;  // 08
	SharedLock* lock;  // 10
};

NodeList* NodeList::impl_Observer_ctor(NodeList& a_rhs)
{
	ScopedSharedLock guard(a_rhs.lock);
	lock = a_rhs.lock;
	head = a_rhs.head;
	tail = a_rhs.tail;
	if (head)
		head->list = this;
	a_rhs.head = 0;
	a_rhs.lock = 0;
	return this;
}
}   // namespace f4m_1425ad960

// @f4 0x1425ada30
// ??0AsyncOperationProxy@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1425ada40 {
struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" {
    void impl_Observer_ctor(TargetObject* self);
}

TargetObject* bnet_AsyncOperationProxy_ctor(TargetObject* self, TargetObject* source) {
    impl_Observer_ctor(self);
    self->unk18 = source->unk18;
    return self;
}
}   // namespace f4m_1425ada40

// @f4 0x1425ada60
// ??0AsyncOperationProxy@bnet@@QEAA@PEAV?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@1@@Z
namespace f4m_1425ada70 {
// src: reasoned name 0x1425ada70 (no symbol or RTTI names it)
// Binds a handle to its source: the handle shares the source's reference-counted block, takes a reference on it,
// and caches the data of the locked source.

struct SharedBlock;
void impl_Mutex_unlock(void* apLock);   // leaves the block's critical section

struct Handle;

struct Source
{
    void* pVTable;           // +00 (not used here)
    void* pData;             // +08 the value a handle caches
    Handle* pHandle;         // +10
    SharedBlock* pBlock;     // +18
};

struct SharedBlock
{
    void* pOwner;               // +00 (not used here)
    volatile long iRefCount;    // +08
    void* pLock;                // +10 the block's critical section starts here
};

// The source, locked through a handle; unlocks the block when it goes out of scope.
struct LockedRef
{
    Source* pSource;         // +00
    SharedBlock* pBlock;     // +08

    ~LockedRef()
    {
        if (pBlock)
            impl_Mutex_unlock(&pBlock->pLock);
    }
};

// One counted reference on a source's shared block.
struct SharedRef
{
    SharedRef(Handle* apHandle, Source* apSource)
    {
        pBlock = apSource->pBlock;
        apSource->pHandle = apHandle;
        _InterlockedExchangeAdd(&pBlock->iRefCount, 1);
    }
    ~SharedRef();

    SharedBlock* pBlock;
};

// The part of the handle that is destroyed when reading the value fails.
struct HandleBase
{
    HandleBase(Handle* apHandle, Source* apSource)
        : pSource(apSource), kShared(apHandle, apSource)
    {
    }
    ~HandleBase();

    Source* pSource;         // 0x00
    void* pNext;             // 0x08
    SharedRef kShared;       // 0x10
};

struct Handle : HandleBase
{
    Handle(Source* apSource);

    LockedRef impl_Observer_Get();

    void* pValue;            // 0x18
};

Handle::Handle(Source* apSource)
    : HandleBase(this, apSource), pValue(apSource ? impl_Observer_Get().pSource->pData : 0)
{
}
}   // namespace f4m_1425ada70

// @f4 0x1425adad0
// ??0AsyncOperationProxy@bnet@@QEAA@XZ
namespace f4m_1425adae0 {
struct Ptr_1425adae0
{
    Ptr_1425adae0() throw() : p(0) {}
    void* p;
};

struct Obj_FUN_1425adae0
{
    Obj_FUN_1425adae0() throw();

    Ptr_1425adae0 a;    // 0x00
    uint64_t pad;       // 0x08
    Ptr_1425adae0 b;    // 0x10
    int64_t c;          // 0x18
};

Obj_FUN_1425adae0::Obj_FUN_1425adae0() throw() : c(-1)
{
}
}   // namespace f4m_1425adae0

// @f4 0x1425adaf0
// ??1?$ConstLockedPtr@VAsyncOperation@_impl@bnet@@VSharedMutex@23@@_impl@bnet@@QEAA@XZ
namespace f4m_1425adb00 {
extern "C" {
    extern void impl_Mutex_unlock(void* rcx);
}

extern "C" void impl_ConstLockedPtr_dtor(void* rcx)
{
    void* unk8 = *(void**)((uint8_t*)rcx + 8);

    if (unk8 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk8 + 0x10;
        impl_Mutex_unlock(adjusted_ptr);
    }
}
}   // namespace f4m_1425adb00

// @f4 0x1425adb10
// ??1?$LockedPtr@VAsyncOperation@_impl@bnet@@VSharedMutex@23@@_impl@bnet@@QEAA@XZ
namespace f4m_1425adb20 {
extern "C" {
    extern void impl_Mutex_unlock(void* rcx);
}

extern "C" void impl_LockedPtr_dtor(void* rcx)
{
    void* unk8 = *(void**)((uint8_t*)rcx + 8);

    if (unk8 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk8 + 0x10;
        impl_Mutex_unlock(adjusted_ptr);
    }
}
}   // namespace f4m_1425adb20

// @f4 0x1425adb30
// ??4?$Observer@V?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1425adb40 {
extern "C" void impl_Mutex_lock(void* lock);
extern "C" void impl_Mutex_unlock(void* lock);

namespace bnet {

enum BNetError {
    kBNetErrorOk = 0
};

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t mutex;

    void Lock() {
        impl_Mutex_lock(&mutex);
    }

    void Unlock() {
        impl_Mutex_unlock(&mutex);
    }
};

struct ObserverNode {
    uint64_t unk00;
    uint64_t unk08;
    void* owner;
};

template <class ObservableType>
struct ObservableLock {
    ObservableType* obs;

    explicit ObservableLock(ObservableType* o) : obs(o) {
        if (obs != 0) {
            obs->Lock();
        }
    }

    ~ObservableLock() {
        if (obs != 0) {
            obs->Unlock();
        }
    }
};

template <class ObservableType>
class Observer {
public:
    ObserverNode* node;
    uint64_t unk08;
    ObservableType* observable;

    void Release();
    Observer& impl_Observer_op_assign(Observer& other);
};

template <>
Observer<Observable<AsyncOperation, BNetError> >&
Observer<Observable<AsyncOperation, BNetError> >::impl_Observer_op_assign(
    Observer<Observable<AsyncOperation, BNetError> >& other) {
    Release();
    ObservableLock<Observable<AsyncOperation, BNetError> > lock(other.observable);
    observable = other.observable;
    node = other.node;
    unk08 = other.unk08;
    if (node != 0) {
        node->owner = this;
    }
    other.node = 0;
    other.observable = 0;
    return *this;
}

} // namespace _impl
} // namespace bnet
}   // namespace f4m_1425adb40

// @f4 0x1425adbb0
// ??4AsyncOperationProxy@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_1425adbc0 {
struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" {
    void impl_Observer_op_assign(TargetObject* self);
}

TargetObject* bnet_AsyncOperationProxy_op_assign(TargetObject* self, TargetObject* source) {
    impl_Observer_op_assign(self);
    self->unk18 = source->unk18;
    return self;
}
}   // namespace f4m_1425adbc0

// @f4 0x1425adc30
// ?Cancel@AsyncOperationProxy@bnet@@QEAAXXZ
namespace f4m_1425adc40 {
// No symbol or RTTI names this function: it takes the locked handle a shared holder hands out
// (impl_Observer_Get: lock taken on the holder's mutex), runs the held object's first virtual
// function if there is one, and lets the handle unlock the mutex again.

struct Mutex;
void impl_Mutex_lock(Mutex* apMutex);   // EnterCriticalSection wrapper
void impl_Mutex_unlock(Mutex* apMutex);   // LeaveCriticalSection wrapper

struct Mutex
{
    void* pDebugInfo;
    void Unlock() { impl_Mutex_unlock(this); }
};

class Runnable
{
public:
    virtual void Run() = 0;
};

struct LockedHolder
{
    Runnable* pObject;    // 00
    void* pReserved;      // 08
    Mutex kMutex;         // 10
};

struct LockedRef
{
    Runnable* pObject;       // 00
    LockedHolder* pHolder;   // 08

    ~LockedRef()
    {
        if (pHolder)
            pHolder->kMutex.Unlock();
    }
};

struct Owner
{
    LockedRef impl_Observer_Get();
    void bnet_AsyncOperationProxy_Cancel();
};

void Owner::bnet_AsyncOperationProxy_Cancel()
{
    LockedRef kRef = impl_Observer_Get();
    if (kRef.pObject)
        kRef.pObject->Run();
}
}   // namespace f4m_1425adc40

// @f4 0x1425adc70
// ?Get@?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@AEAA?AV?$LockedPtr@VAsyncOperation@_impl@bnet@@VSharedMutex@23@@23@XZ
namespace f4m_1425adc80 {
struct Mutex
{
	void impl_Mutex_lock();  // lock
	void impl_Mutex_unlock();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

class LockedList;

struct ListGuard
{
	ListGuard(LockedList* a_list, SharedLock* a_lock) : list(a_list), lock(a_lock)
	{
		if (lock)
			lock->mutex.impl_Mutex_lock();
	}

	~ListGuard()
	{
		if (lock)
			lock->mutex.impl_Mutex_unlock();
	}

	LockedList* list;  // 00
	SharedLock* lock;  // 08
};

class LockedList
{
public:
	ListGuard impl_Observable_Get();

	uint64_t    unk00;  // 00
	uint64_t    unk08;  // 08
	uint64_t    unk10;  // 10
	SharedLock* lock;   // 18
};

ListGuard LockedList::impl_Observable_Get()
{
	return ListGuard(this, lock);
}
}   // namespace f4m_1425adc80

// @f4 0x1425adcb0
// ?Get@?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@AEBA?AV?$ConstLockedPtr@VAsyncOperation@_impl@bnet@@VSharedMutex@23@@23@XZ
namespace f4m_1425adcc0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Mutex
{
	void impl_Mutex_lock();  // lock
	void impl_Mutex_unlock();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

class LockedList;

struct ListGuard
{
	ListGuard(LockedList* a_list, SharedLock* a_lock) : list(a_list), lock(a_lock)
	{
		if (lock)
			lock->mutex.impl_Mutex_lock();
	}

	~ListGuard()
	{
		if (lock)
			lock->mutex.impl_Mutex_unlock();
	}

	LockedList* list;  // 00
	SharedLock* lock;  // 08
};

class LockedList
{
public:
	ListGuard impl_Observable_Get_2();

	uint64_t    unk00;  // 00
	uint64_t    unk08;  // 08
	uint64_t    unk10;  // 10
	SharedLock* lock;   // 18
};

ListGuard LockedList::impl_Observable_Get_2()
{
	return ListGuard(this, lock);
}
}   // namespace f4m_1425adcc0

// @f4 0x1425adcf0
// ?Get@?$Observer@V?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@@_impl@bnet@@QEAA?AV?$LockedPtr@VAsyncOperation@_impl@bnet@@VSharedMutex@23@@23@XZ
namespace f4m_1425add00 {
struct LockState
{
    uint32_t m_state;

    void impl_Mutex_lock();
    void impl_Mutex_unlock();
};

struct RefBase
{
    uint64_t m_strongCount;
    uint64_t m_weakCount;
};

struct SharedState : RefBase, LockState
{
};

// bnet::_impl::LockedPtr<AsyncOperation, SharedMutex>, named after its destructor.
struct impl_LockedPtr_dtor
{
    void* m_target;
    SharedState* m_shared;

    impl_LockedPtr_dtor() : m_target(0), m_shared(0) {}
    ~impl_LockedPtr_dtor();
};

struct TargetObject
{
    uint64_t m_vtable;
    uint64_t m_reserved08;
    uint64_t m_reserved10;
    SharedState* m_shared;

    impl_LockedPtr_dtor impl_Observable_Get();
};

struct SharedLockGuard
{
    SharedState* m_shared;

    explicit SharedLockGuard(SharedState* shared) : m_shared(shared)
    {
        if (m_shared)
        {
            m_shared->impl_Mutex_lock();
        }
    }

    ~SharedLockGuard()
    {
        if (m_shared)
        {
            m_shared->impl_Mutex_unlock();
        }
    }
};

// bnet::_impl::Observer of an asynchronous operation.
struct Observer_1425add00
{
    TargetObject* m_target;
    uint64_t m_reserved08;
    SharedState* m_shared;

    bool IsValid() const
    {
        if (!m_shared)
        {
            return false;
        }
        SharedLockGuard guard(m_shared);
        return m_target != 0;
    }

    impl_LockedPtr_dtor Get();
};

// src: PDB 1.10.155 0x1425add00
impl_LockedPtr_dtor Observer_1425add00::Get()
{
    if (!m_shared)
    {
        return impl_LockedPtr_dtor();
    }

    SharedLockGuard outerGuard(m_shared);
    if (IsValid())
    {
        return m_target->impl_Observable_Get();
    }
    return impl_LockedPtr_dtor();
}
}   // namespace f4m_1425add00

// @f4 0x1425addb0
// ?Get@?$Observer@V?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@@_impl@bnet@@QEBA?AV?$ConstLockedPtr@VAsyncOperation@_impl@bnet@@VSharedMutex@23@@23@XZ
namespace f4m_1425addc0 {
struct LockState
{
    uint32_t m_state;

    void impl_Mutex_lock();
    void impl_Mutex_unlock();
};

struct RefBase
{
    uint64_t m_strongCount;
    uint64_t m_weakCount;
};

struct SharedState : RefBase, LockState
{
};

// bnet::_impl::ConstLockedPtr<AsyncOperation, SharedMutex>, named after its destructor.
struct impl_ConstLockedPtr_dtor
{
    void* m_target;
    SharedState* m_shared;

    impl_ConstLockedPtr_dtor() : m_target(0), m_shared(0) {}
    ~impl_ConstLockedPtr_dtor();
};

struct TargetObject
{
    uint64_t m_vtable;
    uint64_t m_reserved08;
    uint64_t m_reserved10;
    SharedState* m_shared;

    impl_ConstLockedPtr_dtor impl_Observable_Get_2();
};

struct SharedLockGuard
{
    SharedState* m_shared;

    explicit SharedLockGuard(SharedState* shared) : m_shared(shared)
    {
        if (m_shared)
        {
            m_shared->impl_Mutex_lock();
        }
    }

    ~SharedLockGuard()
    {
        if (m_shared)
        {
            m_shared->impl_Mutex_unlock();
        }
    }
};

// bnet::_impl::Observer of an asynchronous operation.
struct Observer_1425addc0
{
    TargetObject* m_target;
    uint64_t m_reserved08;
    SharedState* m_shared;

    bool IsValid() const
    {
        if (!m_shared)
        {
            return false;
        }
        SharedLockGuard guard(m_shared);
        return m_target != 0;
    }

    impl_ConstLockedPtr_dtor Get() const;
};

// src: PDB 1.10.155 0x1425addc0
impl_ConstLockedPtr_dtor Observer_1425addc0::Get() const
{
    if (!m_shared)
    {
        return impl_ConstLockedPtr_dtor();
    }

    SharedLockGuard outerGuard(m_shared);
    if (IsValid())
    {
        return m_target->impl_Observable_Get_2();
    }
    return impl_ConstLockedPtr_dtor();
}
}   // namespace f4m_1425addc0

// @f4 0x1425ade80
// ?GetProgress@AsyncOperationProxy@bnet@@QEBAMXZ
namespace f4m_1425ade90 {
extern const float DAT_142c48d60;
extern "C" void impl_Mutex_unlock(void* apLock);

struct CallbackObj
{
    virtual void VFunc00();
    virtual float VFunc08();
};

struct LockOwner
{
    uint8_t aPad00[0x10];
    uint8_t aLock[8];
};

struct LockedCallback
{
    CallbackObj* pCallback;
    LockOwner* pOwner;

    ~LockedCallback()
    {
        if (pOwner)
            impl_Mutex_unlock(pOwner->aLock);
    }
};

struct CallbackHolder
{
    LockedCallback impl_Observer_Get_2();
    float bnet_AsyncOperationProxy_GetProgress();
};

float CallbackHolder::bnet_AsyncOperationProxy_GetProgress()
{
    {
        LockedCallback kLocked = impl_Observer_Get_2();
        if (kLocked.pCallback)
            return kLocked.pCallback->VFunc08();
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1425ade90

// @f4 0x1425adef0
// ?GetTerminationState@?$Observer@V?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@@_impl@bnet@@QEBAAEBW4BNetError@3@XZ
namespace f4m_1425adf00 {
// A lock of the network library; acquiring and releasing are out of line
class BnetLock
{
};

void impl_Mutex_lock(BnetLock* apLock);
void impl_Mutex_unlock(BnetLock* apLock);

extern "C" __declspec(dllimport) void _wassert(const wchar_t* apExpression, const wchar_t* apFile, unsigned int auiLine);

// The subject an observer watches; its lock is at 0x10
class Subject
{
public:
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    BnetLock lock;   // 0x10
};

// A non-owning reference to a subject
template <class T>
class SubjectPtr
{
public:
    SubjectPtr(T* apSubject) : m_pSubject(apSubject) {}
    operator bool() const { return m_pSubject != 0; }
    T* operator->() const { return m_pSubject; }

    T* m_pSubject;
};

// An observer: alive while its first field is set, attached to one subject
class Observer
{
public:
    bool IsAlive() const { return unk00 != 0; }

    void* unk00;   // 0x00
    void* unk08;   // 0x08
    Subject* pSubject;   // 0x10
};

// While the subject exists, the observer must not be alive any more.
void** impl_Observer_GetTerminationState(Observer* apObserver)
{
    SubjectPtr<Subject> subject(apObserver->pSubject);
    if (subject)
    {
        impl_Mutex_lock(&subject->lock);
        const bool bAlive = apObserver->IsAlive();
        impl_Mutex_unlock(&subject->lock);
        if (bAlive)
        {
            _wassert(L"!IsAlive()", L"c:\\projects\\tools\\bethesdanet\\current\\bnet-sdk-cpp\\include\\impl\\../impl/pattern/Observer.h", 0x82);
        }
    }
    return &apObserver->unk08;
}
}   // namespace f4m_1425adf00

// @f4 0x1425adf70
// ?GetTerminationState@AsyncOperationProxy@bnet@@QEBA?AW4BNetError@2@XZ
namespace f4m_1425adf80 {
struct LockState
{
    uint32_t m_state;

    void impl_Mutex_lock();
    void impl_Mutex_unlock();
};

struct RefBase
{
    uint64_t m_strongCount;
    uint64_t m_weakCount;
};

struct SharedState : RefBase, LockState
{
};

struct SharedLockGuard
{
    SharedState* m_shared;

    explicit SharedLockGuard(SharedState* shared) : m_shared(shared)
    {
        if (m_shared)
            m_shared->impl_Mutex_lock();
    }

    ~SharedLockGuard()
    {
        if (m_shared)
            m_shared->impl_Mutex_unlock();
    }
};

struct AsyncOperationProxy
{
    void* m_observable;
    uint64_t m_reserved08;
    SharedState* m_shared;

    bool IsValid() const
    {
        if (!m_shared)
            return false;
        SharedLockGuard guard(m_shared);
        return m_observable != 0;
    }

    uint64_t* impl_Observer_GetTerminationState();
    uint64_t bnet_AsyncOperationProxy_GetTerminationState();
};

uint64_t AsyncOperationProxy::bnet_AsyncOperationProxy_GetTerminationState()
{
    if (IsValid())
        return 0x1000000000006ULL;
    return *impl_Observer_GetTerminationState();
}
}   // namespace f4m_1425adf80

// @f4 0x1425adfe0
// ?IsAlive@?$Observer@V?$Observable@VAsyncOperation@_impl@bnet@@W4BNetError@3@@_impl@bnet@@@_impl@bnet@@QEBA_NXZ
namespace f4m_1425adff0 {
// Both thunks end in `jmp [__imp_...]`: the game calls EnterCriticalSection and LeaveCriticalSection through the
// linker's import stubs, not through the IAT slots, so they are declared by address.
void impl_Mutex_lock(CRITICAL_SECTION* section);   // EnterCriticalSection
void impl_Mutex_unlock(CRITICAL_SECTION* section);   // LeaveCriticalSection

// src: RTTI ??_R0?AVSharedMutex@_impl@bnet@@@8, vtable 0x14304b690. A reference-counted object of 0x38 bytes that an
// observable shares with its observers: vftable (+0x00), reference count (+0x08) and the critical section (+0x10),
// which the constructor (0x1425e9220) initialises with a spin count of 100 and the destructor (0x1425e9730) deletes.
namespace bnet { namespace _impl {
class SharedMutex
{
public:
    void* vftable;                        // +0x00
    unsigned int m_refCount;              // +0x08
    CRITICAL_SECTION m_criticalSection;   // +0x10
};
} }

// The observer of bnet's observable/observer pair, as far as this function reads it (no RTTI; the shared map names its
// constructor Handle::Handle(Source*) at 0x1425ada70): the observed object (+0x00; the Release of a sibling instance,
// 0x142597100, clears it under the shared mutex and then drops the mutex), an unknown pointer (+0x08) and that mutex
// (+0x10).
class ObservableObserver
{
public:
    bool impl_Observer_IsAlive() const;

    void* m_pObservable;                        // +0x00
    void* unk08;                                // +0x08
    bnet::_impl::SharedMutex* m_pSharedMutex;   // +0x10
};

// True while the observer still refers to its observable. The reference is read under the shared mutex because Release
// clears it under the same mutex; an observer without a mutex has nothing to lock (and no reference either).
bool ObservableObserver::impl_Observer_IsAlive() const
{
    bnet::_impl::SharedMutex* mutex = m_pSharedMutex;
    if (!mutex)
        return false;
    impl_Mutex_lock(&mutex->m_criticalSection);
    bool attached;
    // Q14: both arms assign the same value; kept as a branch, it leaves the mutex pointer in a volatile register and
    // the section's address in a callee-saved one across the two calls, as in the game
    if (m_pSharedMutex != nullptr)
        attached = m_pObservable != nullptr;
    else
        attached = m_pObservable != nullptr;
    impl_Mutex_unlock(&mutex->m_criticalSection);
    return attached;
}
}   // namespace f4m_1425adff0
