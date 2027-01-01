#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142669bc0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Callbac
namespace f4m_142669bd0 {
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
}   // namespace f4m_142669bd0

// @f4 0x142669bf0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Callbac
namespace f4m_142669c00 {
// The engine allocator the callback object is taken from.  src: reasoned name
extern "C" void* (*impl_Memory_s_allocator)(size_t size);

// A holder that owns one callback object together with its release function.
// src: reasoned name
struct CallbackHolder {
    void* object;
    void (*release)(void*);
};

// The state word published while the callback is being attached.  src: reasoned name
struct AttachState {
    volatile int32_t state;
    char pad[0x0c];
};

// Builds the bound callback and installs it on the holder.  src: reasoned name
extern "C" void* bnet_CallbackBind_ctor(void* memory, void* source);
extern "C" CallbackHolder* impl_UniquePtrFactory_Create(CallbackHolder* holder, void* callback);

extern "C" CallbackHolder* bnet_CallbackFactory_Create(CallbackHolder* holder, void* source)
{
    AttachState state = { 0 };
    void* callback = 0;
    void* memory = impl_Memory_s_allocator(0xe88);
    if (memory)
        callback = bnet_CallbackBind_ctor(memory, source);
    impl_UniquePtrFactory_Create(holder, callback);
    return holder;
}
}   // namespace f4m_142669c00

// @f4 0x142669c50
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBi
namespace f4m_142669c60 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_142669c60;
void bnet_Callback_ctor(BaseCb_142669c60* self, const BaseCb_142669c60* other);

struct __declspec(novtable) BaseCb_142669c60 {
    virtual ~BaseCb_142669c60();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142669c60(const BaseCb_142669c60& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkConflictResolveFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142669c60 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142669c60(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkConflictResolveFlow> BindT_142669c60;

struct SharedPtr_142669c60;
void impl_UniquePtrFactory_Create(SharedPtr_142669c60* self, BindT_142669c60* ptr);

struct SharedPtr_142669c60 {
    void* p;
    SharedPtr_142669c60(BindT_142669c60* ptr) { impl_UniquePtrFactory_Create(this, ptr); }
    ~SharedPtr_142669c60();
};

SharedPtr_142669c60 Create_142669c60(const BindT_142669c60& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_142669c60));
    return SharedPtr_142669c60(new (mem) BindT_142669c60(src));
}
}   // namespace f4m_142669c60

// @f4 0x142669d10
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSe
namespace f4m_142669d20 {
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
}   // namespace f4m_142669d20

// @f4 0x142669d40
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VS
namespace f4m_142669d50 {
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
}   // namespace f4m_142669d50

// @f4 0x142669d70
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpRespo
namespace f4m_142669d80 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e918[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_142669d80 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142669d80 {
    uint8_t buf[0xA28];
    InnerObj_142669d80() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_142669d80();
};

struct SubA_142669d80 {
    uint64_t f0;
    uint64_t f8;
    SubA_142669d80() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142669d80 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142669d80() : ptr(0), flag(0) {}
};

struct CallbackBase_142669d80 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142669d80 inner;
    SubA_142669d80 subA;
    SubBuf_142669d80 subB;
    SubBuf_142669d80 subC;

    CallbackBase_142669d80()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142669d80();
};

struct CallbackBind_142669d80 : CallbackBase_142669d80 {
    void* target;
    MemFnPtr_142669d80 fn;

    CallbackBind_142669d80(void* t, MemFnPtr_142669d80 f) : CallbackBase_142669d80(), target(t), fn(f) {
        vftable = DAT_14305e918;
    }
};

CallbackBind_142669d80 bnet_MakeCallback(void* target, MemFnPtr_142669d80 fn) {
    return CallbackBind_142669d80(target, fn);
}
}   // namespace f4m_142669d80

// @f4 0x142669e20
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@
namespace f4m_142669e30 {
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
}   // namespace f4m_142669e30

// @f4 0x142669e50
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSe
namespace f4m_142669e60 {
// src: RTTI (vtable and class names from the image's type information)

extern "C" void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet {

class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkConflictResolveFlow;

// The callback payload; its copy constructor is out of line in the game.
class _FUN_1425fdff0
{
public:
    _FUN_1425fdff0(const _FUN_1425fdff0& other);
    virtual ~_FUN_1425fdff0();

private:
    char m_payload[0xe68];
};

template <class Result, class Info>
class Callback;

template <class Bound, class Bind>
class CallbackBind : public _FUN_1425fdff0
{
public:
    CallbackBind(const CallbackBind& other)
        : _FUN_1425fdff0(other), m_boundObject(other.m_boundObject),
          m_boundHandler(other.m_boundHandler), m_boundExtra(other.m_boundExtra) {}
    virtual ~CallbackBind();

    static void* operator new(size_t bytes, void* where) { return where; }
    static void operator delete(void* memory, void* where) {}

private:
    void* m_boundObject;    // 0xe70
    void* m_boundHandler;   // 0xe78
    void* m_boundExtra;     // 0xe80
};

} // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>,
                           bnet::GameAccountExternalLinkConflictResolveFlow> ExternalLinkCallback;

ExternalLinkCallback* impl_Memory_New_2(const ExternalLinkCallback& value)
{
    ExternalLinkCallback* object = (ExternalLinkCallback*)impl_Memory_s_allocator(sizeof(ExternalLinkCallback));
    return new (object) ExternalLinkCallback(value);
}
}   // namespace f4m_142669e60

// @f4 0x142669ee0
// ??$New@VGameAccountExternalLinkConflictResolveRequest@bnet@@AEBVGlobalInfo@2@AEBVUser@2@AEBV42@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkC
namespace f4m_142669ef0 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Object_FUN_1426c7a00
{
public:
    Object_FUN_1426c7a00(void* a, void* b, void* c, void* d);

    char data[0x22670];
};

Object_FUN_1426c7a00* impl_Memory_New_3(void* a, void* b, void* c, void* d)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_1426c7a00))) Object_FUN_1426c7a00(a, b, c, d);
}
}   // namespace f4m_142669ef0

// @f4 0x142669f60
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlo
namespace f4m_142669f70 {
namespace bnet {

class BaseTarget_142669f70 {};
class DerivedSource_142669f70 : public BaseTarget_142669f70 {};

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
bnet::UniquePtr<bnet::BaseTarget_142669f70> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142669f70>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142669f70*))
{
    bnet::UniquePtr<bnet::DerivedSource_142669f70> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142669f70>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142669f70>(static_cast<bnet::BaseTarget_142669f70*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142669f70

// @f4 0x142669f90
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlo
namespace f4m_142669fa0 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_142669fa0

// @f4 0x14266a000
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14266a010 {
extern const void* const DAT_14305e918[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266a010(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305e918;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266a010

// @f4 0x14266a060
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@QEAA@AEAVGameAccountExternalLinkConflictResolveFlow@1@P821@EAAX_K
namespace f4m_14266a070 {
// Constructor of the callback bind that owns a GameAccountExternalLinkConflictResolveFlow result.
// Its object starts with the bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo> base and ends with
// the bnet::CallbackBind<Callback<...>, bnet::GameAccountExternalLinkConflictResolveFlow> vtable the constructor
// installs last.
// src: RTTI (both vtable class keys and their RTTI records are present in the executable)

// Vtables written by the constructor.
extern char DAT_14304e2d8[];   // the Callback base's vtable
extern char DAT_14305e918[];   // this CallbackBind's vtable

// Builds the callback state subobject at offset 0x18.
void bnet_SessionAuthResult_ctor(void* state);

// The state subobject at 0x18. The constructor only hands its address to bnet_SessionAuthResult_ctor; nothing else is
// modelled because this function never reads or writes it directly.
struct GaeLinkCallbackState {
    uint8_t storage[0xa28];
};

// A fresh handle, reset to zero.
struct GaeLinkHandle {
    int64_t value;
    GaeLinkHandle() : value(0) {}
};

// A handle that starts out invalid.
struct GaeLinkInvalidHandle {
    int64_t value;
    GaeLinkInvalidHandle() : value(-1) {}
};

// A counter together with an enable flag, both cleared.
struct GaeLinkValueWithFlag {
    int64_t value;
    bool flag;
    GaeLinkValueWithFlag() : value(0), flag(false) {}
};

// Two values captured by the bind.
struct GaeLinkCapturedValues {
    void* first;
    void* second;
};

// Head of the object: the Callback base's vtable, request id, bound flag and state.
struct GaeLinkCallbackHead {
    void* vtable;                    // 0x00
    int64_t requestId;               // 0x08
    bool bound;                      // 0x10
    uint8_t unk11;                   // 0x11
    uint8_t unk12;                   // 0x12
    uint8_t unk13;                   // 0x13
    int32_t unk14;                   // 0x14
    GaeLinkCallbackState state;      // 0x18

    GaeLinkCallbackHead()
    {
        requestId = -1;
        bound = false;
        vtable = DAT_14304e2d8;
        bnet_SessionAuthResult_ctor(&state);
    }
};

// Bookkeeping members of the bind, from 0xa40 through 0xe68.
struct GaeLinkCallbackFields {
    GaeLinkHandle pendingId;              // 0xa40
    GaeLinkInvalidHandle invalidId;       // 0xa48
    int64_t unkA50;                       // 0xa50
    GaeLinkValueWithFlag stateValue;      // 0xa58
    uint8_t storageA68[0x200];            // 0xa68, not touched by this constructor
    GaeLinkValueWithFlag pendingState;    // 0xc68
    uint8_t storageC78[0x1f8];            // 0xc78, not touched by this constructor

    GaeLinkCallbackFields() : pendingId(), invalidId(), stateValue(), pendingState() {}
};

struct GaeLinkCallbackBind : GaeLinkCallbackHead, GaeLinkCallbackFields {
    void* owner;            // 0xe70
    void* captured0;        // 0xe78
    void* captured1;        // 0xe80

    GaeLinkCallbackBind(void* owner, const GaeLinkCapturedValues* captured);
};

GaeLinkCallbackBind::GaeLinkCallbackBind(void* owner_, const GaeLinkCapturedValues* captured)
    : owner(owner_)
{
    vtable = DAT_14305e918;
    captured0 = captured->first;
    captured1 = captured->second;
}
}   // namespace f4m_14266a070

// @f4 0x14266a100
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_14266a110 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e918[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266a110_Sub1 {
    uint64_t m00;
    _14266a110_Sub1() : m00((uint64_t)-1) {}
};

struct _14266a110_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266a110_Sub2() : m00(0), m08(0) {}
};

struct _14266a110_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266a110_Base(const _14266a110_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266a110_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266a110_CallbackWrapper : public _14266a110_Base {
    uint64_t a40;
    _14266a110_Sub1 s1;
    uint8_t padA50[8];
    _14266a110_Sub2 s2;
    uint8_t padA68[0x200];
    _14266a110_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266a110_Tail tail;

    _14266a110_CallbackWrapper(const _14266a110_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266a110_CallbackWrapper::_14266a110_CallbackWrapper(const _14266a110_CallbackWrapper& o)
    : _14266a110_Base(o)
    , a40(0)
{
    vtbl = DAT_14305e918;
    tail = o.tail;
}
}   // namespace f4m_14266a110

// @f4 0x14266a380
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@UEAA@XZ
namespace f4m_14266a390 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_14266a390

// @f4 0x14266a3c0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14266a3d0 {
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
}   // namespace f4m_14266a3d0

// @f4 0x14266a420
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14266a430 {
// src: placeholder name FUN_14266a420 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_14266a420(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266a430

// @f4 0x14266a480
// ??_GGameAccountExternalLinkConflictResolveFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14266a490 {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266a480(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266a490

// @f4 0x14266a4b0
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@UEAAXXZ
namespace f4m_14266a4c0 {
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
}   // namespace f4m_14266a4c0

// @f4 0x14266a510
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttp
namespace f4m_14266a520 {
class CallbackBind_14266a520;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266a520Ptr
{
public:
    ~CallbackBind_14266a520Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266a520* m_ptr;
    void (*m_deleter)(CallbackBind_14266a520*);
};

CallbackBind_14266a520Ptr bnet_CallbackFactory_Create(const CallbackBind_14266a520& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266a520Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266a520.
class CallbackBind_14266a520
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x14266a520
bnet_UniquePtr_dtor_2 CallbackBind_14266a520::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14266a520

// @f4 0x14266a570
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHt
namespace f4m_14266a580 {
class CallbackBind_14266a580;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266a580Ptr
{
public:
    ~CallbackBind_14266a580Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266a580* m_ptr;
    void (*m_deleter)(CallbackBind_14266a580*);
};

CallbackBind_14266a580Ptr bnet_CallbackFactory_Create_2(CallbackBind_14266a580& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackBind_14266a580Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266a580.
class CallbackBind_14266a580
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x14266a580
bnet_UniquePtr_dtor_2 CallbackBind_14266a580::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14266a580

// @f4 0x14266a5d0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalLinkConflictResolveFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14266a5e0 {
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
}   // namespace f4m_14266a5e0
