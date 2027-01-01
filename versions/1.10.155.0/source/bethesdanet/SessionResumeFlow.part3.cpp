#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>

// @f4 0x14266e520
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@VSessio
namespace f4m_14266e530 {
extern "C" void impl_Memory_Deleter(void* object);

// A holder that owns one object together with the function that releases it.
// src: reasoned name
struct Holder {
    void* object;
    void (*release)(void*);
};

// The state word published while the holder is attached.  src: reasoned name
struct AttachState {
    volatile int32_t state;
    char pad[0x0c];
};

// Attaches an object to a holder and installs its release function.
// src: reasoned name
extern "C" Holder* impl_UniquePtrFactory_Create(Holder* out, void* object)
{
    AttachState state = { 0 };
    out->object = object;
    out->release = &impl_Memory_Deleter;
    return out;
}
}   // namespace f4m_14266e530

// @f4 0x14266e550
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@VSessio
namespace f4m_14266e560 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* impl_UniquePtrFactory_Create(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = impl_Memory_s_allocator(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor(memory, source) : nullptr;
    impl_UniquePtrFactory_Create(result, created);
    return result;
}
}   // namespace f4m_14266e560

// @f4 0x14266e5b0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAu
namespace f4m_14266e5c0 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14266e5c0;
void bnet_Callback_ctor(BaseCb_14266e5c0* self, const BaseCb_14266e5c0* other);

struct __declspec(novtable) BaseCb_14266e5c0 {
    virtual ~BaseCb_14266e5c0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266e5c0(const BaseCb_14266e5c0& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionResumeFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266e5c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266e5c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionResumeFlow> BindT_14266e5c0;

struct SharedPtr_14266e5c0;
void impl_UniquePtrFactory_Create(SharedPtr_14266e5c0* self, BindT_14266e5c0* ptr);

struct SharedPtr_14266e5c0 {
    void* p;
    SharedPtr_14266e5c0(BindT_14266e5c0* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_14266e5c0();
};

SharedPtr_14266e5c0 Create_14266e5c0(const BindT_14266e5c0& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14266e5c0));
    return SharedPtr_14266e5c0(new (mem) BindT_14266e5c0(src));
}
}   // namespace f4m_14266e5c0

// @f4 0x14266e670
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHt
namespace f4m_14266e680 {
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
}   // namespace f4m_14266e680

// @f4 0x14266e6a0
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VH
namespace f4m_14266e6b0 {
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
}   // namespace f4m_14266e6b0

// @f4 0x14266e6d0
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSession
namespace f4m_14266e6e0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f668[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_14266e6e0 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266e6e0 {
    uint8_t buf[0xA28];
    InnerObj_14266e6e0() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_14266e6e0();
};

struct SubA_14266e6e0 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266e6e0() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266e6e0 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266e6e0() : ptr(0), flag(0) {}
};

struct CallbackBase_14266e6e0 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266e6e0 inner;
    SubA_14266e6e0 subA;
    SubBuf_14266e6e0 subB;
    SubBuf_14266e6e0 subC;

    CallbackBase_14266e6e0()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266e6e0();
};

struct CallbackBind_14266e6e0 : CallbackBase_14266e6e0 {
    void* target;
    MemFnPtr_14266e6e0 fn;

    CallbackBind_14266e6e0(void* t, MemFnPtr_14266e6e0 f) : CallbackBase_14266e6e0(), target(t), fn(f) {
        vftable = DAT_14305f668;
    }
};

CallbackBind_14266e6e0 bnet_MakeCallback(void* target, MemFnPtr_14266e6e0 fn) {
    return CallbackBind_14266e6e0(target, fn);
}
}   // namespace f4m_14266e6e0

// @f4 0x14266e780
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@
namespace f4m_14266e790 {
extern "C" __declspec(dllimport) void* __stdcall impl_Memory_s_allocator_2(int);

void bnet_CallbackBind_ctor(void*, void*);

void impl_Memory_New(void* apArg1)
{
    void* result = impl_Memory_s_allocator_2(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor(result, apArg1);
    }
}
}   // namespace f4m_14266e790

// @f4 0x14266e7b0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHt
namespace f4m_14266e7c0 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14266e7c0;
void bnet_Callback_ctor(BaseCb_14266e7c0* self, const BaseCb_14266e7c0* other);

struct __declspec(novtable) BaseCb_14266e7c0 {
    virtual ~BaseCb_14266e7c0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266e7c0(const BaseCb_14266e7c0& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionResumeFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266e7c0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266e7c0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionResumeFlow> BindT_14266e7c0;

BindT_14266e7c0* New_14266e7c0(const BindT_14266e7c0& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14266e7c0));
    return new (mem) BindT_14266e7c0(src);
}
}   // namespace f4m_14266e7c0

// @f4 0x14266e840
// ??$New@VSessionResumeRequest@bnet@@AEAPEBDAEBVGlobalInfo@2@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@2@@Memory@_impl@bnet@@SAPEAVSessionResu
namespace f4m_14266e850 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_1426b9ec0 { public: _FUN_1426b9ec0(void*,void*,void*); };
_FUN_1426b9ec0* impl_Memory_New_2(void* const& first,void* second,void* third) {
 return new(impl_Memory_s_allocator(0x22670)) _FUN_1426b9ec0(first,second,third);
}
}   // namespace f4m_14266e850

// @f4 0x14266e8b0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@2@@?$UniquePtr@V?$Ca
namespace f4m_14266e8c0 {
namespace bnet {

class BaseTarget_14266e8c0 {};
class DerivedSource_14266e8c0 : public BaseTarget_14266e8c0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266e8c0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14266e8c0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266e8c0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266e8c0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266e8c0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266e8c0>(static_cast<bnet::BaseTarget_14266e8c0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266e8c0

// @f4 0x14266e8e0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@2@@UniquePtrFactory@
namespace f4m_14266e8f0 {
struct Request14266e8f0;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request14266e8f0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266e8f0 {
    Request14266e8f0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request14266e8f0* Request14266e8f0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_14266e8f0

// @f4 0x14266e950
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14266e960 {
extern const void* const DAT_14305f668[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266e960(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305f668;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266e960

// @f4 0x14266e9b0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@QEAA@AEAVSessionResumeFlow@1@P821@EAAX_K$$QEAVSessionAuthResult@1@W4BNetError@1@AEBVHttpRe
namespace f4m_14266e9c0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f668[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266e9c0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266e9c0_Sub1 {
    uint64_t m00;
    _14266e9c0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266e9c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266e9c0_Sub2() : m00(0), m08(0) {}
};

struct _14266e9c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266e9c0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266e9c0_CallbackBind : public _14266e9c0_Base {
    uint64_t a40;
    _14266e9c0_Sub1 s1;
    uint8_t padA50[8];
    _14266e9c0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266e9c0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266e9c0_Pair fn;

    _14266e9c0_CallbackBind(void* tgt, const _14266e9c0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266e9c0_CallbackBind::_14266e9c0_CallbackBind(void* tgt, const _14266e9c0_Pair* method)
    : _14266e9c0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305f668;
    fn = *method;
}
}   // namespace f4m_14266e9c0

// @f4 0x14266ea50
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_14266ea60 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f668[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266ea60_Sub1 {
    uint64_t m00;
    _14266ea60_Sub1() : m00((uint64_t)-1) {}
};

struct _14266ea60_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266ea60_Sub2() : m00(0), m08(0) {}
};

struct _14266ea60_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266ea60_Base(const _14266ea60_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266ea60_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266ea60_CallbackWrapper : public _14266ea60_Base {
    uint64_t a40;
    _14266ea60_Sub1 s1;
    uint8_t padA50[8];
    _14266ea60_Sub2 s2;
    uint8_t padA68[0x200];
    _14266ea60_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266ea60_Tail tail;

    _14266ea60_CallbackWrapper(const _14266ea60_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266ea60_CallbackWrapper::_14266ea60_CallbackWrapper(const _14266ea60_CallbackWrapper& o)
    : _14266ea60_Base(o)
    , a40(0)
{
    vtbl = DAT_14305f668;
    tail = o.tail;
}
}   // namespace f4m_14266ea60

// @f4 0x14266ed00
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@UEAA@XZ
namespace f4m_14266ed10 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_14266ed10

// @f4 0x14266ed40
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14266ed50 {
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
}   // namespace f4m_14266ed50

// @f4 0x14266eda0
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14266edb0 {
// src: placeholder name FUN_14266eda0 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *DAT_14304e2d8;
extern void *DAT_143038348;
void bnet_SessionAuthResult_dtor(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { bnet_SessionAuthResult_dtor(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *FUN_14266eda0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266edb0

// @f4 0x14266ee00
// ??_GSessionResumeFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14266ee10 {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266ee00(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266ee10

// @f4 0x14266ee30
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@UEAAXXZ
namespace f4m_14266ee40 {
extern "C" void bnet_Callback_DefaultData(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void bnet_CallbackBind_Call(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_14266ee40

// @f4 0x14266ee90
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@2@
namespace f4m_14266eea0 {
class CallbackBind_14266eea0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266eea0Ptr
{
public:
    ~CallbackBind_14266eea0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266eea0* m_ptr;
    void (*m_deleter)(CallbackBind_14266eea0*);
};

CallbackBind_14266eea0Ptr bnet_CallbackFactory_Create(const CallbackBind_14266eea0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266eea0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266eea0.
class CallbackBind_14266eea0
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x14266eea0
bnet_UniquePtr_dtor_2 CallbackBind_14266eea0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14266eea0

// @f4 0x14266eef0
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@
namespace f4m_14266ef00 {
class CallbackBind_14266ef00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266ef00Ptr
{
public:
    ~CallbackBind_14266ef00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266ef00* m_ptr;
    void (*m_deleter)(CallbackBind_14266ef00*);
};

CallbackBind_14266ef00Ptr bnet_CallbackFactory_Create_2(CallbackBind_14266ef00& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266ef00Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266ef00.
class CallbackBind_14266ef00
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x14266ef00
bnet_UniquePtr_dtor_2 CallbackBind_14266ef00::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14266ef00

// @f4 0x14266ef50
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionResumeFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14266ef60 {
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
}   // namespace f4m_14266ef60
