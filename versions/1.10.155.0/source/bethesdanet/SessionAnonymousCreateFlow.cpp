#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x142654700
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callbac
namespace f4m_142654710 {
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
}   // namespace f4m_142654710

// @f4 0x142654730
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callbac
namespace f4m_142654740 {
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
}   // namespace f4m_142654740

// @f4 0x142654790
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@V
namespace f4m_1426547a0 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_1426547a0;
void bnet_Callback_ctor(BaseCb_1426547a0* self, const BaseCb_1426547a0* other);

struct __declspec(novtable) BaseCb_1426547a0 {
    virtual ~BaseCb_1426547a0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426547a0(const BaseCb_1426547a0& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionAnonymousCreateFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426547a0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426547a0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionAnonymousCreateFlow> BindT_1426547a0;

struct SharedPtr_1426547a0;
void impl_UniquePtrFactory_Create(SharedPtr_1426547a0* self, BindT_1426547a0* ptr);

struct SharedPtr_1426547a0 {
    void* p;
    SharedPtr_1426547a0(BindT_1426547a0* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_1426547a0();
};

SharedPtr_1426547a0 Create_1426547a0(const BindT_1426547a0& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_1426547a0));
    return SharedPtr_1426547a0(new (mem) BindT_1426547a0(src));
}
}   // namespace f4m_1426547a0

// @f4 0x142654850
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@
namespace f4m_142654860 {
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
}   // namespace f4m_142654860

// @f4 0x142654880
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult
namespace f4m_142654890 {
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
}   // namespace f4m_142654890

// @f4 0x1426548b0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResu
namespace f4m_1426548c0 {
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
}   // namespace f4m_1426548c0

// @f4 0x1426548e0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@
namespace f4m_1426548f0 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction impl_Memory_s_allocator;   // the library's allocation hook

namespace bnet {

    class SessionAuthResult;
    class HttpResponseInfo;
    class SessionAnonymousCreateFlow;

    template <class Result, class Info>
    class Callback;

    // The callback base; its copy constructor is out of line.
    class CallbackBase_FUN_1425fdff0 {
    public:
        CallbackBase_FUN_1425fdff0(const CallbackBase_FUN_1425fdff0& other);
        virtual ~CallbackBase_FUN_1425fdff0();

        char m_pad08[0xe68];
    };

    // A callback bound to a listener's member function.
    template <class CallbackT, class Listener>
    class CallbackBind : public CallbackBase_FUN_1425fdff0 {
    public:
        Listener* m_listener;
        void* m_fct;
        void* m_fctAdjust;
    };

}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionAnonymousCreateFlow> SessionAnonymousCreateBind;

// Clones the bound callback through the library's allocation hook.
SessionAnonymousCreateBind* impl_Memory_New_2(const SessionAnonymousCreateBind* self)
{
    return new (impl_Memory_s_allocator(sizeof(SessionAnonymousCreateBind))) SessionAnonymousCreateBind(*self);
}
}   // namespace f4m_1426548f0

// @f4 0x142654970
// ??$New@VSessionAnonymousAccountCreateRequest@bnet@@AEBVGlobalInfo@2@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@2@@Memory@_impl@bnet@
namespace f4m_142654980 {
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: RTTI (??_7SessionAnonymousAccountCreateRequest@bnet@@6B@ is the vtable its constructor stores);
    // the request posts to "/create-anonymous-account". The constructor is unnamed in the symbol map.
    namespace bnet_SessionAnonymousAccountCreateRequest_ctor
    {
        class SessionAnonymousAccountCreateRequest
        {
        public:
            SessionAnonymousAccountCreateRequest(void* apSession, void* apParams);

            char data[0x22670];
        };
    }
    using bnet_SessionAnonymousAccountCreateRequest_ctor::SessionAnonymousAccountCreateRequest;

    // Allocates the request through the bnet allocation hook and constructs it. Real name unknown.
    SessionAnonymousAccountCreateRequest* impl_Memory_New_3(void* apSession, void* apParams)
    {
        SessionAnonymousAccountCreateRequest* pRequest =
            new (impl_Memory_s_allocator(sizeof(SessionAnonymousAccountCreateRequest))) SessionAnonymousAccountCreateRequest(apSession, apParams);
        return pRequest;
    }
}
}   // namespace f4m_142654980

// @f4 0x1426549d0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@2@@?$Unique
namespace f4m_1426549e0 {
namespace bnet {

class BaseTarget_1426549e0 {};
class DerivedSource_1426549e0 : public BaseTarget_1426549e0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426549e0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426549e0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426549e0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426549e0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426549e0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426549e0>(static_cast<bnet::BaseTarget_1426549e0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426549e0

// @f4 0x142654a00
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@2@@UniquePt
namespace f4m_142654a10 {
struct Request142654a10;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142654a10* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142654a10 {
    Request142654a10* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request142654a10* Request142654a10::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_142654a10

// @f4 0x142654a70
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_142654a80 {
extern "C" void bnet_Callback_ctor(void* self, const void* other);
extern "C" uint8_t DAT_14305aa18[];

// A callback binding: the shared base has its own copy step, and this class
// keeps three pointers above it.  src: RTTI (class key
// ??_7?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@6B@)
struct CallbackBind
{
    void* m_pVtable;               // 0x0000
    uint8_t m_auRest[0xe70 - 8];   // 0x0008
    uint64_t m_uiFieldE70;         // 0x0e70
    uint64_t m_uiFieldE78;         // 0x0e78
    uint64_t m_uiFieldE80;         // 0x0e80
};

CallbackBind* CopyCallbackBind(CallbackBind* self, const CallbackBind* other)
{
    bnet_Callback_ctor(self, other);
    self->m_pVtable = DAT_14305aa18;
    self->m_uiFieldE70 = other->m_uiFieldE70;
    self->m_uiFieldE78 = other->m_uiFieldE78;
    self->m_uiFieldE80 = other->m_uiFieldE80;
    return self;
}
}   // namespace f4m_142654a80

// @f4 0x142654ad0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@QEAA@AEAVSessionAnonymousCreateFlow@1@P821@EAAX_K$$QEAVSessionAuthResult@1@W4BNet
namespace f4m_142654ae0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305aa18[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _142654ae0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142654ae0_Sub1 {
    uint64_t m00;
    _142654ae0_Sub1() : m00((uint64_t)-1) {}
};

struct _142654ae0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142654ae0_Sub2() : m00(0), m08(0) {}
};

struct _142654ae0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142654ae0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _142654ae0_CallbackBind : public _142654ae0_Base {
    uint64_t a40;
    _142654ae0_Sub1 s1;
    uint8_t padA50[8];
    _142654ae0_Sub2 s2;
    uint8_t padA68[0x200];
    _142654ae0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142654ae0_Pair fn;

    _142654ae0_CallbackBind(void* tgt, const _142654ae0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142654ae0_CallbackBind::_142654ae0_CallbackBind(void* tgt, const _142654ae0_Pair* method)
    : _142654ae0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305aa18;
    fn = *method;
}
}   // namespace f4m_142654ae0

// @f4 0x142654b70
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_142654b80 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305aa18[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _142654b80_Sub1 {
    uint64_t m00;
    _142654b80_Sub1() : m00((uint64_t)-1) {}
};

struct _142654b80_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142654b80_Sub2() : m00(0), m08(0) {}
};

struct _142654b80_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142654b80_Base(const _142654b80_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _142654b80_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142654b80_CallbackWrapper : public _142654b80_Base {
    uint64_t a40;
    _142654b80_Sub1 s1;
    uint8_t padA50[8];
    _142654b80_Sub2 s2;
    uint8_t padA68[0x200];
    _142654b80_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142654b80_Tail tail;

    _142654b80_CallbackWrapper(const _142654b80_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142654b80_CallbackWrapper::_142654b80_CallbackWrapper(const _142654b80_CallbackWrapper& o)
    : _142654b80_Base(o)
    , a40(0)
{
    vtbl = DAT_14305aa18;
    tail = o.tail;
}
}   // namespace f4m_142654b80

// @f4 0x142654e40
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@UEAA@XZ
namespace f4m_142654e50 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_142654e50

// @f4 0x142654e80
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142654e90 {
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
}   // namespace f4m_142654e90

// @f4 0x142654ee0
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142654ef0 {
// `scalar deleting destructor' of bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>
// (written out by hand: the compiler-generated one cannot be named per address).
void FreeDefaultAlignedAllocation(void* p); // operator delete
void bnet_SessionAuthResult_dtor(void* self);             // destroys the stored result

namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

struct CallbackResult_142654ef0
{
    ~CallbackResult_142654ef0() { bnet_SessionAuthResult_dtor(this); }
    void* data[2];
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackResult_142654ef0 result;
};

}

void* FUN_142654ee0(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* p, unsigned int flags)
{
    p->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace f4m_142654ef0

// @f4 0x142654f40
// ??_GSessionAnonymousCreateFlow@bnet@@UEAAPEAXI@Z
namespace f4m_142654f50 {
void op_delete(void* allocation);

namespace bnet {
class AuthenticationFlow {
public:
    void bnet_AuthenticationFlow_dtor();
    AuthenticationFlow* FUN_142654f40(uint32_t deleteFlags);
};

AuthenticationFlow* AuthenticationFlow::FUN_142654f40(uint32_t deleteFlags)
{
    bnet_AuthenticationFlow_dtor();
    if (deleteFlags & 1) {
        op_delete(this);
    }
    return this;
}
}
}   // namespace f4m_142654f50

// @f4 0x142654f70
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@UEAAXXZ
namespace f4m_142654f80 {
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
}   // namespace f4m_142654f80

// @f4 0x142654fd0
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@
namespace f4m_142654fe0 {
class CallbackBind_142654fe0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142654fe0Ptr
{
public:
    ~CallbackBind_142654fe0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142654fe0* m_ptr;
    void (*m_deleter)(CallbackBind_142654fe0*);
};

CallbackBind_142654fe0Ptr bnet_CallbackFactory_Create(const CallbackBind_142654fe0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_142654fe0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142654fe0.
class CallbackBind_142654fe0
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x142654fe0
bnet_UniquePtr_dtor_2 CallbackBind_142654fe0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142654fe0

// @f4 0x142655030
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2
namespace f4m_142655040 {
class CallbackBind_142655040;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142655040Ptr
{
public:
    ~CallbackBind_142655040Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142655040* m_ptr;
    void (*m_deleter)(CallbackBind_142655040*);
};

CallbackBind_142655040Ptr bnet_CallbackFactory_Create_2(CallbackBind_142655040& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_142655040Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142655040.
class CallbackBind_142655040
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x142655040
bnet_UniquePtr_dtor_2 CallbackBind_142655040::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142655040

// @f4 0x142655090
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionAnonymousCreateFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426550a0 {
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
}   // namespace f4m_1426550a0
