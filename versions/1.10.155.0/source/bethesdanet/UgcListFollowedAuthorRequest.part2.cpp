#include "f4_common.h"


// @f4 0x142637920
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAX
namespace f4m_142637930 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142637930 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142637930() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142637930 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142637930() : ptr(0), len(0) {}
    ~NetStringBase_142637930() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142637930 : NetStringBase_142637930 {
    wchar_t buf[48];

    NetString48_142637930(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142637930() {}
};

NetString2000_142637930 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142637930& name, const NetString2000_142637930& val);

struct HttpRequest_142637930 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142637930::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142637930(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142637930

// @f4 0x142637a00
// ?ApplyResponse@UgcListFollowedAuthorRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142637a10 {
struct BNetResponseData_142637a10;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142637a10;


struct BNetPayload_142637a10 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x5a0];
};

struct BNetScopedData_142637a10 {
    BNetPayload_142637a10* ptr;
    void (*deleter)(void*);

    BNetScopedData_142637a10(BNetPayload_142637a10* p);
    ~BNetScopedData_142637a10() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142637a10 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142637a10 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142637a10 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142637a10 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142637a10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142637a10* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142637a10(BNetHttpResponse_142637a10* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_142637a10* self, BNetHttpResponse_142637a10* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_142637a10* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_142637a10* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_142637a10* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_142637a10* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertAuthorArray(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_142637a10* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142637a10** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_142637a10**)&other);
}


inline BNetScopedData_142637a10::BNetScopedData_142637a10(BNetPayload_142637a10* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetPayload_142637a10* AllocPayload_142637a10() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_142637a10));
    if (mem) {
        BNetPayload_142637a10* p = static_cast<BNetPayload_142637a10*>(mem);
        p->f0 = 0;
        p->f8 = 0;
        p->f10 = 0;
        p->f18 = 0;
        return p;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142637a10::HandleResponse_142637a10(BNetHttpResponse_142637a10* resp) {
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

    BNetScopedData_142637a10 holder(AllocPayload_142637a10());
    uint64_t parseErr = 0;
    BNetErrorBuf_142637a10 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142637a10* payload = holder.ptr;
    bnet_UgcConverter_ConvertAuthorArray(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142637a10* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142637a10* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142637a10

// @f4 0x142637db0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcAuthor@bnet@@$0BE@$00V?$StdAllocator@VUgcAuthor@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEB
namespace f4m_142637dc0 {
struct FixedStr_142637dc0;
extern "C" void detail_FixedString_Append_2(FixedStr_142637dc0* dst, const char* src, size_t len);

struct FixedStr_142637dc0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142637dc0& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_142637dc0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142637dc0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142637dc0 msg;
    FixedStr_142637dc0 detail;
};

struct ResultObj_142637dc0 {
    uint8_t pad[0x30];
    ErrorBlock_142637dc0 err;
};

struct HttpResp_142637dc0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142637dc0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142637dc0* result;

    void OnHttpError(HttpResp_142637dc0* resp);
};

extern "C" RawBody_142637dc0* bnet_HttpResponse_GetErrorMessage(HttpResp_142637dc0* resp, RawBody_142637dc0* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_142637dc0* body, FixedStr_142637dc0* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_142637dc0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142637dc0::OnHttpError(HttpResp_142637dc0* resp) {
    RawBody_142637dc0 rawBody;
    RawBody_142637dc0* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_142637dc0 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_142637dc0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142637dc0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142637dc0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_142637dc0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_142637dc0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142637dc0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142637dc0
