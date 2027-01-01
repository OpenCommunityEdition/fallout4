#include "f4_common.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x142653c20
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callba
namespace f4m_142653c30 {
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
}   // namespace f4m_142653c30

// @f4 0x142653c50
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callba
namespace f4m_142653c60 {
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
}   // namespace f4m_142653c60

// @f4 0x142653cb0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@
namespace f4m_142653cc0 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_142653cc0;
void bnet_Callback_ctor(BaseCb_142653cc0* self, const BaseCb_142653cc0* other);

struct __declspec(novtable) BaseCb_142653cc0 {
    virtual ~BaseCb_142653cc0();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142653cc0(const BaseCb_142653cc0& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class AnonymousAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142653cc0 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142653cc0(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::AnonymousAuthenticationFlow> BindT_142653cc0;

struct SharedPtr_142653cc0;
void impl_UniquePtrFactory_Create(SharedPtr_142653cc0* self, BindT_142653cc0* ptr);

struct SharedPtr_142653cc0 {
    void* p;
    SharedPtr_142653cc0(BindT_142653cc0* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_142653cc0();
};

SharedPtr_142653cc0 Create_142653cc0(const BindT_142653cc0& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_142653cc0));
    return SharedPtr_142653cc0(new (mem) BindT_142653cc0(src));
}
}   // namespace f4m_142653cc0

// @f4 0x142653d70
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult
namespace f4m_142653d80 {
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
}   // namespace f4m_142653d80

// @f4 0x142653da0
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResul
namespace f4m_142653db0 {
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
}   // namespace f4m_142653db0

// @f4 0x142653dd0
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet
namespace f4m_142653de0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305a7f8[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_142653de0 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142653de0 {
    uint8_t buf[0xA28];
    InnerObj_142653de0() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_142653de0();
};

struct SubA_142653de0 {
    uint64_t f0;
    uint64_t f8;
    SubA_142653de0() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142653de0 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142653de0() : ptr(0), flag(0) {}
};

struct CallbackBase_142653de0 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142653de0 inner;
    SubA_142653de0 subA;
    SubBuf_142653de0 subB;
    SubBuf_142653de0 subC;

    CallbackBase_142653de0()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142653de0();
};

struct CallbackBind_142653de0 : CallbackBase_142653de0 {
    void* target;
    MemFnPtr_142653de0 fn;

    CallbackBind_142653de0(void* t, MemFnPtr_142653de0 f) : CallbackBase_142653de0(), target(t), fn(f) {
        vftable = DAT_14305a7f8;
    }
};

CallbackBind_142653de0 bnet_MakeCallback(void* target, MemFnPtr_142653de0 fn) {
    return CallbackBind_142653de0(target, fn);
}
}   // namespace f4m_142653de0

// @f4 0x142653e80
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthRes
namespace f4m_142653e90 {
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
}   // namespace f4m_142653e90

// @f4 0x142653eb0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult
namespace f4m_142653ec0 {
// Copies a bnet session-auth callback binding into a new heap block (AnonymousAuthenticationFlow).
// Reasoned: allocates sizeof(CallbackBind) through the bnet allocator and copy-constructs it.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
	class SessionAuthResult;
	class HttpResponseInfo;
	class __multiple_inheritance AnonymousAuthenticationFlow;
}

void* bnet_Callback_ctor(void* callback, const void* other);

namespace bnet
{
	template <class R, class I>
	class __declspec(novtable) Callback
	{
	public:
		Callback(const Callback& other) { bnet_Callback_ctor(this, &other); }
		virtual ~Callback();

		char m_body[0xe68];
	};

	template <class C, class L>
	class CallbackBind : public C
	{
	public:
		CallbackBind(const CallbackBind& other) : C(other), m_listener(other.m_listener), m_fct(other.m_fct) {}

		L* m_listener;
		void (L::*m_fct)();
	};

	typedef CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>, AnonymousAuthenticationFlow> SessionAuthBind;
}

bnet::SessionAuthBind* impl_Memory_New_2(const bnet::SessionAuthBind& other)
{
	return new (impl_Memory_s_allocator(sizeof(bnet::SessionAuthBind))) bnet::SessionAuthBind(other);
}
}   // namespace f4m_142653ec0

// @f4 0x142653f40
// ??$New@VAnonymousAuthRequest@bnet@@AEBVGlobalInfo@2@AEAPEBDPEBDAEAW4Platform@2@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@2@@Memory
namespace f4m_142653f50 {
class Obj_FUN_1426c2530
{
public:
    Obj_FUN_1426c2530(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22670];
};

extern void* (*impl_Memory_s_allocator)(size_t);

Obj_FUN_1426c2530* impl_Memory_New_3(void* a1, void* const& a2, void* const& a3, const uint32_t& a4, void* a5)
{
    return new (impl_Memory_s_allocator(sizeof(Obj_FUN_1426c2530))) Obj_FUN_1426c2530(a1, a2, a3, a4, a5);
}
}   // namespace f4m_142653f50

// @f4 0x142653fd0
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@2@@?$Uniqu
namespace f4m_142653fe0 {
namespace bnet {

class BaseTarget_142653fe0 {};
class DerivedSource_142653fe0 : public BaseTarget_142653fe0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142653fe0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142653fe0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142653fe0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142653fe0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142653fe0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142653fe0>(static_cast<bnet::BaseTarget_142653fe0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142653fe0

// @f4 0x142654000
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@2@@UniqueP
namespace f4m_142654010 {
struct Request142654010;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142654010* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142654010 {
    Request142654010* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request142654010* Request142654010::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_142654010

// @f4 0x142654070
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_142654080 {
extern const void* const DAT_14305a7f8[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142654080(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305a7f8;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142654080

// @f4 0x1426540d0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@QEAA@AEAVAnonymousAuthenticationFlow@1@P821@EAAX_K$$QEAVSessionAuthResult@1@W4BN
namespace f4m_1426540e0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305a7f8[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _1426540e0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _1426540e0_Sub1 {
    uint64_t m00;
    _1426540e0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426540e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426540e0_Sub2() : m00(0), m08(0) {}
};

struct _1426540e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426540e0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _1426540e0_CallbackBind : public _1426540e0_Base {
    uint64_t a40;
    _1426540e0_Sub1 s1;
    uint8_t padA50[8];
    _1426540e0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426540e0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _1426540e0_Pair fn;

    _1426540e0_CallbackBind(void* tgt, const _1426540e0_Pair* method);
};

// src: reasoned name
_1426540e0_CallbackBind::_1426540e0_CallbackBind(void* tgt, const _1426540e0_Pair* method)
    : _1426540e0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305a7f8;
    fn = *method;
}
}   // namespace f4m_1426540e0

// @f4 0x142654170
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_142654180 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305a7f8[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _142654180_Sub1 {
    uint64_t m00;
    _142654180_Sub1() : m00((uint64_t)-1) {}
};

struct _142654180_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142654180_Sub2() : m00(0), m08(0) {}
};

struct _142654180_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142654180_Base(const _142654180_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _142654180_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142654180_CallbackWrapper : public _142654180_Base {
    uint64_t a40;
    _142654180_Sub1 s1;
    uint8_t padA50[8];
    _142654180_Sub2 s2;
    uint8_t padA68[0x200];
    _142654180_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142654180_Tail tail;

    _142654180_CallbackWrapper(const _142654180_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142654180_CallbackWrapper::_142654180_CallbackWrapper(const _142654180_CallbackWrapper& o)
    : _142654180_Base(o)
    , a40(0)
{
    vtbl = DAT_14305a7f8;
    tail = o.tail;
}
}   // namespace f4m_142654180

// @f4 0x142654450
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_142654460 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_142654460

// @f4 0x142654490
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426544a0 {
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
}   // namespace f4m_1426544a0

// @f4 0x1426544f0
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142654500 {
// src: placeholder name FUN_1426544f0 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_1426544f0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_142654500

// @f4 0x142654550
// ??_GAnonymousAuthenticationFlow@bnet@@UEAAPEAXI@Z
namespace f4m_142654560 {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142654550(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142654560

// @f4 0x142654580
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_142654590 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint8_t unknown018[0xa28];
    void* unknowna40;
    uint8_t unknowna48[0x428];
    uint8_t* unknowne70;
    void (*unknowne78)(uint8_t*, void*, uint8_t*, void*, uint8_t*);
    int32_t unknowne80;
};

void bnet_Callback_DefaultData(Object* object);

void bnet_CallbackBind_Call(Object* object)
{
    void* field = object->unknowna40;
    if (object->unknown010 == 0)
        bnet_Callback_DefaultData(object);
    object->unknowne78(object->unknowne80 + object->unknowne70, object->unknown008, object->unknown018, field, object->unknowna48);
}
}   // namespace f4m_142654590

// @f4 0x1426545e0
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@
namespace f4m_1426545f0 {
class CallbackBind_1426545f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426545f0Ptr
{
public:
    ~CallbackBind_1426545f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426545f0* m_ptr;
    void (*m_deleter)(CallbackBind_1426545f0*);
};

CallbackBind_1426545f0Ptr bnet_CallbackFactory_Create(const CallbackBind_1426545f0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_1426545f0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426545f0.
class CallbackBind_1426545f0
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x1426545f0
bnet_UniquePtr_dtor_2 CallbackBind_1426545f0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1426545f0

// @f4 0x142654640
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@
namespace f4m_142654650 {
class CallbackBind_142654650;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142654650Ptr
{
public:
    ~CallbackBind_142654650Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142654650* m_ptr;
    void (*m_deleter)(CallbackBind_142654650*);
};

CallbackBind_142654650Ptr bnet_CallbackFactory_Create_2(CallbackBind_142654650& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_142654650Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142654650.
class CallbackBind_142654650
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x142654650
bnet_UniquePtr_dtor_2 CallbackBind_142654650::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142654650

// @f4 0x1426546a0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VAnonymousAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426546b0 {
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
}   // namespace f4m_1426546b0
