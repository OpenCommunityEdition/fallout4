#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x14266ba20
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?
namespace f4m_14266ba30 {
// The destroy hook stored into the wrapper. src: shared symbol map
void impl_Memory_Deleter();

typedef volatile uint32_t published_word;

struct HookedObject {
    void* context;
    void* destroy;
};

// Builds a hooked-object wrapper: the caller's context plus the destroy hook, returned in rax.
// src: name paired with the shared DestroyHookedObject symbol at 0x14266bd40 (HookedObject builder).
HookedObject* CreateHookedObject(HookedObject* self, void* arg) {
    uint32_t scratch[4];
    // Publish the initial zero word before the wrapper is filled in.
    ((published_word*)scratch)[0] = 0;
    self->context = arg;
    self->destroy = (void*)&impl_Memory_Deleter;
    return self;
}
}   // namespace f4m_14266ba30

// @f4 0x14266ba50
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?
namespace f4m_14266ba60 {
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class GameAccountExternalAuthenticationFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, GameAccountExternalAuthenticationFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_14266ba60
{
    ~CallbackHandle_14266ba60();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_14266ba60 impl_UniquePtrFactory_Create(bnet::HttpResponseCallback* callback);

// Copies a bound GameAccountExternalAuthenticationFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_14266ba60 bnet_CallbackFactory_Create(const bnet::ChunkedUploadCallback& callback)
{
    return impl_UniquePtrFactory_Create(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_14266ba60

// @f4 0x14266bb10
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Ca
namespace f4m_14266bb20 {
struct HttpResponseCallback;
struct CallbackHandle;
struct CallbackStorage;
struct CallbackContext;

HttpResponseCallback* impl_Memory_New(const HttpResponseCallback* callback,
                                    const HttpResponseCallback* source,
                                    CallbackStorage* storage, CallbackContext* context,
                                    uint32_t flags);
CallbackHandle* impl_UniquePtrFactory_Create(CallbackHandle* handle, HttpResponseCallback* callback);

CallbackHandle* bnet_CallbackFactory_Create_2(CallbackHandle* handle, const HttpResponseCallback* source,
                              CallbackStorage* storage, CallbackContext* context)
{
    HttpResponseCallback* callback = impl_Memory_New(source, source, storage, context, 0);
    impl_UniquePtrFactory_Create(handle, callback);
    return handle;
}
}   // namespace f4m_14266bb20

// @f4 0x14266bb40
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind
namespace f4m_14266bb50 {
class HookedObject
{
public:
    virtual void* Destroy(unsigned int flags) = 0;
};

void DestroyHookedObject(HookedObject* object);

typedef std::unique_ptr<HookedObject, void (*)(HookedObject*)> HookedObjectPtr;

// src: reasoned name (pointer wrapped with its delete function DestroyHookedObject)
HookedObjectPtr MakeHookedObjectUniquePtr_14266bb50(HookedObject* object)
{
    return HookedObjectPtr(object, DestroyHookedObject);
}
}   // namespace f4m_14266bb50

// @f4 0x14266bb70
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind
namespace f4m_14266bb80 {
// src: Reasoned allocator interface forwarding the caller's allocation context.
extern void* (*impl_Memory_s_allocator)(size_t size, const void* source, void* allocationContext, void* allocationTag, unsigned flags);
extern void* bnet_CallbackBind_ctor(void* storage, const void* source);
extern void impl_UniquePtrFactory_Create_2(void* destination, void* value);

// src: Reasoned allocation and initialization of a wrapper.
void* bnet_CallbackFactory_Create_3(void* destination, const void* source, void* allocationContext, void* allocationTag)
{
    void* value = 0;
    void* storage = impl_Memory_s_allocator(0xE88, source, allocationContext, allocationTag, 0);
    if (storage)
        value = bnet_CallbackBind_ctor(storage, source);
    impl_UniquePtrFactory_Create_2(destination, value);
    return destination;
}
}   // namespace f4m_14266bb80

// @f4 0x14266bbd0
// ??$Create@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?
namespace f4m_14266bbe0 {
extern "C" {
    extern void* (*const impl_Memory_s_allocator)(size_t);
    void bnet_Callback_ctor(void* self, void const* src) throw(...);
    char DAT_14305efc8[];
}

class HookedObject {};
namespace std {
template <class T, class D> class unique_ptr {
    T* m_p; D m_d;
public:
    unique_ptr() : m_p(0), m_d(0) {}
    unique_ptr(unique_ptr const& o) : m_p(o.m_p), m_d(o.m_d) {}
    ~unique_ptr() { if (m_p) m_d(m_p); }
    unique_ptr& operator=(unique_ptr const& o) { m_p=o.m_p; m_d=o.m_d; return *this; }
};
}
typedef std::unique_ptr<HookedObject, void(__cdecl*)(HookedObject*)> UniqueObjPtr;
UniqueObjPtr MakeHookedObjectUniquePtr_14266bb50(HookedObject* p) throw(...);

namespace bnet {
struct CB {
    char m_pad[0xe70];
    void* f_e70; void* f_e78; void* f_e80;
    CB(CB const& src) throw(...)
    {
        bnet_Callback_ctor(this, &src);
        *(void**)this = DAT_14305efc8;
        f_e70 = src.f_e70; f_e78 = src.f_e78; f_e80 = src.f_e80;
    }
};
}

UniqueObjPtr bnet_CallbackFactory_Create_4(bnet::CB const& src)
{
    bnet::CB* obj = new (impl_Memory_s_allocator(0xe88)) bnet::CB(src);
    return MakeHookedObjectUniquePtr_14266bb50((HookedObject*)obj);
}
}   // namespace f4m_14266bbe0

// @f4 0x14266bca0
// ??$Delete@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bne
namespace f4m_14266bcb0 {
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
}   // namespace f4m_14266bcb0

// @f4 0x14266bcd0
// ??$Delete@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSession
namespace f4m_14266bce0 {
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
}   // namespace f4m_14266bce0

// @f4 0x14266bd00
// ??$Deleter@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bn
namespace f4m_14266bd10 {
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
}   // namespace f4m_14266bd10

// @f4 0x14266bd30
// ??$Deleter@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@VSessio
namespace f4m_14266bd40 {
class HookedObject
{
public:
    virtual void* Destroy(unsigned int flags);
};

extern void (*DAT_1465a34c0)(void* memory);

// src: reasoned name (runs the object's destructor, then frees it through the installed free hook)
void DestroyHookedObject(HookedObject* object)
{
    if (object) {
        object->Destroy(0);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266bd40

// @f4 0x14266bd60
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@
namespace f4m_14266bd70 {
// src: RTTI (bnet::CallbackBind over bnet::Callback<void, HttpResponseInfo>, bound to GameAccountExternalAuthenticationFlow)
// Builds a callback bind: the member-function pointer is copied in, the flow reference is kept for the call.

extern void* DAT_14305f000;

struct MemberFuncPtr {
    uint64_t address;
    uint64_t adjustment;
};

struct FixedBufferA {
    uint64_t length;
    char data[0x208];

    FixedBufferA() : length(0) {
        data[0] = 0;
    }
};

struct FixedBufferB {
    uint64_t length;
    char data[0x200];

    FixedBufferB() : length(0) {
        data[0] = 0;
    }
};

struct HttpResponseInfo {
    int64_t field20;
    uint64_t field28;
    FixedBufferA bufferA;
    FixedBufferB bufferB;

    HttpResponseInfo()
        : field20(-1)
    {
    }
};

struct CallbackBase {
    void* vtable;
    int64_t field08;
    uint8_t field10;
    uint64_t field18;
    HttpResponseInfo response;

    CallbackBase()
        : field08(-1),
          field10(0),
          field18(0)
    {
    }
};

struct CallbackBind : public CallbackBase {
    void* flow;
    MemberFuncPtr method;

    CallbackBind(void* inFlow, MemberFuncPtr inMethod)
        : flow(inFlow),
          method(inMethod)
    {
        vtable = &DAT_14305f000;
    }

    ~CallbackBind();
};

CallbackBind bnet_MakeCallback(void* flow, MemberFuncPtr method)
{
    return CallbackBind(flow, method);
}
}   // namespace f4m_14266bd70

// @f4 0x14266bdc0
// ??$MakeCallback@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@YA?AV?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseIn
namespace f4m_14266bdd0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305efc8[];
    void bnet_SessionAuthResult_ctor(void*);
}

struct MemFnPtr_14266bdd0 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266bdd0 {
    uint8_t buf[0xA28];
    InnerObj_14266bdd0() { bnet_SessionAuthResult_ctor(this); }
    ~InnerObj_14266bdd0();
};

struct SubA_14266bdd0 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266bdd0() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266bdd0 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266bdd0() : ptr(0), flag(0) {}
};

struct CallbackBase_14266bdd0 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266bdd0 inner;
    SubA_14266bdd0 subA;
    SubBuf_14266bdd0 subB;
    SubBuf_14266bdd0 subC;

    CallbackBase_14266bdd0()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266bdd0();
};

struct CallbackBind_14266bdd0 : CallbackBase_14266bdd0 {
    void* target;
    MemFnPtr_14266bdd0 fn;

    CallbackBind_14266bdd0(void* t, MemFnPtr_14266bdd0 f) : CallbackBase_14266bdd0(), target(t), fn(f) {
        vftable = DAT_14305efc8;
    }
};

CallbackBind_14266bdd0 bnet_MakeCallback_2(void* target, MemFnPtr_14266bdd0 fn) {
    return CallbackBind_14266bdd0(target, fn);
}
}   // namespace f4m_14266bdd0

// @f4 0x14266be70
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@
namespace f4m_14266be80 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class GameAccountExternalAuthenticationFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::GameAccountExternalAuthenticationFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* impl_Memory_New_2(const BoundCallback* callback)
{
    return new (impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_14266be80

// @f4 0x14266bf10
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bne
namespace f4m_14266bf20 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_14305f000[];
}

struct _14266bf20_Sub1 {
    uint64_t m00;
    _14266bf20_Sub1() : m00((uint64_t)-1) {}
};

struct _14266bf20_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266bf20_Sub2() : m00(0), m08(0) {}
};

struct _14266bf20_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14266bf20_Sub1 s1;
    uint8_t pad28[8];
    _14266bf20_Sub2 s2;
    uint8_t pad40[0x200];
    _14266bf20_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _14266bf20_Base(_14266bf20_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14266bf20_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266bf20_CallbackBind : public _14266bf20_Base {
    _14266bf20_Tail tail;

    _14266bf20_CallbackBind(_14266bf20_CallbackBind& o)
        : _14266bf20_Base(o)
    {
        vtbl = DAT_14305f000;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266bf20_CallbackBind* Clone_14266bf20();
};

_14266bf20_CallbackBind* _14266bf20_CallbackBind::Clone_14266bf20() {
    return new _14266bf20_CallbackBind(*this);
}
}   // namespace f4m_14266bf20

// @f4 0x14266bfc0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSess
namespace f4m_14266bfd0 {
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
}   // namespace f4m_14266bfd0

// @f4 0x14266bff0
// ??$New@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@VSession
namespace f4m_14266c000 {
// src: PDB 1.10.155

extern "C" void* (*impl_Memory_s_allocator)(size_t);

struct BaseCb_14266c000;
void bnet_Callback_ctor(BaseCb_14266c000* self, const BaseCb_14266c000* other);

struct __declspec(novtable) BaseCb_14266c000 {
    virtual ~BaseCb_14266c000();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266c000(const BaseCb_14266c000& o) {
        bnet_Callback_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266c000 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266c000(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalAuthenticationFlow> BindT_14266c000;

BindT_14266c000* New_14266c000(const BindT_14266c000& src)
{
    void* mem = impl_Memory_s_allocator(sizeof(BindT_14266c000));
    return new (mem) BindT_14266c000(src);
}
}   // namespace f4m_14266c000

// @f4 0x14266c080
// ??$New@VGameAccountExternalAuthRequest@bnet@@AEBVGlobalInfo@2@AEBUExternalAuthInfo@2@PEBDAEAW4Platform@2@W4Language@2@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VG
namespace f4m_14266c090 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);
namespace bnet_GameAccountExternalAuthRequest_ctor {
struct Stack { unsigned int value; unsigned char flag; };
struct Obj { Obj(void* b, void* c, void* d, unsigned int e, bnet_GameAccountExternalAuthRequest_ctor::Stack* s, void* g); };
}
// impl_Memory_New_4: allocate a 0x22670-byte object and construct it in place. src: reasoned
void* impl_Memory_New_4(void* a1, void* a2, void** a3, unsigned int* a4, unsigned int* a5, void* a6)
{
    bnet_GameAccountExternalAuthRequest_ctor::Stack s;
    return new (impl_Memory_s_allocator(0x22670)) bnet_GameAccountExternalAuthRequest_ctor::Obj(
        a1, a2, *a3, *a4, (s.flag = 1, s.value = *a5, &s), a6);
}
}   // namespace f4m_14266c090

// @f4 0x14266c130
// ??$New@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@PEBDAEBVGlobalInfo@4@W4Platform@4@AEAUSteamExternalAuthInfo@4@PEBDV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet
namespace f4m_14266c140 {
class UpdateFirstPartyEntitlementRequest {
public:
    UpdateFirstPartyEntitlementRequest(void *, void *, unsigned int, void *, void *, void *);
};
extern void* (*impl_Memory_s_allocator)(size_t);

// src: reasoned from the allocation and UpdateFirstPartyEntitlementRequest constructor
UpdateFirstPartyEntitlementRequest* CreateUpdateFirstPartyEntitlementRequest(void * const& first, void * second, unsigned int const& third, void * fourth, void * const& fifth, void * sixth) {
    void* storage = impl_Memory_s_allocator(140904);
    return new (storage) UpdateFirstPartyEntitlementRequest(first, second, third, fourth, fifth, sixth);
}
}   // namespace f4m_14266c140

// @f4 0x14266c1d0
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@2@@?$U
namespace f4m_14266c1e0 {
// src: PDB 1.10.155
namespace bnet_std {
    struct void_t;
}

namespace bnet {
    class HttpResponseInfo;
    class GameAccountExternalAuthenticationFlow;
    template <class Result, class Arg> class Callback {};
    template <class Base, class Owner> class CallbackBind : public Base {};

    typedef Callback<bnet_std::void_t, HttpResponseInfo> ResponseCallback;
    typedef CallbackBind<ResponseCallback, GameAccountExternalAuthenticationFlow> BoundCallback;

    // src: reasoned from the returned UniquePtr<ResponseCallback>.
    // Its only out-of-line member is the destructor, which supplies the placeholder name.
    class ResponseCallbackPtr_FUN_142590ef0 {
    public:
        typedef void (*Deleter)(ResponseCallback*);

        ResponseCallbackPtr_FUN_142590ef0(ResponseCallback* callback, Deleter destroy)
            : ptr(callback), deleter(destroy) {}

        ResponseCallbackPtr_FUN_142590ef0(ResponseCallbackPtr_FUN_142590ef0&& other)
            : ptr(other.ptr), deleter(other.deleter) {
            other.ptr = nullptr;
        }

        ~ResponseCallbackPtr_FUN_142590ef0();

    private:
        ResponseCallback* ptr;
        Deleter deleter;
    };

    typedef ResponseCallbackPtr_FUN_142590ef0 ResponseCallbackPtr;

    template <class T>
    class UniquePtr {
    public:
        UniquePtr(UniquePtr&& other) : ptr(other.Release()), deleter(other.deleter) {}

        ~UniquePtr() {
            if (ptr)
                deleter(ptr);
        }

        T* Release() {
            T* result = ptr;
            ptr = nullptr;
            return result;
        }

    protected:
        static ResponseCallbackPtr StaticCast(UniquePtr&& source, ResponseCallbackPtr::Deleter deleter);

    private:
        T* ptr;
        void (*deleter)(T*);
    };

    // src: PDB 1.10.155
    template <>
    ResponseCallbackPtr UniquePtr<BoundCallback>::StaticCast(UniquePtr&& source,
                                                            ResponseCallbackPtr::Deleter deleter) {
        UniquePtr owner(static_cast<UniquePtr&&>(source));
        return ResponseCallbackPtr(static_cast<ResponseCallback*>(owner.Release()), deleter);
    }
}
}   // namespace f4m_14266c1e0

// @f4 0x14266c200
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@2@@Uni
namespace f4m_14266c210 {
struct Request14266c210;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request14266c210* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266c210 {
    Request14266c210* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request14266c210* Request14266c210::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_14266c210

// @f4 0x14266c230
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@
namespace f4m_14266c240 {
namespace bnet {

class BaseTarget_14266c240 {};
class DerivedSource_14266c240 : public BaseTarget_14266c240 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266c240> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::DerivedSource_14266c240>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266c240*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266c240> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266c240>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266c240>(static_cast<bnet::BaseTarget_14266c240*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266c240

// @f4 0x14266c260
// ??$StaticCast@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@
namespace f4m_14266c270 {
// impl_UniquePtrFactory_StaticCast_2: initialises the object through the general initialiser, supplying the default
// handler impl_Memory_Deleter_3 and a zero option. Returns the object.

typedef void (*DefaultHandler)();

void impl_Memory_Deleter_3();

struct HandlerObject
{
    HandlerObject* impl_UniquePtrFactory_StaticCast_2(void* a_source, void* a_unused, void* a_context);
    void bnet_UniquePtr_StaticCast_2(void* a_source, DefaultHandler a_handler, void* a_context, int a_option);
};

HandlerObject* HandlerObject::impl_UniquePtrFactory_StaticCast_2(void* a_source, void* a_unused, void* a_context)
{
    bnet_UniquePtr_StaticCast_2(a_source, impl_Memory_Deleter_3, a_context, 0);
    return this;
}
}   // namespace f4m_14266c270

// @f4 0x14266c470
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_14266c480 {
extern const void* const DAT_14305efc8[];
extern uint8_t* bnet_Callback_ctor(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266c480(uint8_t* dest, const uint8_t* source) {
    bnet_Callback_ctor(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305efc8;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266c480

// @f4 0x14266c4d0
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@QEAA@AEAVGameAccountExternalAuthenticationFlow@1@P821@EAAX_K$$QEAVSess
namespace f4m_14266c4e0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305efc8[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266c4e0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14266c4e0_Sub1 {
    uint64_t m00;
    _14266c4e0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266c4e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266c4e0_Sub2() : m00(0), m08(0) {}
};

struct _14266c4e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266c4e0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266c4e0_CallbackBind : public _14266c4e0_Base {
    uint64_t a40;
    _14266c4e0_Sub1 s1;
    uint8_t padA50[8];
    _14266c4e0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266c4e0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14266c4e0_Pair fn;

    _14266c4e0_CallbackBind(void* tgt, const _14266c4e0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14266c4e0_CallbackBind::_14266c4e0_CallbackBind(void* tgt, const _14266c4e0_Pair* method)
    : _14266c4e0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305efc8;
    fn = *method;
}
}   // namespace f4m_14266c4e0

// @f4 0x14266c570
// ??0?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@QEAA@AEBV01@@Z
namespace f4m_14266c580 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305efc8[];
    void __fastcall bnet_SessionAuthResult_ctor(void* p);
}

struct _14266c580_Sub1 {
    uint64_t m00;
    _14266c580_Sub1() : m00((uint64_t)-1) {}
};

struct _14266c580_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266c580_Sub2() : m00(0), m08(0) {}
};

struct _14266c580_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266c580_Base(const _14266c580_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        bnet_SessionAuthResult_ctor(inner18);
    }
};

struct _14266c580_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266c580_CallbackWrapper : public _14266c580_Base {
    uint64_t a40;
    _14266c580_Sub1 s1;
    uint8_t padA50[8];
    _14266c580_Sub2 s2;
    uint8_t padA68[0x200];
    _14266c580_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266c580_Tail tail;

    _14266c580_CallbackWrapper(const _14266c580_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266c580_CallbackWrapper::_14266c580_CallbackWrapper(const _14266c580_CallbackWrapper& o)
    : _14266c580_Base(o)
    , a40(0)
{
    vtbl = DAT_14305efc8;
    tail = o.tail;
}
}   // namespace f4m_14266c580

// @f4 0x14266c880
// ??1?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_14266c890 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackBind_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14266c890

// @f4 0x14266c890
// ??1?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEAA@XZ
namespace f4m_14266c8a0 {
struct Base { virtual ~Base() {} };
struct Member { ~Member(); };
struct Obj : Base { unsigned __int64 m_f00; unsigned __int64 m_f08; Member m_f10; unsigned __int64 m_f18; ~Obj() {} };
void bnet_CallbackBind_dtor_2(Obj* self) { self->Obj::~Obj(); }
}   // namespace f4m_14266c8a0

// @f4 0x14266c8d0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14266c8e0 {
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
}   // namespace f4m_14266c8e0

// @f4 0x14266c910
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_14266c920 {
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
}   // namespace f4m_14266c920

// @f4 0x14266c950
// ??1GameAccountExternalAuthenticationFlow@bnet@@UEAA@XZ
namespace f4m_14266c960 {
// Destructor of a bnet object with a bnet::ExternalAuthInfo member at 0x180; the base part is destroyed by bnet_AuthenticationFlow_dtor.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct Buffer_14266c960
{
    void* first;
    void* last;
    void* end;
    ~Buffer_14266c960()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

namespace bnet {
class ExternalAuthInfo
{
public:
    virtual ~ExternalAuthInfo() {}
    void* unk08;
    Buffer_14266c960 data; // 0x10
};
}

struct Base_14266c960
{
    ~Base_14266c960() { bnet_AuthenticationFlow_dtor(this); }
    static void bnet_AuthenticationFlow_dtor(Base_14266c960* self); // base destructor body
    char pad[0x180];
};

struct Object_14266c960 : Base_14266c960
{
    bnet::ExternalAuthInfo authInfo; // 0x180
};

void bnet_GameAccountExternalAuthenticationFlow_dtor(Object_14266c960* p)
{
    p->~Object_14266c960();
}
}   // namespace f4m_14266c960

// @f4 0x14266c9c0
// ??_G?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14266c9d0 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetGameAccountExternalAuthenticationFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetGameAccountExternalAuthenticationFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14266c9d0

// @f4 0x14266c9f0
// ??_G?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_14266ca00 {
// src: placeholder name FUN_14266c9f0 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_14266c9f0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266ca00

// @f4 0x14266ca50
// ??_GGameAccountExternalAuthenticationFlow@bnet@@UEAAPEAXI@Z
namespace f4m_14266ca60 {
extern void (*DAT_1465a34c0)(void*);
void operator delete(void* p) throw();

namespace bnet {

class ExternalAuthInfo
{
public:
    virtual ~ExternalAuthInfo()
    {
        if (m_handle)
        {
            DAT_1465a34c0(m_handle);
            m_handle = 0;
            m_size = 0;
            m_capacity = 0;
        }
    }

    void* m_unused;         // 0x08
    void* m_handle;         // 0x10
    void* m_size;           // 0x18
    void* m_capacity;       // 0x20
};

class Base_FUN_1426befa0
{
public:
    virtual ~Base_FUN_1426befa0() throw();

    char pad08[0x180 - 0x8];
};

class ExternalAuthenticationFlow : public Base_FUN_1426befa0
{
public:
    void* FUN_14266ca50(uint32_t flags);

    ExternalAuthInfo m_info;        // 0x180
};

void* ExternalAuthenticationFlow::FUN_14266ca50(uint32_t flags)
{
    this->ExternalAuthenticationFlow::~ExternalAuthenticationFlow();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
}   // namespace f4m_14266ca60

// @f4 0x14266cad0
// ?Call@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_14266cae0 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void bnet_CallbackBind_Call(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_14266cae0

// @f4 0x14266cb10
// ?Call@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEAAXXZ
namespace f4m_14266cb20 {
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
void bnet_CallbackBind_Call_2(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        bnet_Callback_DefaultData(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_14266cb20

// @f4 0x14266cb70
// ?Clone@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bn
namespace f4m_14266cb80 {
class CallbackBind_14266cb80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266cb80Ptr
{
public:
    ~CallbackBind_14266cb80Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cb80* m_ptr;
    void (*m_deleter)(CallbackBind_14266cb80*);
};

CallbackBind_14266cb80Ptr bnet_CallbackFactory_Create(const CallbackBind_14266cb80& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(CallbackBind_14266cb80Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266cb80.
class CallbackBind_14266cb80
{
public:
    virtual bnet_UniquePtr_dtor_3 Clone() const;
};

// src: PDB 1.10.155 0x14266cb80
bnet_UniquePtr_dtor_3 CallbackBind_14266cb80::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_14266cb80

// @f4 0x14266cbd0
// ?Clone@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpRespo
namespace f4m_14266cbe0 {
class CallbackBind_14266cbe0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266cbe0Ptr
{
public:
    ~CallbackBind_14266cbe0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cbe0* m_ptr;
    void (*m_deleter)(CallbackBind_14266cbe0*);
};

CallbackBind_14266cbe0Ptr bnet_CallbackFactory_Create_3(const CallbackBind_14266cbe0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackBind_14266cbe0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266cbe0.
class CallbackBind_14266cbe0
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x14266cbe0
bnet_UniquePtr_dtor_4 CallbackBind_14266cbe0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_14266cbe0

// @f4 0x14266cc30
// ?MakePtr@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@
namespace f4m_14266cc40 {
class CallbackBind_14266cc40;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266cc40Ptr
{
public:
    ~CallbackBind_14266cc40Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cc40* m_ptr;
    void (*m_deleter)(CallbackBind_14266cc40*);
};

CallbackBind_14266cc40Ptr bnet_CallbackFactory_Create_2(CallbackBind_14266cc40& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(CallbackBind_14266cc40Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266cc40.
class CallbackBind_14266cc40
{
public:
    virtual bnet_UniquePtr_dtor_3 MakePtr();
};

// src: PDB 1.10.155 0x14266cc40
bnet_UniquePtr_dtor_3 CallbackBind_14266cc40::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_14266cc40

// @f4 0x14266cc90
// ?MakePtr@?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@VSessionAuthResult@bnet@@VHttpRes
namespace f4m_14266cca0 {
class CallbackBind_14266cca0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266cca0Ptr
{
public:
    ~CallbackBind_14266cca0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266cca0* m_ptr;
    void (*m_deleter)(CallbackBind_14266cca0*);
};

CallbackBind_14266cca0Ptr bnet_CallbackFactory_Create_4(CallbackBind_14266cca0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackBind_14266cca0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266cca0.
class CallbackBind_14266cca0
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x14266cca0
bnet_UniquePtr_dtor_4 CallbackBind_14266cca0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_14266cca0

// @f4 0x14266cf00
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14266cf10 {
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
}   // namespace f4m_14266cf10

// @f4 0x14266cf40
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@VGameAccountExternalAuthenticationFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_14266cf50 {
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
}   // namespace f4m_14266cf50
