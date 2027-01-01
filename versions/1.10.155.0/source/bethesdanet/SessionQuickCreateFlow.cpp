#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1426550f0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@VS
namespace f4m_142655100 {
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
}   // namespace f4m_142655100

// @f4 0x142655120
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@VS
namespace f4m_142655130 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper_142655130
{
	void* m_vtable;
};

typedef void* (*AllocateHook_142655130)(unsigned long long a_size);
extern AllocateHook_142655130 impl_Memory_s_allocator;

typedef std::unique_ptr<CallbackWrapper_142655130, void (*)(CallbackWrapper_142655130*)> CallbackPtr_142655130;

CallbackWrapper_142655130* bnet_CallbackBind_ctor(void* a_memory, const CallbackWrapper_142655130& a_other);
CallbackPtr_142655130 impl_UniquePtrFactory_Create(CallbackWrapper_142655130* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_142655130 bnet_CallbackFactory_Create(const CallbackWrapper_142655130& a_other)
{
	void* memory = impl_Memory_s_allocator(0xe88);
	return impl_UniquePtrFactory_Create(memory ? bnet_CallbackBind_ctor(memory, a_other) : 0);
}
}   // namespace f4m_142655130

// @f4 0x142655180
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@VSess
namespace f4m_142655190 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_142655190;
void bnet_Callback_ctor(BaseCb_142655190* self, const BaseCb_142655190* other);

struct __declspec(novtable) BaseCb_142655190 {
    virtual ~BaseCb_142655190();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142655190(const BaseCb_142655190& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionQuickCreateFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142655190 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142655190(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionQuickCreateFlow> BindT_142655190;

struct SharedPtr_142655190;
void impl_UniquePtrFactory_Create(SharedPtr_142655190* self, BindT_142655190* ptr);

struct SharedPtr_142655190 {
    void* p;
    SharedPtr_142655190(BindT_142655190* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_142655190();
};

SharedPtr_142655190 Create_142655190(const BindT_142655190& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_142655190));
    return SharedPtr_142655190(new (mem) BindT_142655190(src));
}
}   // namespace f4m_142655190

// @f4 0x142655240
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet
namespace f4m_142655250 {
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
}   // namespace f4m_142655250

// @f4 0x142655270
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bne
namespace f4m_142655280 {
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
}   // namespace f4m_142655280

// @f4 0x1426552a0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@b
namespace f4m_1426552b0 {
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
}   // namespace f4m_1426552b0

// @f4 0x1426552d0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet
namespace f4m_1426552e0 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_1426552e0;
void bnet_Callback_ctor(BaseCb_1426552e0* self, const BaseCb_1426552e0* other);

struct __declspec(novtable) BaseCb_1426552e0 {
    virtual ~BaseCb_1426552e0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_1426552e0(const BaseCb_1426552e0& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionQuickCreateFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_1426552e0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_1426552e0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionQuickCreateFlow> BindT_1426552e0;

BindT_1426552e0* New_1426552e0(const BindT_1426552e0& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_1426552e0));
    return new (mem) BindT_1426552e0(src);
}
}   // namespace f4m_1426552e0

// @f4 0x142655360
// ??$New@VSessionQuickCreateRequest@bnet@@AEBVGlobalInfo@2@AEBVAccountQuickCreationInfo@2@W4Platform@2@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreate
namespace f4m_142655370 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// bnet_SessionQuickCreateRequest_ctor: construct the allocated object in place. src: reasoned
namespace bnet_SessionQuickCreateRequest_ctor {
struct Obj {
    Obj(void* p1, void* p2, unsigned int p3, void* p4);
};
}

// impl_Memory_New_2: allocate a 0x22670-byte object and construct it in place. src: reasoned
void* impl_Memory_New_2(void* p1, void* p2, unsigned int* p3, void* p4)
{
    return new (impl_Memory_s_allocator(0x22670))
        bnet_SessionQuickCreateRequest_ctor::Obj(p1, p2, *p3, p4);
}
}   // namespace f4m_142655370

// @f4 0x1426553e0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@2@@?$UniquePtr@
namespace f4m_1426553f0 {
namespace bnet {

class BaseTarget_1426553f0 {};
class DerivedSource_1426553f0 : public BaseTarget_1426553f0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426553f0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426553f0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426553f0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426553f0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426553f0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426553f0>(static_cast<bnet::BaseTarget_1426553f0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426553f0

// @f4 0x142655410
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@2@@UniquePtrFac
namespace f4m_142655420 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_142655420

// @f4 0x142655480
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_142655490 {
extern const void* const DAT_14305ac38[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142655490(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305ac38;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142655490

// @f4 0x1426554e0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@QEAA@AEAVSessionQuickCreateFlow@1@P821@EAAX_K$$QEAVSessionAuthResult@1@W4BNetError@1@
namespace f4m_1426554f0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305ac38[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _1426554f0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _1426554f0_Sub1 {
    uint64_t m00;
    _1426554f0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426554f0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426554f0_Sub2() : m00(0), m08(0) {}
};

struct _1426554f0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426554f0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _1426554f0_CallbackBind : public _1426554f0_Base {
    uint64_t a40;
    _1426554f0_Sub1 s1;
    uint8_t padA50[8];
    _1426554f0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426554f0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _1426554f0_Pair fn;

    _1426554f0_CallbackBind(void* tgt, const _1426554f0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_1426554f0_CallbackBind::_1426554f0_CallbackBind(void* tgt, const _1426554f0_Pair* method)
    : _1426554f0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305ac38;
    fn = *method;
}
}   // namespace f4m_1426554f0

// @f4 0x142655580
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_142655590 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305ac38[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _142655590_Sub1 {
    uint64_t m00;
    _142655590_Sub1() : m00((uint64_t)-1) {}
};

struct _142655590_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142655590_Sub2() : m00(0), m08(0) {}
};

struct _142655590_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142655590_Base(const _142655590_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _142655590_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142655590_CallbackWrapper : public _142655590_Base {
    uint64_t a40;
    _142655590_Sub1 s1;
    uint8_t padA50[8];
    _142655590_Sub2 s2;
    uint8_t padA68[0x200];
    _142655590_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142655590_Tail tail;

    _142655590_CallbackWrapper(const _142655590_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142655590_CallbackWrapper::_142655590_CallbackWrapper(const _142655590_CallbackWrapper& o)
    : _142655590_Base(o)
    , a40(0)
{
    vtbl = DAT_14305ac38;
    tail = o.tail;
}
}   // namespace f4m_142655590

// @f4 0x1426558b0
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@UEAA@XZ
namespace f4m_1426558c0 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_1426558c0

// @f4 0x1426558f0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142655900 {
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
}   // namespace f4m_142655900

// @f4 0x142655950
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142655960 {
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

struct CallbackResult_142655960
{
    ~CallbackResult_142655960() { bnet_SessionAuthResult_dtor(this); }
    void* data[2];
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackResult_142655960 result;
};

}

void* FUN_142655950(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* p, unsigned int flags)
{
    p->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace f4m_142655960

// @f4 0x1426559b0
// ??_GSessionQuickCreateFlow@bnet@@UEAAPEAXI@Z
namespace f4m_1426559c0 {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426559b0(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426559c0

// @f4 0x1426559e0
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@UEAAXXZ
namespace f4m_1426559f0 {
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
}   // namespace f4m_1426559f0

// @f4 0x142655a40
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet
namespace f4m_142655a50 {
class CallbackBind_142655a50;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142655a50Ptr
{
public:
    ~CallbackBind_142655a50Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142655a50* m_ptr;
    void (*m_deleter)(CallbackBind_142655a50*);
};

CallbackBind_142655a50Ptr bnet_CallbackFactory_Create(const CallbackBind_142655a50& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_142655a50Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142655a50.
class CallbackBind_142655a50
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x142655a50
bnet_UniquePtr_dtor_2 CallbackBind_142655a50::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142655a50

// @f4 0x142655ab0
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bn
namespace f4m_142655ac0 {
class CallbackBind_142655ac0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142655ac0Ptr
{
public:
    ~CallbackBind_142655ac0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142655ac0* m_ptr;
    void (*m_deleter)(CallbackBind_142655ac0*);
};

CallbackBind_142655ac0Ptr bnet_CallbackFactory_Create_2(CallbackBind_142655ac0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_142655ac0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142655ac0.
class CallbackBind_142655ac0
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x142655ac0
bnet_UniquePtr_dtor_2 CallbackBind_142655ac0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142655ac0

// @f4 0x142655b10
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VSessionQuickCreateFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142655b20 {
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
}   // namespace f4m_142655b20
