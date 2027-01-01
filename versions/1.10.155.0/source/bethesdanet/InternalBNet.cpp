#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdint.h>
#include <vector>
#include <algorithm>
#include <cstring>
#include <intrin.h>
#include <windows.h>
#include <assert.h>
#include <atomic>

// @f4 0x1425f8a40
// ??$?0P6AXPEAVInternalBNet@bnet@@@ZPEAV01@@Thread@bnet@@QEAA@P6AXPEAVInternalBNet@1@@Z0@Z
namespace f4m_1425f8a50 {
extern void* DAT_14304d788[];

struct FUN_1425f8a50_Caller {
    FUN_1425f8a50_Caller(void* callback, void* argument) : callback(callback), argument(argument) { vtable = DAT_14304d788; }

    void** vtable;
    void* callback;
    void* argument;
};

struct FUN_1425f8a50_Handler {
    FUN_1425f8a50_Caller* caller;
    uint64_t reserved;
    uint32_t state;
    void* owner;
};

void* bnet_Thread_Create(FUN_1425f8a50_Handler* handler);

extern void* (*impl_Memory_s_allocator)(size_t size);

// Constructor: allocates a caller bound to the callback and argument, and initialises the handler state.
FUN_1425f8a50_Handler* bnet_Thread_ctor(FUN_1425f8a50_Handler* handler, void* callback, void* argument)
{
    handler->caller = new (impl_Memory_s_allocator(0x18)) FUN_1425f8a50_Caller(callback, argument);
    handler->reserved = 0;
    handler->state = 0;
    handler->owner = bnet_Thread_Create(handler);
    return handler;
}
}   // namespace f4m_1425f8a50

// @f4 0x1425f8bc0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425f8bd0 {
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
}   // namespace f4m_1425f8bd0

// @f4 0x1425f8bf0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425f8c00 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_14304d750[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425f8c00 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425f8c00 {
    size_t status;
    uint64_t state;
    RespText_1425f8c00<0x208> textBuf;
    RespText_1425f8c00<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425f8c00 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1425f8c00 resp;

    CallbackBase_1425f8c00(const CallbackBase_1425f8c00& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425f8c00 : CallbackBase_1425f8c00 {
    DerivedCB_1425f8c00(const CallbackBase_1425f8c00& o)
        : CallbackBase_1425f8c00(o)
    {
        vtbl = DAT_14304d750;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425f8c00 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425f8c00(const CallbackBase_1425f8c00* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425f8c00::CallbackHandle_1425f8c00(const CallbackBase_1425f8c00* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create(this, new (src, a3, a4, 0) DerivedCB_1425f8c00(*src));
}
}   // namespace f4m_1425f8c00

// @f4 0x1425f8c90
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_1425f8ca0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_14304d750[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425f8ca0 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1425f8ca0 {
    size_t len;
    char text[0x208];

    HdrBuf_1425f8ca0() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1425f8ca0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1425f8ca0<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1425f8ca0(const CallbackBase_1425f8ca0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425f8ca0 : CallbackBase_1425f8ca0 {
    HdrBuf_1425f8ca0 headerBuf;

    DerivedCB_1425f8ca0(const CallbackBase_1425f8ca0& o)
        : CallbackBase_1425f8ca0(o)
    {
        vtbl = DAT_14304d750;
    }
};


struct CallbackHandle_1425f8ca0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425f8ca0(const CallbackBase_1425f8ca0* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1425f8ca0::CallbackHandle_1425f8ca0(const CallbackBase_1425f8ca0* src, void* a3, void* a4) {
    void* mem = impl_Memory_s_allocator(sizeof(DerivedCB_1425f8ca0), src, a3, a4, 0);
    DerivedCB_1425f8ca0* p = mem ? new (mem) DerivedCB_1425f8ca0(*src) : 0;
    impl_UniquePtrFactory_Create(this, p);
}
}   // namespace f4m_1425f8ca0

// @f4 0x1425f8d30
// ??$Create@VUserProcessor@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUserProcessor@bnet@@@2@PEAVUserProcessor@2@@Z
namespace f4m_1425f8d40 {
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
}   // namespace f4m_1425f8d40

// @f4 0x1425f8d80
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425f8d90 {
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
}   // namespace f4m_1425f8d90

// @f4 0x1425f8db0
// ??$Delete@VUserProcessor@bnet@@@Memory@_impl@bnet@@SAXPEAVUserProcessor@2@@Z
namespace f4m_1425f8dc0 {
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
}   // namespace f4m_1425f8dc0

// @f4 0x1425f8de0
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_1425f8df0 {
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
}   // namespace f4m_1425f8df0

// @f4 0x1425f8e10
// ??$Deleter@VUserProcessor@bnet@@@Memory@_impl@bnet@@SAXPEAVUserProcessor@2@@Z
namespace f4m_1425f8e20 {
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
}   // namespace f4m_1425f8e20

// @f4 0x1425f8e40
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@b
namespace f4m_1425f8e50 {
extern char DAT_14304d750[];

typedef volatile int32_t vint32;

struct WrapperLayout {
    void* vptr;
    int64_t f08;
    uint8_t f10;
    int64_t f18;
    int64_t f20;
    char pad28[8];
    int64_t f30;
    uint8_t f38;
    char pad39[0x240 - 0x39];
    int64_t f240;
    uint8_t f248;
};

WrapperLayout* bnet_MakeCallback(WrapperLayout* self) {
    uint8_t local[16];
    vint32* pl = (vint32*)(void*)local;
    *pl = 0;
    self->f08 = -1;
    self->f10 = 0;
    self->f18 = 0;
    int64_t* pf = &self->f20; *pf = -1;
    self->f30 = 0;
    self->f38 = 0;
    self->f240 = 0;
    self->f248 = 0;
    self->vptr = DAT_14304d750;
    return self;
}
}   // namespace f4m_1425f8e50

// @f4 0x1425f8e90
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_1425f8ea0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_14304d750[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(DAT_14303b2f8), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_ede56f28 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_ede56f28(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_14304d750;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_ede56f28* CreateHttpResponseWrapper_ede56f28(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_ede56f28(*callback);
}
}   // namespace f4m_1425f8ea0

// @f4 0x1425f8f00
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425f8f10 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_14304d750[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = DAT_14303b2f8; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_14304d750; }

    ResponseCallbackWrapper* impl_Memory_New() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::impl_Memory_New() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_1425f8f10

// @f4 0x1425f8f80
// ??$New@V?$Caller@P6AXPEAVInternalBNet@bnet@@@ZPEAV12@@bnet@@AEAP6AXPEAVInternalBNet@2@@ZAEAPEAV32@@Memory@_impl@bnet@@SAPEAV?$Caller@P6AXPEAVInternalBNet@bnet@@@ZPEAV12@@2@AEAP6AXPEAVInternalBNet@2@@Z
namespace f4m_1425f8f90 {
extern void* (*impl_Memory_s_allocator)(size_t size);

inline void* operator new(size_t, void* where) { return where; }

namespace bnet {

class InternalBNet;

class __declspec(novtable) CallerBase {
public:
    virtual void Invoke() = 0;
};

template <class Function, class Argument>
class Caller : public CallerBase {
public:
    Caller(Function function, Argument argument) : function(function), argument(argument) {}
    virtual void Invoke() { function(argument); }

    Function function;
    Argument argument;
};

}

typedef void (*BNetCallback)(bnet::InternalBNet*);

// Allocates a deferred call of callback(argument).
bnet::CallerBase* impl_Memory_New_2(BNetCallback* callback, bnet::InternalBNet** argument) {
    void* memory = impl_Memory_s_allocator(0x18);
    return new (memory) bnet::Caller<BNetCallback, bnet::InternalBNet*>(*callback, *argument);
}
}   // namespace f4m_1425f8f90

// @f4 0x1425f8fd0
// ??$New@VUserProcessor@bnet@@AEAPEAVUser@2@AEBVOnInternalError@2@@Memory@_impl@bnet@@SAPEAVUserProcessor@2@AEAPEAVUser@2@AEBVOnInternalError@2@@Z
namespace f4m_1425f8fe0 {
extern "C" void* (*impl_Memory_s_allocator)(size_t);

namespace bnet {
class UserProcessor {
public:
    unsigned char data[0x1b8];
    UserProcessor(void* user, void* const* err);
};
}

bnet::UserProcessor* impl_Memory_New_3(void** user, void* const* err) {
    void* mem = impl_Memory_s_allocator(sizeof(bnet::UserProcessor));
    return ::new (mem) bnet::UserProcessor(*user, err);
}
}   // namespace f4m_1425f8fe0

// @f4 0x1425f9030
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@
namespace f4m_1425f9040 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1425f9040 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1425f9040;

Owner bnet_UniquePtr_StaticCast(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace f4m_1425f9040

// @f4 0x1425f9060
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@
namespace f4m_1425f9070 {
struct Request1425f9070;
// The completion callback.
void impl_Memory_Deleter_3(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1425f9070* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425f9070 {
    Request1425f9070* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_3 as its callback.
Request1425f9070* Request1425f9070::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_3, context, 0);
    return this;
}
}   // namespace f4m_1425f9070

// @f4 0x1425f92e0
// ??0?$Composite@UThreadSafe@ta@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425f92f0 {
void impl_WinSRWMutex_ctor(void* lock);
void ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor(void* buffer);
void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* buffer);

typedef void (*BufferLifetimeFunction)(void*);
void eh_vector_constructor_iterator(void* buffers, size_t stride, int count,
                   BufferLifetimeFunction construct, BufferLifetimeFunction destroy);

namespace bnet
{
    // src: RTTI
    class __declspec(novtable) Job
    {
    public:
        virtual ~Job();

    private:
        uint64_t reserved08;
        uint64_t reserved10;
    };

    // src: RTTI
    class __declspec(novtable) IJobCollection
    {
    public:
        virtual ~IJobCollection();
    };

    // src: RTTI
    template <class T>
    class UniquePtr;

    namespace ta
    {
        // src: RTTI
        struct ThreadSafe;
    }

    // src: RTTI
    template <class T>
    class __declspec(novtable) IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue();
    };

    // src: reasoned name for the two queue buffers
    struct QueueBuffer
    {
        uint64_t reserved00;
        uint64_t reserved08;
        uint64_t reserved10;
        uint64_t reserved18;
        uint64_t reserved20;
        uint64_t reserved28;
        uint64_t reserved30;
        uint64_t reserved38;
    };

    // src: RTTI
    template <class T, class ThreadingPolicy>
    class ProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        ProducerConsumerQueue() : activeBuffer(0)
        {
            eh_vector_constructor_iterator(buffers, sizeof(QueueBuffer), 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor);
        }

        virtual ~ProducerConsumerQueue();

    private:
        int activeBuffer;
        QueueBuffer buffers[2];
    };

    namespace _detail
    {
        // src: reasoned name for the collection lock
        class CollectionLock
        {
        public:
            CollectionLock()
            {
                impl_WinSRWMutex_ctor(this);
            }

        private:
            void* state;
        };

        // src: RTTI
        class __declspec(novtable) Composite_FUN_1425ec320 : public Job, public IJobCollection
        {
        public:
            Composite_FUN_1425ec320();

            virtual ~Composite_FUN_1425ec320();

        private:
            uint64_t reserved20;
            uint64_t reserved28;
            uint64_t reserved30;
            uint64_t reserved38;
            uint64_t reserved40;
            uint64_t reserved48;
            uint64_t reserved50;
            uint64_t reserved58;
            uint64_t reserved60;
            uint64_t reserved68;
            uint64_t reserved70;
            uint64_t reserved78;
            uint64_t reserved80;
            uint64_t reserved88;
            uint64_t reserved90;
            uint64_t reserved98;
            uint64_t reservedA0;
            uint64_t reservedA8;
            uint64_t reservedB0;
            uint64_t reservedB8;
            uint64_t reservedC0;
            uint64_t reservedC8;
            uint64_t reservedD0;
            uint64_t reservedD8;
        };

        // src: RTTI
        template <class ThreadingPolicy>
        class implComposite : public Composite_FUN_1425ec320
        {
        public:
            virtual ~implComposite();

        private:
            CollectionLock collectionLock;
        };
    }

    // src: RTTI
    template <class ThreadingPolicy>
    class Composite : public _detail::implComposite<ThreadingPolicy>
    {
    public:
        Composite();
        virtual ~Composite();

    private:
        ProducerConsumerQueue<UniquePtr<Job>, ThreadingPolicy> pendingJobs;
    };

    // src: RTTI
    template <>
    Composite<ta::ThreadSafe>::Composite()
    {
    }
}
}   // namespace f4m_1425f92f0

// @f4 0x1425f9380
// ??0?$FixedString@$03$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425f9390 {
// src: PC_PDB_2019 0x1425f9390
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425f9390 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425f9390();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1425f9390::FixedVectorImpl2_1425f9390()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1425f9390

// @f4 0x1425f93c0
// ??0?$FixedString@$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425f93d0 {
void detail_FixedString_Append_2(void*, void*, void*);

void* impl_FixedString_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append_2(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f93d0

// @f4 0x1425f93f0
// ??0?$FixedString@$0CB@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425f9400 {
// Small-buffer string: header, length, then the inline characters.
struct InlineString
{
    void* vtable;
    uint64_t length;    // 0x08
    char buffer[0x10];  // 0x10
};

void detail_FixedString_Append_3(InlineString* string, const char* text, uint64_t length);

// Copy-constructs string from other: starts empty, then assigns other's characters.
InlineString* impl_FixedString_ctor_2(InlineString* string, const InlineString* other)
{
    string->length = 0;
    string->buffer[0] = 0;
    detail_FixedString_Append_3(string, other->buffer, other->length);
    return string;
}
}   // namespace f4m_1425f9400

// @f4 0x1425f9420
// ??0?$FixedString@$0CF@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425f9430 {
void detail_FixedString_Append_4(void*, void*, void*);

void* impl_FixedString_ctor_3(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append_4(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f9430

// @f4 0x1425f9450
// ??0?$FixedString@$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425f9460 {
// src: PC_PDB_2019 0x1425f9460
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425f9460 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425f9460();
};

void detail_FixedString_Append_5(void* apThis);

FixedVectorImpl2_1425f9460::FixedVectorImpl2_1425f9460()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_5(this);
}
}   // namespace f4m_1425f9460

// @f4 0x1425f9490
// ??0?$FixedString@$0IB@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_1425f94a0 {
// Buffer of a fixed-capacity string: an allocator pointer, the current
// length and the character data. src: reasoned
struct BNetFixedBuffer {
	void* allocator;
	unsigned __int64 length;
	char data;
};

// Appends characters to a fixed-size string buffer. src: reasoned
void detail_FixedString_Append_6(BNetFixedBuffer* target, const char* text, unsigned __int64 length);

// Clears the buffer and copies in the contents of another one. src: reasoned
BNetFixedBuffer* impl_FixedString_ctor_4(BNetFixedBuffer* target, const BNetFixedBuffer* source)
{
	target->length = 0;
	target->data = 0;
	detail_FixedString_Append_6(target, &source->data, source->length);
	return target;
}
}   // namespace f4m_1425f94a0

// @f4 0x1425f94c0
// ??0?$FixedString@D$03$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425f94d0 {
// src: PC_PDB_2019 0x1425f94d0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425f94d0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425f94d0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1425f94d0::FixedVectorImpl2_1425f94d0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1425f94d0

// @f4 0x1425f9500
// ??0?$FixedString@D$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425f9510 {
void detail_FixedString_Append_2(void*, void*, void*);

void* detail_FixedString_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append_2(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f9510

// @f4 0x1425f9530
// ??0?$FixedString@D$0CB@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425f9540 {
void detail_FixedString_Append_3(void*, void*, void*);

void* detail_FixedString_ctor_2(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append_3(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f9540

// @f4 0x1425f9560
// ??0?$FixedString@D$0CF@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425f9570 {
void detail_FixedString_Append_4(void*, void*, void*);

void* detail_FixedString_ctor_3(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append_4(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f9570

// @f4 0x1425f9590
// ??0?$FixedString@D$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425f95a0 {
// src: PC_PDB_2019 0x1425f95a0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425f95a0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425f95a0();
};

void detail_FixedString_Append_5(void* apThis);

FixedVectorImpl2_1425f95a0::FixedVectorImpl2_1425f95a0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_5(this);
}
}   // namespace f4m_1425f95a0

// @f4 0x1425f95d0
// ??0?$FixedString@D$0IB@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_1425f95e0 {
void detail_FixedString_Append_6(void*, void*, void*);

void* detail_FixedString_ctor_4(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    detail_FixedString_Append_6(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f95e0

// @f4 0x1425f9600
// ??0?$Parallel@UThreadSafe@ta@bnet@@UNoErrorPropagation@23@@bnet@@QEAA@XZ
namespace f4m_1425f9610 {
extern void* DAT_14304d5a8[];
extern void* DAT_14304d5f8[];
void bnet_Composite_ctor(void* apThis);

void** bnet_Parallel_ctor(void** apThis)
{
	bnet_Composite_ctor(apThis);
	apThis[0] = DAT_14304d5a8;
	apThis[3] = DAT_14304d5f8;
	return apThis;
}
}   // namespace f4m_1425f9610

// @f4 0x1425f9630
// ??0?$ScopedMutex@VWinSRWMutex@_impl@bnet@@@_impl@bnet@@QEAA@PEAVWinSRWMutex@12@@Z
namespace f4m_1425f9640 {
extern "C" {
    void impl_WinSRWMutex_lock(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* impl_ScopedMutex_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        impl_WinSRWMutex_lock(value);
    }
    return self;
}
}   // namespace f4m_1425f9640

// @f4 0x1425f9660
// ??0?$ScopedSharedMutex@VWinSRWMutex@_impl@bnet@@@_impl@bnet@@QEAA@PEAVWinSRWMutex@12@@Z
namespace f4m_1425f9670 {
extern "C" {
    void impl_WinSRWMutex_lock_shared(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* impl_ScopedSharedMutex_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        impl_WinSRWMutex_lock_shared(value);
    }
    return self;
}
}   // namespace f4m_1425f9670

// @f4 0x1425f96d0
// ??0?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@QEAA@XZ
namespace f4m_1425f96e0 {
namespace bnet {

namespace ta {
struct ThreadSafe;
}

class Job
{
public:
    virtual ~Job();

    Job* volatile m_next;          // 08, cleared with xchg by the ctor
    volatile long m_state;         // 10
    volatile long m_refCount;      // 14
};

class IJobCollection
{
public:
    virtual ~IJobCollection();
};

namespace _detail {
// bnet::_detail::Composite (src: RTTI ??_7Composite@_detail@bnet@@), built by the unbound constructor at this address
namespace detail_Composite_ctor {
class Composite : public Job, public IJobCollection
{
public:
    Composite();
    virtual ~Composite();

    char m_children[0xe0 - 0x20];  // 20, first four pointers zeroed by the ctor
};
}
}

// member at 0xe0, built by the unbound constructor at this address
namespace impl_WinSRWMutex_ctor {
struct JobList
{
    JobList();
    ~JobList();
};
}

namespace _detail {

template<class Policy>
class implComposite : public detail_Composite_ctor::Composite
{
public:
    implComposite();

    impl_WinSRWMutex_ctor::JobList m_jobs;
};

// src: RTTI ??_7?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@6BJob@2@@
template<>
implComposite<ta::ThreadSafe>::implComposite()
{
}

} // namespace _detail
} // namespace bnet
}   // namespace f4m_1425f96e0

// @f4 0x1425f9a80
// ??0JobProcessorCollection@bnet@@QEAA@XZ
namespace f4m_1425f9a90 {
extern void* DAT_14304d6c8[];
extern void* DAT_14304d718[];
void bnet_Composite_ctor(void* apThis);

void** bnet_JobProcessorCollection_ctor(void** apThis)
{
	bnet_Composite_ctor(apThis);
	apThis[0] = DAT_14304d6c8;
	apThis[3] = DAT_14304d718;
	return apThis;
}
}   // namespace f4m_1425f9a90

// @f4 0x1425f9ab0
// ??0Product@bnet@@QEAA@AEBV01@@Z
namespace f4m_1425f9ac0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Product;
struct Object2_1425f9ac0;
struct Object3_1425f9ac0;
struct Object4_1425f9ac0;
struct Object5_1425f9ac0;
struct Object6_1425f9ac0;
struct Object7_1425f9ac0;
struct Object8_1425f9ac0;
struct Object9_1425f9ac0;
struct Object10_1425f9ac0;

struct Product
{
    Product(Object2_1425f9ac0* other);
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x10f];
    unsigned char m1b0; // +0x1b0
    uint8_t pad1b1[0x37];
    unsigned char m1e8; // +0x1e8
    uint8_t pad1e9[0x10f];
    unsigned char m2f8; // +0x2f8
    uint8_t pad2f9[0x37];
    unsigned char m330; // +0x330
    uint8_t pad331[0x10f];
    unsigned char m440; // +0x440
    uint8_t pad441[0x37];
    unsigned char m478; // +0x478
    uint8_t pad479[0x10f];
    unsigned char m588; // +0x588
    uint8_t pad589[0x7];
    void* m590; // +0x590
    unsigned char m598; // +0x598
    uint8_t pad599[0x97];
    int m630; // +0x630
    unsigned char m634; // +0x634
};

struct Object2_1425f9ac0
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    uint8_t pad81[0x27];
    void* ma8; // +0xa8
    unsigned char mb0; // +0xb0
    uint8_t padb1[0x107];
    void* m1b8; // +0x1b8
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x2f];
    void* m1f0; // +0x1f0
    unsigned char m1f8; // +0x1f8
    uint8_t pad1f9[0x107];
    void* m300; // +0x300
    unsigned char m308; // +0x308
    uint8_t pad309[0x2f];
    void* m338; // +0x338
    unsigned char m340; // +0x340
    uint8_t pad341[0x107];
    void* m448; // +0x448
    unsigned char m450; // +0x450
    uint8_t pad451[0x2f];
    void* m480; // +0x480
    unsigned char m488; // +0x488
    uint8_t pad489[0xff];
    unsigned char m588; // +0x588
    uint8_t pad589[0x7];
    void* m590; // +0x590
    uint8_t pad598[0x8];
    void* m5a0; // +0x5a0
    unsigned char m5a8; // +0x5a8
    uint8_t pad5a9[0x87];
    int m630; // +0x630
    unsigned char m634; // +0x634
};

struct Object3_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object4_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object5_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object6_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object7_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object8_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object9_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object10_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void detail_FixedString_Append_2(void*, void*, void*);
void detail_FixedString_Append_3(void*, void*, void*);
void detail_FixedString_Append_6(Object10_1425f9ac0*, void*, void*);
void impl_StringUtil_SafeCopy(void*, void*, int);
void detail_FixedString_Append_4(Object6_1425f9ac0*, void*, void*);

// src: PDB 1.10.155 0x1425f9ac0 (bnet::Product copy constructor)
Product::Product(Object2_1425f9ac0* other)
{
    Object3_1425f9ac0* sub = (Object3_1425f9ac0*)&this->ma0;
    sub->m8 = 0;
    sub->m10 = 0;
    detail_FixedString_Append_2(sub, &other->mb0, other->ma8);
    Object4_1425f9ac0* sub2 = (Object4_1425f9ac0*)&this->m1b0;
    sub2->m8 = 0;
    sub2->m10 = 0;
    detail_FixedString_Append_3(sub2, &other->m1c0, other->m1b8);
    Object5_1425f9ac0* sub3 = (Object5_1425f9ac0*)&this->m1e8;
    sub3->m8 = 0;
    sub3->m10 = 0;
    detail_FixedString_Append_2(sub3, &other->m1f8, other->m1f0);
    Object6_1425f9ac0* sub4 = (Object6_1425f9ac0*)&this->m2f8;
    sub4->m8 = 0;
    sub4->m10 = 0;
    detail_FixedString_Append_4(sub4, &other->m308, other->m300);
    Object7_1425f9ac0* sub5 = (Object7_1425f9ac0*)&this->m330;
    sub5->m8 = 0;
    sub5->m10 = 0;
    detail_FixedString_Append_2(sub5, &other->m340, other->m338);
    Object8_1425f9ac0* sub6 = (Object8_1425f9ac0*)&this->m440;
    sub6->m8 = 0;
    sub6->m10 = 0;
    detail_FixedString_Append_3(sub6, &other->m450, other->m448);
    Object9_1425f9ac0* sub7 = (Object9_1425f9ac0*)&this->m478;
    sub7->m8 = 0;
    sub7->m10 = 0;
    detail_FixedString_Append_2(sub7, &other->m488, other->m480);
    this->m588 = other->m588;
    this->m590 = other->m590;
    Object10_1425f9ac0* sub8 = (Object10_1425f9ac0*)&this->m598;
    sub8->m8 = 0;
    sub8->m10 = 0;
    detail_FixedString_Append_6(sub8, &other->m5a8, other->m5a0);
    this->m630 = other->m630;
    this->m634 = other->m634;
    impl_StringUtil_SafeCopy(other, this, 0x80);
    impl_StringUtil_SafeCopy(&other->m80, &this->m80, 0 + 0x20);
}
}   // namespace f4m_1425f9ac0

// @f4 0x1425f9c50
// ??0UserProcessorCollection@bnet@@QEAA@XZ
namespace f4m_1425f9c60 {
extern void* DAT_14304d668[];
extern void* DAT_14304d6b8[];
void bnet_Composite_ctor(void* apThis);

void** bnet_UserProcessorCollection_ctor(void** apThis)
{
	bnet_Composite_ctor(apThis);
	apThis[0] = DAT_14304d668;
	apThis[3] = DAT_14304d6b8;
	return apThis;
}
}   // namespace f4m_1425f9c60

// @f4 0x1425f9c80
// ??0UserQueue@bnet@@QEAA@XZ
namespace f4m_1425f9c90 {
extern void* DAT_14304d608[];
extern void* DAT_14304d658[];
void bnet_Composite_ctor(void* apThis);

void** bnet_UserQueue_ctor(void** apThis)
{
	bnet_Composite_ctor(apThis);
	apThis[0] = DAT_14304d608;
	apThis[3] = DAT_14304d658;
	return apThis;
}
}   // namespace f4m_1425f9c90

// @f4 0x1425f9cb0
// ??1?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@UEAA@XZ
namespace f4m_1425f9cc0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_CallbackWrapper_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f9cc0

// @f4 0x1425f9cc0
// ??1?$Caller@P6AXPEAVInternalBNet@bnet@@@ZPEAV12@@bnet@@UEAA@XZ
namespace f4m_1425f9cd0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void bnet_Caller_dtor(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f9cd0

// @f4 0x1425f9cd0
// ??1?$ScopedMutex@VWinSRWMutex@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f9ce0 {
void impl_WinSRWMutex_unlock(void* apObject);

void impl_ScopedMutex_dtor(void** apThis)
{
	if (*apThis)
		impl_WinSRWMutex_unlock(*apThis);
}
}   // namespace f4m_1425f9ce0

// @f4 0x1425f9ce0
// ??1?$ScopedSharedMutex@VWinSRWMutex@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425f9cf0 {
void impl_WinSRWMutex_unlock_shared(void* apObject);

void impl_ScopedSharedMutex_dtor(void** apThis)
{
	if (*apThis)
		impl_WinSRWMutex_unlock_shared(*apThis);
}
}   // namespace f4m_1425f9cf0

// @f4 0x1425f9cf0
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425f9d00 {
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
}   // namespace f4m_1425f9d00

// @f4 0x1425f9d30
// ??1?$UniquePtr@VUserProcessor@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425f9d40 {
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
}   // namespace f4m_1425f9d40

// @f4 0x1425f9d70
// ??4?$FixedString@$0BAB@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_1425f9d80 {
struct impl_FixedString_op_assign;
void detail_FixedString_Append_7(impl_FixedString_op_assign* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_op_assign
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_op_assign();
};

impl_FixedString_op_assign::impl_FixedString_op_assign() :
	bFlag(false)
{
	detail_FixedString_Append_7(this);
}
}   // namespace f4m_1425f9d80

// @f4 0x1425f9da0
// ??4?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_1425f9db0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_8(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* impl_FixedString_op_assign_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_8(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1425f9db0

// @f4 0x1425f9e10
// ??4?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_1425f9e20 {
struct BnetBuffer_1425f9e20;
void detail_FixedString_Append_9(BnetBuffer_1425f9e20* self);
struct BnetBuffer_1425f9e20 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1425f9e20& Reset();
};
BnetBuffer_1425f9e20& BnetBuffer_1425f9e20::Reset() { Clear(); detail_FixedString_Append_9(this); return *this; }
}   // namespace f4m_1425f9e20

// @f4 0x1425f9e40
// ??4?$FixedString@D$0BAB@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_1425f9e50 {
struct detail_FixedString_op_assign;
void detail_FixedString_Append_7(detail_FixedString_op_assign* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_op_assign
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_op_assign();
};

detail_FixedString_op_assign::detail_FixedString_op_assign() :
	bFlag(false)
{
	detail_FixedString_Append_7(this);
}
}   // namespace f4m_1425f9e50

// @f4 0x1425f9e70
// ??4?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_1425f9e80 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append_8(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* detail_FixedString_op_assign_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append_8(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1425f9e80

// @f4 0x1425f9ee0
// ??4?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_1425f9ef0 {
struct BnetBuffer_1425f9ef0;
void detail_FixedString_Append_9(BnetBuffer_1425f9ef0* self);
struct BnetBuffer_1425f9ef0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1425f9ef0& Reset();
};
BnetBuffer_1425f9ef0& BnetBuffer_1425f9ef0::Reset() { Clear(); detail_FixedString_Append_9(this); return *this; }
}   // namespace f4m_1425f9ef0

// @f4 0x1425f9f80
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425f9f90 {
struct DispatchReleaser1425f9f90 { const void* dispatch; };
extern const char DAT_143038348[];
void op_delete(DispatchReleaser1425f9f90* self);

DispatchReleaser1425f9f90* FUN_1425f9f80(DispatchReleaser1425f9f90* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425f9f90

// @f4 0x1425f9fb0
// ??_G?$Caller@P6AXPEAVInternalBNet@bnet@@@ZPEAV12@@bnet@@UEAAPEAXI@Z
namespace f4m_1425f9fc0 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallerVoidCdeclBnetInternalBNetBnetInternalBNet; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallerVoidCdeclBnetInternalBNetBnetInternalBNet(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_1425f9fc0

// @f4 0x1425fa0e0
// ??_G?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@UEAAPEAXI@Z
namespace f4m_1425fa0f0 {
void detail_Composite_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425fa0e0(void* apArg1, int apArg2)
{
    detail_Composite_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425fa0f0

// @f4 0x1425fa290
// ?AddUser@InternalBNet@bnet@@QEAAXPEAVUser@2@@Z
namespace f4m_1425fa2a0 {
struct FUN_1425fa2a0_Owner;

struct FUN_1425fa2a0_Table
{
    void bnet_UserProcessorCollection_AddUser(void* key, FUN_1425fa2a0_Owner** owner);
};

// Reasoned: registers this object in its table under the key.
struct FUN_1425fa2a0_Owner
{
    void bnet_InternalBNet_AddUser(void* key);

    uint8_t             unk00000[0x1a950];
    FUN_1425fa2a0_Table table; // 0x1a950
};

void FUN_1425fa2a0_Owner::bnet_InternalBNet_AddUser(void* key)
{
    FUN_1425fa2a0_Owner* self = this;
    table.bnet_UserProcessorCollection_AddUser(key, &self);
}
}   // namespace f4m_1425fa2a0

// @f4 0x1425fa2b0
// ?AddUser@UserProcessorCollection@bnet@@QEAAXPEAVUser@2@AEBVOnInternalError@2@@Z
namespace f4m_1425fa2c0 {
extern void* (*impl_Memory_s_allocator)(size_t uiSize);

namespace bnet
{
class Job;
class Network;
class UserProcessor;

// src: reasoned from impl_UniquePtrFactory_Create_2 (builds {object, deleter}), from the destructor bnet_UniquePtr_dtor_2 that the unwind
// code of this function calls (it tests the deleter, then empties the pointer) and from bnet::Network::Pick, which
// empties an element of a UniquePtr array field by field. The owning pointer, 0x10 bytes: the object at +0, the
// deleter function at +8.
template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(T* apPtr, void (*apDeleter)(T*)) : m_ptr(apPtr), m_deleter(apDeleter) {}

    // A copy of a non-const pointer hands the object over: the copy owns it from then on and the source is left
    // empty, as a queue entry moved out by Network::Pick is
    // Q14: the argument of IJobCollection::Submit is such a copy of the local pointer, which leaves it empty
    UniquePtr(UniquePtr& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
    {
        arOther.m_ptr = nullptr;
        arOther.m_deleter = nullptr;
    }

    ~UniquePtr()
    {
        if (m_deleter)
        {
            m_deleter(m_ptr);
            m_ptr = nullptr;
        }
    }

    T* Get() const { return m_ptr; }

private:
    T* m_ptr;
    void (*m_deleter)(T*);
};

// src: RTTI. The primary base of the flows and processors: 0x18 bytes; the IJobCollection subobject of a processor
// follows it at +0x18
class Job
{
public:
    virtual ~Job();

    void* unk08;
    void* unk10;
};

// src: RTTI. A collection of jobs. Its first slot queues a job (0x1425ecd40): it hands the owning pointer, taken
// by value, to the third slot of the object that the collection's Job slot 8 returns, then destroys the emptied
// argument
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<UserProcessor> aProcessor);
};

// src: RTTI. Job at +0, IJobCollection at +0x18 (the constructor bnet_UserProcessor_ctor stores both vtables); 0x1b8 bytes.
// The second constructor parameter points at the network pointer, which is kept at +0x1a8
class UserProcessor : public Job, public IJobCollection
{
public:
    UserProcessor(void* apUser, void* const* appNetwork);

    std::aligned_storage<0x178 - 0x20, 8>::type unk020;
    std::aligned_storage<0x188 - 0x178, 8>::type unk178; // built by bnet_UserProvider_ctor from apUser
    std::aligned_storage<0x190 - 0x188, 8>::type unk188; // built by impl_WinSRWMutex_ctor
    void* unk190;
    bool unk198;
    void* unk1a0;
    Network* unk1a8; // *appNetwork
    std::aligned_storage<0x1b8 - 0x1b0, 8>::type unk1b0;
};

// src: reasoned. bnet::Network (RTTI) holds the UserProcessorCollection at +0x1a950: bnet_InternalBNet_AddUser adds 0x1a950
// to the network pointer that the global bnet_g_bnet holds. The slot at +0x15d8 receives the job collection of
// the processor being added
class Network
{
public:
    std::aligned_storage<0x15d8, 8>::type unk000;
    IJobCollection* unk15d8;
};

// src: reasoned from the first parameter: an object whose first field is the network the processor works for
class User
{
public:
    Network* m_network;
};

// src: RTTI (??_7UserProcessorCollection@bnet@@6BJob@1@@ and ...IJobCollection@1@@): Job at +0, IJobCollection at
// +0x18
class UserProcessorCollection : public Job, public IJobCollection
{
public:
    void bnet_UserProcessorCollection_AddUser(User* apUser, Network* const* appNetwork);
};
}

// src: reasoned from its body: calls the processor's first virtual slot with 0 and frees the memory
void impl_Memory_Deleter_2(bnet::UserProcessor* apProcessor);

// src: reasoned from its body: wraps a processor in the owning pointer with the deleter impl_Memory_Deleter_2.
// Q14: defined here as the game's own function rather than only declared: with its body in the file the call
// stays a call and the local pointer keeps its value across the store through the network
bnet::UniquePtr<bnet::UserProcessor> impl_UniquePtrFactory_Create_2(bnet::UserProcessor* apProcessor)
{
    return bnet::UniquePtr<bnet::UserProcessor>(apProcessor, &impl_Memory_Deleter_2);
}

// src: reasoned: creates the user's processor, publishes its job collection in the network's slot and queues the
// processor on this collection
void bnet::UserProcessorCollection::bnet_UserProcessorCollection_AddUser(User* apUser, Network* const* appNetwork)
{
    UniquePtr<UserProcessor> pOwned = impl_UniquePtrFactory_Create_2(
        new (impl_Memory_s_allocator(sizeof(UserProcessor))) UserProcessor(apUser, reinterpret_cast<void* const*>(appNetwork)));
    apUser->m_network->unk15d8 = pOwned.Get();
    Submit(pOwned);
}
}   // namespace f4m_1425fa2c0

// @f4 0x1425fa370
// ?Append@?$FixedString@D$03$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_1425fa380 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_10(void* self, const char* src, size_t count);
}

void detail_FixedString_Append(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_10(self, src, len);
}
}   // namespace f4m_1425fa380

// @f4 0x1425fa3e0
// ?Append@?$FixedString@D$03$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD_K@Z
namespace f4m_1425fa3f0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
void std_vector_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 3;
    }

    void detail_FixedString_Append_10(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4];
};

void FixedString::detail_FixedString_Append_10(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425fa3f0

// @f4 0x1425fa6e0
// ?Append@?$FixedString@D$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_1425fa6f0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
void bnet_Logger_Log(int32_t level, const char* file, const char* msg);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append_11(void* self, const char* src, size_t count);
}

void detail_FixedString_Append_5(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = impl_StringUtil_CodePointLength(src);
    detail_FixedString_Append_11(self, src, len);
}
}   // namespace f4m_1425fa6f0

// @f4 0x1425faa00
// ?BaseClone@?$Caller@P6AXPEAVInternalBNet@bnet@@@ZPEAV12@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_1425faa10 {
struct UniquePtr
{
    uint64_t m_pObject;
    uint64_t m_pDeleter;
};

struct Local
{
    volatile uint32_t value;
    uint32_t a;
    uint64_t b;
};

struct Caller
{
    UniquePtr bnet_Caller_BaseClone() const;
};

UniquePtr Caller::bnet_Caller_BaseClone() const
{
    Local local;
    local.value = 0;

    UniquePtr result;
    result.m_pObject = 0;
    result.m_pDeleter = 0;
    return result;
}
}   // namespace f4m_1425faa10

// @f4 0x1425faa20
// ?Call@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@UEAAXXZ
namespace f4m_1425faa30 {
// Does nothing (an empty override or callback).
void bnet_CallbackWrapper_Call()
{
}
}   // namespace f4m_1425faa30

// @f4 0x1425faa30
// ?Call@?$Caller@P6AXPEAVInternalBNet@bnet@@@ZPEAV12@@bnet@@UEAAXXZ
namespace f4m_1425faa40 {
struct Object_1425faa40
{
    void bnet_Caller_Call();

    uint8_t unk00[0x8];
    void (*callback)(void* context); // 0x08
    void* context; // 0x10
};

// Calls the callback with the context.
void Object_1425faa40::bnet_Caller_Call()
{
    callback(context);
}
}   // namespace f4m_1425faa40

// @f4 0x1425faa40
// ?ClearCompletedJobs@?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@MEAAXXZ
namespace f4m_1425faa50 {
__declspec(noalias) void detail_implComposite_JobLock(void*, void* __restrict);
void detail_Composite_ClearCompletedJobs(void*);
void impl_WinSRWMutex_unlock(void*);

struct LockGuard
{
    void* mLock;

    LockGuard(void* owner) { detail_implComposite_JobLock(owner, &mLock); }
    ~LockGuard() { if (mLock != 0) impl_WinSRWMutex_unlock(mLock); }
};

void detail_implComposite_ClearCompletedJobs(void* apArg1)
{
    LockGuard guard(apArg1);
    detail_Composite_ClearCompletedJobs(apArg1);
}
}   // namespace f4m_1425faa50

// @f4 0x1425faa80
// ?ClearUserBUID@InternalBNet@bnet@@QEAAXPEBD@Z
namespace f4m_1425faa90 {
extern char DAT_142c4bb83;

struct StreamCursor_1425faa90
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint8_t unk20;
};

struct StreamHolder_1425faa90
{
    uint8_t unk00[0x1c7d8];
    StreamCursor_1425faa90 cursor;
};

int impl_StringUtil_AsciiCaseCompare(void* buffer);
uint64_t impl_StringUtil_CodePointLength(char* name);
void detail_FixedString_Append_8(StreamCursor_1425faa90* cursor, char* name, uint64_t value);

void bnet_InternalBNet_ClearUserBUID(StreamHolder_1425faa90* holder)
{
    StreamCursor_1425faa90* cursor = &holder->cursor;
    void* source = cursor->unk00;
    if (cursor->unk10 == source)
    {
        source = &cursor->unk20;
    }

    if (impl_StringUtil_AsciiCaseCompare(source) != 0)
    {
        return;
    }

    uint8_t* flag = &cursor->unk20;
    cursor->unk18 = 0;
    *flag = 0;
    cursor->unk08 = cursor->unk00;

    char* name = &DAT_142c4bb83;
    uint64_t hash = impl_StringUtil_CodePointLength(name);
    detail_FixedString_Append_8(cursor, name, hash);
}
}   // namespace f4m_1425faa90

// @f4 0x1425faae0
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_1425faaf0 {
class CallbackWrapper_1425faaf0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425faaf0Ptr
{
public:
    ~CallbackWrapper_1425faaf0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425faaf0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425faaf0*);
};

CallbackWrapper_1425faaf0Ptr bnet_CallbackFactory_Create(const CallbackWrapper_1425faaf0& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(CallbackWrapper_1425faaf0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425faaf0.
class CallbackWrapper_1425faaf0
{
public:
    virtual bnet_UniquePtr_dtor_3 Clone() const;
};

// src: PDB 1.10.155 0x1425faaf0
bnet_UniquePtr_dtor_3 CallbackWrapper_1425faaf0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1425faaf0

// @f4 0x1425fab40
// ?Count@Composite@_detail@bnet@@IEBA_KXZ
namespace f4m_1425fab50 {
class FUN_1425fab50_Part
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual int64_t GetSize(); // 0x28
};

// Reasoned: the part's size (virtual 0x38 then 0x28) plus the extra size (0x38).
class FUN_1425fab50_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual FUN_1425fab50_Part* GetPart(); // 0x38

    int64_t detail_Composite_Count();

    uint8_t unk08[0x30];
    int64_t extra; // 0x38
};

int64_t FUN_1425fab50_Object::detail_Composite_Count()
{
    FUN_1425fab50_Part* part = GetPart();
    int64_t e = extra;
    return part->GetSize() + e;
}
}   // namespace f4m_1425fab50

// @f4 0x1425fab70
// ?DoAbort@?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@MEAAXXZ
namespace f4m_1425fab80 {
__declspec(noalias) void detail_implComposite_JobLock(void* self, void* __restrict out);
void detail_Composite_DoAbort(void* self);
void impl_WinSRWMutex_unlock(void* lock);

struct Guard {
    void* state;
    Guard(void* self) { detail_implComposite_JobLock(self, &state); }
    ~Guard() { if (state) impl_WinSRWMutex_unlock(state); }
};

void detail_implComposite_DoAbort(void* self)
{
    Guard guard(self);
    detail_Composite_DoAbort(self);
}
}   // namespace f4m_1425fab80

// @f4 0x1425fabb0
// ?DoIsCompleted@?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@MEBA_NXZ
namespace f4m_1425fabc0 {
void detail_implComposite_JobSharedLock(const void* self, void* lock);
bool detail_Composite_DoIsCompleted(const void* self);
void impl_WinSRWMutex_unlock_shared(void* lockPtr);

namespace bnet {
    namespace ta {
        struct ThreadSafe {};
    }

    namespace _detail {
        struct ScopedLock {
            void* ptr;
            ScopedLock(const void* owner) {
                detail_implComposite_JobSharedLock(owner, this);
            }
            ~ScopedLock() {
                if (ptr != nullptr) {
                    impl_WinSRWMutex_unlock_shared(ptr);
                }
            }
        };

        template <class T>
        class implComposite {
        public:
            virtual void v0() = 0;
            virtual void v1() = 0;
            virtual void v2() = 0;
            virtual void v3() = 0;
            virtual void v4() = 0;
            // src: RTTI (virtual slot 5 on bnet::_detail::implComposite<bnet::ta::ThreadSafe>)
            virtual bool detail_implComposite_DoIsCompleted();
        };

        template <class T>
        bool implComposite<T>::detail_implComposite_DoIsCompleted() {
            ScopedLock lock(this);
            return detail_Composite_DoIsCompleted(this);
        }
    }
}

template bool bnet::_detail::implComposite<bnet::ta::ThreadSafe>::detail_implComposite_DoIsCompleted();
}   // namespace f4m_1425fabc0

// @f4 0x1425fabf0
// ?DoIsCompleted@JobProcessorCollection@bnet@@MEBA_NXZ
namespace f4m_1425fac00 {
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void detail_implComposite_JobSharedLock(Record*,Guard*);
extern bool detail_Composite_DoIsCompleted(Record*);
extern void impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { detail_implComposite_JobSharedLock(object,this); } ~Guard() { if(lock) impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_JobProcessorCollection_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=detail_Composite_DoIsCompleted(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
}   // namespace f4m_1425fac00

// @f4 0x1425fac60
// ?DoPump@?$Parallel@UThreadSafe@ta@bnet@@UNoErrorPropagation@23@@bnet@@MEAAXXZ
namespace f4m_1425fac70 {
struct Guard; class Record;
struct Entry { void* job; unsigned __int64 state; };
extern void detail_implComposite_JobLock(Record*,Guard*);
extern void detail_Composite_DoPump(Record*);
extern void impl_WinSRWMutex_unlock(void*);
extern Entry* detail_Composite_End(Record*);
extern void bnet_Job_Pump(void*);
struct Guard { void* lock; Guard(Record* r){detail_implComposite_JobLock(r,this);} ~Guard(){if(lock) impl_WinSRWMutex_unlock(lock);} };
class Record { public:
 virtual void method0(); virtual void method1(); virtual void method2(); virtual void method3(); virtual void method4(); virtual void method5(); virtual void Finish();
 unsigned __int64 field08,field10,field18; Entry* first; Entry* allocation; unsigned __int64 field30,field38; Entry local[1];
};
void bnet_Parallel_DoPump(Record* object) {
 { Guard guard(object); detail_Composite_DoPump(object); }
 Entry* item=object->first==object->allocation ? object->local : object->first;
 for(;item!=detail_Composite_End(object);++item) bnet_Job_Pump(item->job);
 object->Finish();
}
}   // namespace f4m_1425fac70

// @f4 0x1425facf0
// ?DoPump@?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@MEAAXXZ
namespace f4m_1425fad00 {
__declspec(noalias) void detail_implComposite_JobLock(void* self, void* __restrict out);
unsigned int detail_Composite_DoPump(void* self);
void impl_WinSRWMutex_unlock(void* lock);

struct Guard {
    void* state;
    Guard(void* self) { detail_implComposite_JobLock(self, &state); }
    ~Guard() { if (state) impl_WinSRWMutex_unlock(state); }
};

void detail_implComposite_DoPump(void* self)
{
    Guard guard(self);
    detail_Composite_DoPump(self);
}
}   // namespace f4m_1425fad00

// @f4 0x1425fae00
// ?HasOpenJobs@JobProcessorCollection@bnet@@QEAA_NXZ
namespace f4m_1425fae10 {
// The part of an object's virtual table this routine reaches.  src: reasoned name
struct Vtbl
{
    char pad000[0x28];
    size_t (*m_pfn28)(void* aSelf);  // 0x28
    char pad030[0x08];
    void* (*m_pfn38)(void* aSelf);   // 0x38
};

// The object being measured.  src: reasoned name
struct Self
{
    Vtbl* m_pVtbl;  // 0x00
    char pad008[0x30];
    size_t m_p38;   // 0x38
};

// Reports whether the measured size is non-zero.
// src: reasoned name
bool bnet_JobProcessorCollection_HasOpenJobs(Self* self)
{
    void* obj = self->m_pVtbl->m_pfn38(self);
    size_t offset = self->m_p38;
    size_t value = ((Vtbl*)*(void**)obj)->m_pfn28(obj);
    return (value + offset) != 0;
}
}   // namespace f4m_1425fae10

// @f4 0x1425fae30
// ?HasOpenJobs@Network@bnet@@QEAA_NXZ
namespace f4m_1425fae40 {
struct Node
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
    virtual void unknown018();
    virtual bool unknown020();
};

struct BigObject
{
    uint8_t unknown000[0x450];
    SubObject unknown450;
};

bool bnet_Network_HasOpenJobs(BigObject* object)
{
    SubObject* sub = &object->unknown450;
    if (sub->unknown020())
    {
        Node* node = sub->unknown010();
        if (node->unknown000 == node->unknown008)
            return false;
    }
    return true;
}
}   // namespace f4m_1425fae40

// @f4 0x1425faed0
// ?JobLock@?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@IEBA?AV?$ScopedMutex@VWinSRWMutex@_impl@bnet@@@_impl@3@XZ
namespace f4m_1425faee0 {
extern "C" void impl_WinSRWMutex_lock(void* apLock);

struct Mutex { char pad00[8]; };
struct Holder { char pad00[0xe0]; Mutex lock; };
struct Result { Mutex* ptr; };

struct ZeroLocal { volatile int value; char pad[12]; };

// src: PDB 1.10.155
Result* detail_implComposite_JobLock(Holder* self, Result* out)
{
    Mutex* lock = &self->lock;
    ZeroLocal zero;
    zero.value = 0;
    out->ptr = lock;
    if (lock != 0)
        impl_WinSRWMutex_lock(lock);
    return out;
}
}   // namespace f4m_1425faee0

// @f4 0x1425faf00
// ?JobSharedLock@?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@IEBA?AV?$ScopedSharedMutex@VWinSRWMutex@_impl@bnet@@@_impl@3@XZ
namespace f4m_1425faf10 {
extern "C" void impl_WinSRWMutex_lock_shared(void* apLock);

struct Mutex { char pad00[8]; };
struct Holder { char pad00[0xe0]; Mutex lock; };
struct Result { Mutex* ptr; };

struct ZeroLocal { volatile int value; char pad[12]; };

// src: PDB 1.10.155
Result* detail_implComposite_JobSharedLock(Holder* self, Result* out)
{
    Mutex* lock = &self->lock;
    ZeroLocal zero;
    zero.value = 0;
    out->ptr = lock;
    if (lock != 0)
        impl_WinSRWMutex_lock_shared(lock);
    return out;
}
}   // namespace f4m_1425faf10

// @f4 0x1425fafb0
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_1425fafc0 {
class CallbackWrapper_1425fafc0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_3
{
public:
    ~bnet_UniquePtr_dtor_3();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425fafc0Ptr
{
public:
    ~CallbackWrapper_1425fafc0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425fafc0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425fafc0*);
};

CallbackWrapper_1425fafc0Ptr bnet_CallbackFactory_Create_2(CallbackWrapper_1425fafc0& source);
bnet_UniquePtr_dtor_3 impl_UniquePtrFactory_StaticCast(CallbackWrapper_1425fafc0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425fafc0.
class CallbackWrapper_1425fafc0
{
public:
    virtual bnet_UniquePtr_dtor_3 MakePtr();
};

// src: PDB 1.10.155 0x1425fafc0
bnet_UniquePtr_dtor_3 CallbackWrapper_1425fafc0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_1425fafc0

// @f4 0x1425fb020
// ?Pump@InternalBNet@bnet@@QEAAXXZ
namespace f4m_1425fb030 {
class LoadQueue {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool IsDone();
};

struct WorldLoader {
    void bnet_Network_Pump();
    void bnet_Network_Terminate();
    void bnet_InternalBNet_State_TerminatingJobs();
    void bnet_InternalBNet_State_TerminatingUserProcessors();
    void bnet_InternalBNet_Pump();

    uint8_t unk00[0x1b260];
    uint32_t state;
    uint8_t unk1b264[0x138c];
    LoadQueue queue;
};

// Advances the loader state machine.
void WorldLoader::bnet_InternalBNet_Pump() {
    switch (state) {
    case 0:
    case 4:
        bnet_Network_Pump();
        break;
    case 1:
        bnet_InternalBNet_State_TerminatingUserProcessors();
        break;
    case 2:
        bnet_InternalBNet_State_TerminatingJobs();
        break;
    case 3:
        bnet_Network_Pump();
        if (queue.IsDone()) {
            state = 4;
            bnet_Network_Terminate();
        }
        break;
    }
}
}   // namespace f4m_1425fb030

// @f4 0x1425fb4c0
// ?State_TerminatingJobQueue@InternalBNet@bnet@@AEAAXXZ
namespace f4m_1425fb4d0 {
uint64_t bnet_Network_Pump();
class DispatchInterface1425fb4d0_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t bnet_Network_Terminate(uint64_t);

uint64_t bnet_InternalBNet_State_TerminatingJobQueue(uint64_t arg1)
{
    bnet_Network_Pump();
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1425fb4d0_18*>(arg1 + 0x1c5f0)->Invoke();
    if (static_cast<uint8_t>(callResult2) == 0) {
        return callResult2;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x1b260) = 4;
    return bnet_Network_Terminate(arg1);
}
}   // namespace f4m_1425fb4d0

// @f4 0x1425fb500
// ?State_TerminatingJobs@InternalBNet@bnet@@AEAAXXZ
namespace f4m_1425fb510 {
extern "C" void bnet_Network_Pump(void* self);
extern "C" void bnet_Job_Abort(void* self);
extern "C" __declspec(dllimport) long long _Xtime_get_ticks();

struct Cls_1425fb510 {
    uint8_t unk00[0x450];
    uint8_t unk450[0x1b260 - 0x450];
    uint32_t unk_1b260;
    uint8_t unk_1b264[0x1c5f0 - 0x1b264];
    uint8_t unk_1c5f0[0x1c628 - 0x1c5f0];
    long long unk_1c628;
    uint8_t unk_1c630[0x1c7c8 - 0x1c630];
    long long unk_1c7c8;
};

extern "C" void bnet_InternalBNet_State_TerminatingJobs(Cls_1425fb510* self)
{
    bnet_Network_Pump(self);

    void** vtbl = *reinterpret_cast<void***>(self->unk_1c5f0);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl[7])(self->unk_1c5f0);

    long long base = self->unk_1c628;
    void** vtbl2 = *reinterpret_cast<void***>(obj);
    long long val = reinterpret_cast<long long(*)(void*)>(vtbl2[5])(obj);
    if (val + base != 0) {
        goto checkTime;
    }

    {
        void** vtbl3 = *reinterpret_cast<void***>(self->unk450);
        if (!reinterpret_cast<bool(*)(void*)>(vtbl3[4])(self->unk450)) {
            goto checkTime;
        }
        void** vtbl4 = *reinterpret_cast<void***>(self->unk450);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl4[2])(self->unk450);
        if (*reinterpret_cast<void**>(r) == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
            goto doReset;
        }
    }

checkTime:
    if (self->unk_1c7c8 >= _Xtime_get_ticks()) {
        return;
    }

doReset:
    self->unk_1b260 = 3;
    bnet_Job_Abort(self->unk_1c5f0);
}
}   // namespace f4m_1425fb510

// @f4 0x1425fb5c0
// ?State_TerminatingUserProcessors@InternalBNet@bnet@@AEAAXXZ
namespace f4m_1425fb5d0 {
extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int64_t DAT_1438b6b40;

class Peer_1425fb5d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsReady();     // 0x28
};

struct Client_1425fb5d0 {
    char pad0[0x1a950];
    Peer_1425fb5d0 peer;
    char pad1[0x1b260 - 0x1a950 - sizeof(Peer_1425fb5d0)];
    int state;
    char pad2[0x1c7c8 - 0x1b264];
    int64_t deadline;
};

void bnet_Network_Pump(Client_1425fb5d0* c);
void bnet_InternalBNet_LogTermination(Client_1425fb5d0* c);

void bnet_InternalBNet_State_TerminatingUserProcessors(Client_1425fb5d0* self) {
    bnet_Network_Pump(self);
    if (self->peer.IsReady()) {
        bnet_InternalBNet_LogTermination(self);
        self->state = 2;
        self->deadline = _Xtime_get_ticks() + DAT_1438b6b40 * 10000;
    }
}
}   // namespace f4m_1425fb5d0

// @f4 0x1425fb7f0
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_ede56f28efebb3c2d40cf8b19f53b40e>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425fb800 {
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
}   // namespace f4m_1425fb800

// @f4 0x1425fb830
// ?reset@?$UniquePtr@VUserProcessor@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425fb840 {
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
}   // namespace f4m_1425fb840
