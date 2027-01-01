#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <cstdint>
#include <atomic>
#include <new>

// @f4 0x142661000
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$C
namespace f4m_142661010 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_142661010

// @f4 0x142661030
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$C
namespace f4m_142661040 {
void* impl_Memory_New(void* first, void* second, void* third, void* fourth, int flags);

struct Value_142661040
{
    Value_142661040(void* first, void* second, void* third);

    void* data;
};

void impl_UniquePtrFactory_Create(Value_142661040* value, void* source);

// Initialises the value from impl_Memory_New of the arguments (the first is passed for both leading parameters).
Value_142661040::Value_142661040(void* first, void* second, void* third)
{
    impl_UniquePtrFactory_Create(this, impl_Memory_New(first, first, second, third, 0));
}
}   // namespace f4m_142661040

// @f4 0x142661060
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Call
namespace f4m_142661070 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_142661070

// @f4 0x142661090
// ??$Create@VRetrieveExternalAccountRequest@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VRetrieveExternalAccountRequest@bnet@@@2@PEAVRetrieveExternalAccountRequest@2@@Z
namespace f4m_1426610a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_2(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_2(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_2);
}
}   // namespace f4m_1426610a0

// @f4 0x1426610f0
// ??$DefaultData@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@AEAAXXZ
namespace f4m_142661100 {
// src: placeholder name bnet_Callback_DefaultData (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142661100

// @f4 0x142661140
// ??$Delete@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2
namespace f4m_142661150 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142661150

// @f4 0x142661170
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callba
namespace f4m_142661180 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142661180

// @f4 0x1426611a0
// ??$Delete@VRetrieveExternalAccountRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVRetrieveExternalAccountRequest@2@@Z
namespace f4m_1426611b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426611b0

// @f4 0x1426611d0
// ??$Deleter@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@
namespace f4m_1426611e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426611e0

// @f4 0x142661200
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callb
namespace f4m_142661210 {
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
}   // namespace f4m_142661210

// @f4 0x142661230
// ??$Deleter@VRetrieveExternalAccountRequest@bnet@@@Memory@_impl@bnet@@SAXPEAVRetrieveExternalAccountRequest@2@@Z
namespace f4m_142661240 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_2(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142661240

// @f4 0x142661270
// ??$MakeCallback@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccount
namespace f4m_142661280 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet
{
class ExternalAccountInfo {};

namespace _impl
{
template <class T>
class StdAllocator {};

template <class T, int N, int M, class Alloc>
class FixedVector {};
}

template <class T>
class UniquePtr {};

class HttpResponseInfo {};
class RetrieveExternalAccountJob {};

struct MethodPtr
{
    char raw[16];
};

class FixedString512
{
public:
    void* pHeap;          // +0x000
    bool  bSet;           // +0x008
    char  szBuf[0x1ff];   // +0x009

    FixedString512() : pHeap(0), bSet(false) {}
};

// no virtuals: the error fields live in their own base
class CallbackState
{
public:
    int64_t m_errorCode;  // +0x030
    int64_t m_unk38;      // +0x038

    CallbackState() : m_errorCode(-1) {}
};

class CallbackCore
{
public:
    virtual ~CallbackCore();

    int64_t m_requestId;  // +0x008
    bool    m_hasResult;  // +0x010
    void*   m_ptr18;      // +0x018
    void*   m_ptr20;      // +0x020
    void*   m_ptr28;      // +0x028

    CallbackCore()
        : m_requestId(-1)
        , m_hasResult(false)
        , m_ptr18(0)
        , m_ptr20(0)
        , m_ptr28(0)
    {
    }
};

template <class TResult, class TInfo>
class Callback : public CallbackCore, public CallbackState
{
public:
    FixedString512 m_str1;   // +0x040
    char           m_pad248[8]; // +0x248
    FixedString512 m_str2;   // +0x250
};

template <class TCallback, class TOwner>
class CallbackBind : public TCallback
{
public:
    TOwner*   m_owner;    // +0x458
    MethodPtr m_method;   // +0x460

    CallbackBind(TOwner* apOwner, MethodPtr aMethod)
        : m_method(aMethod)
    {
        m_owner = apOwner;
    }

    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<
    bnet::Callback<
        bnet::UniquePtr<bnet::ExternalAccountInfo>,
        bnet::HttpResponseInfo>,
    bnet::RetrieveExternalAccountJob>
    AuthLegalDocsCallbackBind;

// src: RTTI (bnet::CallbackBind for AuthenticationFlow)
AuthLegalDocsCallbackBind bnet_MakeCallback(bnet::RetrieveExternalAccountJob* apOwner, bnet::MethodPtr aMethod)
{
    return AuthLegalDocsCallbackBind(apOwner, aMethod);
}
}   // namespace f4m_142661280

// @f4 0x1426612e0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Cal
namespace f4m_1426612f0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305d6c8[];
    extern void* DAT_14305d870[];
}

struct _1426612f0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426612f0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426612f0_Sub1 {
    uint64_t m00;
    _1426612f0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426612f0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426612f0_Sub2() : m00(0), m08(0) {}
};

struct _1426612f0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426612f0_Zero3 z;
    _1426612f0_Sub1 s1;
    uint8_t pad38[8];
    _1426612f0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426612f0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426612f0_Base(const _1426612f0_Base& o)
        : vtbl(DAT_14305d6c8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426612f0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426612f0_CallbackBind : public _1426612f0_Base {
    _1426612f0_Tail tail;

    _1426612f0_CallbackBind(const _1426612f0_CallbackBind& o)
        : _1426612f0_Base(o)
    {
        vtbl = DAT_14305d870;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426612f0_CallbackBind* Clone();
};

_1426612f0_CallbackBind* _1426612f0_CallbackBind::Clone() {
    return new _1426612f0_CallbackBind(*this);
}
}   // namespace f4m_1426612f0

// @f4 0x142661390
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callba
namespace f4m_1426613a0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305d6c8[];
    extern void* DAT_14305d870[];
}

struct _1426613a0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426613a0_MovePair(_1426613a0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426613a0_Sub1 {
    uint64_t m00;
    _1426613a0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426613a0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426613a0_Sub2() : m00(0), m08(0) {}
};

struct _1426613a0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426613a0_MovePair mp;
    uint64_t p28;
    _1426613a0_Sub1 s1;
    uint8_t pad38[8];
    _1426613a0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426613a0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _1426613a0_Base(_1426613a0_Base& o)
        : vtbl(DAT_14305d6c8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426613a0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426613a0_CallbackBind : public _1426613a0_Base {
    _1426613a0_Tail tail;

    _1426613a0_CallbackBind(_1426613a0_CallbackBind& o)
        : _1426613a0_Base(o)
    {
        vtbl = DAT_14305d870;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426613a0_CallbackBind* MoveClone();
};

_1426613a0_CallbackBind* _1426613a0_CallbackBind::MoveClone() {
    return new _1426613a0_CallbackBind(*this);
}
}   // namespace f4m_1426613a0

// @f4 0x142661450
// ??$New@VRetrieveExternalAccountRequest@bnet@@AEBVGlobalInfo@2@AEBUExternalAuthInfo@2@AEAV?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveE
namespace f4m_142661460 {
extern void* (*impl_Memory_s_allocator)(size_t);

struct Callback_FUN_1426c6ba0 {
    Callback_FUN_1426c6ba0(void* a, void* b, void* c);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char storage[0x22668];
};

Callback_FUN_1426c6ba0* impl_Memory_New_3(void* a, void* b, void* c)
{
    return new (impl_Memory_s_allocator(sizeof(Callback_FUN_1426c6ba0))) Callback_FUN_1426c6ba0(a, b, c);
}
}   // namespace f4m_142661460

// @f4 0x1426614c0
// ??$SetData@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VExternalAccountInfo@bnet@@@1@@Z
namespace f4m_1426614d0 {
struct MovePair_1426614d0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426614d0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426614d0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426614d0 pair;

    void bnet_Callback_SetData(MovePair_1426614d0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426614d0::bnet_Callback_SetData(MovePair_1426614d0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426614d0

// @f4 0x142661520
// ??$StaticCast@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet
namespace f4m_142661530 {
namespace bnet {

class BaseTarget_142661530 {};
class DerivedSource_142661530 : public BaseTarget_142661530 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142661530> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142661530>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142661530*))
{
    bnet::UniquePtr<bnet::DerivedSource_142661530> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142661530>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142661530>(static_cast<bnet::BaseTarget_142661530*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142661530

// @f4 0x142661550
// ??$StaticCast@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet
namespace f4m_142661560 {
extern const char impl_Memory_Deleter_4[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_4, key, 0);
    return self;
}
}   // namespace f4m_142661560

// @f4 0x142661610
// ??0?$BaseCallbackJob@V?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@UThreadSafe@ta@2@@bnet@@IEAA@AEBVOnO
namespace f4m_142661620 {
// bnet::BaseCallbackJob<Sequence<ThreadSafe, ErrorPropagation>, Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, ThreadSafe>
// constructor.  src: RTTI (vtable names ??_7?$BaseCallbackJob@...@6BJob@1@@ / 6BIJobCollection@1@@)
namespace bnet {

namespace ta {
struct ThreadSafe;
struct ErrorPropagation;

template <class T>
class Atomic
{
public:
    Atomic(T v) { _InterlockedExchange(&value, v); }
    long value;
};
}

class ExternalAccountInfo;
class HttpResponseInfo;
template <class T> class UniquePtr;

class Job
{
public:
    virtual ~Job();
    virtual void Run();
    void* jobData[2];
};

class IJobCollection
{
public:
    virtual void Add();
};

// Composite<ThreadSafe> (out-of-line ctor 0x1425f92f0)
class Composite_FUN_1425f92f0 : public Job, public IJobCollection
{
public:
    Composite_FUN_1425f92f0();
    ~Composite_FUN_1425f92f0();
    char compositeData[0x178 - 0x20];
};

template <class P, class E>
class Sequence : public Composite_FUN_1425f92f0
{
public:
    Sequence() {}
};

// type-erased callable stored in place; copies itself into a destination buffer
class CallbackImpl
{
public:
    virtual ~CallbackImpl();
    virtual void Invoke();
    virtual void Unused2();
    virtual void Unused3();
    virtual void CloneTo(void* where) const;
};

template <class R, class A>
class Callback
{
public:
    void* storage[4];
};

template <class Base, class CB, class P>
class BaseCallbackJob : public Base
{
public:
    BaseCallbackJob(void* const& context, const CallbackImpl& cb);

    ta::Atomic<long> state;
    ta::Atomic<long> result;
    void* context;
    CB callback;
};

template <class Base, class CB, class P>
BaseCallbackJob<Base, CB, P>::BaseCallbackJob(void* const& ctx, const CallbackImpl& cb)
    : state(0), result(0), context(ctx)
{
    cb.CloneTo(&callback);
}

template BaseCallbackJob<Sequence<ta::ThreadSafe, ta::ErrorPropagation>, Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, ta::ThreadSafe>::BaseCallbackJob(void* const&, const CallbackImpl&);

}
}   // namespace f4m_142661620

// @f4 0x142661920
// ??0?$CallbackSequence@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UThreadSafe@ta@2@UErrorPropagation@42@@bnet@@IEAA@AEBVOnOperationCompleted@1@AEBV?$Callback@
namespace f4m_142661930 {
extern void* DAT_14305d778[];
extern void* DAT_14305d7d0[];
void bnet_BaseCallbackJob_ctor(void* apThis);

void** bnet_CallbackSequence_ctor(void** apThis)
{
	bnet_BaseCallbackJob_ctor(apThis);
	apThis[0] = DAT_14305d778;
	apThis[3] = DAT_14305d7d0;
	return apThis;
}
}   // namespace f4m_142661930

// @f4 0x142661bd0
// ??1?$BaseCallbackJob@V?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@UThreadSafe@ta@2@@bnet@@MEAA@XZ
namespace f4m_142661be0 {
void eh_vector_destructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* apSlot);

namespace bnet {
template <class T>
class UniquePtr {
public:
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }

    T* pObject;
    void (*pDeleter)(T*);
};

class ExternalAccountInfo;
class Job;
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08, field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20[25]; };
struct JobBase_FUN_1425ec3a0 : JobStorage, JobCollectionStorage { virtual ~JobBase_FUN_1425ec3a0(); };
template <class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue() {} unsigned __int64 head; };
struct JobQueueSlot { char Storage[0x40]; };
struct JobQueue {
    IProducerConsumerQueue<Job> Interface;
    JobQueueSlot Slots[2];

    ~JobQueue() { eh_vector_destructor_iterator(Slots, sizeof(JobQueueSlot), 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor); }
};
// Never the final class, so it has no tables of its own.
struct __declspec(novtable) JobHolder : JobBase_FUN_1425ec3a0 { virtual ~JobHolder() {} };
struct __declspec(novtable) QueueJobBase : JobHolder {
    JobQueue Jobs;

    virtual ~QueueJobBase() {}
};

class ExternalAccountInfoCallbackJob_FUN_142661be0 : public QueueJobBase {
public:
    virtual ~ExternalAccountInfoCallbackJob_FUN_142661be0();

    char unk178[0x188 - 0x178];
    UniquePtr<ExternalAccountInfo> Result;
};

// src: RTTI 0x142661be0 (vtables in the code)
// src: RTTI (bnet::UniquePtr<T>)
// src: RTTI (bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>, vftable only)
// src: RTTI (the fixed two-slot producer/consumer job queue)
// src: RTTI (bnet::BaseCallbackJob's base part, destroyed out of line)
// src: RTTI (bnet::BaseCallbackJob<..., Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, ...>)
ExternalAccountInfoCallbackJob_FUN_142661be0::~ExternalAccountInfoCallbackJob_FUN_142661be0() {}
}
}   // namespace f4m_142661be0

// @f4 0x142661c70
// ??1?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA@XZ
namespace f4m_142661c80 {
struct CallbackBase_142661c80 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142661c80() {}
};

struct Callback_142661c80 : public CallbackBase_142661c80 {
    virtual ~Callback_142661c80();
};

// src: PDB 1.10.155
Callback_142661c80::~Callback_142661c80() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142661c80

// @f4 0x142661cc0
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@UEAA@XZ
namespace f4m_142661cd0 {
struct CallbackBase_142661cd0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_142661cd0() {}
};

struct Callback_142661cd0 : public CallbackBase_142661cd0 {
    virtual ~Callback_142661cd0();
};

// src: PDB 1.10.155
Callback_142661cd0::~Callback_142661cd0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142661cd0

// @f4 0x142661d10
// ??1?$CallbackSequence@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UThreadSafe@ta@2@UErrorPropagation@42@@bnet@@UEAA@XZ
namespace f4m_142661d20 {
void bnet_BaseCallbackJob_dtor();

void bnet_CallbackSequence_dtor(void)
{
    bnet_BaseCallbackJob_dtor();
    return;
}
}   // namespace f4m_142661d20

// @f4 0x142661d20
// ??1?$UniquePtr@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142661d30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142661d30

// @f4 0x142661d60
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142661d70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142661d70

// @f4 0x142661da0
// ??1?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@QEAA@XZ
namespace f4m_142661db0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142661db0

// @f4 0x142661de0
// ??1?$UniquePtr@VRetrieveExternalAccountRequest@bnet@@@bnet@@QEAA@XZ
namespace f4m_142661df0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142661df0

// @f4 0x142661e20
// ??1RetrieveExternalAccountJob@bnet@@UEAA@XZ
namespace f4m_142661e30 {
extern void impl_Observable_Destroy(void*);
extern void bnet_BaseCallbackJob_dtor(void*);
struct RootStorage {  unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; ~RootStorage(){bnet_BaseCallbackJob_dtor(this);} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { impl_Observable_Destroy(this); }
};
class bnet_RetrieveExternalAccountJob_dtor:public RootStorage { public: ObservableStorage operation; ~bnet_RetrieveExternalAccountJob_dtor(); };
// src: RTTI Observable<AsyncOperation,BNetError> base cleanup at +0x198, 0x142661e30
bnet_RetrieveExternalAccountJob_dtor::~bnet_RetrieveExternalAccountJob_dtor(){}
}   // namespace f4m_142661e30

// @f4 0x142661e80
// ??4?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_142661e90 {
struct CallbackOwnedPointer142661e90 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142661e90* MoveCallbackOwnedPointer_142661e90(CallbackOwnedPointer142661e90* destination, CallbackOwnedPointer142661e90* source)
{
    const CallbackOwnedPointer142661e90::Release sourceRelease = source->release;
    const CallbackOwnedPointer142661e90::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142661e90::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142661e90

// @f4 0x142661f10
// ??_G?$BaseCallbackJob@V?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@UThreadSafe@ta@2@@bnet@@MEAAPEAXI@Z
namespace f4m_142661f20 {
void bnet_BaseCallbackJob_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142661f10(void* apArg1, int apArg2)
{
    bnet_BaseCallbackJob_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142661f20

// @f4 0x142661f40
// ??_G?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142661f50 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class ExternalAccountInfo;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>;

}
}   // namespace f4m_142661f50

// @f4 0x142661fb0
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142661fc0 {
namespace bnet {

class ExternalAccountInfo;
class HttpResponseInfo;
class RetrieveExternalAccountJob;
template <class T> class UniquePtr {};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    char pad08[0x10];
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback()
    {
        if (cleanup)
            cleanup(context);
        context = 0;
    }
    void* context;           // 0x18
    void (*cleanup)(void*);  // 0x20
    char pad28[0x420];
};

template <class C, class T>
class CallbackBind : public C
{
public:
    virtual ~CallbackBind() {}
    void* FUN_142661fb0(unsigned int flags);
    void* object;
};

template <class C, class T>
void* CallbackBind<C, T>::FUN_142661fb0(unsigned int flags)
{
    this->CallbackBind::~CallbackBind();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class CallbackBind<Callback<UniquePtr<ExternalAccountInfo>, HttpResponseInfo>, RetrieveExternalAccountJob>;

}
}   // namespace f4m_142661fc0

// @f4 0x142662020
// ??_G?$CallbackSequence@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UThreadSafe@ta@2@UErrorPropagation@42@@bnet@@UEAAPEAXI@Z
namespace f4m_142662030 {
void bnet_BaseCallbackJob_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142662020(void* apArg1, int apArg2)
{
    bnet_BaseCallbackJob_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142662030

// @f4 0x142662050
// ??_GRetrieveExternalAccountJob@bnet@@UEAAPEAXI@Z
namespace f4m_142662060 {
extern void impl_Observable_Destroy(void*);
extern void bnet_BaseCallbackJob_dtor(void*);
struct RootStorage {  unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; ~RootStorage(){bnet_BaseCallbackJob_dtor(this);} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { impl_Observable_Destroy(this); }
};
struct Record:public RootStorage { ObservableStorage operation; };
extern void FreeDefaultAlignedAllocation(void*);
// src: RTTI RetrieveExternalAccountJob deleting destructor, 0x142662060
void* FUN_142662050(Record* object,unsigned int flags){object->~Record();if(flags&1)FreeDefaultAlignedAllocation(object);return object;}
}   // namespace f4m_142662060

// @f4 0x1426620d0
// ?BaseClone@?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_1426620e0 {
// src: PC_PDB_2019 0x1426620e0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1426620e0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1426620e0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1426620e0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1426620e0

// @f4 0x142662140
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@UEAAXXZ
namespace f4m_142662150 {
// src: PDB 1.10.155

struct UniquePtr_142662150 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_142662150() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_142662150& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_142662150() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142662150 {
    uint8_t data[0x428];
};

struct BaseA_142662150 { int a; };
struct BaseB_142662150 { int b; };
struct TargetObj_142662150 : BaseA_142662150, BaseB_142662150 {};

struct CallbackBind_142662150 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142662150 up;
    void* arg2;
    Arg3_142662150 arg3;
    TargetObj_142662150* obj;
    void (TargetObj_142662150::*fn)(void*, UniquePtr_142662150&, void*, const Arg3_142662150&);

    void Call();
};

void CallbackBind_142662150::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142662150 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142662150

// @f4 0x1426621d0
// ?Cancel@RetrieveExternalAccountJob@bnet@@UEAAXXZ
namespace f4m_1426621e0 {
// The record that holds this part at 0x198 (virtual 0x20).
class FUN_1426621e0_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct FUN_1426621e0_Inner
{
    void bnet_RetrieveExternalAccountJob_Cancel();
};

// Sends message 0x3000000000008 to the record.
void FUN_1426621e0_Inner::bnet_RetrieveExternalAccountJob_Cancel()
{
    reinterpret_cast<FUN_1426621e0_Outer*>(reinterpret_cast<char*>(this) - 0x198)->Send(0x3000000000008ull);
}
}   // namespace f4m_1426621e0

// @f4 0x1426621f0
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VExternalAc
namespace f4m_142662200 {
class CallbackBind_142662200;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142662200Ptr
{
public:
    ~CallbackBind_142662200Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142662200* m_ptr;
    void (*m_deleter)(CallbackBind_142662200*);
};

CallbackBind_142662200Ptr bnet_CallbackFactory_Create_2(const CallbackBind_142662200& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast(CallbackBind_142662200Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142662200.
class CallbackBind_142662200
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PDB 1.10.155 0x142662200
bnet_UniquePtr_dtor CallbackBind_142662200::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142662200

// @f4 0x142662250
// ?DoAbort@?$BaseCallbackJob@V?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@UThreadSafe@ta@2@@bnet@@MEAAXX
namespace f4m_142662260 {
// BaseCallbackJob<...>::DoAbort: abort the composite job under its job lock,
// then mark the job aborted.

struct WinSRWMutex_impl {
    long state;
};

void impl_WinSRWMutex_unlock(WinSRWMutex_impl* self);

struct ScopedMutex_impl {
    WinSRWMutex_impl* mutex;
    ~ScopedMutex_impl()
    {
        if (mutex)
            impl_WinSRWMutex_unlock(mutex);
    }
};

// The job's locking base; named with its address placeholder so the undefined
// member symbol binds to that address.
struct detail_implComposite_JobLock {
    ScopedMutex_impl JobLock();
};

void detail_Composite_DoAbort(void* self);

struct BaseCallbackJob_impl : detail_implComposite_JobLock {
    uint8_t unk_0000[0x17c];
    long abortFlag;
};

void bnet_BaseCallbackJob_DoAbort(BaseCallbackJob_impl* self)
{
    {
        ScopedMutex_impl lock = self->JobLock();
        detail_Composite_DoAbort(self);
    }
    _InterlockedExchange(&self->abortFlag, 1);
}
}   // namespace f4m_142662260

// @f4 0x1426622a0
// ?DoIsCompleted@?$BaseCallbackJob@V?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@UThreadSafe@ta@2@@bnet@@
namespace f4m_1426622b0 {
struct Guard;
struct Record { unsigned char pad00[0x178]; long count; };
extern void detail_implComposite_JobSharedLock(Record*,Guard*);
extern bool detail_Composite_DoIsCompleted(Record*);
extern void impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { detail_implComposite_JobSharedLock(object,this); } ~Guard() { if(lock) impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_BaseCallbackJob_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=detail_Composite_DoIsCompleted(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
}   // namespace f4m_1426622b0

// @f4 0x142662320
// ?DoPump@?$BaseCallbackJob@V?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@UThreadSafe@ta@2@@bnet@@MEAAXXZ
namespace f4m_142662330 {
struct CallbackResult_142662330;
struct CallbackSink_142662330;
struct Cleanup_142662330;

struct CallbackResult_142662330
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18() = 0;
};

struct CallbackSink_142662330
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(const Cleanup_142662330& result) = 0;

    uint64_t unk08Data;
    uint64_t unk10Data;
    uint64_t unk18Data;
    uint64_t unk20Data;
    volatile uint64_t unk28Data;
};

struct Cleanup_142662330
{
    CallbackSink_142662330* context;
    void (*callback)(void*);

    Cleanup_142662330(CallbackSink_142662330*& aContext, void (*&aCallback)(void*)) : context(aContext), callback(aCallback)
    {
        aContext = nullptr;
        aCallback = nullptr;
    }
    ~Cleanup_142662330()
    {
        if (callback != nullptr)
            callback(context);
    }
};

struct BaseCallbackJob
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual bool unk48() = 0;

    volatile long long refFlag; // +0x8
    uint8_t padding[0x168]; // +0x10
    long state; // +0x178
    CallbackSink_142662330* sink; // +0x180
    CallbackSink_142662330* pendingSink; // +0x188
    void (*pendingCallback)(void*); // +0x190

    void bnet_BaseCallbackJob_DoPump();
};

extern "C" int bnet_Sequence_DoPump(BaseCallbackJob* job);

static inline void DispatchResult(CallbackSink_142662330* sink, const Cleanup_142662330& result)
{
    if (sink != nullptr) {
        sink->unk18(result);
    } else {
        (&result.context)[0]->unk08();
    }
}

void BaseCallbackJob::bnet_BaseCallbackJob_DoPump()
{
    bnet_Sequence_DoPump(this);

    if (!this->unk48())
        return;

    if (_InterlockedOr(&this->state, 0) != 0)
        return;

    long long oldRef = _InterlockedOr64(&this->refFlag, 0);
    if (oldRef != 0)
    {
        CallbackSink_142662330* sink = this->pendingSink;
        void** vtable = *(void***)sink;
        CallbackResult_142662330* result = ((CallbackResult_142662330* (*)(CallbackSink_142662330*))vtable[3])(sink);
        if (result == nullptr)
        {
            long long oldRef2 = _InterlockedOr64(&this->refFlag, 0);
            (&this->pendingSink->unk28Data)[0] = oldRef2;
        }
    }

    {
      Cleanup_142662330 cleanup(this->pendingSink, this->pendingCallback);

      DispatchResult(this->sink, cleanup);
    }

    const int& done = 1;
    _InterlockedExchange((long*)&this->state, done);
}
}   // namespace f4m_142662330

// @f4 0x142662440
// ?GetError@?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_142662450 {
// bnet_Callback_GetError: 8-byte field getter at offset 0x28.
// src: reasoned â€” plain qword getter shape.
struct Self142662450 {
    long long f00, f08, f10, f18, f20;
    long long value;
};

long long bnet_Callback_GetError(Self142662450* self) {
    return self->value;
}
}   // namespace f4m_142662450

// @f4 0x142662450
// ?GetOperationId@?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEBA_KXZ
namespace f4m_142662460 {
// Object whose second pointer field is read by the accessor below.
struct PointerPair
{
    void* first;
    void* second;  // 0x08
};

// Returns the second pointer.
void* bnet_Callback_GetOperationId(const PointerPair* pair)
{
    return pair->second;
}
}   // namespace f4m_142662460

// @f4 0x142662460
// ?GetProgress@RetrieveExternalAccountJob@bnet@@UEBAMXZ
namespace f4m_142662470 {
extern "C" float DAT_142c48d60;

struct VTable_142662470 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool (*func28)(void*);
};

extern "C" float bnet_RetrieveExternalAccountJob_GetProgress(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self) - 0x198;
    VTable_142662470* vtbl = *reinterpret_cast<VTable_142662470**>(base);
    if (vtbl->func28(base)) {
        return DAT_142c48d60;
    }
    return 0.0f;
}
}   // namespace f4m_142662470

// @f4 0x1426624d0
// ?IsCallbackReady@?$CallbackSequence@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UThreadSafe@ta@2@UErrorPropagation@42@@bnet@@MEBA_NXZ
namespace f4m_1426624e0 {
class StreamSource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int64_t GetPosition();
};

class StreamReader
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual StreamSource* GetSource();

    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
    int64_t unk20;
    int64_t unk28;
    int64_t unk30;
    int64_t offset;
    uint8_t unk40;
    long& GetState() { return *reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x17c); }

    bool bnet_CallbackSequence_IsCallbackReady();
};

bool StreamReader::bnet_CallbackSequence_IsCallbackReady()
{
    if (_InterlockedOr(&GetState(), 0) != 0)
    {
        StreamSource* source = GetSource();
        int64_t start = offset;
        if (start + source->GetPosition() == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1426624e0

// @f4 0x142662530
// ?MakePtr@?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@
namespace f4m_142662540 {
// bnet_Callback_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142662540 {
    Result_142662540();
    Result_142662540(const Result_142662540& a_other);

    uint64_t unk00;  // 00
};

class Object_142662540 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142662540 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142662540 bnet_Callback_MakePtr(void* a_arg1, void* a_arg2);
};

Result_142662540 Object_142662540::bnet_Callback_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142662540

// @f4 0x142662550
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$UniquePtr@VExternal
namespace f4m_142662560 {
class CallbackBind_142662560;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142662560Ptr
{
public:
    ~CallbackBind_142662560Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142662560* m_ptr;
    void (*m_deleter)(CallbackBind_142662560*);
};

CallbackBind_142662560Ptr bnet_CallbackFactory_Create(CallbackBind_142662560& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast(CallbackBind_142662560Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142662560.
class CallbackBind_142662560
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x142662560
bnet_UniquePtr_dtor CallbackBind_142662560::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142662560

// @f4 0x1426625b0
// ?MoveData@?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAA$$QEAV?$UniquePtr@VExternalAccountInfo@bnet@@@2@XZ
namespace f4m_1426625c0 {
// src: placeholder name bnet_Callback_MoveData (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1426625c0

// @f4 0x142662610
// ?OnError@RetrieveExternalAccountJob@bnet@@AEAAXW4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142662620 {
extern "C" bool bnet_Job_SetIfNoError(void* self);
extern "C" void bnet_Callback_SetStatus(void* self, void* arg);

struct Cls_142662620 {
    uint8_t unk00[0x188];
    void* unk188;
};

extern "C" void bnet_RetrieveExternalAccountJob_OnError(Cls_142662620* self, void* arg, void* arg3)
{
    if (bnet_Job_SetIfNoError(self)) {
        void* p = self->unk188;
        if (p != nullptr) {
            bnet_Callback_SetStatus(p, arg3);
        }
    }
}
}   // namespace f4m_142662620

// @f4 0x142662650
// ?OnExternalAccountRetrieved@RetrieveExternalAccountJob@bnet@@AEAAX_K$$QEAV?$UniquePtr@VExternalAccountInfo@bnet@@@2@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142662660 {
struct Task;
struct TaskKey;
struct TaskOptions;
struct TaskResult;

struct TaskCallback
{
    Task* task;
    void (*release)(Task* task);
};

struct TaskState
{
    void* dispatch;
    TaskResult* result;
    bool hasCallback;
    TaskCallback callback;
};

struct TaskOwner
{
    long& Pending()
    {
        return *reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x17c);
    }

    TaskState* State()
    {
        return *reinterpret_cast<TaskState**>(reinterpret_cast<uint8_t*>(this) + 0x188);
    }
};

bool bnet_Job_SetIfNoError(TaskOwner* owner, const TaskKey* key);
void bnet_Callback_SetStatus(TaskState* state, const TaskOptions* options);

void bnet_RetrieveExternalAccountJob_OnExternalAccountRetrieved(TaskOwner* owner, const void* reserved, TaskCallback* callback,
                   const TaskKey* key, const TaskOptions* options)
{
    TaskState* preparedState = 0;
    if (key)
    {
        if (bnet_Job_SetIfNoError(owner, key))
            preparedState = owner->State();
    }
    else
    {
        preparedState = owner->State();
    }
    if (preparedState)
        bnet_Callback_SetStatus(preparedState, options);
    TaskState* state = owner->State();
    if (state)
    {
        bool& hasCallback = state->hasCallback;
        hasCallback = true;
        const auto incomingRelease = callback->release;
        const auto previousRelease = state->callback.release;
        state->callback.release = incomingRelease;
        callback->release = previousRelease;

        Task* incomingTask = callback->task;
        Task* previousTask = state->callback.task;
        state->callback.task = incomingTask;
        callback->task = previousTask;

        if (callback->release)
            callback->release(previousTask);
        callback->task = 0;
    }
    _InterlockedExchange(&owner->Pending(), 1);
}
}   // namespace f4m_142662660

// @f4 0x1426626f0
// ?SetCallbackData@?$BaseCallbackJob@V?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@2@UThreadSafe@ta@2@@bnet
namespace f4m_142662700 {
struct Cls_142662700 {
    uint8_t unk00[0x188];
    void* ptr188;
};

struct Cls_142662700_b {
    void* unk00;
    void* unk08;
};

extern "C" void bnet_BaseCallbackJob_SetCallbackData(Cls_142662700* self, Cls_142662700_b* other)
{
    void* p = self->ptr188;
    if (p != nullptr) {
        uint8_t* b = static_cast<uint8_t*>(p);
        b[0x10] = 1;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        void* rax = other->unk08;
        void* rcx = *reinterpret_cast<void**>(b + 0x20);
        *reinterpret_cast<void**>(b + 0x20) = rax;
        rax = other->unk00;
        other->unk08 = rcx;
        rcx = *reinterpret_cast<void**>(b + 0x18);
        *reinterpret_cast<void**>(b + 0x18) = rax;
        rax = other->unk08;
        other->unk00 = rcx;
        if (rax != nullptr) {
            reinterpret_cast<void(*)()>(rax)();
        }
        other->unk00 = nullptr;
    }
}
}   // namespace f4m_142662700

// @f4 0x1426627b0
// ?SetStatus@?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXAEBVHttpResponseInfo@2@@Z
namespace f4m_1426627c0 {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void detail_FixedString_Append(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        detail_FixedString_Append(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void bnet_Callback_SetStatus(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::bnet_Callback_SetStatus(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace f4m_1426627c0

// @f4 0x142662830
// ?reset@?$UniquePtr@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142662840 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142662840

// @f4 0x142662870
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VRetrieveExternalAccountJob@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142662880 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142662880

// @f4 0x1426628b0
// ?reset@?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426628c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426628c0

// @f4 0x1426628f0
// ?reset@?$UniquePtr@VRetrieveExternalAccountRequest@bnet@@@bnet@@QEAAXXZ
namespace f4m_142662900 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_4(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142662900
