#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include <utility>
#include <stdarg.h>
#include <cstdarg>

// @f4 0x142615380
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bn
namespace f4m_142615390 {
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
}   // namespace f4m_142615390

// @f4 0x1426153b0
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bn
namespace f4m_1426153c0 {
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
    class ChunkedUploadFlow;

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
    typedef CallbackBind<HttpResponseCallback, ChunkedUploadFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle impl_UniquePtrFactory_Create(bnet::HttpResponseCallback* callback);

// Copies a bound ChunkedUploadFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create(const bnet::ChunkedUploadCallback& callback)
{
    return impl_UniquePtrFactory_Create(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_1426153c0

// @f4 0x142615470
// ??$Create@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_
namespace f4m_142615480 {
struct UploadCallback;
struct CallbackAllocator;
struct CallbackStorage;

struct CallbackBinding
{
    UploadCallback* callback;
    void (*destroy)(UploadCallback*);
};

UploadCallback* impl_Memory_New(const UploadCallback* source, const UploadCallback* prototype,
                             CallbackAllocator* allocator, CallbackStorage* storage, uint32_t flags);
CallbackBinding* impl_UniquePtrFactory_Create(CallbackBinding* binding, UploadCallback* callback);

CallbackBinding* bnet_CallbackFactory_Create_2(CallbackBinding* binding, const UploadCallback* source,
                             CallbackAllocator* allocator, CallbackStorage* storage)
{
    UploadCallback* callback = impl_Memory_New(source, source, allocator, storage, 0);
    impl_UniquePtrFactory_Create(binding, callback);
    return binding;
}
}   // namespace f4m_142615480

// @f4 0x1426154a0
// ??$Create@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@
namespace f4m_1426154b0 {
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
}   // namespace f4m_1426154b0

// @f4 0x1426154d0
// ??$Create@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@AEBV12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@
namespace f4m_1426154e0 {
extern void* (*impl_Memory_s_allocator)(size_t size);

namespace bnet {

class HttpResponseInfo;
class ChunkedUploadFlow;

template <class TKey, class TValue>
class Callback {
public:
    Callback(const Callback& other)
        : id(other.id),
          active(other.active),
          request(0),
          status(-1),
          body(0),
          hasBody(false),
          headers(0),
          hasHeaders(false) {}
    virtual ~Callback();

    uint64_t id;
    bool active;
    uint8_t pad11[0xf];
    void* request;
    int64_t status;
    uint64_t pad30;
    void* body;
    bool hasBody;
    uint8_t pad41[0x207];
    void* headers;
    bool hasHeaders;
    uint8_t pad251[0x1ff];
};

template <class TBase, class TOwner>
class CallbackBind : public TBase {
public:
    CallbackBind(const CallbackBind& other)
        : TBase(other), owner(other.owner), method(other.method), adjust(other.adjust) {}
    virtual ~CallbackBind();

    TOwner* owner;
    void* method;
    uint64_t adjust;
};

}

typedef bnet::CallbackBind<bnet::Callback<unsigned __int64, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> UploadCallback;

struct CallbackPtr {
    ~CallbackPtr();

    void* callback;
    void (*destroy)(void* callback);
};

CallbackPtr impl_UniquePtrFactory_Create_2(UploadCallback* callback);

// Clones a bound upload-progress callback into a new heap object and wraps it.
CallbackPtr bnet_CallbackFactory_Create_3(const UploadCallback& source) {
    void* memory = impl_Memory_s_allocator(sizeof(UploadCallback));
    UploadCallback* copy = memory ? new (memory) UploadCallback(source) : 0;
    return impl_UniquePtrFactory_Create_2(copy);
}
}   // namespace f4m_1426154e0

// @f4 0x142615590
// ??$Create@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@V12@@CallbackFactory@bnet@@SA?AV?$UniquePtr@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bn
namespace f4m_1426155a0 {
void* impl_Memory_New_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void impl_UniquePtrFactory_Create_2(void* self, void* value);

void* bnet_CallbackFactory_Create_4(void* self, void* input, void* settings, void* extra)
{
    void* value = impl_Memory_New_2(input, input, settings, extra, 0);
    impl_UniquePtrFactory_Create_2(self, value);
    return self;
}
}   // namespace f4m_1426155a0

// @f4 0x1426155c0
// ??$Create@VUgcChunkUploadResult@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUgcChunkUploadResult@bnet@@@2@PEAVUgcChunkUploadResult@2@@Z
namespace f4m_1426155d0 {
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
}   // namespace f4m_1426155d0

// @f4 0x142615640
// ??$Delete@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@_KVHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142615650 {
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
}   // namespace f4m_142615650

// @f4 0x142615670
// ??$Delete@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponse
namespace f4m_142615680 {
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
}   // namespace f4m_142615680

// @f4 0x1426156a0
// ??$Delete@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUpload
namespace f4m_1426156b0 {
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
}   // namespace f4m_1426156b0

// @f4 0x1426156d0
// ??$Delete@VUgcChunkUploadResult@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcChunkUploadResult@2@@Z
namespace f4m_1426156e0 {
extern void* DAT_1465a34c0;

void bnet_UgcChunkUploadResult_dtor(void* apArg1);

void impl_Memory_Delete_4(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcChunkUploadResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426156e0

// @f4 0x142615700
// ??$Deleter@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$Callback@_KVHttpResponseInfo@bnet@@@2@@Z
namespace f4m_142615710 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter_4(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142615710

// @f4 0x142615730
// ??$Deleter@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespons
namespace f4m_142615740 {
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
}   // namespace f4m_142615740

// @f4 0x142615760
// ??$Deleter@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@Memory@_impl@bnet@@SAXPEAV?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploa
namespace f4m_142615770 {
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
}   // namespace f4m_142615770

// @f4 0x142615790
// ??$Deleter@VUgcChunkUploadResult@bnet@@@Memory@_impl@bnet@@SAXPEAVUgcChunkUploadResult@2@@Z
namespace f4m_1426157a0 {
extern void* DAT_1465a34c0;

void bnet_UgcChunkUploadResult_dtor(void* apArg1);

void impl_Memory_Deleter_3(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_UgcChunkUploadResult_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426157a0

// @f4 0x1426157c0
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpRespo
namespace f4m_1426157d0 {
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
class ChunkedUploadFlow;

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

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* impl_Memory_New_3(const BoundCallback* callback)
{
    return new (impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_1426157d0

// @f4 0x142615860
// ??$New@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponse
namespace f4m_142615870 {
extern "C" {
    extern void* (__fastcall *impl_Memory_s_allocator)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_143051750[];
}

struct _142615870_Sub1 {
    uint64_t m00;
    _142615870_Sub1() : m00((uint64_t)-1) {}
};

struct _142615870_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142615870_Sub2() : m00(0), m08(0) {}
};

struct _142615870_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142615870_Sub1 s1;
    uint8_t pad28[8];
    _142615870_Sub2 s2;
    uint8_t pad40[0x200];
    _142615870_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return impl_Memory_s_allocator(sz);
    }

    _142615870_Base(_142615870_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142615870_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142615870_CallbackBind : public _142615870_Base {
    _142615870_Tail tail;

    _142615870_CallbackBind(_142615870_CallbackBind& o)
        : _142615870_Base(o)
    {
        vtbl = DAT_143051750;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142615870_CallbackBind* Clone_142615870();
};

_142615870_CallbackBind* _142615870_CallbackBind::Clone_142615870() {
    return new _142615870_CallbackBind(*this);
}
}   // namespace f4m_142615870

// @f4 0x142615910
// ??$New@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@AEBV12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUpl
namespace f4m_142615920 {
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
class ChunkedUploadFlow;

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

typedef bnet::CallbackBind<bnet::Callback<uint64_t, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* impl_Memory_New_4(const BoundCallback* callback)
{
    return new (impl_Memory_s_allocator(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_142615920

// @f4 0x1426159b0
// ??$New@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@V12@@Memory@_impl@bnet@@SAPEAV?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUpload
namespace f4m_1426159c0 {
extern "C" {
    extern void* (*const impl_Memory_s_allocator)(size_t);
    extern const void* DAT_1430516e0;
    extern const void* DAT_143051718;
}

// src: F4 staging obj f4blk_142610000_o2; name from FUN_ address (reasoned)
namespace bnet {
namespace _1426159c0 {

struct Callback {
    const void* vtable;         // 0x00
    uint64_t    f08;            // 0x08
    uint8_t     f10;            // 0x10
    uint8_t     pad11[7];       // 0x11
    uint64_t    f18;            // 0x18
    uint64_t    f20;            // 0x20
    uint64_t    f28;            // 0x28
    uint64_t    f30;            // 0x30
    uint64_t    f38;            // 0x38
    uint8_t     f40;            // 0x40
    uint8_t     pad41[0x207];   // 0x41..0x248
    uint64_t    f248;           // 0x248
    uint8_t     f250;           // 0x250
    uint8_t     pad251[0x1ff];  // -> 0x450
    uint64_t    f450;           // 0x450
    uint64_t    f458;           // 0x458
    uint64_t    f460;           // 0x460

    Callback(const Callback& o) {
        vtable = &DAT_1430516e0;
        f08   = o.f08;
        f10   = o.f10;
        f18   = o.f18;
        f20   = o.f20;
        uint64_t* p28 = &f28; *p28 = ~(uint64_t)0;
        f38   = 0;
        f40   = 0;
        f248  = 0;
        f250  = 0;
    }
};

struct CallbackBind : Callback {
    CallbackBind(const CallbackBind& o) : Callback(o) {
        vtable = &DAT_143051718;
        f450 = o.f450;
        f458 = o.f458;
        f460 = o.f460;
    }
};

} // namespace _1426159c0
} // namespace bnet

void* impl_Memory_New_2(void* src)
{
    typedef bnet::_1426159c0::CallbackBind CB;
    CB* p = new (impl_Memory_s_allocator(0x468)) CB(*(const CB*)src);
    return p;
}
}   // namespace f4m_1426159c0

// @f4 0x142615a70
// ??$New@VUgcCancelUploadRequest@bnet@@AEAVInternalUser@2@AEAVGlobalInfo@2@AEA_KV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@2@@Memory@_impl@bnet@@S
namespace f4m_142615a80 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

namespace bnet_UgcCancelUploadRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// impl_Memory_New_5: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* impl_Memory_New_5(void* a, void* b, void** c, void* d)
{
    return new (impl_Memory_s_allocator(0x22668)) bnet_UgcCancelUploadRequest_ctor::Obj(a, b, *c, d);
}
}   // namespace f4m_142615a80

// @f4 0x142615af0
// ??$New@VUgcChunkUploadRequest@bnet@@AEAVInternalUser@2@AEAVGlobalInfo@2@PEBDAEA_KAEA_KAEAPEBEAEA_KV?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@2@@Memory@_impl@bne
namespace f4m_142615b00 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned long long);

// impl_Memory_New_6: allocate a 0x22678-byte object from the big-object allocator
// and construct it in place, forwarding six caller arguments.
// src: reasoned from the allocator call and constructor forwarding sequence.
namespace bnet_UgcChunkUploadRequest_ctor {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h);
};
}

void* impl_Memory_New_6(void* p1, void* p2, void** p3, void** p4,
                    void** p5, void** p6, void** p7, void* p8)
{
    bnet_UgcChunkUploadRequest_ctor::Obj* o = new (impl_Memory_s_allocator(0x22678))
        bnet_UgcChunkUploadRequest_ctor::Obj(p1, p2, *p3, *p4, *p5, *p6, *p7, p8);
    return o;
}
}   // namespace f4m_142615b00

// @f4 0x142615bb0
// ??$New@VUgcChunkUploadResult@bnet@@W4Status@12@AEA_KAEA_KQEAVChunkedUploadFlow@2@AEAPEAVSharedMutex@_impl@2@@Memory@_impl@bnet@@SAPEAVUgcChunkUploadResult@2@$$QEAW4Status@32@AEA_K1$$QEBQEAVChunkedUplo
namespace f4m_142615bc0 {
extern void* (*impl_Memory_s_allocator)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Shared { uint8_t pad[8]; volatile long refs; };
struct Derived { uint8_t pad[0x1a0]; };

// src: reasoned
class Node28 {
public:
    Derived* p;
    int a;
    unsigned long long b;
    unsigned long long c;
    Shared* s;
    Node28(Derived* p_, int a_, unsigned long long b_, unsigned long long c_, Shared* s_) : p(p_), a(a_), b(b_), c(c_), s(s_) {
        _InterlockedExchangeAdd(&s->refs, 1);
    }
    static void* operator new(size_t size) throw() { return impl_Memory_s_allocator(size); }
};

// src: reasoned
Node28* impl_Memory_New_7(int* a, unsigned long long* b, unsigned long long* c, Derived** d, Shared** s) throw() {
    return new Node28(*d ? (Derived*)((char*)*d + 0x1a0) : 0, *a, *b, *c, *s);
}
}   // namespace f4m_142615bc0

// @f4 0x142615c40
// ??$New@VUgcChunkUploadResult@bnet@@W4Status@12@IAEA_KPEAVChunkedUploadFlow@2@AEAPEAVSharedMutex@_impl@2@@Memory@_impl@bnet@@SAPEAVUgcChunkUploadResult@2@$$QEAW4Status@32@$$QEAIAEA_K$$QEAPEAVChunkedUpl
namespace f4m_142615c50 {
extern void* (*impl_Memory_s_allocator)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Shared { uint8_t pad[8]; volatile long refs; };
struct Derived { uint8_t pad[0x1a0]; };

// src: reasoned
class Node28 {
public:
    Derived* p;
    int a;
    unsigned long long b;
    unsigned long long c;
    Shared* s;
    Node28(Derived* p_, int a_, unsigned b_, unsigned long long c_, Shared* s_) : p(p_), a(a_), b(b_), c(c_), s(s_) {
        _InterlockedExchangeAdd(&s->refs, 1);
    }
    static void* operator new(size_t size) throw() { return impl_Memory_s_allocator(size); }
};

// src: reasoned
Node28* impl_Memory_New_8(int* a, unsigned* b, unsigned long long* c, Derived** d, Shared** s) throw() {
    return new Node28(*d ? (Derived*)((char*)*d + 0x1a0) : 0, *a, *b, *c, *s);
}
}   // namespace f4m_142615c50

// @f4 0x142615cd0
// ??$New@VUgcChunkedUploadCompletionRequest@bnet@@AEAVInternalUser@2@AEAVGlobalInfo@2@AEA_KPEBDV?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@2@@Memor
namespace f4m_142615ce0 {
extern void* (*impl_Memory_s_allocator)(size_t);

class Object_FUN_142697730
{
public:
    Object_FUN_142697730(void* a, void* b, void* c, void* d, void* e);

    char data[0x22668];
};

Object_FUN_142697730* impl_Memory_New_9(void* a, void* b, void** c, void** d, void* e)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_142697730))) Object_FUN_142697730(a, b, *c, *d, e);
}
}   // namespace f4m_142615ce0

// @f4 0x142615d60
// ??$New@VUgcChunkedUploadInitiationRequest@bnet@@AEAVInternalUser@2@AEAVGlobalInfo@2@PEBDAEAV?$Optional@W4Platform@bnet@@$00@2@PEBDAEA_KV?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChu
namespace f4m_142615d70 {
// Bethesda.net request factory: allocates a 0x22668-byte request through the bnet allocation hook and constructs it
// in place from the caller's arguments (the optional id is passed on by value). Unknown name: placeholder kept.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: reasoned name (an optional 32-bit value: the value, then whether it is set)
    template <class T>
    class Optional
    {
    public:
        Optional(const Optional& arOther) : bHasValue(arOther.bHasValue)
        {
            if (bHasValue)
                value = arOther.value;
        }

        T value;          // 00
        bool bHasValue;   // 04
    };

    // The request class this factory builds (its constructor is unbound, so it is named after its address).
    namespace bnet_UgcChunkedUploadInitiationRequest_ctor
    {
        class Request
        {
        public:
            Request(void* apSession, void* apOwner, void* apContext, Optional<unsigned int> aId, void* apFirst,
                void* apSecond, void* apCallback);

            char data[0x22668];
        };
    }
    using bnet_UgcChunkedUploadInitiationRequest_ctor::Request;

    Request* impl_Memory_New_10(void* apSession, void* apOwner, void* const& arpContext, const Optional<unsigned int>& arId,
        void* const& arpFirst, void* const& arpSecond, void* apCallback)
    {
        return new (impl_Memory_s_allocator(sizeof(Request)))
            Request(apSession, apOwner, arpContext, arId, arpFirst, arpSecond, apCallback);
    }
}
}   // namespace f4m_142615d70

// @f4 0x142615e20
// ??$New@VUgcChunkedUploadInitiationRequest@bnet@@AEBVInternalUser@2@AEAVGlobalInfo@2@PEBDAEAV?$Optional@W4Platform@bnet@@$00@2@PEBDAEA_KV?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChu
namespace f4m_142615e30 {
// Bethesda.net request factory: allocates a 0x22668-byte request through the bnet allocation hook and constructs it
// in place from the caller's arguments (the optional id is passed on by value). Unknown name: placeholder kept.

extern void* (*impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: reasoned name (an optional 32-bit value: the value, then whether it is set)
    template <class T>
    class Optional
    {
    public:
        Optional(const Optional& arOther) : bHasValue(arOther.bHasValue)
        {
            if (bHasValue)
                value = arOther.value;
        }

        T value;          // 00
        bool bHasValue;   // 04
    };

    // The request class this factory builds (its constructor is unbound, so it is named after its address).
    namespace bnet_UgcChunkedUploadInitiationRequest_ctor
    {
        class Request
        {
        public:
            Request(void* apSession, void* apOwner, void* apContext, Optional<unsigned int> aId, void* apFirst,
                void* apSecond, void* apCallback);

            char data[0x22668];
        };
    }
    using bnet_UgcChunkedUploadInitiationRequest_ctor::Request;

    Request* impl_Memory_New_11(void* apSession, void* apOwner, void* const& arpContext, const Optional<unsigned int>& arId,
        void* const& arpFirst, void* const& arpSecond, void* apCallback)
    {
        return new (impl_Memory_s_allocator(sizeof(Request)))
            Request(apSession, apOwner, arpContext, arId, arpFirst, arpSecond, apCallback);
    }
}
}   // namespace f4m_142615e30

// @f4 0x142615ef0
// ??$PlacementNew@UCSha256@@@Memory@_impl@bnet@@SAPEAUCSha256@@PEAX@Z
namespace f4m_142615f00 {
uint64_t memset(uint64_t, uint32_t, uint32_t);

uint64_t impl_Memory_PlacementNew(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        memset(arg1, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x68));
        return arg1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_142615f00

// @f4 0x142615f20
// ??$SetData@V?$UniquePtr@VUgcChunkUploadResult@bnet@@@bnet@@@?$Callback@V?$UniquePtr@VUgcChunkUploadResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VUgcChunkUploadResult@bnet@@@1@
namespace f4m_142615f30 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142615f30 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142615f30 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142615f30 inner;         // 0x18
};

void bnet_Callback_SetData(Outer142615f30* self, Inner142615f30* other)
{
    self->hasValue = true;

    Inner142615f30& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142615f30* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_142615f30

// @f4 0x142615f70
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@2@@?$UniquePtr@V?$Callback
namespace f4m_142615f80 {
namespace bnet {

class BaseTarget_142615f80 {};
class DerivedSource_142615f80 : public BaseTarget_142615f80 {};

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
bnet::UniquePtr<bnet::BaseTarget_142615f80> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_142615f80>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142615f80*))
{
    bnet::UniquePtr<bnet::DerivedSource_142615f80> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142615f80>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142615f80>(static_cast<bnet::BaseTarget_142615f80*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142615f80

// @f4 0x142615fa0
// ??$StaticCast@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@2@@UniquePtrFactory@_impl@
namespace f4m_142615fb0 {
struct Request142615fb0;
// The completion callback.
void impl_Memory_Deleter_5(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142615fb0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142615fb0 {
    Request142615fb0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_5 as its callback.
Request142615fb0* Request142615fb0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_5, context, 0);
    return this;
}
}   // namespace f4m_142615fb0

// @f4 0x142615fd0
// ??$StaticCast@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@2@@?$UniquePtr@V?$CallbackBind@V?$Callback@_KVHttpResponse
namespace f4m_142615fe0 {
namespace bnet {

class BaseTarget_142615fe0 {};
class DerivedSource_142615fe0 : public BaseTarget_142615fe0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142615fe0> bnet_UniquePtr_StaticCast_2(
    bnet::UniquePtr<bnet::DerivedSource_142615fe0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142615fe0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142615fe0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142615fe0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142615fe0>(static_cast<bnet::BaseTarget_142615fe0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142615fe0

// @f4 0x142616000
// ??$StaticCast@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@V?$Callba
namespace f4m_142616010 {
extern const char impl_Memory_Deleter_6[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, impl_Memory_Deleter_6, key, 0);
    return self;
}
}   // namespace f4m_142616010

// @f4 0x142616030
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcChunkUploadResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@?$UniquePtr@V?$Callback@V?$UniquePtr@VUgcChunkUploadResult@bnet@@@bnet@@VHttpRespo
namespace f4m_142616040 {
namespace bnet {

class BaseTarget_142616040 {};
class DerivedSource_142616040 : public BaseTarget_142616040 {};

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
bnet::UniquePtr<bnet::BaseTarget_142616040> bnet_UniquePtr_StaticCast_3(
    bnet::UniquePtr<bnet::DerivedSource_142616040>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142616040*))
{
    bnet::UniquePtr<bnet::DerivedSource_142616040> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142616040>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142616040>(static_cast<bnet::BaseTarget_142616040*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142616040

// @f4 0x142616060
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@VUgcChunkUploadResult@bnet@@@bnet@@VHttpResponseInfo@2@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$Uniqu
namespace f4m_142616070 {
extern const char impl_Memory_Deleter_7[];
void bnet_UniquePtr_StaticCast_3(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* impl_UniquePtrFactory_StaticCast_3(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_3(self, input, impl_Memory_Deleter_7, key, 0);
    return self;
}
}   // namespace f4m_142616070

// @f4 0x1426165b0
// ??0?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@QEAA@XZ
namespace f4m_1426165c0 {
extern void* DAT_1430515e8[];
extern void* DAT_143051638[];
void bnet_Composite_ctor(void* apThis);

void** bnet_Sequence_ctor(void** apThis)
{
	bnet_Composite_ctor(apThis);
	apThis[0] = DAT_1430515e8;
	apThis[3] = DAT_143051638;
	return apThis;
}
}   // namespace f4m_1426165c0

// @f4 0x142616b40
// ??1?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@UEAA@XZ
namespace f4m_142616b50 {
// src: reasoned name 0x142616b50

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _FUN_1425afd50 {
    uint8_t pad[0x40];
    ~_FUN_1425afd50();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _FUN_1425afd50 m_buffers[2];
};

class _FUN_1425ec3a0 {
public:
    uint8_t pad[0xe8];
    ~_FUN_1425ec3a0();
};

// the worker with nothing of its own to destroy
class JobWorker : public _FUN_1425ec3a0 {
public:
    ~JobWorker() {}
};

class JobQueueHolder_142616b50 : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder_142616b50();
};

JobQueueHolder_142616b50::~JobQueueHolder_142616b50()
{
}
}   // namespace f4m_142616b50

// @f4 0x142616ba0
// ??1?$UniquePtr@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142616bb0 {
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
}   // namespace f4m_142616bb0

// @f4 0x142616be0
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142616bf0 {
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
}   // namespace f4m_142616bf0

// @f4 0x142616c20
// ??1?$UniquePtr@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@bnet@@QEAA@XZ
namespace f4m_142616c30 {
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
}   // namespace f4m_142616c30

// @f4 0x142616c60
// ??1ChunkedUploadFlow@bnet@@UEAA@XZ
namespace f4m_142616c70 {
// Layouts follow the matched bnet::DownloadFlow destructor (submitted/0x14261b9e0) and the ChunkedUploadFlow members
// read by tried/0x1426177a0; only the members this destructor touches are named.
extern void (*DAT_1465a34c0)(void *);
namespace bnet {
class Job {
public:
  virtual ~Job();
  long long jobId;
  void *parent;
};
class IJobCollection {
public:
  virtual ~IJobCollection();
};
namespace _detail {
class Composite : public Job, public IJobCollection {
public:
  char compositeState[0xe8 - 0x20];
  virtual ~Composite();
};
} // namespace _detail
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*release)(T *);
  ~UniquePtr() {
    if (release)
      release(ptr);
    ptr = 0;
  }
};
template <class T> class IProducerConsumerQueue {
public:
  virtual ~IProducerConsumerQueue() {}
};
class QueueBuffer_FUN_1425afd50 {
  char elements[0x40];

public:
  ~QueueBuffer_FUN_1425afd50();
};
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job> > {
  size_t cursor;
  QueueBuffer_FUN_1425afd50 buffers[2];
};
enum BNetError { success };
namespace _impl {
class AsyncOperation {
public:
  virtual ~AsyncOperation() {}
  char operationState[0x18];
  long long operationId;
};
template <class T, class E> class Observable : public T {
public:
  void notify() { impl_Observable_Destroy(); }
  void impl_Observable_Destroy();
  virtual ~Observable() { notify(); }
};
template <class Subject> class Observer {
public:
  void Release();
};
} // namespace _impl
class IUgcUploader {
public:
  virtual ~IUgcUploader() {}
};
struct RefControl {
  virtual void Dispose() = 0;
  virtual void Release() = 0;
  long owners, weakOwners;
};
struct WeakSession {
  void *session;
  RefControl *control;
  ~WeakSession() {
    RefControl *owner = control;
    if (owner && !_InterlockedDecrement(&owner->weakOwners))
      owner->Release();
  }
};
class ByteBuffer {
  unsigned char *first, *last, *limit;

public:
  ~ByteBuffer() {
    if (first) {
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
// an optional value: trivially destructible storage, then the engaged flag the destructor clears
struct OptionalState {
  char storage[0x1c];
  bool engaged;
  ~OptionalState() {
    if (engaged)
      engaged = false;
  }
};
class UploadHandle : public _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > {
public:
  ~UploadHandle() { Release(); }
  char handleState[0x20];
};
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void impl_Mutex_lock(void *);
extern void impl_Mutex_unlock(void *);
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class ChunkedUploadFlow : public QueuedComposite,
                          public _impl::Observable<_impl::AsyncOperation, BNetError>,
                          public IUgcUploader {
public:
  char destination[8];        // +0x1a8
  WeakSession session;        // +0x1b0
  ByteBuffer contentType;     // +0x1c0
  OptionalState contentState; // +0x1d8
  ByteBuffer chunk;           // +0x1f8
  char chunkState[0x2a0 - 0x210];
  UploadHandle uploadHandle;  // +0x2a0
  char hash[0x340 - 0x2c0];
  UniquePtr<void> job;        // +0x340
  void **link;                // +0x350
  OwnerLock *owner;           // +0x358
  bool cancelled;             // +0x360
  long long requestId;        // +0x368
  virtual ~ChunkedUploadFlow();
};
// src: RTTI bnet::ChunkedUploadFlow
ChunkedUploadFlow::~ChunkedUploadFlow() {
  operationId = requestId;
  notify();
  OwnerLock *lock = owner;
  if (lock)
    impl_Mutex_lock(lock->mutex);
  if (link) {
    *link = 0;
    link = 0;
  }
  if (lock)
    impl_Mutex_unlock(lock->mutex);
  lock = owner;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    DAT_1465a34c0(lock);
  }
}
} // namespace bnet
}   // namespace f4m_142616c70

// @f4 0x142616e50
// ??1IUgcUploader@bnet@@IEAA@XZ
namespace f4m_142616e60 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430515c8[];
}

void bnet_IUgcUploader_dtor(void* self)
{
    *(void**)self = DAT_1430515c8;
}
}   // namespace f4m_142616e60

// @f4 0x142616e60
// ??1UserProvider@bnet@@QEAA@XZ
namespace f4m_142616e70 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[4];
    long refCount;
};

struct Holder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void bnet_UserProvider_dtor(Holder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
}
}   // namespace f4m_142616e70

// @f4 0x142616e80
// ??4?$UniquePtr@VHttpTransport@bnet@@@bnet@@QEAAAEAV01@$$QEAV01@@Z
namespace f4m_142616e90 {
struct CallbackOwnedPointer142616e90 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142616e90* MoveCallbackOwnedPointer_142616e90(CallbackOwnedPointer142616e90* destination, CallbackOwnedPointer142616e90* source)
{
    const CallbackOwnedPointer142616e90::Release sourceRelease = source->release;
    const CallbackOwnedPointer142616e90::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142616e90::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142616e90

// @f4 0x142616f00
// ??_G?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142616f10 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackUnsignedInt64BnetHttpResponseInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackUnsignedInt64BnetHttpResponseInfo(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_142616f10

// @f4 0x142616f30
// ??_G?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142616f40 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetChunkedUploadFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetChunkedUploadFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_142616f40

// @f4 0x142616f60
// ??_G?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@UEAAPEAXI@Z
namespace f4m_142616f70 {
extern const void* const DAT_143038348[];
void op_delete(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackUnsignedInt64BnetHttpResponseInfoBnetChunkedUploadFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackUnsignedInt64BnetHttpResponseInfoBnetChunkedUploadFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_142616f70

// @f4 0x142616f90
// ??_G?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@UEAAPEAXI@Z
namespace f4m_142616fa0 {
extern void detail_Composite_dtor(void*);
extern void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet {
class Job; template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; };
}
struct __declspec(novtable) CompositeStorage {  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; unsigned __int64 fielde0; virtual ~CompositeStorage(){detail_Composite_dtor(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10,field18,field20,field28,field30,field38; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){eh_vector_destructor_iterator(entries,sizeof(QueueEntry),2,ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor);} };
struct Record { CompositeStorage composite; Queue queue; };
void* FUN_142616f90(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_142616fa0

// @f4 0x142617010
// ??_GChunkedUploadFlow@bnet@@UEAAPEAXI@Z
namespace f4m_142617020 {
void bnet_ChunkedUploadFlow_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142617010(void* apArg1, int apArg2)
{
    bnet_ChunkedUploadFlow_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142617020

// @f4 0x142617040
// ??_GUgcChunkUploadResult@bnet@@QEAAPEAXI@Z
namespace f4m_142617050 {
void bnet_UgcChunkUploadResult_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142617040(void* apArg1, int apArg2)
{
    bnet_UgcChunkUploadResult_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142617050

// @f4 0x142617070
// ?BaseClone@?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@UEBA?AV?$UniquePtr@VBaseCallback@bnet@@@2@XZ
namespace f4m_142617080 {
// src: PC_PDB_2019 0x142617080

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142617080 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142617080> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142617080::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142617080

// @f4 0x1426170e0
// ?Call@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@UEAAXXZ
namespace f4m_1426170f0 {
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
}   // namespace f4m_1426170f0

// @f4 0x142617120
// ?Call@?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@UEAAXXZ
namespace f4m_142617130 {
struct FUN_142617130_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11[7];
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28[0x428];
    uint64_t unk450;
    void* unk458;
    int32_t unk460;
};

extern "C" void bnet_CallbackBind_Call_2(FUN_142617130_Struct* self)
{
    FUN_142617130_Struct* r10 = self;
    if (self->unk10 == 0) {
        self->unk18 = 0;
    }
    uint64_t r9 = r10->unk20;
    uint64_t r8 = r10->unk18;
    uint64_t rdx = r10->unk08;
    void* rax = reinterpret_cast<uint8_t*>(self) + 0x28;
    int64_t rcx = static_cast<int64_t>(self->unk460);
    rcx += r10->unk450;
    typedef void (*Func)(int64_t, uint64_t, uint64_t, uint64_t, void*);
    Func func = reinterpret_cast<Func>(r10->unk458);
    func(rcx, rdx, r8, r9, rax);
}
}   // namespace f4m_142617130

// @f4 0x142617330
// ?Clone@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_142617340 {
class CallbackBind_142617340;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_4
{
public:
    ~bnet_UniquePtr_dtor_4();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142617340Ptr
{
public:
    ~CallbackBind_142617340Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142617340* m_ptr;
    void (*m_deleter)(CallbackBind_142617340*);
};

CallbackBind_142617340Ptr bnet_CallbackFactory_Create(const CallbackBind_142617340& source);
bnet_UniquePtr_dtor_4 impl_UniquePtrFactory_StaticCast(CallbackBind_142617340Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142617340.
class CallbackBind_142617340
{
public:
    virtual bnet_UniquePtr_dtor_4 Clone() const;
};

// src: PDB 1.10.155 0x142617340
bnet_UniquePtr_dtor_4 CallbackBind_142617340::Clone() const
{
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create(*this));
}
}   // namespace f4m_142617340

// @f4 0x142617390
// ?Clone@?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@UEBA?AV?$UniquePtr@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_1426173a0 {
class CallbackBind_1426173a0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426173a0Ptr
{
public:
    ~CallbackBind_1426173a0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426173a0* m_ptr;
    void (*m_deleter)(CallbackBind_1426173a0*);
};

CallbackBind_1426173a0Ptr bnet_CallbackFactory_Create_3(const CallbackBind_1426173a0& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackBind_1426173a0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426173a0.
class CallbackBind_1426173a0
{
public:
    virtual bnet_UniquePtr_dtor Clone() const;
};

// src: PDB 1.10.155 0x1426173a0
bnet_UniquePtr_dtor CallbackBind_1426173a0::Clone() const
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_3(*this));
}
}   // namespace f4m_1426173a0

// @f4 0x1426173f0
// ?CompleteWithError@ChunkedUploadFlow@bnet@@AEAAXW4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142617400 {
struct Object {
  virtual void Destroy();
  virtual void Release();
};

struct Guard {
  Object* arg;
  void (*release)(void*);
  Guard(struct Factory* factory);
  Guard() {}
  ~Guard() {
    if (release) release(arg);
  }
};

// The task made from an item, on its way to the sink.
struct TaskGuard {
  Object* arg;
  void (*release)(void*);
  void Submit(struct Sink* sink);
  ~TaskGuard() {
    if (release) release(arg);
  }
};

void detail_FixedString_Append(struct NameBuf* dst, const char* src, unsigned long long len);

struct NameBuf {
  void* data;
  unsigned long long length;
  bool owned;
};

struct Item {
  char pad0[0x28];
  void* owner;
  unsigned int a;
  unsigned int b;
  NameBuf name;
  char pad1[0x248 - 0x38 - sizeof(NameBuf)];
  NameBuf path;

};

struct Info {
  unsigned int a;
  unsigned int b;
  unsigned long long pad;
  unsigned long long nameLen;
  char name[0x208];
  unsigned long long pathLen;
  char path[1];
};

struct Factory {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Create(Guard* out);
};

struct Sink {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void Add(TaskGuard* h);
};

TaskGuard impl_UniquePtrFactory_StaticCast_3(Guard* src);


struct Owner {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Set(void* p);
  char pad[0x2d0 - 8];
  Sink* sink;
  char pad2[0x340 - 0x2d8];
  Factory* factory;
  char pad3[0x361 - 0x348];
  bool flag;
  char pad4[6];
  void* ptr;
  void bnet_ChunkedUploadFlow_CompleteWithError(void* p, Info* info);
};

Guard::Guard(Factory* factory) {
  factory->Create(this);
}

void TaskGuard::Submit(Sink* sink) {
  if (sink)
    sink->Add(this);
  else
    arg->Release();
}

void Owner::bnet_ChunkedUploadFlow_CompleteWithError(void* p, Info* info) {
  ptr = p;
  Guard created(factory);
  Item* item = (Item*)created.arg;
  item->owner = p;
  item = (Item*)created.arg;
  item->a = info->a;
  item->b = info->b;
  NameBuf* name = &item->name;
  name->length = 0;
  name->owned = false;
  detail_FixedString_Append(name, info->name, info->nameLen);
  NameBuf* path = &item->path;
  path->length = 0;
  path->owned = false;
  detail_FixedString_Append(path, info->path, info->pathLen);
  Set(p);
  impl_UniquePtrFactory_StaticCast_3(&created).Submit(sink);
  flag = true;
}
}   // namespace f4m_142617400

// @f4 0x142617510
// ?DetachResult@ChunkedUploadFlow@bnet@@AEAAXXZ
namespace f4m_142617520 {
extern "C" void impl_Mutex_lock(void* self);
extern "C" void impl_Mutex_unlock(void* self);

struct Cls_142617520 {
    uint8_t unk00[0x350];
    void** ptr350;
    void* ptr358;
};

extern "C" void bnet_ChunkedUploadFlow_DetachResult(Cls_142617520* self)
{
    void* rbx = self->ptr358;
    if (rbx != nullptr) {
        impl_Mutex_lock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
    void** rax = self->ptr350;
    if (rax != nullptr) {
        *rax = nullptr;
        self->ptr350 = nullptr;
    }
    if (rbx != nullptr) {
        impl_Mutex_unlock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
}
}   // namespace f4m_142617520

// @f4 0x142617580
// ?DoIsCompleted@ChunkedUploadFlow@bnet@@MEBA_NXZ
namespace f4m_142617590 {
struct Object
{
    uint8_t pad0[0x361];
    unsigned char m361;
};

void detail_implComposite_JobSharedLock(void*, void*);
unsigned char detail_Composite_DoIsCompleted(void*);
void impl_WinSRWMutex_unlock_shared(void*);

struct LockGuard
{
    void* mLock;

    LockGuard(void* owner) { detail_implComposite_JobSharedLock(owner, &mLock); }
    ~LockGuard() { if (mLock != 0) impl_WinSRWMutex_unlock_shared(mLock); }
};

bool bnet_ChunkedUploadFlow_DoIsCompleted(Object* apArg1)
{
    if (apArg1->m361 != 0)
    {
        unsigned char result;
        {
            LockGuard guard(apArg1);
            result = detail_Composite_DoIsCompleted(apArg1);
        }
        if (result != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142617590

// @f4 0x1426175d0
// ?DoPump@?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@MEAAXXZ
namespace f4m_1426175e0 {
void impl_WinSRWMutex_unlock(void* srwLock);

// Exclusive SRW lock held for a scope; released only when one was taken.
struct ScopedExclusiveLock
{
    ~ScopedExclusiveLock()
    {
        if (lock)
        {
            impl_WinSRWMutex_unlock(lock);
        }
    }

    void* lock;
};

struct SequenceTask
{
    void bnet_Job_Pump();

    const void* const* vtable;
    volatile __int64 error;

    __int64 GetError() { return _InterlockedOr64(&error, 0); }
};

struct SequenceEntry
{
    SequenceTask* task;
    void* unk08;
};

// Task list: heap block when one is allocated, inline storage otherwise.
struct SequenceTaskList
{
    SequenceEntry* Data() { return first == last ? local : first; }
    SequenceEntry* begin() { return first != last ? first : local; }
    SequenceEntry* end() { return first != last ? first + count : &local[count]; }
    SequenceEntry& front() { return *Data(); }

    SequenceEntry* first;
    SequenceEntry* last;
    SequenceEntry* capacityEnd;
    size_t count;
    SequenceEntry local[1];
};

// bnet::Sequence<bnet::ta::ThreadSafe, bnet::ta::ErrorPropagation>  // src: RTTI
class Sequence
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void bnet_Sequence_DoPump();
    virtual void Unknown03();
    virtual void OnError(__int64 error);
    virtual void Unknown05();
    virtual void Finish();

    ScopedExclusiveLock detail_implComposite_JobLock();
    void detail_Composite_DoPump();

    void* unk08;
    void* unk10;
    void* unk18;
    SequenceTaskList tasks;
};

void Sequence::bnet_Sequence_DoPump()
{
    {
        ScopedExclusiveLock lock = detail_implComposite_JobLock();
        detail_Composite_DoPump();
    }
    SequenceTaskList& list = tasks;
    if (list.begin() != list.end())
    {
        SequenceTask* task = list.front().task;
        task->bnet_Job_Pump();
        if (task->GetError() != 0)
        {
            OnError(task->GetError());
        }
    }
    Finish();
}
}   // namespace f4m_1426175e0

// @f4 0x1426176e0
// ?GetProgress@ChunkedUploadFlow@bnet@@UEBAMXZ
namespace f4m_1426176f0 {
extern const float DAT_142c48d60;
extern const float DAT_142cc01d4;

struct LoadTimer {
    float bnet_AsyncOperationProxy_GetProgress();
};

struct LoadProgress {
    float bnet_ChunkedUploadFlow_GetProgress();

    uint8_t unk00[0x120];
    uint64_t loaded;
    LoadTimer timer;
    uint8_t unk129[0x1f];
    uint64_t total;
    uint64_t base;
    uint8_t unk158[0x91];
    bool finished;
};

// Fraction of loading done, capped at the maximum.
float LoadProgress::bnet_ChunkedUploadFlow_GetProgress() {
    if (finished) {
        return DAT_142c48d60;
    }
    float progress = (timer.bnet_AsyncOperationProxy_GetProgress() * static_cast<float>(loaded) + static_cast<float>(base)) / static_cast<float>(total);
    if (progress > DAT_142cc01d4) {
        progress = DAT_142cc01d4;
    }
    return progress;
}
}   // namespace f4m_1426176f0

// @f4 0x142617ad0
// ?MakePtr@?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_142617ae0 {
// bnet_Callback_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142617ae0 {
    Result_142617ae0();
    Result_142617ae0(const Result_142617ae0& a_other);

    uint64_t unk00;  // 00
};

class Object_142617ae0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142617ae0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142617ae0 bnet_Callback_MakePtr(void* a_arg1, void* a_arg2);
};

Result_142617ae0 Object_142617ae0::bnet_Callback_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142617ae0

// @f4 0x142617af0
// ?MakePtr@?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_142617b00 {
namespace BSPlatform { class BSCreationClubManager; }
namespace bnet_std { struct void_t {}; }
namespace bnet {
class HttpResponseInfo;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
namespace _impl {
struct UniquePtrFactory {
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& p);
};
}
class CallbackFactory {
public:
    template <class T, class A>
    static UniquePtr<T> Create(A&& arg);
};
class BaseCallback {
public:
    virtual ~BaseCallback();
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual UniquePtr<CB> MakePtr();
    UniquePtr<CB> bnet_CallbackBind_MakePtr();
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSCreationClubManager> LegalCallbackBind;

bnet::UniquePtr<LegalCallbackBind> bnet_CallbackFactory_Create_2(LegalCallbackBind&& arBind);              // CallbackFactory::Create<...>
bnet::UniquePtr<LegalCallback> impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<LegalCallbackBind>&& arPtr);   // UniquePtrFactory::StaticCast<...>

// unnamed CallbackBind<...>::MakePtr instantiation (same shape as 0x1425d6380)
template <>
bnet::UniquePtr<LegalCallback> LegalCallbackBind::bnet_CallbackBind_MakePtr() {
    return impl_UniquePtrFactory_StaticCast(bnet_CallbackFactory_Create_2(std::move(*this)));
}
}   // namespace f4m_142617b00

// @f4 0x142617b50
// ?MakePtr@?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@UEAA?AV?$UniquePtr@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@2@XZ
namespace f4m_142617b60 {
class CallbackBind_142617b60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor
{
public:
    ~bnet_UniquePtr_dtor();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142617b60Ptr
{
public:
    ~CallbackBind_142617b60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142617b60* m_ptr;
    void (*m_deleter)(CallbackBind_142617b60*);
};

CallbackBind_142617b60Ptr bnet_CallbackFactory_Create_4(CallbackBind_142617b60& source);
bnet_UniquePtr_dtor impl_UniquePtrFactory_StaticCast_2(CallbackBind_142617b60Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142617b60.
class CallbackBind_142617b60
{
public:
    virtual bnet_UniquePtr_dtor MakePtr();
};

// src: PDB 1.10.155 0x142617b60
bnet_UniquePtr_dtor CallbackBind_142617b60::MakePtr()
{
    return impl_UniquePtrFactory_StaticCast_2(bnet_CallbackFactory_Create_4(*this));
}
}   // namespace f4m_142617b60

// @f4 0x142618030
// ?OnCurrentUploadCancelled@ChunkedUploadFlow@bnet@@AEAAX_K$$QEAUvoid_t@bnet_std@@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142618040 {
extern void *(*impl_Memory_s_allocator)(size_t);

// Every type below is a private stand-in whose layout is read off the listing (offsets and vtable slots the function
// touches), in the shape of the matched bnet flows (submitted 0x142615090) and the parked sibling tried/0x1426177a0.
namespace bnet_std {
struct void_t {};
}
namespace bnet {
// 64-bit: the listing stores the error register whole (mov qword) into two u64 fields
enum BNetError : unsigned long long { BNetErrorNone };

struct FixedString512 {
    size_t capacity, length;
    char text[512];
    void assign(const FixedString512 &source);
};
class HttpResponseInfo {
public:
    int status;
    int serverCode;
    FixedString512 headers;
    FixedString512 message;
    HttpResponseInfo &operator=(const HttpResponseInfo &other) {
        status = other.status;
        serverCode = other.serverCode;
        headers.assign(other.headers);
        message.assign(other.message);
        return *this;
    }
};

// an owning pointer with its deleter, as the bnet jobs and callbacks are passed around
template <class T> struct Owned {
    T *p;
    void (*destroy)(void *);
    void Reset() {
        if (destroy)
            destroy(p);
        p = 0;
    }
    Owned &operator=(Owned &&other) {
        void (*d)(void *) = destroy;
        destroy = other.destroy;
        other.destroy = d;
        T *q = p;
        p = other.p;
        other.p = q;
        other.Reset();
        return *this;
    }
    ~Owned() { Reset(); }
};

struct Job;
struct UploadCallback {
    virtual ~UploadCallback();
    long long id;
    bool started;
    Owned<Job> job;
    BNetError error;
    HttpResponseInfo info;
    void Start(Owned<Job> &&pending) {
        started = true;
        job = static_cast<Owned<Job> &&>(pending);
    }
};
struct CallbackFactory {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual Owned<UploadCallback> Create();
};
struct Runnable {
    virtual ~Runnable();
    virtual void Run();
};
struct Dispatcher {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void Post(const Owned<Runnable> &task);
};
struct Lock {
    char lockState[0x10];
};
struct LockedOwner {
    void *vtable;
    long refs;
    char pad0c[4];
    Lock lock;  // +0x10
};
struct Link {
    void *back;
};
// the cancel request the flow hands to its job wrapper
struct CancelRequest {
    void *first;
    int kind;
    void *second;
    unsigned long long chunkSize;
    LockedOwner *owner;
    CancelRequest(unsigned long long size, LockedOwner *o) : first(0), kind(2), second(0), chunkSize(size), owner(o) {
        _InterlockedExchangeAdd(&o->refs, 1);
    }
};

} // namespace bnet

extern void impl_Mutex_lock(bnet::Lock *);
extern void impl_Mutex_unlock(bnet::Lock *);
extern bnet::Owned<bnet::Job> impl_UniquePtrFactory_Create_3(bnet::CancelRequest *);
extern bnet::Owned<bnet::Runnable> impl_UniquePtrFactory_StaticCast_3(const bnet::Owned<bnet::UploadCallback> &);
extern void detail_FixedString_Append(bnet::FixedString512 *, const char *, size_t);

namespace bnet {

struct Guard {
    LockedOwner *held;
    Guard(LockedOwner *o) : held(o) {
        if (held)
            impl_Mutex_lock(&held->lock);
    }
    ~Guard() {
        if (held)
            impl_Mutex_unlock(&held->lock);
    }
};

class ChunkedUploadFlow {
public:
    char flowState[0x288];
    unsigned long long chunkSize;   // +0x288
    char pad290[0x2d0 - 0x290];
    Dispatcher *dispatcher;         // +0x2d0
    char pad2d8[0x340 - 0x2d8];
    CallbackFactory *factory;       // +0x340
    char pad348[8];
    Link *link;                     // +0x350
    LockedOwner *owner;             // +0x358
    bool cancelled;                 // +0x360
    bool finished;                  // +0x361
    BNetError lastError;            // +0x368
private:
    void Dispatch(const Owned<Runnable> &task) {
        if (dispatcher)
            dispatcher->Post(task);
        else
            task.p->Run();
    }
    void OnCurrentUploadCancelled(unsigned long long, bnet_std::void_t &&, BNetError, const HttpResponseInfo &);
};

inline void FixedString512::assign(const FixedString512 &source) {
    length = 0;
    text[0] = 0;
    detail_FixedString_Append(this, source.text, source.length);
}

// src: PC_PDB_2019 0x142618040 (bnet::ChunkedUploadFlow::OnCurrentUploadCancelled)
void ChunkedUploadFlow::OnCurrentUploadCancelled(unsigned long long, bnet_std::void_t &&, BNetError aError,
                                                 const HttpResponseInfo &info) {
    lastError = aError;
    Owned<UploadCallback> callback = factory->Create();
    callback.p->info = info;
    callback.p->error = aError;
    {
        Guard guard(owner);
        if (link) {
            link->back = 0;
            link = 0;
        }
    }
    callback.p->Start(impl_UniquePtrFactory_Create_3(new (impl_Memory_s_allocator(sizeof(CancelRequest))) CancelRequest(chunkSize, owner)));
    Dispatch(impl_UniquePtrFactory_StaticCast_3(callback));
    finished = true;
}
} // namespace bnet
}   // namespace f4m_142618040

// @f4 0x142618220
// ?OnError@?$Sequence@UThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@AEAAXPEAVJob@2@UErrorPropagation@ta@2@@Z
namespace f4m_142618230 {
// src: PDB 1.10.155
// bnet::ta::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>::OnError(Job*, ErrorPropagation)
//
// Reads the job's 64-bit state word twice under a full barrier: the first read decides whether the
// error has to be reported at all, the second hands the observed value to the sequence's error handler.
// Reproducing the two hand-written barrier loops (an interlocked OR with an empty mask) is what keeps
// the compare-exchange shape and the handler call's vtable slot.

namespace bnet
{
namespace ta
{

struct NonThreadSafe { };
struct ErrorPropagation { };

class Job
{
public:
    long long pad0;
    volatile __int64 state;     // 0x08
};

class Sequence
{
public:
    virtual void OnJobStarted();
    virtual void OnJobFinished();
    virtual void OnJobCancelled();
    virtual void OnJobSucceeded();
    virtual void OnErrorReported(__int64 state);
};

} // namespace ta
} // namespace bnet

void bnet_Sequence_OnError(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace f4m_142618230

// @f4 0x142618270
// ?OnFileCompleted@ChunkedUploadFlow@bnet@@AEAAX_K$$QEAUvoid_t@bnet_std@@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142618280 {
// src: PDB 1.10.155 - bnet::ChunkedUploadFlow::OnFileCompleted

extern void* (*impl_Memory_s_allocator)(size_t size);

struct Watched_142618280 {
    void* unk00;
    long refCount;
    uint32_t reserved;
    uint8_t unk10[8];
};

struct StateNode_142618280 {
    void* unk00;
    void* unk08;
    uint8_t active;
    uint8_t unk11[7];
    void* item;
    void (*pendingRelease)(void*);
};

struct ObjectGuard_142618280 {
    void* object;
    void (*destroy)(void*);
    ~ObjectGuard_142618280() { if (destroy) destroy(object); }
};

struct Pending_142618280 {
    void* item;
    void (*release)(void*);
};

struct Change_142618280 {
    Change_142618280() { }
    void* target;
    uint32_t unk08;
    void* unk10;
    void* unk18;
    Watched_142618280* watched;
};

struct Provider_142618280 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual ObjectGuard_142618280 getObject();
};

struct Handler_142618280 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void handle(void* result);
};

struct ResultObject_142618280 {
    virtual void unk00();
    virtual void unk08();
};

void bnet_ChunkedUploadFlow_CompleteWithError(void* context, void* arg4, void* arg5);
void bnet_Callback_SetStatus(void* object, void* arg5);
void impl_Mutex_lock(void* data);
void impl_Mutex_unlock(void* data);
void* impl_UniquePtrFactory_Create_3(ObjectGuard_142618280* guard, void* object);
ObjectGuard_142618280 impl_UniquePtrFactory_StaticCast_3(void** object);

struct Context_142618280 {
    uint8_t unk000[0x1a0];
    void* unk1a0;
    uint8_t unk1a8[0xd8];
    void* unk280;
    void* unk288;
    uint8_t unk290[0x40];
    Handler_142618280* handler;
    uint8_t unk2d8[0x68];
    Provider_142618280* provider;
    uint8_t unk348[8];
    Change_142618280* change;
    Watched_142618280* watched;
    uint8_t unk360;
    uint8_t flag361;
};


static inline void dispatchResult(Context_142618280* context, const ObjectGuard_142618280& res)
{
    if (context->handler)
        context->handler->handle((void*)&res);
    else
    {
        ResultObject_142618280* resultObject = (ResultObject_142618280*)res.object;
        resultObject->unk08();
    }
}

void bnet_ChunkedUploadFlow_OnFileCompleted(Context_142618280* context, void* arg2, void* arg3, void* arg4, void* arg5)
{
    if (arg4)
    {
        bnet_ChunkedUploadFlow_CompleteWithError(context, arg4, arg5);
    }
    else
    {
        ObjectGuard_142618280 state = context->provider->getObject();
        bnet_Callback_SetStatus(state.object, arg5);

        struct WRef { Watched_142618280* p; };
        WRef w = { context->watched };
        if (w.p)
            impl_Mutex_lock(w.p->unk10);

        Change_142618280* previous = context->change;
        if (previous)
        {
            previous->target = 0;
            context->change = 0;
        }

        if (w.p)
            impl_Mutex_unlock(w.p->unk10);

        void* mem = impl_Memory_s_allocator(0x28);
        Change_142618280* change = mem ? new (mem) Change_142618280() : 0;
        if (change)
        {
            void* t = &context->unk1a0;
            Watched_142618280* wp = context->watched;
            void* b = context->unk288;
            void* a = context->unk280;
            change->target = t;
            change->unk08 = 0;
            change->unk10 = a;
            change->unk18 = b;
            change->watched = wp;
            _InterlockedExchangeAdd(&wp->refCount, 1);
        }
        context->change = change;

        {
            ObjectGuard_142618280 pendingGuard;
            Pending_142618280* pending = (Pending_142618280*)impl_UniquePtrFactory_Create_3(&pendingGuard, change);
            StateNode_142618280* node = (StateNode_142618280*)state.object;
            node->active = 1;

            void (*oldRelease)(void*) = node->pendingRelease;
            node->pendingRelease = pending->release;
            pending->release = oldRelease;

            void* oldItem = node->item;
            node->item = pending->item;
            pending->item = oldItem;

            void (*release)(void*) = pending->release;
            if (release)
                release(oldItem);
            pending->item = 0;
        }

        dispatchResult(context, impl_UniquePtrFactory_StaticCast_3(&state.object));
    }

    context->flag361 = 1;
}
}   // namespace f4m_142618280

// @f4 0x142618430
// ?OnResultDestruction@ChunkedUploadFlow@bnet@@UEAAXPEBVUgcChunkUploadResult@2@@Z
namespace f4m_142618440 {
struct Request_142618440;

struct Primary_142618440
{
    virtual void v0();
};

struct Flow_142618440
{
    void bnet_ChunkedUploadFlow_OnResultDestruction(Request_142618440* req);

    char pad[0x1b0];
    Request_142618440* pending;     // 0x1b0
    char pad2[0x1c1 - 0x1b8];
    bool done;                      // 0x1c1
};

void Flow_142618440::bnet_ChunkedUploadFlow_OnResultDestruction(Request_142618440* req)
{
    if (pending && req == pending && !done)
    {
        Primary_142618440* p = (Primary_142618440*)((char*)this - 0x28);
        p->v0();
    }
    pending = 0;
}
}   // namespace f4m_142618440

// @f4 0x142618970
// ?SetStatus@?$Callback@V?$UniquePtr@VUgcChunkUploadResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@QEAAXAEBVHttpResponseInfo@2@@Z
namespace f4m_142618980 {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void detail_FixedString_Append(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        detail_FixedString_Append(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void bnet_Callback_SetStatus(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::bnet_Callback_SetStatus(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace f4m_142618980

// @f4 0x142618a80
// ?format@?$FixedString@D$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_142618a90 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142618a90

// @f4 0x142618ab0
// ?reserve@?$FixedString@D$0EB@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142618ac0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142683cf0 {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log(int level, const char* file, const char* message);
void std_vector_Reallocate(Bytes_142683cf0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x41.
void detail_FixedString_reserve(Bytes_142683cf0* bytes, size_t count)
{
    if (count > 0x41) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate(bytes, count);
        }
    }
}
}   // namespace f4m_142618ac0

// @f4 0x142618b40
// ?reset@?$UniquePtr@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142618b50 {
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
}   // namespace f4m_142618b50

// @f4 0x142618b80
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142618b90 {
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
}   // namespace f4m_142618b90

// @f4 0x142618bc0
// ?reset@?$UniquePtr@V?$CallbackBind@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@VChunkedUploadFlow@2@@bnet@@@bnet@@QEAAXXZ
namespace f4m_142618bd0 {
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
}   // namespace f4m_142618bd0
