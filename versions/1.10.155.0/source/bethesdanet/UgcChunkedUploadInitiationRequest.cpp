#include "f4_common.h"
#include <cstdarg>
#include <type_traits>
#include <stdint.h>
#include <new>
#include <stdarg.h>
#include <xutility>

// @f4 0x1426979a0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@_KVHttpResponseInfo@bnet@@@2@@?$UniquePtr@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@KA?AV?$UniquePtr@VBaseCallback@bnet@@@1@$$QEAV01@P6AXPEAVBas
namespace f4m_1426979b0 {
namespace bnet {

class BaseTarget_1426979b0 {};
class DerivedSource_1426979b0 : public BaseTarget_1426979b0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426979b0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426979b0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426979b0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426979b0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426979b0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426979b0>(static_cast<bnet::BaseTarget_1426979b0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426979b0

// @f4 0x1426979d0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@_KVHttpResponseInfo@bnet@@@2@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAV?$UniquePtr@V?$Callback@_KVHttpResponseInfo@bnet@
namespace f4m_1426979e0 {
struct Request1426979e0;
// The completion callback.
void impl_Memory_Deleter(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request1426979e0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426979e0 {
    Request1426979e0* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter as its callback.
Request1426979e0* Request1426979e0::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter, context, 0);
    return this;
}
}   // namespace f4m_1426979e0

// @f4 0x142697a00
// ??0?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@QEAA@W4BNetServer@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@_KVHttpResponseInfo@bnet@@@1@_N@Z
namespace f4m_142697a10 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_142697a10;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_142697a10* self, size_t cap);
void std_vector_push_back(SmallVec_142697a10* self, const char* const* val);

struct SmallVec_142697a10 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_push_back(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                impl_FixedVector_CopyStaticToDynamic(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142697a10 {
    uint8_t unk00[0x18];
    ~CbSlot_142697a10();
};

struct CbBase_142697a10 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142697a10 Clone() const;
};

struct Member215d8_142697a10;
void impl_JsonBuilder_ctor(Member215d8_142697a10* self);
struct Member215d8_142697a10 {
    uint8_t unk00[0x1070];
    Member215d8_142697a10() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_142697a10();
};

struct HttpRequestBase_142697a10;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_142697a10* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142697a10 {
    virtual ~HttpRequestBase_142697a10();
    uint8_t unk08[0x1158];
    SmallVec_142697a10 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142697a10(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142697e20 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_142697a10 {
public:
    Member215d8_142697a10 m_215d8;
    CbSlot_142697a10 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142697a10& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<uint64_t, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142697a10& cb, bool a7)
    : HttpRequestBase_142697a10(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142697e20*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_142697a10

// @f4 0x142697b00
// ??0UgcChunkedUploadInitiationRequest@bnet@@QEAA@AEBVInternalUser@1@AEBVGlobalInfo@1@PEBDV?$Optional@W4Platform@bnet@@$00@1@2_KAEBV?$Callback@_KVHttpResponseInfo@bnet@@@1@@Z
namespace f4m_142697b10 {
struct CbBase_142697a10;
extern const char* bnet_UgcChunkedUploadInitiationRequest_ENDPOINT;
struct RequestBodyWriter {
    void impl_JsonBuilder_ObjectBegin();
    void impl_JsonBuilder_AddKeyValue(const char* name, const char* value);
    void impl_JsonBuilder_AddKeyValue_2(const char* name, unsigned long long value);
    void impl_JsonBuilder_ObjectEnd();
};

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;

typedef unsigned long long ChunkInitiationResult;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ChunkInitiationResult,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142697a10&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void*);
    void bnet_BaseHttpRequest_AddContentType(const char*);
};
typedef HttpRequest<Callback<ChunkInitiationResult,HttpResponseInfo> > ChunkInitiationBase;
enum Platform : int;
const char* PlatformEnumToString(Platform);
struct OptionalPlatform {
    Platform value;
    bool present;
    OptionalPlatform(const OptionalPlatform&);
    ~OptionalPlatform() { if (present) present = false; }
};
class UgcChunkedUploadInitiationRequest : public ChunkInitiationBase {
public:
    UgcChunkedUploadInitiationRequest(const void* options, const void* service, const char* contentId, OptionalPlatform platform, const char* filename, unsigned long long parts, const CbBase_142697a10& callback);
private:
    unsigned char storage[0x215d8 - sizeof(ChunkInitiationBase)];
    RequestBodyWriter writer;
};
// src: request RTTI and the JSON keys used to initiate a chunked upload.
UgcChunkedUploadInitiationRequest::UgcChunkedUploadInitiationRequest(const void* options, const void* service, const char* contentId, OptionalPlatform platform, const char* filename, unsigned long long parts, const CbBase_142697a10& callback)
    : ChunkInitiationBase(6, service, bnet_UgcChunkedUploadInitiationRequest_ENDPOINT, 1, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options);
    bnet_BaseHttpRequest_AddContentType("application/json");
    writer.impl_JsonBuilder_ObjectBegin();
    writer.impl_JsonBuilder_AddKeyValue("content_id", contentId);
    writer.impl_JsonBuilder_AddKeyValue_2("number_of_parts", parts);
    writer.impl_JsonBuilder_AddKeyValue("filename", filename);
    if (platform.present)
        writer.impl_JsonBuilder_AddKeyValue("platform", PlatformEnumToString(platform.value));
    writer.impl_JsonBuilder_ObjectEnd();
}
}
}   // namespace f4m_142697b10

// @f4 0x142697c30
// ??1?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEAA@XZ
namespace f4m_142697c40 {
struct Member_142697c40 {
    ~Member_142697c40();   // 0x14260c2a0
};

struct Base_142697c40 {
    virtual ~Base_142697c40();   // 0x14260c030
};

struct HttpRequest_142697c40 : public Base_142697c40 {
    char unk08[0x215d0];
    Member_142697c40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142697c40();
};

// src: PDB 1.10.155
HttpRequest_142697c40::~HttpRequest_142697c40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142697c40

// @f4 0x142697c90
// ??1UgcChunkedUploadInitiationRequest@bnet@@UEAA@XZ
namespace f4m_142697ca0 {
struct Member_142697ca0 {
    ~Member_142697ca0();   // 0x14260c2a0
};

struct Base_142697ca0 {
    virtual ~Base_142697ca0();   // 0x14260c030
};

struct HttpRequest_142697ca0 : public Base_142697ca0 {
    char unk08[0x215d0];
    Member_142697ca0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142697ca0();
};

// src: PDB 1.10.155
HttpRequest_142697ca0::~HttpRequest_142697ca0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142697ca0

// @f4 0x142697d10
// ??_G?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEAAPEAXI@Z
namespace f4m_142697d20 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142697d20 {
    ~Member_142697d20();   // 0x14260c2a0
};

struct Base_142697d20 {
    virtual ~Base_142697d20();   // 0x14260c030
};

struct HttpRequest_142697d20 : public Base_142697d20 {
    char unk08[0x215d0];
    Member_142697d20 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142697d20() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142697d20(HttpRequest_142697d20* p, unsigned int flags) {
    p->HttpRequest_142697d20::~HttpRequest_142697d20();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142697d20

// @f4 0x142697d90
// ??_GUgcChunkedUploadInitiationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142697da0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142697da0 {
    ~Member_142697da0();   // 0x14260c2a0
};

struct Base_142697da0 {
    virtual ~Base_142697da0();   // 0x14260c030
};

struct HttpRequest_142697da0 : public Base_142697da0 {
    char unk08[0x215d0];
    Member_142697da0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142697da0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142697da0(HttpRequest_142697da0* p, unsigned int flags) {
    p->HttpRequest_142697da0::~HttpRequest_142697da0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142697da0

// @f4 0x142697ef0
// ?ApplyResponse@UgcChunkedUploadInitiationRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142697f00 {
namespace bnet {

struct HttpResponse {
    uint32_t unk00;
    uint32_t statusCode;
};

struct UploadState {
    char pad00[0x10];
    bool started;
    char pad11[7];
    uint64_t uploadId;
    uint64_t result;
};

struct JsonValue;
struct ResultCode;

class UgcChunkedUploadInitiationRequest {
public:
    virtual void callback0();
    virtual void callback1();
    virtual void callback2();
    virtual void callback3();
    virtual void SetResult(ResultCode* result, uint64_t value);
    virtual void callback5();
    virtual void SetError(const char* message);

    ResultCode* ApplyResponse(ResultCode* result, HttpResponse* response, uint64_t extra);

    char field_8[0x22640];
    UploadState* state;
};

} // namespace bnet

extern "C" void bnet_HttpRequest_SetResponseInfo(bnet::UgcChunkedUploadInitiationRequest* request, bnet::HttpResponse* response, bnet::HttpResponse* source, uint64_t context, int flags);
extern "C" int bnet_HttpResponse_GetCode(bnet::HttpResponse* response);
extern "C" uint64_t bnet_StatusCodeToUslError(uint32_t status, int code);
extern "C" char bnet_HttpResponse_HasError(bnet::HttpResponse* response);
extern "C" bnet::JsonValue* bnet_HttpResponse_GetData(bnet::HttpResponse* response);
extern "C" int bnet_ElementNode_GetNode(bnet::JsonValue* json, const char* name, bnet::JsonValue** out);
extern "C" int bnet_ElementNode_GetUnsignedLongLong(bnet::JsonValue* json, const char* name, uint64_t* out);
extern "C" void impl_UniquePtrFactory_StaticCast(bnet::ResultCode* result, bnet::UploadState** slot);

extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_14306aa18[];
extern const char DAT_14306ada8[];

// src: PDB 1.10.155
bnet::ResultCode* bnet::UgcChunkedUploadInitiationRequest::ApplyResponse(ResultCode* result, HttpResponse* response, uint64_t extra)
{
    uint64_t context = extra;
    bnet_HttpRequest_SetResponseInfo(this, response, response, context, 0);
    uint32_t status = response->statusCode;
    uint64_t handle = bnet_StatusCodeToUslError(status, bnet_HttpResponse_GetCode(response));
    if (bnet_HttpResponse_HasError(response)) {
        SetResult(result, handle);
        return result;
    }
    JsonValue* platform;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(response), DAT_143052be8, &platform)) {
        SetError(DAT_143052c00);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    uint64_t outValue;
    if (bnet_ElementNode_GetUnsignedLongLong(platform, DAT_14306aa18, &outValue)) {
        SetError(DAT_14306ada8);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    UploadState** slot = &state;
    (*slot)->result = handle;
    UploadState* current = *slot;
    current->started = true;
    current->uploadId = outValue;
    impl_UniquePtrFactory_StaticCast(result, slot);
    return result;
}
}   // namespace f4m_142697f00

// @f4 0x142698010
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@MEBAPEBDHH@Z
namespace f4m_142698020 {
struct TargetStruct
{
    uint8_t unk00[0x22648];
    void* unk22648;
};

extern "C" void* bnet_BaseHttpRequest_GetAdditionalInfo(void* self);

extern "C" void* bnet_HttpRequest_GetAdditionalInfo(TargetStruct* self)
{
    void* ptr = self->unk22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0x250);
    }

    return bnet_BaseHttpRequest_GetAdditionalInfo(self);
}
}   // namespace f4m_142698020

// @f4 0x142698030
// ?GetBody@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEBAPEBEXZ
namespace f4m_142698040 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142698040

// @f4 0x142698050
// ?GetBodySize@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_142698060 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142698060

// @f4 0x142698060
// ?GetData@?$Optional@W4Platform@bnet@@@detail@bnet@@QEAAAEAW4Platform@3@XZ
namespace f4m_142698070 {
// Returns its argument unchanged.
void* detail_Optional_GetData(void* object)
{
    return object;
}
}   // namespace f4m_142698070

// @f4 0x142698070
// ?GetOperationId@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEBA_KXZ
namespace f4m_142698080 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142698080

// @f4 0x142698080
// ?GetSetupError@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEBA?AW4BNetError@2@XZ
namespace f4m_142698090 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142698090

// @f4 0x142698090
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@MEBA_NXZ
namespace f4m_1426980a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace f4m_1426980a0

// @f4 0x1426980a0
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@MEAAXPEBD@Z
namespace f4m_1426980b0 {
struct Buffer_1426980b0 {
    void* begin;  // 00
    void* data;   // 08
    bool flag;    // 10
};
struct Inner_1426980b0 {
    char pad00[0x240];
    Buffer_1426980b0 buffer;  // 240
};
struct Object_1426980b0 {
    char pad00[0x22648];
    Inner_1426980b0* inner;  // 22648
};
void detail_FixedString_Append(Buffer_1426980b0* buffer);

// Sets up the inner object's buffer at +0x240 when it has no data yet.
void bnet_HttpRequest_SetAdditionalInfo(Object_1426980b0* object)
{
    Inner_1426980b0* inner = object->inner;
    if (!inner->buffer.data) {
        Buffer_1426980b0* buffer = &inner->buffer;
        buffer->data = 0;
        buffer->flag = false;
        detail_FixedString_Append(buffer);
    }
}
}   // namespace f4m_1426980b0

// @f4 0x1426980d0
// ?SetError@?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@QEAAXW4BNetError@2@@Z
namespace f4m_1426980e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void bnet_Callback_SetError(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_1426980e0

// @f4 0x1426980e0
// ?SetError@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@W4BNetError@2@@Z
namespace f4m_1426980f0 {
uint64_t impl_UniquePtrFactory_StaticCast(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t bnet_HttpRequest_SetError(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x20) = arg3;
    impl_UniquePtrFactory_StaticCast(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_1426980f0

// @f4 0x142698280
// ?SetSetupError@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@MEAAXW4BNetError@2@@Z
namespace f4m_142698290 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142698290

// @f4 0x142698290
// ?SetStatus@?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@QEAAX$$QEAVHttpResponseInfo@2@@Z
namespace f4m_1426982a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m28);
}
}   // namespace f4m_1426982a0

// @f4 0x1426982a0
// ?get@?$UniquePtr@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@QEBAPEAV?$Callback@_KVHttpResponseInfo@bnet@@@2@XZ
namespace f4m_1426982b0 {
struct Object_1426982b0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_UniquePtr_get(const Object_1426982b0* object)
{
    return object->value;
}
}   // namespace f4m_1426982b0
