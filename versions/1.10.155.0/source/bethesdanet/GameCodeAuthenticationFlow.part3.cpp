#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14265a180
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callbac
namespace f4m_14265a190 {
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
}   // namespace f4m_14265a190

// @f4 0x14265a1b0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callbac
namespace f4m_14265a1c0 {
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
}   // namespace f4m_14265a1c0

// @f4 0x14265a210
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@V
namespace f4m_14265a220 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14265a220;
void bnet_Callback_ctor(BaseCb_14265a220* self, const BaseCb_14265a220* other);

struct __declspec(novtable) BaseCb_14265a220 {
    virtual ~BaseCb_14265a220();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14265a220(const BaseCb_14265a220& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14265a220 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14265a220(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameCodeAuthenticationFlow> BindT_14265a220;

struct SharedPtr_14265a220;
void impl_UniquePtrFactory_Create(SharedPtr_14265a220* self, BindT_14265a220* ptr);

struct SharedPtr_14265a220 {
    void* p;
    SharedPtr_14265a220(BindT_14265a220* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_14265a220();
};

SharedPtr_14265a220 Create_14265a220(const BindT_14265a220& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14265a220));
    return SharedPtr_14265a220(new (mem) BindT_14265a220(src));
}
}   // namespace f4m_14265a220

// @f4 0x14265a2d0
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@
namespace f4m_14265a2e0 {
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
}   // namespace f4m_14265a2e0

// @f4 0x14265a300
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessionAuthResult
namespace f4m_14265a310 {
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
}   // namespace f4m_14265a310

// @f4 0x14265a330
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@
namespace f4m_14265a340 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bda8[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_14265a340 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14265a340 {
    uint8_t buf[0xA28];
    InnerObj_14265a340() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_14265a340();
};

struct SubA_14265a340 {
    uint64_t f0;
    uint64_t f8;
    SubA_14265a340() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14265a340 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14265a340() : ptr(0), flag(0) {}
};

struct CallbackBase_14265a340 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14265a340 inner;
    SubA_14265a340 subA;
    SubBuf_14265a340 subB;
    SubBuf_14265a340 subC;

    CallbackBase_14265a340()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14265a340();
};

struct CallbackBind_14265a340 : CallbackBase_14265a340 {
    void* target;
    MemFnPtr_14265a340 fn;

    CallbackBind_14265a340(void* t, MemFnPtr_14265a340 f) : CallbackBase_14265a340(), target(t), fn(f) {
        vftable = DAT_14305bda8;
    }
};

CallbackBind_14265a340 bnet_MakeCallback(void* target, MemFnPtr_14265a340 fn) {
    return CallbackBind_14265a340(target, fn);
}
}   // namespace f4m_14265a340

// @f4 0x14265a3e0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResu
namespace f4m_14265a3f0 {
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
}   // namespace f4m_14265a3f0

// @f4 0x14265a410
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSessionAuthResult@
namespace f4m_14265a420 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14265a420;
void bnet_Callback_ctor(BaseCb_14265a420* self, const BaseCb_14265a420* other);

struct __declspec(novtable) BaseCb_14265a420 {
    virtual ~BaseCb_14265a420();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14265a420(const BaseCb_14265a420& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14265a420 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14265a420(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameCodeAuthenticationFlow> BindT_14265a420;

BindT_14265a420* New_14265a420(const BindT_14265a420& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14265a420));
    return new (mem) BindT_14265a420(src);
}
}   // namespace f4m_14265a420

// @f4 0x14265a4a0
// ??$New@VGameCodeAuthRequest@Session@bnet@@AEBVGlobalInfo@3@AEAPEBDPEBDV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@3@@Memory@_impl@bne
namespace f4m_14265a4b0 {
struct GlobalInfo;
class GameCodeAuthRequest {
public:
    GameCodeAuthRequest(GlobalInfo &, char *, char *, void *);
};
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and GameCodeAuthRequest constructor
GameCodeAuthRequest* CreateGameCodeAuthRequest(GlobalInfo & first, char * const& second, char * const& third, void * fourth) {
    void* storage = impl_Memory_s_allocator(140912);
    return new (storage) GameCodeAuthRequest(first, second, third, fourth);
}
}   // namespace f4m_14265a4b0

// @f4 0x14265a520
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@2@@?$Unique
namespace f4m_14265a530 {
namespace bnet {

class BaseTarget_14265a530 {};
class DerivedSource_14265a530 : public BaseTarget_14265a530 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265a530> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14265a530>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265a530*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265a530> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265a530>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265a530>(static_cast<bnet::BaseTarget_14265a530*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265a530

// @f4 0x14265a550
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@2@@UniquePt
namespace f4m_14265a560 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_14265a560

// @f4 0x14265a5c0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14265a5d0 {
extern const void* const DAT_14305bda8[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14265a5d0(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305bda8;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14265a5d0

// @f4 0x14265a620
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@QEAA@AEAVGameCodeAuthenticationFlow@1@P821@EAAX_K$$QEAVSessionAuthResult@1@W4BNet
namespace f4m_14265a630 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bda8[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14265a630_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14265a630_Sub1 {
    uint64_t m00;
    _14265a630_Sub1() : m00((uint64_t)-1) {}
};

struct _14265a630_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265a630_Sub2() : m00(0), m08(0) {}
};

struct _14265a630_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14265a630_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14265a630_CallbackBind : public _14265a630_Base {
    uint64_t a40;
    _14265a630_Sub1 s1;
    uint8_t padA50[8];
    _14265a630_Sub2 s2;
    uint8_t padA68[0x200];
    _14265a630_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14265a630_Pair fn;

    _14265a630_CallbackBind(void* tgt, const _14265a630_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14265a630_CallbackBind::_14265a630_CallbackBind(void* tgt, const _14265a630_Pair* method)
    : _14265a630_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305bda8;
    fn = *method;
}
}   // namespace f4m_14265a630

// @f4 0x14265a6c0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_14265a6d0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bda8[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14265a6d0_Sub1 {
    uint64_t m00;
    _14265a6d0_Sub1() : m00((uint64_t)-1) {}
};

struct _14265a6d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265a6d0_Sub2() : m00(0), m08(0) {}
};

struct _14265a6d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14265a6d0_Base(const _14265a6d0_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14265a6d0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265a6d0_CallbackWrapper : public _14265a6d0_Base {
    uint64_t a40;
    _14265a6d0_Sub1 s1;
    uint8_t padA50[8];
    _14265a6d0_Sub2 s2;
    uint8_t padA68[0x200];
    _14265a6d0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14265a6d0_Tail tail;

    _14265a6d0_CallbackWrapper(const _14265a6d0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14265a6d0_CallbackWrapper::_14265a6d0_CallbackWrapper(const _14265a6d0_CallbackWrapper& o)
    : _14265a6d0_Base(o)
    , a40(0)
{
    vtbl = DAT_14305bda8;
    tail = o.tail;
}
}   // namespace f4m_14265a6d0

// @f4 0x14265a970
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_14265a980 {

void bnet_SessionAuthResult_dtor(void*);

// The callback's own class: its base only holds the two words after the table.
struct BaseCallback {
    virtual ~BaseCallback() {}

    uint64_t unk08;
    uint64_t unk10;
};

struct Obj : BaseCallback {
    virtual ~Obj() { bnet_SessionAuthResult_dtor(&m_sub); }

    uint64_t m_sub;
    uint64_t m_f20;
    uint64_t m_f28;
    uint64_t m_f30;
};

// src: PC_PDB_2019 0x14265a980
void bnet_CallbackBind_dtor(Obj* self)
{
    self->Obj::~Obj();
}

}   // namespace f4m_14265a980

// @f4 0x14265a9b0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14265a9c0 {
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
}   // namespace f4m_14265a9c0

// @f4 0x14265aa10
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14265aa20 {
// src: placeholder name FUN_14265aa10 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_14265aa10(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14265aa20

// @f4 0x14265aa70
// ??_GGameCodeAuthenticationFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14265aa80 {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14265aa70(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14265aa80

// @f4 0x14265aaa0
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_14265aab0 {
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
}   // namespace f4m_14265aab0

// @f4 0x14265ab00
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@
namespace f4m_14265ab10 {
class CallbackBind_14265ab10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265ab10Ptr
{
public:
    ~CallbackBind_14265ab10Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265ab10* m_ptr;
    void (*m_deleter)(CallbackBind_14265ab10*);
};

CallbackBind_14265ab10Ptr bnet_CallbackFactory_Create(const CallbackBind_14265ab10& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14265ab10Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265ab10.
class CallbackBind_14265ab10
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x14265ab10
bnet_UniquePtr_dtor_2 CallbackBind_14265ab10::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14265ab10

// @f4 0x14265ab60
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2
namespace f4m_14265ab70 {
class CallbackBind_14265ab70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265ab70Ptr
{
public:
    ~CallbackBind_14265ab70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265ab70* m_ptr;
    void (*m_deleter)(CallbackBind_14265ab70*);
};

CallbackBind_14265ab70Ptr bnet_CallbackFactory_Create_2(CallbackBind_14265ab70& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14265ab70Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265ab70.
class CallbackBind_14265ab70
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x14265ab70
bnet_UniquePtr_dtor_2 CallbackBind_14265ab70::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14265ab70

// @f4 0x14265abc0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameCodeAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14265abd0 {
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
}   // namespace f4m_14265abd0
