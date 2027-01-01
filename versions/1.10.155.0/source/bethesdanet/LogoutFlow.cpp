#include "f4_common.h"
#include <new>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <cstdint>

// @f4 0x142614410
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_142614420 {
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
}   // namespace f4m_142614420

// @f4 0x142614440
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_142614450 {
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_143051128[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(DAT_14303b2f8), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*impl_Memory_s_allocator)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = DAT_143051128;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return impl_Memory_s_allocator(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void impl_UniquePtrFactory_Create(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* bnet_CallbackFactory_Create(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    impl_UniquePtrFactory_Create(handler, callback);
    return handler;
}
}   // namespace f4m_142614450

// @f4 0x1426144f0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_142614500 {
namespace bnet_std {
struct void_t {};
}

namespace bnet {
class HttpResponseInfo {};

struct FixedBuffer512 {
    FixedBuffer512() : length(0) {
        buf[0] = 0;
    }
    uint64_t length;
    char buf[0x200];
};

struct CallbackHeader {
    CallbackHeader(const CallbackHeader& other)
        : f08(other.f08), f10(other.f10), f18(other.f18) {}

    uint64_t f08;
    uint8_t f10;
    uint8_t pad11[7];
    uint64_t f18;
};

struct InitMinusOne {
    InitMinusOne() : value(-1) {}
    int64_t value;
};

template <class T, class U>
class Callback {
public:
    virtual ~Callback() {}

    CallbackHeader header;
    InitMinusOne f20;
    uint64_t pad28;
    FixedBuffer512 f30;
    uint64_t pad238;
    FixedBuffer512 f240;

    Callback(const Callback& other)
        : header(other.header) {}
};
}

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void* DAT_143051128[];
void impl_UniquePtrFactory_Create(void* outHandle, void* cb);
}

struct HttpResponseCallback : public bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> {
    uint64_t f448;

    HttpResponseCallback(const HttpResponseCallback& other)
        : bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>(other) {
        *reinterpret_cast<void***>(this) = DAT_143051128;
        f448 = other.f448;
    }

    static void* operator new(size_t size) {
        return impl_Memory_s_allocator(size);
    }
};

struct CallbackHandle {
    ~CallbackHandle();
    uint64_t ptr;
    uint64_t ctrl;
};

// src: placeholder name
CallbackHandle bnet_CallbackFactory_Create_2(const HttpResponseCallback* src) {
    HttpResponseCallback* copy = new HttpResponseCallback(*src);
    CallbackHandle out;
    impl_UniquePtrFactory_Create(&out, copy);
    return out;
}
}   // namespace f4m_142614500

// @f4 0x1426145b0
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1426145c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1426145c0 {
public:
    virtual void Slot0(int);
};

extern void (*DAT_1465a34c0)(Cls1426145c0*);

void impl_Memory_Delete(Cls1426145c0* p1)
{
    if (p1 == 0) {
        return;
    }
    p1->Slot0(0);
    DAT_1465a34c0(p1);
}
}   // namespace f4m_1426145c0

// @f4 0x1426145e0
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_1426145f0 {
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
}   // namespace f4m_1426145f0

// @f4 0x142614610
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@AEBV<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInf
namespace f4m_142614620 {
// Virtual table of the callback wrapper below (bnet::CallbackWrapper<...>::vftable).
extern "C" const void* DAT_143051128[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, ...>
// src: PDB 1.10.155
struct CallbackObject {
    const void* vtable;   // +0x000
    int64_t operationId;  // +0x008
    bool dataSet;         // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1ff];
    int64_t field448;     // +0x448
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback(CallbackObject* self, const int64_t* source) {
    VolLocal vl;
    self->operationId = -1;
    memset(&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_143051128;
    self->field448 = *source;
    return self;
}
}   // namespace f4m_142614620

// @f4 0x142614660
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_142614670 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_143051128[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(0) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_143051128;
        lambda = other.lambda;
    }

    CallbackWrapper* impl_Memory_New() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::impl_Memory_New() const
{
    return new (impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_142614670

// @f4 0x1426146e0
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1426146f0 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*impl_Memory_s_allocator)(size_t size);

// The lambda-bound callback's vtable.  src: RTTI bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, lambda>
extern void* DAT_143051128[];

namespace bnet_std {
// src: RTTI
struct void_t {};
}

namespace bnet {

// A string in a fixed buffer.  src: reasoned name
struct ResponseText {
    char unknown000[8];
    size_t length;
    char text[0x200];

    ResponseText() : length(0) { text[0] = 0; }
};

// What a web request answered.  src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : status(-1) {}

    int64_t status;
    ResponseText body;
    ResponseText headers;
};

// A pending web request's callback.  src: RTTI
template <class R, class I>
class Callback {
public:
    Callback(const Callback& other) : context(other.context), active(other.active), request(other.request) {}
    virtual ~Callback();

    uint64_t context;
    bool active;
    uint64_t request;
    I info;
};

}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> ResponseCallback;

// The callback bound to a lambda (the lambda's capture follows the callback).  src: RTTI bnet::CallbackWrapper
struct CallbackWrapper {
    ResponseCallback callback;
    void* lambda;

    CallbackWrapper(const CallbackWrapper& other) : callback(other.callback)
    {
        *(void***)this = DAT_143051128;
        lambda = other.lambda;
    }

    CallbackWrapper* impl_Memory_New_2() const;
};

// Makes a heap copy of the callback.
CallbackWrapper* CallbackWrapper::impl_Memory_New_2() const
{
    return new (impl_Memory_s_allocator(sizeof(CallbackWrapper))) CallbackWrapper(*this);
}
}   // namespace f4m_1426146f0

// @f4 0x142614770
// ??$New@VSessionLogoutRequest@bnet@@AEBVUser@2@AEBVGlobalInfo@2@W4Platform@2@PEBDV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce85953
namespace f4m_142614780 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_1426972a0 { public: _FUN_1426972a0(void*,void*,unsigned int,void*,void*); };
_FUN_1426972a0* impl_Memory_New_3(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_1426972a0(first,second,third,fourth,fifth);
}
}   // namespace f4m_142614780

// @f4 0x142614800
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@
namespace f4m_142614810 {
namespace bnet {

class BaseTarget_142614810 {};
class DerivedSource_142614810 : public BaseTarget_142614810 {};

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
bnet::UniquePtr<bnet::BaseTarget_142614810> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142614810>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142614810*))
{
    bnet::UniquePtr<bnet::DerivedSource_142614810> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142614810>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142614810>(static_cast<bnet::BaseTarget_142614810*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142614810

// @f4 0x142614830
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@
namespace f4m_142614840 {
extern const char impl_Memory_Deleter_2[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_2, key, 0);
    return self;
}
}   // namespace f4m_142614840

// @f4 0x142614a00
// ??0LogoutFlow@bnet@@QEAA@AEBVOnOperationCompleted@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_142614a10 {
// src: reasoned — bnet::LogoutFlow constructor.
extern "C" void bnet_Composite_ctor(void* p) throw(...);
extern "C" long _InterlockedExchange(volatile long* target, long value);
extern "C" char DAT_14304dbf8[];
extern "C" char DAT_14304dc48[];
extern "C" char DAT_1430510a8[];
extern "C" char DAT_1430510f8[];
extern "C" char DAT_143051108[];
typedef void (*Fn20)(void* self, void* out);

namespace impl_Observable_ctor { struct Obj { Obj() throw(...); ~Obj(); }; }

struct Base {
    void* vptr_job;
    char pad08[0x10];
    void* vptr_collection;
    char pad20[0x100];
    Base() {
        bnet_Composite_ctor(this);
        vptr_job = DAT_14304dbf8;
        vptr_collection = DAT_14304dc48;
    }
    ~Base();
};

struct LogoutFlow : Base {
    impl_Observable_ctor::Obj m_obs;
    void* field_128;
    char pad130[0x18];
    void* result_148;
    char pad150[8];
    void* src_158;
    unsigned long long scale_160;
    long flags_168;
    LogoutFlow(void* arg2, void** arg3);
};

LogoutFlow::LogoutFlow(void* arg2, void** arg3) : m_obs()
{
    vptr_job = DAT_1430510a8;
    vptr_collection = DAT_1430510f8;
    *(void**)&m_obs = DAT_143051108;
    void** vtable = *(void***)arg3;
    ((Fn20)vtable[4])(arg3, &result_148);
    src_158 = *(void**)arg2;
    scale_160 = 0x3f800000ULL;
    _InterlockedExchange(&flags_168, 0);
    void* srcField = field_128;
    void* dst = result_148;
    *(void**)((char*)dst + 8) = srcField;
}
}   // namespace f4m_142614a10

// @f4 0x142614ad0
// ??0LogoutFlow@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@AEBVIHttpConnectionProvider@1@AEBVOnOperationCompleted@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_142614ae0 {
namespace bnet {

enum BNetError { BNET_OK = 0 };

namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
}

namespace _impl {
class AsyncOperation;

template <class T, class E>
class Observable
{
public:
    Observable();
    virtual ~Observable();
    void* m_pFirst;        // 0x08
    void* m_pUnk10;        // 0x10
    void* m_pUnk18;        // 0x18
    void* m_pUnk20;        // 0x20
};
}

class Job;
}

// The job base constructor body: sets up a job from the flow arguments.
void bnet_Composite_ctor(bnet::Job* apJob, void* a, void* b, void* c);

namespace bnet {

class __declspec(novtable) Job
{
public:
    Job(void* a, void* b, void* c) { bnet_Composite_ctor(this, a, b, c); }
    virtual ~Job();
    virtual void Tick();
    void* m_pUnk08;
    void* m_pUnk10;
};

class __declspec(novtable) IJobCollection
{
public:
    virtual ~IJobCollection();
};

struct JobState
{
    void* pOwner;      // 0x00
    void* pSource;     // 0x08
};

class JobStatePtr
{
public:
    ~JobStatePtr();
    JobState* operator->() const { return m_pState; }
    JobState* m_pState;     // 0x00
    void* m_pControl;       // 0x08
};

struct JobOwner
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual JobStatePtr CreateState();
};

}

namespace bnet {

template <class TS, class EP>
class Sequence : public Job, public IJobCollection
{
public:
    Sequence(void* a, void* b, void* c) : Job(a, b, c) {}
    virtual ~Sequence();
    virtual void Tick();
    void* m_pUnk20;
    void* m_pUnk28;
    void* m_pUnk30;
    void* m_pUnk38;
    void* m_pUnk40;
    void* m_pUnk48;
    void* m_pUnk50;
    void* m_pUnk58;
    void* m_pUnk60;
    void* m_pUnk68;
    void* m_pUnk70;
    void* m_pUnk78;
    void* m_pUnk80;
    void* m_pUnk88;
    void* m_pUnk90;
    void* m_pUnk98;
    void* m_pUnkA0;
    void* m_pUnkA8;
    void* m_pUnkB0;
    void* m_pUnkB8;
    void* m_pUnkC0;
    void* m_pUnkC8;
    void* m_pUnkD0;
    void* m_pUnkD8;
    void* m_pUnkE0;
    void* m_pUnkE8;
    void* m_pUnkF0;
    void* m_pUnkF8;
    void* m_pUnk100;
    void* m_pUnk108;
    void* m_pUnk110;
    void* m_pUnk118;
};

class LogoutFlow : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>, public _impl::Observable<_impl::AsyncOperation, BNetError>
{
public:
    LogoutFlow(void* a, void* b, void* c, void** apValue, JobOwner* apOwner);
    virtual ~LogoutFlow();
    virtual void Tick();
    void bnet_LogoutFlow_PushLogoutSteps(void* a, void* b, void* c);

    JobStatePtr m_spState;   // 0x148
    void* m_pValue;          // 0x158
    void* m_pUnk160;         // 0x160
    long m_lFlag;            // 0x168
};

// src: RTTI (LogoutFlow and its vftables; constructor of bnet::LogoutFlow)
LogoutFlow::LogoutFlow(void* a, void* b, void* c, void** apValue, JobOwner* apOwner)
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>(a, b, c)
    , m_spState(apOwner->CreateState())
    , m_pValue(*apValue)
    , m_pUnk160(0)
{
    _InterlockedExchange(&m_lFlag, 0);
    void* pFirst = m_pFirst;
    m_spState->pSource = pFirst;
    bnet_LogoutFlow_PushLogoutSteps(a, b, c);
}

}
}   // namespace f4m_142614ae0

// @f4 0x142614be0
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142614bf0 {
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
}   // namespace f4m_142614bf0

// @f4 0x142614c20
// ??1LogoutFlow@bnet@@UEAA@XZ
namespace f4m_142614c30 {
extern void impl_Observable_Destroy(void*);
extern void ProducerConsumerQueue_QueueInternal_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08,field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; };
struct JobBase_FUN_1425ec3a0 : JobStorage, JobCollectionStorage { virtual ~JobBase_FUN_1425ec3a0(); };
struct QueueEntry { unsigned __int64 field00,field08,field10; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){eh_vector_destructor_iterator(entries,sizeof(QueueEntry),2,ProducerConsumerQueue_QueueInternal_dtor);} };
// Never final classes, so they have no tables of their own.
struct __declspec(novtable) FlowStorage : JobBase_FUN_1425ec3a0 { virtual ~FlowStorage() {} };
struct __declspec(novtable) ImplStorage : FlowStorage { Queue queue; virtual ~ImplStorage() {} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { impl_Observable_Destroy(this); }
};
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class bnet_LogoutFlow_dtor : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~bnet_LogoutFlow_dtor(); };
// src: RTTI LogoutFlow destructor and its Job, IJobCollection and operation vtables, 0x142614c30
bnet_LogoutFlow_dtor::~bnet_LogoutFlow_dtor(){impl_Observable_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace f4m_142614c30

// @f4 0x142614da8
// ??_ELogoutFlow@bnet@@WBCA@EAAPEAXI@Z
namespace f4m_142614d00 {
void detail_FixedString_Append(__int64, __int64, __int64);

void FUN_142614da8(__int64 obj, __int64 unused, __int64 unused2, __int64 value, __int64 obj2)
{
    *(__int64*)((char*)*(__int64*)((char*)*(__int64*)obj + 0x148) + 0x18) = value;
    __int64 ptr = *(__int64*)obj;
    __int64 value2 = obj2 + 24;
    __int64 ptr2 = *(__int64*)((char*)ptr + 0x148);
    *(int*)((char*)ptr2 + 0x20) = (unsigned int)*(int*)obj2;
    unsigned int value3 = *(int*)((char*)obj2 + 4);
    __int64 ptr3 = ptr2 + 40;
    *(int*)((char*)ptr2 + 0x24) = value3;
    *(__int64*)((char*)ptr3 + 8) = 0;
    *(unsigned char*)((char*)ptr3 + 0x10) = 0;
    detail_FixedString_Append(ptr3, value2, *(__int64*)((char*)obj2 + 0x10));
    __int64 ptr4 = ptr2 + 568;
    __int64 value4 = obj2 + 552;
    *(__int64*)((char*)ptr4 + 8) = 0;
    *(unsigned char*)((char*)ptr4 + 0x10) = 0;
    detail_FixedString_Append(ptr4, value4, *(__int64*)((char*)obj2 + 0x220));
    __int64 ptr5 = *(__int64*)obj;
    *(float*)((char*)ptr5 + 0x160) = *(float*)((char*)ptr5 + 0x164) + *(float*)((char*)ptr5 + 0x160);
    _InterlockedExchangeAdd((long*)((char*)*(__int64*)obj + 0x168), (long)(int)((unsigned int)ptr5 | -1));
}
}   // namespace f4m_142614d00

// @f4 0x142614dc0
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@UEAAPEAXI@Z
namespace f4m_142614dd0 {
void op_delete(void *object);

extern void *DAT_143038348;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142614dc0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_143038348;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_142614dd0

// @f4 0x142614df0
// ??_GLogoutFlow@bnet@@UEAAPEAXI@Z
namespace f4m_142614e00 {
void bnet_LogoutFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142614df0(void* apArg1, int apArg2)
{
    bnet_LogoutFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142614e00

// @f4 0x142614e20
// ?Call@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@UEAAXXZ
namespace f4m_142614e30 {
struct Object;

struct Member11_Object
{
	char data[0x7];
};

struct Member20_Object
{
	char data[0x428];
};

struct Member448_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x1];
	Member11_Object k11;
	unsigned __int64 u18;
	Member20_Object k20;
	Member448_Object k448;
};

void FUN_142614da8(void*, unsigned __int64, void*, unsigned __int64, void*);

void bnet_CallbackWrapper_Call(Object* apThis)
{
	FUN_142614da8(&apThis->k448, apThis->u8, &apThis->k11, apThis->u18, &apThis->k20);
}
}   // namespace f4m_142614e30

// @f4 0x142614e50
// ?Cancel@LogoutFlow@bnet@@UEAAXXZ
namespace f4m_142614e60 {
// The record that holds this part at 0x120 (virtual 0x20).
class FUN_142614e60_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct FUN_142614e60_Inner
{
    void bnet_LogoutFlow_Cancel();
};

// Sends message 0x3000000000008 to the record.
void FUN_142614e60_Inner::bnet_LogoutFlow_Cancel()
{
    reinterpret_cast<FUN_142614e60_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}
}   // namespace f4m_142614e60

// @f4 0x142614e70
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_142614e80 {
class CallbackWrapper_142614e80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_142614e80Ptr
{
public:
    ~CallbackWrapper_142614e80Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_142614e80* m_ptr;
    void (*m_deleter)(CallbackWrapper_142614e80*);
};

CallbackWrapper_142614e80Ptr bnet_CallbackFactory_Create(const CallbackWrapper_142614e80& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackWrapper_142614e80Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x142614e80.
class CallbackWrapper_142614e80
{
public:
    virtual bnet_UniquePtr_dtor_2 Clone() const;
};

// src: PDB 1.10.155 0x142614e80
bnet_UniquePtr_dtor_2 CallbackWrapper_142614e80::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142614e80

// @f4 0x142614ed0
// ?DoIsCompleted@LogoutFlow@bnet@@EEBA_NXZ
namespace f4m_142614ee0 {
extern "C" {
    bool detail_Composite_DoIsCompleted(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_148;
};

bool bnet_LogoutFlow_DoIsCompleted(TargetObject* self) {
    if (detail_Composite_DoIsCompleted(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142614ee0

// @f4 0x142614f00
// ?DoPump@LogoutFlow@bnet@@EEAAXXZ
namespace f4m_142614f10 {
namespace bnet {

struct LogoutResult {
    virtual void VFunc0();
    virtual void Release();
    virtual void VFunc2();
    virtual uint64_t GetResult();

    uint64_t pad08;
    uint64_t pad10;
    uint64_t m_status;
};

struct LogoutGuard {
    LogoutResult* m_ptr;
    void (*m_dtor)(LogoutResult*);

    ~LogoutGuard() {
        if (m_dtor) {
            m_dtor(m_ptr);
        }
    }
};

struct LogoutHandler {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void OnComplete(const LogoutGuard& guard);
};

extern "C" void bnet_Sequence_DoPump(void* self);
LogoutGuard impl_UniquePtrFactory_StaticCast_2(LogoutResult** ppResult);

class LogoutFlow {
public:
    virtual ~LogoutFlow();
    virtual void VFunc1();
    virtual void Update();

    __forceinline void Dispatch(const LogoutGuard& guard) {
        if (m_handler != nullptr) {
            m_handler->OnComplete(guard);
        } else {
            guard.m_ptr->Release();
        }
    }

    std::atomic<uint64_t> m_state;
    uint8_t pad10[0x130];
    uint64_t m_result;
    LogoutResult* m_logoutResult;
    uint64_t pad150;
    LogoutHandler* m_handler;
    uint64_t pad160;
    std::atomic<uint32_t> m_completed;
};

// src: reasoned name 0x142614f10
void LogoutFlow::Update() {
    bnet_Sequence_DoPump(this);
    if (m_completed.load() == 0 && m_logoutResult != nullptr) {
        if (m_state.load() == 0x3000000000008ULL) {
            m_logoutResult->m_status = 0x3000000000008ULL;
        }
        m_result = m_logoutResult->GetResult();
        Dispatch(impl_UniquePtrFactory_StaticCast_2(&m_logoutResult));
    }
}

} // namespace bnet
}   // namespace f4m_142614f10

// @f4 0x142615020
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_142615030 {
class CallbackWrapper_142615030;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_2
{
public:
    ~bnet_UniquePtr_dtor_2();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_142615030Ptr
{
public:
    ~CallbackWrapper_142615030Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_142615030* m_ptr;
    void (*m_deleter)(CallbackWrapper_142615030*);
};

CallbackWrapper_142615030Ptr bnet_CallbackFactory_Create_2(CallbackWrapper_142615030& source);
bnet_UniquePtr_dtor_2 impl_UniquePtrFactory_StaticCast(CallbackWrapper_142615030Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142615030.
class CallbackWrapper_142615030
{
public:
    virtual bnet_UniquePtr_dtor_2 MakePtr();
};

// src: PDB 1.10.155 0x142615030
bnet_UniquePtr_dtor_2 CallbackWrapper_142615030::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_142615030

// @f4 0x1426152b0
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_52f202907a4771e1bca18533ce859533>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1426152c0 {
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
}   // namespace f4m_1426152c0
