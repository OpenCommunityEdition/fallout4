#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142668690
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@VSess
namespace f4m_1426686a0 {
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
}   // namespace f4m_1426686a0

// @f4 0x1426686c0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@VSess
namespace f4m_1426686d0 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper_1426686d0
{
	void* m_vtable;
};

typedef void* (*AllocateHook_1426686d0)(unsigned long long a_size);
extern AllocateHook_1426686d0 impl_Memory_s_allocator;

typedef std::unique_ptr<CallbackWrapper_1426686d0, void (*)(CallbackWrapper_1426686d0*)> CallbackPtr_1426686d0;

CallbackWrapper_1426686d0* bnet_CallbackBind_ctor(void* a_memory, const CallbackWrapper_1426686d0& a_other);
CallbackPtr_1426686d0 impl_UniquePtrFactory_Create(CallbackWrapper_1426686d0* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_1426686d0 bnet_CallbackFactory_Create(const CallbackWrapper_1426686d0& a_other)
{
	void* memory = impl_Memory_s_allocator(0xe88);
	return impl_UniquePtrFactory_Create(memory ? bnet_CallbackBind_ctor(memory, a_other) : 0);
}
}   // namespace f4m_1426686d0

// @f4 0x142668720
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@VSession
namespace f4m_142668730 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_142668730;
void bnet_Callback_ctor(BaseCb_142668730* self, const BaseCb_142668730* other);

struct __declspec(novtable) BaseCb_142668730 {
    virtual ~BaseCb_142668730();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142668730(const BaseCb_142668730& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142668730 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142668730(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkFlow> BindT_142668730;

struct SharedPtr_142668730;
void impl_UniquePtrFactory_Create(SharedPtr_142668730* self, BindT_142668730* ptr);

struct SharedPtr_142668730 {
    void* p;
    SharedPtr_142668730(BindT_142668730* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_142668730();
};

SharedPtr_142668730 Create_142668730(const BindT_142668730& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_142668730));
    return SharedPtr_142668730(new (mem) BindT_142668730(src));
}
}   // namespace f4m_142668730

// @f4 0x1426687e0
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@V
namespace f4m_1426687f0 {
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
}   // namespace f4m_1426687f0

// @f4 0x142668810
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@
namespace f4m_142668820 {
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
}   // namespace f4m_142668820

// @f4 0x142668840
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameA
namespace f4m_142668850 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e4d8[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_142668850 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142668850 {
    uint8_t buf[0xA28];
    InnerObj_142668850() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_142668850();
};

struct SubA_142668850 {
    uint64_t f0;
    uint64_t f8;
    SubA_142668850() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142668850 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142668850() : ptr(0), flag(0) {}
};

struct CallbackBase_142668850 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142668850 inner;
    SubA_142668850 subA;
    SubBuf_142668850 subB;
    SubBuf_142668850 subC;

    CallbackBase_142668850()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142668850();
};

struct CallbackBind_142668850 : CallbackBase_142668850 {
    void* target;
    MemFnPtr_142668850 fn;

    CallbackBind_142668850(void* t, MemFnPtr_142668850 f) : CallbackBase_142668850(), target(t), fn(f) {
        vftable = DAT_14305e4d8;
    }
};

CallbackBind_142668850 bnet_MakeCallback(void* target, MemFnPtr_142668850 fn) {
    return CallbackBind_142668850(target, fn);
}
}   // namespace f4m_142668850

// @f4 0x1426688f0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet
namespace f4m_142668900 {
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
}   // namespace f4m_142668900

// @f4 0x142668920
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@V
namespace f4m_142668930 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_142668930;
void bnet_Callback_ctor(BaseCb_142668930* self, const BaseCb_142668930* other);

struct __declspec(novtable) BaseCb_142668930 {
    virtual ~BaseCb_142668930();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142668930(const BaseCb_142668930& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142668930 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142668930(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkFlow> BindT_142668930;

BindT_142668930* New_142668930(const BindT_142668930& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_142668930));
    return new (mem) BindT_142668930(src);
}
}   // namespace f4m_142668930

// @f4 0x1426689b0
// ??$New@VGameAccountLinkRequest@bnet@@AEBVGlobalInfo@2@AEBVUser@2@AEBW4AuthScheme@2@AEAPEBDV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@2@@Mem
namespace f4m_1426689c0 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_1426c74f0 { public: _FUN_1426c74f0(void*,void*,void*,void*,void*); };
_FUN_1426c74f0* impl_Memory_New_2(void* first,void* second,void* third,void* const& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22670)) _FUN_1426c74f0(first,second,third,fourth,fifth);
}
}   // namespace f4m_1426689c0

// @f4 0x142668a40
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@2@@?$UniquePtr@V?$
namespace f4m_142668a50 {
namespace bnet {

class BaseTarget_142668a50 {};
class DerivedSource_142668a50 : public BaseTarget_142668a50 {};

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
bnet::UniquePtr<bnet::BaseTarget_142668a50> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142668a50>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142668a50*))
{
    bnet::UniquePtr<bnet::DerivedSource_142668a50> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142668a50>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142668a50>(static_cast<bnet::BaseTarget_142668a50*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142668a50

// @f4 0x142668a70
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@2@@UniquePtrFactor
namespace f4m_142668a80 {
struct Request142668a80;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142668a80* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142668a80 {
    Request142668a80* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request142668a80* Request142668a80::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_142668a80

// @f4 0x142668ae0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_142668af0 {
extern const void* const DAT_14305e4d8[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142668af0(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305e4d8;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142668af0

// @f4 0x142668b40
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@QEAA@AEAVGameAccountLinkFlow@1@P821@EAAX_K$$QEAVSessionAuthResult@1@W4BNetError@1@AEBVHt
namespace f4m_142668b50 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e4d8[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _142668b50_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142668b50_Sub1 {
    uint64_t m00;
    _142668b50_Sub1() : m00((uint64_t)-1) {}
};

struct _142668b50_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142668b50_Sub2() : m00(0), m08(0) {}
};

struct _142668b50_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142668b50_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _142668b50_CallbackBind : public _142668b50_Base {
    uint64_t a40;
    _142668b50_Sub1 s1;
    uint8_t padA50[8];
    _142668b50_Sub2 s2;
    uint8_t padA68[0x200];
    _142668b50_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142668b50_Pair fn;

    _142668b50_CallbackBind(void* tgt, const _142668b50_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142668b50_CallbackBind::_142668b50_CallbackBind(void* tgt, const _142668b50_Pair* method)
    : _142668b50_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305e4d8;
    fn = *method;
}
}   // namespace f4m_142668b50

// @f4 0x142668be0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_142668bf0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e4d8[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _142668bf0_Sub1 {
    uint64_t m00;
    _142668bf0_Sub1() : m00((uint64_t)-1) {}
};

struct _142668bf0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142668bf0_Sub2() : m00(0), m08(0) {}
};

struct _142668bf0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142668bf0_Base(const _142668bf0_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _142668bf0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142668bf0_CallbackWrapper : public _142668bf0_Base {
    uint64_t a40;
    _142668bf0_Sub1 s1;
    uint8_t padA50[8];
    _142668bf0_Sub2 s2;
    uint8_t padA68[0x200];
    _142668bf0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142668bf0_Tail tail;

    _142668bf0_CallbackWrapper(const _142668bf0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142668bf0_CallbackWrapper::_142668bf0_CallbackWrapper(const _142668bf0_CallbackWrapper& o)
    : _142668bf0_Base(o)
    , a40(0)
{
    vtbl = DAT_14305e4d8;
    tail = o.tail;
}
}   // namespace f4m_142668bf0

// @f4 0x142668ea0
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@UEAA@XZ
namespace f4m_142668eb0 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_142668eb0

// @f4 0x142668ee0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142668ef0 {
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
}   // namespace f4m_142668ef0

// @f4 0x142668f40
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142668f50 {
// src: placeholder name FUN_142668f40 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_142668f40(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_142668f50

// @f4 0x142668fa0
// ??_GGameAccountLinkFlow@bnet@@UEAAPEAXI@Z
namespace f4m_142668fb0 {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142668fa0(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142668fb0

// @f4 0x142668fd0
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@UEAAXXZ
namespace f4m_142668fe0 {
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
}   // namespace f4m_142668fe0

// @f4 0x142669030
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@
namespace f4m_142669040 {
class CallbackBind_142669040;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142669040Ptr
{
public:
    ~CallbackBind_142669040Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142669040* m_ptr;
    void (*m_deleter)(CallbackBind_142669040*);
};

CallbackBind_142669040Ptr bnet_CallbackFactory_Create(const CallbackBind_142669040& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_142669040Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142669040.
class CallbackBind_142669040
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x142669040
bnet_UniquePtr_dtor_2 CallbackBind_142669040::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142669040

// @f4 0x142669090
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@
namespace f4m_1426690a0 {
class CallbackBind_1426690a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426690a0Ptr
{
public:
    ~CallbackBind_1426690a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426690a0* m_ptr;
    void (*m_deleter)(CallbackBind_1426690a0*);
};

CallbackBind_1426690a0Ptr bnet_CallbackFactory_Create_2(CallbackBind_1426690a0& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_1426690a0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426690a0.
class CallbackBind_1426690a0
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x1426690a0
bnet_UniquePtr_dtor_2 CallbackBind_1426690a0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_1426690a0

// @f4 0x1426690f0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountLinkFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142669100 {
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
}   // namespace f4m_142669100
