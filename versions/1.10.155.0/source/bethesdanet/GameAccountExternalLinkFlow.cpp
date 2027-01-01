#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>

// @f4 0x14266cfa0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callba
namespace f4m_14266cfb0 {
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
}   // namespace f4m_14266cfb0

// @f4 0x14266cfd0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callba
namespace f4m_14266cfe0 {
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
}   // namespace f4m_14266cfe0

// @f4 0x14266d030
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@
namespace f4m_14266d040 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14266d040;
void bnet_Callback_ctor(BaseCb_14266d040* self, const BaseCb_14266d040* other);

struct __declspec(novtable) BaseCb_14266d040 {
    virtual ~BaseCb_14266d040();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266d040(const BaseCb_14266d040& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266d040 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266d040(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkFlow> BindT_14266d040;

struct SharedPtr_14266d040;
void impl_UniquePtrFactory_Create(SharedPtr_14266d040* self, BindT_14266d040* ptr);

struct SharedPtr_14266d040 {
    void* p;
    SharedPtr_14266d040(BindT_14266d040* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_14266d040();
};

SharedPtr_14266d040 Create_14266d040(const BindT_14266d040& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14266d040));
    return SharedPtr_14266d040(new (mem) BindT_14266d040(src));
}
}   // namespace f4m_14266d040

// @f4 0x14266d0f0
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult
namespace f4m_14266d100 {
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
}   // namespace f4m_14266d100

// @f4 0x14266d120
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResul
namespace f4m_14266d130 {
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
}   // namespace f4m_14266d130

// @f4 0x14266d150
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet
namespace f4m_14266d160 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f228[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_14266d160 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266d160 {
    uint8_t buf[0xA28];
    InnerObj_14266d160() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_14266d160();
};

struct SubA_14266d160 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266d160() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266d160 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266d160() : ptr(0), flag(0) {}
};

struct CallbackBase_14266d160 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266d160 inner;
    SubA_14266d160 subA;
    SubBuf_14266d160 subB;
    SubBuf_14266d160 subC;

    CallbackBase_14266d160()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266d160();
};

struct CallbackBind_14266d160 : CallbackBase_14266d160 {
    void* target;
    MemFnPtr_14266d160 fn;

    CallbackBind_14266d160(void* t, MemFnPtr_14266d160 f) : CallbackBase_14266d160(), target(t), fn(f) {
        vftable = DAT_14305f228;
    }
};

CallbackBind_14266d160 bnet_MakeCallback(void* target, MemFnPtr_14266d160 fn) {
    return CallbackBind_14266d160(target, fn);
}
}   // namespace f4m_14266d160

// @f4 0x14266d200
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthRes
namespace f4m_14266d210 {
struct Obj3720;
extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);
Obj3720* bnet_CallbackBind_ctor(Obj3720* self, void* arg);

Obj3720* impl_Memory_New(void* arg)
{
    Obj3720* mem = (Obj3720*)impl_Memory_s_allocator(0xe88);
    if (mem) {
        return bnet_CallbackBind_ctor(mem, arg);
    }
    return 0;
}
}   // namespace f4m_14266d210

// @f4 0x14266d230
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult
namespace f4m_14266d240 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14266d240;
void bnet_Callback_ctor(BaseCb_14266d240* self, const BaseCb_14266d240* other);

struct __declspec(novtable) BaseCb_14266d240 {
    virtual ~BaseCb_14266d240();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266d240(const BaseCb_14266d240& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266d240 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266d240(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkFlow> BindT_14266d240;

BindT_14266d240* New_14266d240(const BindT_14266d240& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14266d240));
    return new (mem) BindT_14266d240(src);
}
}   // namespace f4m_14266d240

// @f4 0x14266d2c0
// ??$New@VGameAccountExternalLinkRequest@bnet@@AEBVGlobalInfo@2@AEBVUser@2@AEBUExternalAuthInfo@2@AEAW4Platform@2@W4Language@2@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@b
namespace f4m_14266d2d0 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_GameAccountExternalLinkRequest_ctor {
struct Stack {
    unsigned int value;
    unsigned char flag;
};
struct Obj {
    Obj(void* a, void* b, void* c, unsigned int d, Stack* e, void* f);
};
}

// impl_Memory_New_2: allocate an object from the big-object allocator and construct
// it in place, forwarding the caller's arguments plus a small settings temp.
// src: reasoned from the allocator call and constructor forwarding sequence.
void* impl_Memory_New_2(void* a, void* b, void* c, unsigned int* d, unsigned int* e, void* f)
{
    bnet_GameAccountExternalLinkRequest_ctor::Stack s;
    bnet_GameAccountExternalLinkRequest_ctor::Obj* o = new (impl_Memory_s_allocator(0x22670))
        bnet_GameAccountExternalLinkRequest_ctor::Obj(a, b, c, *d, (s.flag = 1, s.value = *e, &s), f);
    return o;
}
}   // namespace f4m_14266d2d0

// @f4 0x14266d370
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@2@@?$Uniqu
namespace f4m_14266d380 {
namespace bnet {

class BaseTarget_14266d380 {};
class DerivedSource_14266d380 : public BaseTarget_14266d380 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266d380> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14266d380>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266d380*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266d380> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266d380>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266d380>(static_cast<bnet::BaseTarget_14266d380*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266d380

// @f4 0x14266d3a0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@2@@UniqueP
namespace f4m_14266d3b0 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14266d3b0

// @f4 0x14266d410
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14266d420 {
extern const void* const DAT_14305f228[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266d420(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305f228;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266d420

// @f4 0x14266d470
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@QEAA@AEAVGameAccountExternalLinkFlow@1@P821@EAAX_K$$QEAVSessionAuthResult@1@W4BN
namespace f4m_14266d480 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f228[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266d480_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266d480_Sub1 {
    uint64_t m00;
    _14266d480_Sub1() : m00((uint64_t)-1) {}
};

struct _14266d480_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266d480_Sub2() : m00(0), m08(0) {}
};

struct _14266d480_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266d480_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266d480_CallbackBind : public _14266d480_Base {
    uint64_t a40;
    _14266d480_Sub1 s1;
    uint8_t padA50[8];
    _14266d480_Sub2 s2;
    uint8_t padA68[0x200];
    _14266d480_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266d480_Pair fn;

    _14266d480_CallbackBind(void* tgt, const _14266d480_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266d480_CallbackBind::_14266d480_CallbackBind(void* tgt, const _14266d480_Pair* method)
    : _14266d480_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305f228;
    fn = *method;
}
}   // namespace f4m_14266d480

// @f4 0x14266d510
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_14266d520 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f228[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266d520_Sub1 {
    uint64_t m00;
    _14266d520_Sub1() : m00((uint64_t)-1) {}
};

struct _14266d520_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266d520_Sub2() : m00(0), m08(0) {}
};

struct _14266d520_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266d520_Base(const _14266d520_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266d520_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266d520_CallbackWrapper : public _14266d520_Base {
    uint64_t a40;
    _14266d520_Sub1 s1;
    uint8_t padA50[8];
    _14266d520_Sub2 s2;
    uint8_t padA68[0x200];
    _14266d520_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266d520_Tail tail;

    _14266d520_CallbackWrapper(const _14266d520_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266d520_CallbackWrapper::_14266d520_CallbackWrapper(const _14266d520_CallbackWrapper& o)
    : _14266d520_Base(o)
    , a40(0)
{
    vtbl = DAT_14305f228;
    tail = o.tail;
}
}   // namespace f4m_14266d520

// @f4 0x14266d7e0
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@UEAA@XZ
namespace f4m_14266d7f0 {
namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;

void bnet_SessionAuthResult_dtor(SessionAuthResult* result);

class SessionAuthResult
{
public:
    ~SessionAuthResult() { bnet_SessionAuthResult_dtor(this); }

    void* pBuffer;
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    void* unk08;
    void* unk10;
};

template <class R, class I>
class Callback : public BaseCallback
{
public:
    virtual ~Callback();

    R result;
};

// src: RTTI
template <>
Callback<SessionAuthResult, HttpResponseInfo>::~Callback()
{
}

} // namespace bnet
}   // namespace f4m_14266d7f0

// @f4 0x14266d820
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14266d830 {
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
}   // namespace f4m_14266d830

// @f4 0x14266d880
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14266d890 {
namespace bnet {

class HttpResponseInfo;
class SessionAuthResult;

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
    char pad08[0x10];
};

class Target_FUN_1425ff040
{
public:
    ~Target_FUN_1425ff040();
    char data[0x20];
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback();
    void* FUN_14266d880(uint32_t flags);
    Target_FUN_1425ff040 m_target;      // 0x18
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionAuthCallback;

}

template <>
bnet::SessionAuthCallback::~Callback()
{
}

// src: PC_PDB_2019 0x14266d890 (deleting destructor)
template <>
void* bnet::SessionAuthCallback::FUN_14266d880(uint32_t flags)
{
    this->bnet::SessionAuthCallback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>;
}   // namespace f4m_14266d890

// @f4 0x14266d8e0
// ??_GGameAccountExternalLinkFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14266d8f0 {
void FreeDefaultAlignedAllocation(void* memory);

// Account-link flow object of the online service layer.
struct ExternalLinkFlow
{
    void bnet_AuthenticationFlow_dtor();
    ExternalLinkFlow* FUN_14266d8e0(uint32_t flags);
};

// Deleting destructor: destroys the flow and frees it when asked to.
ExternalLinkFlow* ExternalLinkFlow::FUN_14266d8e0(uint32_t flags)
{
    bnet_AuthenticationFlow_dtor();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_14266d8f0

// @f4 0x14266d910
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@UEAAXXZ
namespace f4m_14266d920 {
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
}   // namespace f4m_14266d920

// @f4 0x14266d970
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@
namespace f4m_14266d980 {
class CallbackBind_14266d980;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266d980Ptr
{
public:
    ~CallbackBind_14266d980Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266d980* m_ptr;
    void (*m_deleter)(CallbackBind_14266d980*);
};

CallbackBind_14266d980Ptr bnet_CallbackFactory_Create(const CallbackBind_14266d980& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266d980Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266d980.
class CallbackBind_14266d980
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x14266d980
bnet_UniquePtr_dtor_2 CallbackBind_14266d980::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14266d980

// @f4 0x14266d9d0
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@
namespace f4m_14266d9e0 {
class CallbackBind_14266d9e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266d9e0Ptr
{
public:
    ~CallbackBind_14266d9e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266d9e0* m_ptr;
    void (*m_deleter)(CallbackBind_14266d9e0*);
};

CallbackBind_14266d9e0Ptr bnet_CallbackFactory_Create_2(CallbackBind_14266d9e0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266d9e0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266d9e0.
class CallbackBind_14266d9e0
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x14266d9e0
bnet_UniquePtr_dtor_2 CallbackBind_14266d9e0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14266d9e0

// @f4 0x14266da30
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14266da40 {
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
}   // namespace f4m_14266da40
