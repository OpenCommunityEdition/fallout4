#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>
#include <chrono>
#include <vector>

// @f4 0x1425de1f0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425de200 {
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
}   // namespace f4m_1425de200

// @f4 0x1425de220
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425de230 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143049988[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425de230 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425de230 {
    size_t status;
    uint64_t state;
    RespText_1425de230<0x208> textBuf;
    RespText_1425de230<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425de230 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1425de230 resp;

    CallbackBase_1425de230(const CallbackBase_1425de230& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425de230 : CallbackBase_1425de230 {
    DerivedCB_1425de230(const CallbackBase_1425de230& o)
        : CallbackBase_1425de230(o)
    {
        vtbl = DAT_143049988;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425de230 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425de230(const CallbackBase_1425de230* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425de230::CallbackHandle_1425de230(const CallbackBase_1425de230* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create(this, new (src, a3, a4, 0) DerivedCB_1425de230(*src));
}
}   // namespace f4m_1425de230

// @f4 0x1425de2c0
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_1425de2d0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143049988[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425de2d0 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425de2d0 {
    size_t status;
    uint64_t state;
    RespText_1425de2d0<0x208> textBuf;
    RespText_1425de2d0<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425de2d0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t fn;
    HttpResp_1425de2d0 resp;

    CallbackBase_1425de2d0(const CallbackBase_1425de2d0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), fn(o.fn)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425de2d0 : CallbackBase_1425de2d0 {
    DerivedCB_1425de2d0(const CallbackBase_1425de2d0& o)
        : CallbackBase_1425de2d0(o)
    {
        vtbl = DAT_143049988;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425de2d0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425de2d0(const CallbackBase_1425de2d0* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet CallbackWrapper, then registers it.
CallbackHandle_1425de2d0::CallbackHandle_1425de2d0(const CallbackBase_1425de2d0* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create(this, new (src, a3, a4, 0) DerivedCB_1425de2d0(*src));
}
}   // namespace f4m_1425de2d0

// @f4 0x1425de360
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425de370 {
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
}   // namespace f4m_1425de370

// @f4 0x1425de390
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackW
namespace f4m_1425de3a0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143049950[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create_2(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425de3a0 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425de3a0 {
    size_t status;
    uint64_t state;
    RespText_1425de3a0<0x208> textBuf;
    RespText_1425de3a0<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425de3a0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1425de3a0 resp;

    CallbackBase_1425de3a0(const CallbackBase_1425de3a0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425de3a0 : CallbackBase_1425de3a0 {
    DerivedCB_1425de3a0(const CallbackBase_1425de3a0& o)
        : CallbackBase_1425de3a0(o)
    {
        vtbl = DAT_143049950;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425de3a0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425de3a0(const CallbackBase_1425de3a0* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425de3a0::CallbackHandle_1425de3a0(const CallbackBase_1425de3a0* src, void* a3, void* a4)
{
    impl_UniquePtrFactory_Create_2(this, new (src, a3, a4, 0) DerivedCB_1425de3a0(*src));
}
}   // namespace f4m_1425de3a0

// @f4 0x1425de430
// ??$Create@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackWrap
namespace f4m_1425de440 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143049950[];
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void impl_UniquePtrFactory_Create_2(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425de440 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1425de440 {
    size_t len;
    char text[0x208];

    HdrBuf_1425de440() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1425de440 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1425de440<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1425de440(const CallbackBase_1425de440& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425de440 : CallbackBase_1425de440 {
    HdrBuf_1425de440 headerBuf;

    DerivedCB_1425de440(const CallbackBase_1425de440& o)
        : CallbackBase_1425de440(o)
    {
        vtbl = DAT_143049950;
    }
};


struct CallbackHandle_1425de440 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425de440(const CallbackBase_1425de440* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1425de440::CallbackHandle_1425de440(const CallbackBase_1425de440* src, void* a3, void* a4) {
    void* mem = impl_Memory_s_allocator(sizeof(DerivedCB_1425de440), src, a3, a4, 0);
    DerivedCB_1425de440* p = mem ? new (mem) DerivedCB_1425de440(*src) : 0;
    impl_UniquePtrFactory_Create_2(this, p);
}
}   // namespace f4m_1425de440

// @f4 0x1425de4d0
// ??$Create@VLogoutFlow@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VLogoutFlow@bnet@@@2@PEAVLogoutFlow@2@@Z
namespace f4m_1425de4e0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter_3(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create_3(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter_3);
}
}   // namespace f4m_1425de4e0

// @f4 0x1425de530
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425de540 {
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
}   // namespace f4m_1425de540

// @f4 0x1425de560
// ??$Delete@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425de570 {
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
}   // namespace f4m_1425de570

// @f4 0x1425de590
// ??$Delete@VLogoutFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVLogoutFlow@2@@Z
namespace f4m_1425de5a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425de5a0

// @f4 0x1425de5c0
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_1425de5d0 {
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
}   // namespace f4m_1425de5d0

// @f4 0x1425de5f0
// ??$Deleter@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackWrapper@V?$Callback@U
namespace f4m_1425de600 {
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
}   // namespace f4m_1425de600

// @f4 0x1425de620
// ??$Deleter@VLogoutFlow@bnet@@@Memory@_impl@bnet@@SAXPEAVLogoutFlow@2@@Z
namespace f4m_1425de630 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_3(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425de630

// @f4 0x1425de650
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@b
namespace f4m_1425de660 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_143049988[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_143049988;
    return self;
}
}   // namespace f4m_1425de660

// @f4 0x1425de6a0
// ??$MakeCallback@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@YA?AV?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@b
namespace f4m_1425de6b0 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_143049950[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* bnet_MakeCallback_2(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_143049950;
    return self;
}
}   // namespace f4m_1425de6b0

// @f4 0x1425de6f0
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_1425de700 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_143049988[];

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
struct HttpResponseCallbackWrapper_bcae189c : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_bcae189c(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_143049988;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_bcae189c* CreateHttpResponseWrapper_bcae189c(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_bcae189c(*callback);
}
}   // namespace f4m_1425de700

// @f4 0x1425de760
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425de770 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_143049988[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_143049988; }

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
}   // namespace f4m_1425de770

// @f4 0x1425de7e0
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback
namespace f4m_1425de7f0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_143049950[];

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
struct HttpResponseCallbackWrapper_c211967a : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return impl_Memory_s_allocator(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_c211967a(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_143049950;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_c211967a* CreateHttpResponseWrapper_c211967a(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_c211967a(*callback);
}
}   // namespace f4m_1425de7f0

// @f4 0x1425de850
// ??$New@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackWrapper@V?$Callback@Uv
namespace f4m_1425de860 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate impl_Memory_s_allocator;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_143049950[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_143049950; }

    ResponseCallbackWrapper* impl_Memory_New_2() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::impl_Memory_New_2() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = impl_Memory_s_allocator(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_1425de860

// @f4 0x1425de8d0
// ??$New@VLogoutFlow@bnet@@AEBVUser@2@VGlobalInfo@2@AEAVNetwork@2@VOnOperationCompleted@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVLogoutFlow@2@AEBVUser@2@$$
namespace f4m_1425de8e0 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// src: reasoned (f4blk_1425d0000 staging obj)
namespace bnet_LogoutFlow_ctor {
typedef struct { void* m_pad; void* m_payload; } ObjView;
struct Obj {
    Obj(void* a1, void* a2, void* a3, void* a4, void* a5);
};
}

void* impl_Memory_New_3(void* a1, void* a2, void* a3, void* a4, void* a5)
{
    return new (impl_Memory_s_allocator(0x170)) bnet_LogoutFlow_ctor::Obj(
        a1, a2, a3 ? (void*)&((bnet_LogoutFlow_ctor::ObjView*)a3)->m_payload : 0, a4, a5);
}
}   // namespace f4m_1425de8e0

// @f4 0x1425de970
// ??$New@VLogoutFlow@bnet@@VOnOperationCompleted@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Memory@_impl@bnet@@SAPEAVLogoutFlow@2@$$QEAVOnOperationCompleted@2@AEBV?$Callback@Uvoid_t@
namespace f4m_1425de980 {
extern void* (*impl_Memory_s_allocator)(size_t size);

class Object_FUN_142614a10
{
public:
    Object_FUN_142614a10(void* a, void* b);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char data[0x170];
};

Object_FUN_142614a10* impl_Memory_New_4(void* a, void* b)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_142614a10))) Object_FUN_142614a10(a, b);
}
}   // namespace f4m_1425de980

// @f4 0x1425de9d0
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@
namespace f4m_1425de9e0 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> bnet_UniquePtr_StaticCast(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    return UniquePtr<void>(UniquePtr<void>(ptr.Release(), newDeleter));
}
}   // namespace f4m_1425de9e0

// @f4 0x1425dea00
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@
namespace f4m_1425dea10 {
extern const char impl_Memory_Deleter_4[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, impl_Memory_Deleter_4, key, 0);
    return self;
}
}   // namespace f4m_1425dea10

// @f4 0x1425dea30
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@
namespace f4m_1425dea40 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> bnet_UniquePtr_StaticCast_2(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    return UniquePtr<void>(UniquePtr<void>(ptr.Release(), newDeleter));
}
}   // namespace f4m_1425dea40

// @f4 0x1425dea60
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@
namespace f4m_1425dea70 {
extern const char impl_Memory_Deleter_4[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, impl_Memory_Deleter_4, key, 0);
    return self;
}
}   // namespace f4m_1425dea70

// @f4 0x1425def60
// ??0InternalUser@bnet@@QEAA@XZ
namespace f4m_1425def70 {
namespace bnet {
template<unsigned storageBytes>
struct UserString {
    std::vector<char> overflow;
    unsigned __int64 localSize;
    char storage[storageBytes];

    UserString() : localSize(0) {
        storage[localSize] = 0;
        overflow.clear();
    }
};

struct UserAccountDetails {
    UserString<64> identity;
    UserString<32> platform;
    UserString<40> externalId;
    UserString<40> displayName;
};

struct InternalUser : std::enable_shared_from_this<InternalUser> {
    UserString<40> accountId;
    UserString<40> profileId;
    UserString<64> userName;
    UserString<1104> credentials;
    unsigned platformType;
    UserString<2000> platformTicket;
    unsigned __int64 accountHandle;
    unsigned __int64 platformHandle;
    UserAccountDetails details;
    UserString<1800> accessToken;
    std::atomic<long> state;
    unsigned __int64 sessionHandle;
    UserString<40> sessionId;
    std::chrono::system_clock::time_point updated;

    InternalUser();
};

// src: RTTI from the shared-pointer allocation that constructs InternalUser
InternalUser::InternalUser()
    : platformType(6), accountHandle(0), platformHandle(0), state(0),
      updated(std::chrono::system_clock::now()) {}
}
}   // namespace f4m_1425def70

// @f4 0x1425df290
// ??1?$FixedString@$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425df2a0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df2a0

// @f4 0x1425df2c0
// ??1?$FixedString@$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425df2d0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df2d0

// @f4 0x1425df2f0
// ??1?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425df300 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor_3(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df300

// @f4 0x1425df320
// ??1?$FixedString@D$0EEM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425df330 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df330

// @f4 0x1425df350
// ??1?$FixedString@D$0HAI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425df360 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df360

// @f4 0x1425df380
// ??1?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425df390 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_3(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df390

// @f4 0x1425df3b0
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425df3c0 {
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
}   // namespace f4m_1425df3c0

// @f4 0x1425df3f0
// ??1?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425df400 {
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
}   // namespace f4m_1425df400

// @f4 0x1425df430
// ??1?$UniquePtr@VLogoutFlow@bnet@@@bnet@@QEAA@XZ
namespace f4m_1425df440 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425df440

// @f4 0x1425df4f0
// ??1AccessToken@bnet@@QEAA@XZ
namespace f4m_1425df500 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_AccessToken_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df500

// @f4 0x1425df520
// ??1CdpAccessToken@bnet@@QEAA@XZ
namespace f4m_1425df530 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_CdpAccessToken_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df530

// @f4 0x1425df550
// ??1SessionExternalAccountInfo@bnet@@QEAA@XZ
namespace f4m_1425df560 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
    uint8_t unknown18[72];
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint8_t unknown78[40];
    uint64_t fielda0;
    uint64_t fielda8;
    uint64_t fieldb0;
    uint8_t unknownb8[48];
    uint64_t fielde8;
    uint64_t fieldf0;
    uint64_t fieldf8;
};

void bnet_SessionExternalAccountInfo_dtor(ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->fielde8;
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        typed1->fielde8 = static_cast<uint64_t>(0);
        typed1->fieldf0 = static_cast<uint64_t>(0);
        typed1->fieldf8 = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = typed1->fielda0;
    if (!(value541 == 0)) {
        DAT_1465a34c0(value541);
        typed1->fielda0 = static_cast<uint64_t>(0);
        typed1->fielda8 = static_cast<uint64_t>(0);
        typed1->fieldb0 = static_cast<uint64_t>(0);
    }
    const uint64_t value931 = typed1->field60;
    if (!(value931 == 0)) {
        DAT_1465a34c0(value931);
        typed1->field60 = static_cast<uint64_t>(0);
        typed1->field68 = static_cast<uint64_t>(0);
        typed1->field70 = static_cast<uint64_t>(0);
    }
    const uint64_t value1201 = typed1->field0;
    if (!(value1201 == 0)) {
        DAT_1465a34c0(value1201);
        typed1->field0 = static_cast<uint64_t>(0);
        typed1->field8 = static_cast<uint64_t>(0);
        typed1->field10 = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_1425df560

// @f4 0x1425df5f0
// ??1Token@Session@bnet@@QEAA@XZ
namespace f4m_1425df600 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void Session_Token_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425df600

// @f4 0x1425df620
// ??1User@bnet@@QEAA@XZ
namespace f4m_1425df630 {
struct RefCountBase_1425df630
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long uses;
    volatile long weaks;
};

struct SharedPtr_1425df630
{
    RefCountBase_1425df630* m_rep;
    ~SharedPtr_1425df630()
    {
        RefCountBase_1425df630* rep = m_rep;
        if (rep)
        {
            if (_InterlockedDecrement(&rep->uses) == 0)
            {
                rep->Destroy();
                if (_InterlockedDecrement(&rep->weaks) == 0)
                    rep->DeleteThis();
            }
        }
    }
};

class Object_FUN_1425df630;
void bnet_User_Logout(Object_FUN_1425df630* self);

class ObjectState_1425df630
{
public:
    ~ObjectState_1425df630() {}

    void* m_field0;
    SharedPtr_1425df630 m_ptr;
};

class Object_FUN_1425df630 : public ObjectState_1425df630
{
public:
    ~Object_FUN_1425df630();
};

Object_FUN_1425df630::~Object_FUN_1425df630()
{
    bnet_User_Logout(this);
}
}   // namespace f4m_1425df630

// @f4 0x1425df720
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425df730 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI CallbackWrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteCallbackWrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_1425df730

// @f4 0x1425df750
// ??_G?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@UEAAPEAXI@Z
namespace f4m_1425df760 {
struct DispatchReleaser1425df760 { const void* dispatch; };
extern const char DAT_143038348[];
void op_delete(DispatchReleaser1425df760* self);

DispatchReleaser1425df760* FUN_1425df750(DispatchReleaser1425df760* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425df760

// @f4 0x1425df7b0
// ?Clone@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseI
namespace f4m_1425df7c0 {
class CallbackWrapper_1425df7c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425df7c0Ptr
{
public:
    ~CallbackWrapper_1425df7c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425df7c0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425df7c0*);
};

CallbackWrapper_1425df7c0Ptr bnet_CallbackFactory_Create(const CallbackWrapper_1425df7c0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast(CallbackWrapper_1425df7c0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1425df7c0.
class CallbackWrapper_1425df7c0
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x1425df7c0
bnet_UniquePtr_dtor_4 CallbackWrapper_1425df7c0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_1425df7c0

// @f4 0x1425dfd50
// ?Logout@User@bnet@@QEAA?AVAsyncOperationProxy@2@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@2@@Z
namespace f4m_1425dfd60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void bnet_InternalUser_Logout(unsigned __int64, unsigned __int64, Object*, unsigned __int64, unsigned int);

unsigned __int64 bnet_User_Logout_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	bnet_InternalUser_Logout(apThis->u0, auiArg1, apThis, auiArg2, 0);
	return auiArg1;
}
}   // namespace f4m_1425dfd60

// @f4 0x1425dfe50
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_1425dfe60 {
class CallbackWrapper_1425dfe60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425dfe60Ptr
{
public:
    ~CallbackWrapper_1425dfe60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425dfe60* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425dfe60*);
};

CallbackWrapper_1425dfe60Ptr bnet_CallbackFactory_Create_2(CallbackWrapper_1425dfe60& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast(CallbackWrapper_1425dfe60Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425dfe60.
class CallbackWrapper_1425dfe60
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x1425dfe60
bnet_UniquePtr_dtor_4 CallbackWrapper_1425dfe60::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(*this));
}
}   // namespace f4m_1425dfe60

// @f4 0x1425dfeb0
// ?MakePtr@?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_1425dfec0 {
class CallbackWrapper_1425dfec0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1425dfec0Ptr
{
public:
    ~CallbackWrapper_1425dfec0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1425dfec0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1425dfec0*);
};

CallbackWrapper_1425dfec0Ptr bnet_CallbackFactory_Create_3(CallbackWrapper_1425dfec0& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast_2(CallbackWrapper_1425dfec0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1425dfec0.
class CallbackWrapper_1425dfec0
{
public:
    virtual bnet_UniquePtr_dtor_4 MakePtr();
};

// src: PDB 1.10.155 0x1425dfec0
bnet_UniquePtr_dtor_4 CallbackWrapper_1425dfec0::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_1425dfec0

// @f4 0x1425e0020
// ?_Decref@_Ref_count_base@std@@QEAAXXZ
namespace f4m_1425e0030 {
struct RefCounted_1425e0030 {
    virtual void FUN_0000();
    virtual void FUN_0008();
    volatile long refCount08;
    volatile long refCount0c;
};

extern "C" void std_Ref_count_base_Decref(RefCounted_1425e0030* self)
{
    if (_InterlockedDecrement(&self->refCount08) == 0) {
        self->FUN_0000();
        if (_InterlockedDecrement(&self->refCount0c) == 0) {
            self->FUN_0008();
        }
    }
}
}   // namespace f4m_1425e0030

// @f4 0x1425e02b0
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_bcae189c2ac764aa6f3e67710cd5d9f3>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425e02c0 {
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
}   // namespace f4m_1425e02c0

// @f4 0x1425e02f0
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_c211967adeece705f7f006a03cf00ecb>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425e0300 {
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
}   // namespace f4m_1425e0300

// @f4 0x1425e0330
// ?reset@?$UniquePtr@VLogoutFlow@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425e0340 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425e0340
