#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>
#include <string.h>

// @f4 0x14266a640
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$U
namespace f4m_14266a650 {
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
}   // namespace f4m_14266a650

// @f4 0x14266a670
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$U
namespace f4m_14266a680 {
void* impl_Memory_New(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_14266a680

// @f4 0x14266a6a0
// ??$Create@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$Uniq
namespace f4m_14266a6b0 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create(void* self, void* value);

void* bnet_CallbackFactory_Create_2(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create(self, value);
    return self;
}
}   // namespace f4m_14266a6b0

// @f4 0x14266a6d0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Callb
namespace f4m_14266a6e0 {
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
}   // namespace f4m_14266a6e0

// @f4 0x14266a700
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Callb
namespace f4m_14266a710 {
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
OwnedPtr* impl_UniquePtrFactory_Create_2(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_3(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = impl_Memory_s_allocator(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor(memory, source) : nullptr;
    impl_UniquePtrFactory_Create_2(result, created);
    return result;
}
}   // namespace f4m_14266a710

// @f4 0x14266a760
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$Callback
namespace f4m_14266a770 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14266a770;
void bnet_Callback_ctor(BaseCb_14266a770* self, const BaseCb_14266a770* other);

struct __declspec(novtable) BaseCb_14266a770 {
    virtual ~BaseCb_14266a770();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266a770(const BaseCb_14266a770& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountUserCredentialsAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266a770 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266a770(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountUserCredentialsAuthenticationFlow> BindT_14266a770;

struct SharedPtr_14266a770;
void impl_UniquePtrFactory_Create_2(SharedPtr_14266a770* self, BindT_14266a770* ptr);

struct SharedPtr_14266a770 {
    void* p;
    SharedPtr_14266a770(BindT_14266a770* ptr) { impl_UniquePtrFactory_Create_2(this, ptr); }
    ~SharedPtr_14266a770();
};

SharedPtr_14266a770 Create_14266a770(const BindT_14266a770& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14266a770));
    return SharedPtr_14266a770(new (mem) BindT_14266a770(src));
}
}   // namespace f4m_14266a770

// @f4 0x14266a830
// ??$Delete@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackB
namespace f4m_14266a840 {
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
}   // namespace f4m_14266a840

// @f4 0x14266a860
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@V
namespace f4m_14266a870 {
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
}   // namespace f4m_14266a870

// @f4 0x14266a890
// ??$Deleter@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback
namespace f4m_14266a8a0 {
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
}   // namespace f4m_14266a8a0

// @f4 0x14266a8c0
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@
namespace f4m_14266a8d0 {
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
}   // namespace f4m_14266a8d0

// @f4 0x14266a8f0
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpRes
namespace f4m_14266a900 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305ec90[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_14266a900 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266a900 {
    uint8_t buf[0xA28];
    InnerObj_14266a900() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_14266a900();
};

struct SubA_14266a900 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266a900() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266a900 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266a900() : ptr(0), flag(0) {}
};

struct CallbackBase_14266a900 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266a900 inner;
    SubA_14266a900 subA;
    SubBuf_14266a900 subB;
    SubBuf_14266a900 subC;

    CallbackBase_14266a900()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266a900();
};

struct CallbackBind_14266a900 : CallbackBase_14266a900 {
    void* target;
    MemFnPtr_14266a900 fn;

    CallbackBind_14266a900(void* t, MemFnPtr_14266a900 f) : CallbackBase_14266a900(), target(t), fn(f) {
        vftable = DAT_14305ec90;
    }
};

CallbackBind_14266a900 bnet_MakeCallback(void* target, MemFnPtr_14266a900 fn) {
    return CallbackBind_14266a900(target, fn);
}
}   // namespace f4m_14266a900

// @f4 0x14266a9a0
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$Callba
namespace f4m_14266a9b0 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305ec58[];
}

struct _14266a9b0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _14266a9b0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _14266a9b0_Sub1 {
    uint64_t m00;
    _14266a9b0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266a9b0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266a9b0_Sub2() : m00(0), m08(0) {}
};

struct _14266a9b0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14266a9b0_Zero3 z;
    _14266a9b0_Sub1 s1;
    uint8_t pad38[8];
    _14266a9b0_Sub2 s2;
    uint8_t pad50[0x200];
    _14266a9b0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14266a9b0_Base(const _14266a9b0_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _14266a9b0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266a9b0_CallbackBind : public _14266a9b0_Base {
    _14266a9b0_Tail tail;

    _14266a9b0_CallbackBind(const _14266a9b0_CallbackBind& o)
        : _14266a9b0_Base(o)
    {
        vtbl = DAT_14305ec58;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266a9b0_CallbackBind* Clone();
};

_14266a9b0_CallbackBind* _14266a9b0_CallbackBind::Clone() {
    return new _14266a9b0_CallbackBind(*this);
}
}   // namespace f4m_14266a9b0

// @f4 0x14266aa50
// ??$New@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackB
namespace f4m_14266aa60 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305ec58[];
}

struct _14266aa60_MovePair {
    uint64_t p18;
    uint64_t p20;
    _14266aa60_MovePair(_14266aa60_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _14266aa60_Sub1 {
    uint64_t m00;
    _14266aa60_Sub1() : m00((uint64_t)-1) {}
};

struct _14266aa60_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266aa60_Sub2() : m00(0), m08(0) {}
};

struct _14266aa60_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14266aa60_MovePair mp;
    uint64_t p28;
    _14266aa60_Sub1 s1;
    uint8_t pad38[8];
    _14266aa60_Sub2 s2;
    uint8_t pad50[0x200];
    _14266aa60_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14266aa60_Base(_14266aa60_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _14266aa60_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266aa60_CallbackBind : public _14266aa60_Base {
    _14266aa60_Tail tail;

    _14266aa60_CallbackBind(_14266aa60_CallbackBind& o)
        : _14266aa60_Base(o)
    {
        vtbl = DAT_14305ec58;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266aa60_CallbackBind* MoveClone();
};

_14266aa60_CallbackBind* _14266aa60_CallbackBind::MoveClone() {
    return new _14266aa60_CallbackBind(*this);
}
}   // namespace f4m_14266aa60

// @f4 0x14266ab10
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callbac
namespace f4m_14266ab20 {
extern "C" __declspec(dllimport) void* __stdcall impl_Memory_s_allocator_2(int);

void bnet_CallbackBind_ctor(void*, void*);

void impl_Memory_New_3(void* apArg1)
{
    void* result = impl_Memory_s_allocator_2(0xe88);
    if (result != 0)
    {
        bnet_CallbackBind_ctor(result, apArg1);
    }
}
}   // namespace f4m_14266ab20

// @f4 0x14266ab40
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@V
namespace f4m_14266ab50 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14266ab50;
void bnet_Callback_ctor(BaseCb_14266ab50* self, const BaseCb_14266ab50* other);

struct __declspec(novtable) BaseCb_14266ab50 {
    virtual ~BaseCb_14266ab50();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266ab50(const BaseCb_14266ab50& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountUserCredentialsAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266ab50 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266ab50(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountUserCredentialsAuthenticationFlow> BindT_14266ab50;

BindT_14266ab50* New_14266ab50(const BindT_14266ab50& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14266ab50));
    return new (mem) BindT_14266ab50(src);
}
}   // namespace f4m_14266ab50

// @f4 0x14266abd0
// ??$New@VBeamUserCredentialsAuthenticationRequest@bnet@@AEBVGlobalInfo@2@AEAPEBDAEAPEBDAEAW4Platform@2@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V
namespace f4m_14266abe0 {
extern void* (*impl_Memory_s_allocator)(size_t);
// Opaque request type; its constructor is known by address and the caller supplies the full allocation extent.
class _FUN_1426c2f50 { public: _FUN_1426c2f50(void*,void*,void*,int,void*); };
_FUN_1426c2f50* impl_Memory_New_4(void* first,void* const& second,void* const& third,const int& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_1426c2f50(first,second,third,fourth,fifth);
}
}   // namespace f4m_14266abe0

// @f4 0x14266ac60
// ??$New@VGameAccountAuthenticationRequest@bnet@@AEBVGlobalInfo@2@AEAPEBDAEAPEBDAEAW4Platform@2@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredential
namespace f4m_14266ac70 {
class Obj_FUN_1426c7c50
{
public:
    Obj_FUN_1426c7c50(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22670];
};

extern void* (*impl_Memory_s_allocator)(size_t);

Obj_FUN_1426c7c50* impl_Memory_New_5(void* a1, void* const& a2, void* const& a3, const uint32_t& a4, void* a5)
{
    return new (impl_Memory_s_allocator(sizeof(Obj_FUN_1426c7c50))) Obj_FUN_1426c7c50(a1, a2, a3, a4, a5);
}
}   // namespace f4m_14266ac70

// @f4 0x14266acf0
// ??$StaticCast@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAcc
namespace f4m_14266ad00 {
namespace bnet {

class BaseTarget_14266ad00 {};
class DerivedSource_14266ad00 : public BaseTarget_14266ad00 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266ad00> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_14266ad00>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266ad00*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266ad00> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266ad00>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266ad00>(static_cast<bnet::BaseTarget_14266ad00*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266ad00

// @f4 0x14266ad20
// ??$StaticCast@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAcc
namespace f4m_14266ad30 {
struct Request14266ad30;
// The completion callback.
void impl_Memory_Deleter_3(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request14266ad30* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266ad30 {
    Request14266ad30* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_3 as its callback.
Request14266ad30* Request14266ad30::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_3, context, 0);
    return this;
}
}   // namespace f4m_14266ad30

// @f4 0x14266ad50
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationF
namespace f4m_14266ad60 {
namespace bnet {

class BaseTarget_14266ad60 {};
class DerivedSource_14266ad60 : public BaseTarget_14266ad60 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266ad60> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::DerivedSource_14266ad60>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266ad60*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266ad60> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266ad60>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266ad60>(static_cast<bnet::BaseTarget_14266ad60*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266ad60

// @f4 0x14266ad80
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationF
namespace f4m_14266ad90 {
extern const char impl_Memory_Deleter_4[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, impl_Memory_Deleter_4, key, 0);
    return self;
}
}   // namespace f4m_14266ad90

// @f4 0x14266afb0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14266afc0 {
extern const void* const DAT_14305ec90[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266afc0(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305ec90;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266afc0

// @f4 0x14266b010
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@QEAA@AEAVGameAccountUserCredentialsAuthenticationFlow@1@P821@EA
namespace f4m_14266b020 {
struct AuthenticationFlow;

struct CallbackHeader
{
    const void* vtable;
    int64_t requestId;
    bool cancelled;
};

struct ResponseState
{
    uint8_t storage[0xa28];
};

template <size_t Capacity>
struct InlineText
{
    uint64_t length;
    char text[Capacity];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct ResponseMetadata
{
    uint64_t completionTime;
    int64_t responseId;
    uint64_t responseFlags;

    void Reset()
    {
        memset(&completionTime, 0, sizeof(completionTime));
        responseId = -1;
    }
};

struct CallbackMethod
{
    void* function;
    intptr_t thisAdjustment;
};

struct AuthenticationCallback
{
    CallbackHeader header;
    ResponseState response;
    ResponseMetadata metadata;
    InlineText<0x208> responseText;
    InlineText<0x200> diagnosticText;
    AuthenticationFlow* receiver;
    CallbackMethod method;
};

extern const void* DAT_14304e2d8[];
extern const void* DAT_14305ec90[];
void bnet_SessionAuthResult_ctor(ResponseState* response);

AuthenticationCallback* bnet_CallbackBind_ctor_2(AuthenticationCallback* callback, AuthenticationFlow* receiver,
                                      const CallbackMethod& method)
{
    callback->header.requestId = -1;
    callback->header.cancelled = false;
    callback->header.vtable = DAT_14304e2d8;
    bnet_SessionAuthResult_ctor(&callback->response);

    callback->metadata.Reset();
    callback->responseText.Clear();
    callback->diagnosticText.Clear();

    callback->receiver = receiver;
    callback->header.vtable = DAT_14305ec90;
    callback->method = method;
    return callback;
}
}   // namespace f4m_14266b020

// @f4 0x14266b0b0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_14266b0c0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305ec90[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266b0c0_Sub1 {
    uint64_t m00;
    _14266b0c0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266b0c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266b0c0_Sub2() : m00(0), m08(0) {}
};

struct _14266b0c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266b0c0_Base(const _14266b0c0_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266b0c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266b0c0_CallbackWrapper : public _14266b0c0_Base {
    uint64_t a40;
    _14266b0c0_Sub1 s1;
    uint8_t padA50[8];
    _14266b0c0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266b0c0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266b0c0_Tail tail;

    _14266b0c0_CallbackWrapper(const _14266b0c0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266b0c0_CallbackWrapper::_14266b0c0_CallbackWrapper(const _14266b0c0_CallbackWrapper& o)
    : _14266b0c0_Base(o)
    , a40(0)
{
    vtbl = DAT_14305ec90;
    tail = o.tail;
}
}   // namespace f4m_14266b0c0

// @f4 0x14266b4d0
// ??1?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_14266b4e0 {
struct CallbackBase_14266b4e0 {
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    virtual ~CallbackBase_14266b4e0() {}
};

struct Callback_14266b4e0 : public CallbackBase_14266b4e0 {
    virtual ~Callback_14266b4e0();
};

// src: PDB 1.10.155
Callback_14266b4e0::~Callback_14266b4e0() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14266b4e0

// @f4 0x14266b520
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_14266b530 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_14266b530

// @f4 0x14266b560
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14266b570 {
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
}   // namespace f4m_14266b570

// @f4 0x14266b5a0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14266b5b0 {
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
}   // namespace f4m_14266b5b0

// @f4 0x14266b600
// ??_G?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14266b610 {
// src: placeholder name FUN_14266b600 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x14266b610)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_14305b578;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_14266b600(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14305b578;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266b610

// @f4 0x14266b670
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14266b680 {
// src: placeholder name FUN_14266b670 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_14266b670(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266b680

// @f4 0x14266b6d0
// ??_GGameAccountUserCredentialsAuthenticationFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14266b6e0 {
void bnet_AuthenticationFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266b6d0(void* apArg1, int apArg2)
{
    bnet_AuthenticationFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266b6e0

// @f4 0x14266b700
// ?Call@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_14266b710 {
// src: PDB 1.10.155

struct UniquePtr_14266b710 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_14266b710() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_14266b710& other)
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
    ~UniquePtr_14266b710() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14266b710 {
    uint8_t data[0x428];
};

struct BaseA_14266b710 { int a; };
struct BaseB_14266b710 { int b; };
struct TargetObj_14266b710 : BaseA_14266b710, BaseB_14266b710 {};

struct CallbackBind_14266b710 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14266b710 up;
    void* arg2;
    Arg3_14266b710 arg3;
    TargetObj_14266b710* obj;
    void (TargetObj_14266b710::*fn)(void*, UniquePtr_14266b710&, void*, const Arg3_14266b710&);

    void Call();
};

void CallbackBind_14266b710::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14266b710 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14266b710

// @f4 0x14266b790
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_14266b7a0 {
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
}   // namespace f4m_14266b7a0

// @f4 0x14266b7f0
// ?Clone@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@V?$UniquePt
namespace f4m_14266b800 {
class CallbackBind_14266b800;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266b800Ptr
{
public:
    ~CallbackBind_14266b800Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b800* m_ptr;
    void (*m_deleter)(CallbackBind_14266b800*);
};

CallbackBind_14266b800Ptr bnet_CallbackFactory_Create(const CallbackBind_14266b800& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(CallbackBind_14266b800Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266b800.
class CallbackBind_14266b800
{
public:
    virtual bnet_UniquePtr_dtor_3 Clone() const;
};

// src: PDB 1.10.155 0x14266b800
bnet_UniquePtr_dtor_3 CallbackBind_14266b800::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14266b800

// @f4 0x14266b850
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHt
namespace f4m_14266b860 {
class CallbackBind_14266b860;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266b860Ptr
{
public:
    ~CallbackBind_14266b860Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b860* m_ptr;
    void (*m_deleter)(CallbackBind_14266b860*);
};

CallbackBind_14266b860Ptr bnet_CallbackFactory_Create_3(const CallbackBind_14266b860& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackBind_14266b860Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266b860.
class CallbackBind_14266b860
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x14266b860
bnet_UniquePtr_dtor_4 CallbackBind_14266b860::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_14266b860

// @f4 0x14266b8b0
// ?MakePtr@?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@V?$Unique
namespace f4m_14266b8c0 {
class CallbackBind_14266b8c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266b8c0Ptr
{
public:
    ~CallbackBind_14266b8c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b8c0* m_ptr;
    void (*m_deleter)(CallbackBind_14266b8c0*);
};

CallbackBind_14266b8c0Ptr bnet_CallbackFactory_Create_2(CallbackBind_14266b8c0& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(CallbackBind_14266b8c0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266b8c0.
class CallbackBind_14266b8c0
{
public:
    virtual bnet_UniquePtr_dtor_3 MakePtr();
};

// src: PDB 1.10.155 0x14266b8c0
bnet_UniquePtr_dtor_3 CallbackBind_14266b8c0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14266b8c0

// @f4 0x14266b910
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@V
namespace f4m_14266b920 {
class CallbackBind_14266b920;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266b920Ptr
{
public:
    ~CallbackBind_14266b920Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b920* m_ptr;
    void (*m_deleter)(CallbackBind_14266b920*);
};

CallbackBind_14266b920Ptr bnet_CallbackFactory_Create_4(CallbackBind_14266b920& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackBind_14266b920Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266b920.
class CallbackBind_14266b920
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x14266b920
bnet_UniquePtr_dtor_4 CallbackBind_14266b920::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_14266b920

// @f4 0x14266b970
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14266b980 {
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
}   // namespace f4m_14266b980

// @f4 0x14266b9b0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountUserCredentialsAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14266b9c0 {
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
}   // namespace f4m_14266b9c0
