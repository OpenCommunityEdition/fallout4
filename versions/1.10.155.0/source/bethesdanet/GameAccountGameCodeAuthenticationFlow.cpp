#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <memory>

// @f4 0x14266da90
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind
namespace f4m_14266daa0 {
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
}   // namespace f4m_14266daa0

// @f4 0x14266dac0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind
namespace f4m_14266dad0 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper_14266dad0
{
	void* m_vtable;
};

typedef void* (*AllocateHook_14266dad0)(unsigned long long a_size);
extern AllocateHook_14266dad0 impl_Memory_s_allocator;

typedef std::unique_ptr<CallbackWrapper_14266dad0, void (*)(CallbackWrapper_14266dad0*)> CallbackPtr_14266dad0;

CallbackWrapper_14266dad0* bnet_CallbackBind_ctor(void* a_memory, const CallbackWrapper_14266dad0& a_other);
CallbackPtr_14266dad0 impl_UniquePtrFactory_Create(CallbackWrapper_14266dad0* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_14266dad0 bnet_CallbackFactory_Create(const CallbackWrapper_14266dad0& a_other)
{
	void* memory = impl_Memory_s_allocator(0xe88);
	return impl_UniquePtrFactory_Create(memory ? bnet_CallbackBind_ctor(memory, a_other) : 0);
}
}   // namespace f4m_14266dad0

// @f4 0x14266db20
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?
namespace f4m_14266db30 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14266db30;
void bnet_Callback_ctor(BaseCb_14266db30* self, const BaseCb_14266db30* other);

struct __declspec(novtable) BaseCb_14266db30 {
    virtual ~BaseCb_14266db30();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266db30(const BaseCb_14266db30& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountGameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266db30 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266db30(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountGameCodeAuthenticationFlow> BindT_14266db30;

struct SharedPtr_14266db30;
void impl_UniquePtrFactory_Create(SharedPtr_14266db30* self, BindT_14266db30* ptr);

struct SharedPtr_14266db30 {
    void* p;
    SharedPtr_14266db30(BindT_14266db30* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_14266db30();
};

SharedPtr_14266db30 Create_14266db30(const BindT_14266db30& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14266db30));
    return SharedPtr_14266db30(new (mem) BindT_14266db30(src));
}
}   // namespace f4m_14266db30

// @f4 0x14266dbe0
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSession
namespace f4m_14266dbf0 {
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
}   // namespace f4m_14266dbf0

// @f4 0x14266dc10
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessio
namespace f4m_14266dc20 {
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
}   // namespace f4m_14266dc20

// @f4 0x14266dc40
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseIn
namespace f4m_14266dc50 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f448[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_14266dc50 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266dc50 {
    uint8_t buf[0xA28];
    InnerObj_14266dc50() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_14266dc50();
};

struct SubA_14266dc50 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266dc50() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266dc50 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266dc50() : ptr(0), flag(0) {}
};

struct CallbackBase_14266dc50 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266dc50 inner;
    SubA_14266dc50 subA;
    SubBuf_14266dc50 subB;
    SubBuf_14266dc50 subC;

    CallbackBase_14266dc50()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266dc50();
};

struct CallbackBind_14266dc50 : CallbackBase_14266dc50 {
    void* target;
    MemFnPtr_14266dc50 fn;

    CallbackBind_14266dc50(void* t, MemFnPtr_14266dc50 f) : CallbackBase_14266dc50(), target(t), fn(f) {
        vftable = DAT_14305f448;
    }
};

CallbackBind_14266dc50 bnet_MakeCallback(void* target, MemFnPtr_14266dc50 fn) {
    return CallbackBind_14266dc50(target, fn);
}
}   // namespace f4m_14266dc50

// @f4 0x14266dcf0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSess
namespace f4m_14266dd00 {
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
}   // namespace f4m_14266dd00

// @f4 0x14266dd20
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSession
namespace f4m_14266dd30 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14266dd30;
void bnet_Callback_ctor(BaseCb_14266dd30* self, const BaseCb_14266dd30* other);

struct __declspec(novtable) BaseCb_14266dd30 {
    virtual ~BaseCb_14266dd30();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266dd30(const BaseCb_14266dd30& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountGameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266dd30 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266dd30(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountGameCodeAuthenticationFlow> BindT_14266dd30;

BindT_14266dd30* New_14266dd30(const BindT_14266dd30& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14266dd30));
    return new (mem) BindT_14266dd30(src);
}
}   // namespace f4m_14266dd30

// @f4 0x14266ddb0
// ??$New@VGameAccountGameCodeAuthRequest@Session@bnet@@AEBVGlobalInfo@3@AEAPEBDPEBDV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@
namespace f4m_14266ddc0 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_1426c8420 { public: _FUN_1426c8420(void*,void*,void*,void*); };
_FUN_1426c8420* impl_Memory_New_2(void* first,void* const& second,void* const& third,void* fourth) {
 return new(impl_Memory_s_allocator(0x22670)) _FUN_1426c8420(first,second,third,fourth);
}
}   // namespace f4m_14266ddc0

// @f4 0x14266de30
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@
namespace f4m_14266de40 {
namespace bnet {

class BaseTarget_14266de40 {};
class DerivedSource_14266de40 : public BaseTarget_14266de40 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266de40> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14266de40>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266de40*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266de40> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266de40>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266de40>(static_cast<bnet::BaseTarget_14266de40*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266de40

// @f4 0x14266de60
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@
namespace f4m_14266de70 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14266de70

// @f4 0x14266ded0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14266dee0 {
extern const void* const DAT_14305f448[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266dee0(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305f448;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266dee0

// @f4 0x14266df30
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@QEAA@AEAVGameAccountGameCodeAuthenticationFlow@1@P821@EAAX_K$$QEAVSess
namespace f4m_14266df40 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f448[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266df40_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266df40_Sub1 {
    uint64_t m00;
    _14266df40_Sub1() : m00((uint64_t)-1) {}
};

struct _14266df40_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266df40_Sub2() : m00(0), m08(0) {}
};

struct _14266df40_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266df40_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266df40_CallbackBind : public _14266df40_Base {
    uint64_t a40;
    _14266df40_Sub1 s1;
    uint8_t padA50[8];
    _14266df40_Sub2 s2;
    uint8_t padA68[0x200];
    _14266df40_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266df40_Pair fn;

    _14266df40_CallbackBind(void* tgt, const _14266df40_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266df40_CallbackBind::_14266df40_CallbackBind(void* tgt, const _14266df40_Pair* method)
    : _14266df40_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305f448;
    fn = *method;
}
}   // namespace f4m_14266df40

// @f4 0x14266dfd0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_14266dfe0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305f448[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266dfe0_Sub1 {
    uint64_t m00;
    _14266dfe0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266dfe0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266dfe0_Sub2() : m00(0), m08(0) {}
};

struct _14266dfe0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266dfe0_Base(const _14266dfe0_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266dfe0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266dfe0_CallbackWrapper : public _14266dfe0_Base {
    uint64_t a40;
    _14266dfe0_Sub1 s1;
    uint8_t padA50[8];
    _14266dfe0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266dfe0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266dfe0_Tail tail;

    _14266dfe0_CallbackWrapper(const _14266dfe0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266dfe0_CallbackWrapper::_14266dfe0_CallbackWrapper(const _14266dfe0_CallbackWrapper& o)
    : _14266dfe0_Base(o)
    , a40(0)
{
    vtbl = DAT_14305f448;
    tail = o.tail;
}
}   // namespace f4m_14266dfe0

// @f4 0x14266e280
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_14266e290 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_14266e290

// @f4 0x14266e2c0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14266e2d0 {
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
}   // namespace f4m_14266e2d0

// @f4 0x14266e320
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14266e330 {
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
    void* FUN_14266e320(uint32_t flags);
    Target_FUN_1425ff040 m_target;      // 0x18
};

typedef Callback<SessionAuthResult, HttpResponseInfo> SessionAuthCallback;

}

template <>
bnet::SessionAuthCallback::~Callback()
{
}

// src: PC_PDB_2019 0x14266e330 (deleting destructor)
template <>
void* bnet::SessionAuthCallback::FUN_14266e320(uint32_t flags)
{
    this->bnet::SessionAuthCallback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}

template class bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>;
}   // namespace f4m_14266e330

// @f4 0x14266e380
// ??_GGameAccountGameCodeAuthenticationFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14266e390 {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266e380(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266e390

// @f4 0x14266e3b0
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_14266e3c0 {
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
}   // namespace f4m_14266e3c0

// @f4 0x14266e410
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpRespo
namespace f4m_14266e420 {
class CallbackBind_14266e420;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266e420Ptr
{
public:
    ~CallbackBind_14266e420Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266e420* m_ptr;
    void (*m_deleter)(CallbackBind_14266e420*);
};

CallbackBind_14266e420Ptr bnet_CallbackFactory_Create(const CallbackBind_14266e420& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266e420Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266e420.
class CallbackBind_14266e420
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x14266e420
bnet_UniquePtr_dtor_2 CallbackBind_14266e420::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14266e420

// @f4 0x14266e470
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpRes
namespace f4m_14266e480 {
class CallbackBind_14266e480;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266e480Ptr
{
public:
    ~CallbackBind_14266e480Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266e480* m_ptr;
    void (*m_deleter)(CallbackBind_14266e480*);
};

CallbackBind_14266e480Ptr bnet_CallbackFactory_Create_2(CallbackBind_14266e480& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266e480Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266e480.
class CallbackBind_14266e480
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x14266e480
bnet_UniquePtr_dtor_2 CallbackBind_14266e480::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14266e480

// @f4 0x14266e4d0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountGameCodeAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14266e4e0 {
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
}   // namespace f4m_14266e4e0
