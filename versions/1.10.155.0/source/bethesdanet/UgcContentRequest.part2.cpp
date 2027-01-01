#include "f4_common.h"


// @f4 0x142629a00
// ??0UgcContentRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDAEBV?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_142629a10 {
struct CbBase_1426293e0;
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
namespace bnet { _impl::UgcPath bnet_UgcContentRequest_GetQuery(const char*); }

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcContent;
typedef UniquePtr<UgcContent> UgcContentCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcContentCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426293e0&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddLanguage();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options, bool enabled);
};
typedef HttpRequest<Callback<UgcContentCallbackValue,HttpResponseInfo> > UgcContentRequestBase;
class UgcContentRequest : public UgcContentRequestBase {
public:
    UgcContentRequest(const void* options, const void* service, const char* contentId, const CbBase_1426293e0& callback);
};

// src: bnet::UgcContentRequest RTTI and the bound HTTP base constructor.
UgcContentRequest::UgcContentRequest(const void* options, const void* service, const char* contentId, const CbBase_1426293e0& callback)
    : UgcContentRequestBase(6, service, bnet_UgcContentRequest_GetQuery(contentId).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options, true);
    bnet_BaseHttpRequest_AddLanguage();
}
}
}   // namespace f4m_142629a10

// @f4 0x142629cd0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_142629ce0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142629ce0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142629ce0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142629ce0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142629ce0() : ptr(0), len(0) {}
    ~NetStringBase_142629ce0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142629ce0 : NetStringBase_142629ce0 {
    wchar_t buf[48];

    NetString48_142629ce0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142629ce0() {}
};

NetString2000_142629ce0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142629ce0& name, const NetString2000_142629ce0& val);

struct HttpRequest_142629ce0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142629ce0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142629ce0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142629ce0

// @f4 0x142629db0
// ?ApplyResponse@UgcContentRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142629dc0 {
struct BNetResponseData_142629dc0;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    void* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142629dc0;


extern "C" void* (*impl_Memory_s_allocator)(size_t size);
extern "C" const char DAT_143053c58[];   // "platform.response.content"
extern "C" const char DAT_143053c78[];   // the not-found message

// The parsed content payload (0xbfe0 bytes) with its own constructor (0x142629670).
struct BNetPayload_142629670 {
    BNetPayload_142629670();
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    uint8_t data[0xbfe0];
};
typedef BNetPayload_142629670 BNetPayload_142629670;

struct BNetScopedData_142629dc0 {
    BNetPayload_142629670* ptr;
    void (*deleter)(void*);

    BNetScopedData_142629dc0(BNetPayload_142629670* p);
    ~BNetScopedData_142629dc0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142629dc0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142629dc0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142629dc0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142629dc0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142629dc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142629dc0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142629dc0(BNetHttpResponse_142629dc0* resp);
};

extern "C" {
void bnet_HttpRequest_SetResponseInfo(BNetHandler_142629dc0* self, BNetHttpResponse_142629dc0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_142629dc0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_142629dc0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_142629dc0* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_142629dc0* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertContent(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf_142629dc0* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142629dc0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_142629dc0**)&other);
}


inline BNetScopedData_142629dc0::BNetScopedData_142629dc0(BNetPayload_142629670* p) {
    impl_UniquePtrFactory_Create(this, p);
}



// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name (0x142629dc0: the content-key sibling of 0x14263d7c0)
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142629dc0::HandleResponse_142629dc0(BNetHttpResponse_142629dc0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), DAT_143053c58, &node) != 0) {
        this->LogError(DAT_143053c78);
        return this->MakeError(0x2000000000005ULL);
    }

    uint64_t parseErr = 0;
    BNetScopedData_142629dc0 holder(new (impl_Memory_s_allocator(sizeof(BNetPayload_142629670))) BNetPayload_142629670);
    BNetErrorBuf_142629dc0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142629670* payload = holder.ptr;
    bnet_UgcConverter_ConvertContent(node, false, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142629dc0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142629670* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142629dc0

// @f4 0x14262a150
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcContent@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_14262a160 {
struct FixedStr_14262a160;
extern "C" void detail_FixedString_Append_2(FixedStr_14262a160* dst, const char* src, size_t len);

struct FixedStr_14262a160 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14262a160& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_14262a160 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14262a160 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14262a160 msg;
    FixedStr_14262a160 detail;
};

struct ResultObj_14262a160 {
    uint8_t pad[0x30];
    ErrorBlock_14262a160 err;
};

struct HttpResp_14262a160 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14262a160 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14262a160* result;

    void OnHttpError(HttpResp_14262a160* resp);
};

extern "C" RawBody_14262a160* bnet_HttpResponse_GetErrorMessage(HttpResp_14262a160* resp, RawBody_14262a160* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_14262a160* body, FixedStr_14262a160* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_14262a160* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14262a160::OnHttpError(HttpResp_14262a160* resp) {
    RawBody_14262a160 rawBody;
    RawBody_14262a160* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_14262a160 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_14262a160 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14262a160* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14262a160* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_14262a160* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_14262a160*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14262a160*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14262a160
