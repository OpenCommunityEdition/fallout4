#include "f4_common.h"
#include <new>

// @f4 0x14265e010
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_14265e020 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14265e020 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14265e020() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14265e020 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14265e020() : ptr(0), len(0) {}
    ~NetStringBase_14265e020() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14265e020 : NetStringBase_14265e020 {
    wchar_t buf[48];

    NetString48_14265e020(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_14265e020() {}
};

NetString2000_14265e020 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_14265e020& name, const NetString2000_14265e020& val);

struct HttpRequest_14265e020 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14265e020::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_14265e020(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_14265e020

// @f4 0x14265e0f0
// ?ApplyResponse@TwitchAccountInfoRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14265e100 {
namespace bnet {
template<class T> class UniquePtr {
public:
    T* ptr;
    void (*deleter)(T*);
    UniquePtr() : ptr(0), deleter(0) {}
    UniquePtr(UniquePtr& other) : ptr(other.ptr), deleter(other.deleter) {
        other.ptr = 0;
        other.deleter = 0;
    }
    ~UniquePtr() { if (deleter) deleter(ptr); }
    void take(UniquePtr&& other) {
        exchange(other);
        if (other.deleter) other.deleter(other.ptr);
        other.ptr = 0;
    }
    void exchange(UniquePtr& other) {
        void (*oldDeleter)(T*) = deleter;
        deleter = other.deleter;
        other.deleter = oldDeleter;
        T* old = ptr;
        ptr = other.ptr;
        other.ptr = old;
    }
};
class TwitchAccountInfoResult;
class BaseCallback {
public:
    char header[16];
    bool hasAccount;
    UniquePtr<TwitchAccountInfoResult> account;
    unsigned __int64 status;
    void SetAccount(UniquePtr<TwitchAccountInfoResult>&& owned) {
        hasAccount = true;
        account.exchange(owned);
        if (owned.deleter) owned.deleter(owned.ptr);
        owned.ptr = 0;
    }
};
}
extern void* (*impl_Memory_s_allocator)(size_t);
namespace bnet {
class TwitchAccountInfoResult {
    char accountInfo[0x130];
public:
    
    TwitchAccountInfoResult(UniquePtr<TwitchAccountInfoResult>);
};
}
using bnet::TwitchAccountInfoResult;
using bnet::UniquePtr;
typedef UniquePtr<TwitchAccountInfoResult> AccountPtr;
typedef unsigned __int64 ServiceStatus;
struct ErrorMessage {
    size_t capacity, length;
    char text[512];
    ErrorMessage() : length(0) { text[0] = 0; }
};
struct HttpResponse {
    unsigned state, code;
};
typedef bnet::BaseCallback ServiceReply;
class HttpRequest {
public:
    virtual void Release();
    virtual void Begin();
    virtual void Send();
    virtual void Complete();
    virtual UniquePtr<ServiceReply> Error(ServiceStatus);
    virtual void Cancel();
    virtual void SetErrorText(const char*);
    char requestStorage[0x22640];
    UniquePtr<ServiceReply> response;
    UniquePtr<ServiceReply> bnet_TwitchAccountInfoRequest_ApplyResponse(HttpResponse*);
};
extern void bnet_HttpRequest_SetResponseInfo(HttpRequest*, HttpResponse*);
extern unsigned bnet_HttpResponse_GetCode(HttpResponse*);
extern ServiceStatus bnet_StatusCodeToUslError(unsigned, unsigned);
extern bool bnet_HttpResponse_HasError(HttpResponse*);
extern void* bnet_HttpResponse_GetData(HttpResponse*);
extern AccountPtr bnet_TwitchConverter_CreateTwitchAccountData(void*, ServiceStatus&, ErrorMessage&);
extern AccountPtr impl_UniquePtrFactory_Create(TwitchAccountInfoResult*);

UniquePtr<ServiceReply> HttpRequest::bnet_TwitchAccountInfoRequest_ApplyResponse(HttpResponse* http) {
    bnet_HttpRequest_SetResponseInfo(this, http);
    const unsigned code = http->code;
    ServiceStatus status = bnet_StatusCodeToUslError(code, bnet_HttpResponse_GetCode(http));
    if (bnet_HttpResponse_HasError(http))
        return Error(status);
    AccountPtr parsed;
    ErrorMessage message;
    ServiceStatus parseError;
    parsed.take(bnet_TwitchConverter_CreateTwitchAccountData(bnet_HttpResponse_GetData(http), parseError, message));
    if (parseError) {
        SetErrorText(message.text);
        return Error(parseError);
    }
    response.ptr->SetAccount(impl_UniquePtrFactory_Create(
        ::new (impl_Memory_s_allocator(sizeof(TwitchAccountInfoResult))) TwitchAccountInfoResult(parsed)));
    response.ptr->status = status;
    return response;
}
}   // namespace f4m_14265e100

// @f4 0x14265e4d0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VTwitchAccountInfoResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_14265e4e0 {
struct FixedStr_14265e4e0;
extern "C" void detail_FixedString_Append_2(FixedStr_14265e4e0* dst, const char* src, size_t len);

struct FixedStr_14265e4e0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14265e4e0& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_14265e4e0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14265e4e0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14265e4e0 msg;
    FixedStr_14265e4e0 detail;
};

struct ResultObj_14265e4e0 {
    uint8_t pad[0x30];
    ErrorBlock_14265e4e0 err;
};

struct HttpResp_14265e4e0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14265e4e0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14265e4e0* result;

    void OnHttpError(HttpResp_14265e4e0* resp);
};

extern "C" RawBody_14265e4e0* bnet_HttpResponse_GetErrorMessage(HttpResp_14265e4e0* resp, RawBody_14265e4e0* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_14265e4e0* body, FixedStr_14265e4e0* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_14265e4e0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14265e4e0::OnHttpError(HttpResp_14265e4e0* resp) {
    RawBody_14265e4e0 rawBody;
    RawBody_14265e4e0* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_14265e4e0 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_14265e4e0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14265e4e0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14265e4e0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_14265e4e0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_14265e4e0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14265e4e0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14265e4e0
