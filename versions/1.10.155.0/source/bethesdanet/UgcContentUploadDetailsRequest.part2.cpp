#include "f4_common.h"
#include <vector>

// @f4 0x14262a5b0
// ??0UgcContentUploadDetailsRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@_KAEBV?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_14262a5c0 {
struct CbBase_14262a4b0;
extern void (*DAT_1465a34c0)(void*);
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, unsigned N, bool Expand, bool Terminate, class Allocator>
class FixedString {
public:
    char* first;
    char* last;
    char* end;
    size_t length;
    C local[N];
    const char* Data() const { return end == first ? local : first; }
    ~FixedString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
}
typedef _detail::FixedString<char, 1024, true, true, StdAllocator<char> > UgcPath;
} }
namespace bnet { _impl::UgcPath bnet_UgcContentUploadDetailsRequest_GetQuery(unsigned long long); }

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcUploadDetails;
typedef UniquePtr<UgcUploadDetails> UgcUploadDetailsCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcUploadDetailsCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_14262a4b0&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options, bool enabled);
};
typedef HttpRequest<Callback<UgcUploadDetailsCallbackValue,HttpResponseInfo> > UgcUploadDetailsRequestBase;
class UgcContentUploadDetailsRequest : public UgcUploadDetailsRequestBase {
public:
    UgcContentUploadDetailsRequest(const void* options, const void* service, unsigned long long uploadId, const CbBase_14262a4b0& callback);
};

// src: bnet::UgcContentUploadDetailsRequest RTTI and the bound HTTP base constructor.
UgcContentUploadDetailsRequest::UgcContentUploadDetailsRequest(const void* options, const void* service, unsigned long long uploadId, const CbBase_14262a4b0& callback)
    : UgcUploadDetailsRequestBase(6, service, bnet_UgcContentUploadDetailsRequest_GetQuery(uploadId).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options, true);
}
}
}   // namespace f4m_14262a5c0

// @f4 0x14262ab00
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_14262ab10 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14262ab10 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14262ab10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14262ab10 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14262ab10() : ptr(0), len(0) {}
    ~NetStringBase_14262ab10() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14262ab10 : NetStringBase_14262ab10 {
    wchar_t buf[48];

    NetString48_14262ab10(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_14262ab10() {}
};

NetString2000_14262ab10 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_14262ab10& name, const NetString2000_14262ab10& val);

struct HttpRequest_14262ab10 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14262ab10::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_14262ab10(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_14262ab10

// @f4 0x14262abe0
// ?ApplyResponse@UgcContentUploadDetailsRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14262abf0 {
struct BNetResponseData_14262abf0;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    T* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14262abf0;


struct BNetPayload_14262abf0 {
    uint8_t data[0x230];
};

struct BNetScopedData_14262abf0 {
    BNetPayload_14262abf0* ptr;
    void (*deleter)(void*);

    BNetScopedData_14262abf0(BNetPayload_14262abf0* p);
    ~BNetScopedData_14262abf0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14262abf0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14262abf0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14262abf0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14262abf0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14262abf0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_14262abf0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14262abf0(BNetHttpResponse_14262abf0* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_14262abf0* self, BNetHttpResponse_14262abf0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_14262abf0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_14262abf0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_14262abf0* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
BNetPayload_14262abf0* bnet_UgcUploadDetails_ctor(BNetPayload_14262abf0* self);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_14262abf0* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertUploadDetails(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_14262abf0* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_14262abf0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_14262abf0**)&other);
}


inline BNetScopedData_14262abf0::BNetScopedData_14262abf0(BNetPayload_14262abf0* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetPayload_14262abf0* AllocPayload_14262abf0() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_14262abf0));
    if (mem) {
        return bnet_UgcUploadDetails_ctor(static_cast<BNetPayload_14262abf0*>(mem));
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14262abf0::HandleResponse_14262abf0(BNetHttpResponse_14262abf0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    uint64_t parseErr = 0;
    BNetErrorBuf_14262abf0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetScopedData_14262abf0 holder(AllocPayload_14262abf0());
    BNetPayload_14262abf0* payload = holder.ptr;
    bnet_UgcConverter_ConvertUploadDetails(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_14262abf0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14262abf0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_14262abf0

// @f4 0x14262ae40
// ?GetQuery@UgcContentUploadDetailsRequest@bnet@@CA?AV?$FixedString@$0EAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@_K@Z
namespace f4m_14262ae50 {
namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);
}

// The pointers of a string's storage (a vector in the original).
struct TextStorage
{
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
        {
            bnet::DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
    void clear() { last = first; }

    char* first;
    char* last;
    char* limit;
};

// The length of a text.
size_t impl_StringUtil_CodePointLength_2(const char* text);

// A number formatted as text: bnet::_impl::FixedString<128, 1, 1, StdAllocator<char>>.
class NumberText
{
public:
    NumberText() : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }
    // Formats into the string (printf style).
    NumberText& detail_FixedString_format(const char* format, ...);

    const char* c_str() const
    {
        return m_dynamicBuffer.limit - m_dynamicBuffer.first != 0 ? m_dynamicBuffer.first : m_buffer;
    }
    uint64_t length() const { return m_length; }

private:
    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[128];
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class impl_FixedString_dtor
{
public:
    explicit impl_FixedString_dtor(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        detail_FixedString_Append_2(text);
    }
    ~impl_FixedString_dtor();

    void append(const char* prefix, const char* value, size_t count)
    {
        detail_FixedString_Append_3(prefix, impl_StringUtil_CodePointLength_2(prefix));
        detail_FixedString_Append_3(value, count);
    }

private:
    // Append text, and append a number of characters.
    void detail_FixedString_Append_2(const char* text);
    void detail_FixedString_Append_3(const char* text, uint64_t count);

    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[1024];
};
typedef impl_FixedString_dtor FixedString1024;

extern const char* bnet_UgcContentUploadDetailsRequest_ENDPOINT;

namespace bnet
{
class UgcContentUploadDetailsRequest
{
private:
    static FixedString1024 GetQuery(uint64_t uploadId);
};
}

// src: PDB 1.10.155 0x14262ae50
FixedString1024 bnet::UgcContentUploadDetailsRequest::GetQuery(uint64_t uploadId)
{
    FixedString1024 query(bnet_UgcContentUploadDetailsRequest_ENDPOINT);
    NumberText id;
    id.detail_FixedString_format("%llu", uploadId);
    query.append("?upload_id=", id.c_str(), id.length());
    return query;
}
}   // namespace f4m_14262ae50

// @f4 0x14262b020
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcUploadDetails@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_14262b030 {
struct FixedStr_14262b030;
extern "C" void detail_FixedString_Append_4(FixedStr_14262b030* dst, const char* src, size_t len);

struct FixedStr_14262b030 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14262b030& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_4(this, o.buf, o.len);
    }
};

struct RawBody_14262b030 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14262b030 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14262b030 msg;
    FixedStr_14262b030 detail;
};

struct ResultObj_14262b030 {
    uint8_t pad[0x30];
    ErrorBlock_14262b030 err;
};

struct HttpResp_14262b030 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14262b030 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14262b030* result;

    void OnHttpError(HttpResp_14262b030* resp);
};

extern "C" RawBody_14262b030* bnet_HttpResponse_GetErrorMessage(HttpResp_14262b030* resp, RawBody_14262b030* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_14262b030* body, FixedStr_14262b030* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_14262b030* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14262b030::OnHttpError(HttpResp_14262b030* resp) {
    RawBody_14262b030 rawBody;
    RawBody_14262b030* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_14262b030 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_14262b030 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14262b030* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14262b030* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_4(dm, err.msg.buf, mlen);

    FixedStr_14262b030* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_4(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_14262b030*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14262b030*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14262b030
