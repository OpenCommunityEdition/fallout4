#include "f4_common.h"


// @f4 0x1426dd8f0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_1426dd900 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426dd900 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426dd900() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426dd900 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426dd900() : ptr(0), len(0) {}
    ~NetStringBase_1426dd900() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426dd900 : NetStringBase_1426dd900 {
    wchar_t buf[48];

    NetString48_1426dd900(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_1426dd900() {}
};

NetString2000_1426dd900 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_1426dd900& name, const NetString2000_1426dd900& val);

struct HttpRequest_1426dd900 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426dd900::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_1426dd900(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426dd900

// @f4 0x1426dd9d0
// ?ApplyResponse@SessionResumeTokenRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426dd9e0 {
struct BNetResponseData_1426dd9e0;

struct BNetResultPtr_1426dd9e0 {
    void* ptr;
    void* pad;
    BNetResultPtr_1426dd9e0(const BNetResultPtr_1426dd9e0& other);
    ~BNetResultPtr_1426dd9e0();
};

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
}

struct BNetParsed_1426dd9e0 {
    void* ptr;
    uint8_t pad08[72];
    ~BNetParsed_1426dd9e0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct BNetJsonVal_1426dd9e0 {
    uint64_t f0;
    uint64_t f8;
    BNetJsonVal_1426dd9e0() : f0(0), f8(0) {}
    BNetParsed_1426dd9e0 bnet_JsonSubString_str() throw(...);
};

struct BNetResponseData_1426dd9e0 {
    uint8_t pad0[96];
    uint64_t statusCode;
};

struct BNetHttpResponse_1426dd9e0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426dd9e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr_1426dd9e0 MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426dd9e0* result;

    BNetResultPtr_1426dd9e0 HandleResponse_1426dd9e0(BNetHttpResponse_1426dd9e0* resp);
};

extern "C" {
void bnet_HttpRequest_SetResponseInfo(BNetHandler_1426dd9e0* self, BNetHttpResponse_1426dd9e0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_1426dd9e0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_1426dd9e0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_1426dd9e0* resp);
int bnet_ElementNode_GetString(void* json, const char* key, BNetJsonVal_1426dd9e0* outVal);
void bnet_Callback_SetData(BNetResponseData_1426dd9e0* dst, const BNetParsed_1426dd9e0& src) throw(...);
void impl_UniquePtrFactory_StaticCast(BNetResultPtr_1426dd9e0* out, BNetResponseData_1426dd9e0** src) throw(...);
}

inline BNetResultPtr_1426dd9e0::BNetResultPtr_1426dd9e0(const BNetResultPtr_1426dd9e0& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_1426dd9e0**)&other);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
BNetResultPtr_1426dd9e0 BNetHandler_1426dd9e0::HandleResponse_1426dd9e0(BNetHttpResponse_1426dd9e0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetJsonVal_1426dd9e0 val;
    if (bnet_ElementNode_GetString(bnet_HttpResponse_GetData(resp), "platform.response", &val) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    this->result->statusCode = errCode;
    bnet_Callback_SetData(this->result, val.bnet_JsonSubString_str());
    return *reinterpret_cast<BNetResultPtr_1426dd9e0*>(&this->result);
}
}   // namespace f4m_1426dd9e0

// @f4 0x1426ddc30
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_1426ddc40 {
struct FixedStr_1426ddc40;
extern "C" void detail_FixedString_Append_2(FixedStr_1426ddc40* dst, const char* src, size_t len);

struct FixedStr_1426ddc40 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426ddc40& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_1426ddc40 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426ddc40 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426ddc40 msg;
    FixedStr_1426ddc40 detail;
};

struct ResultObj_1426ddc40 {
    uint8_t pad[0x68];
    ErrorBlock_1426ddc40 err;
};

struct HttpResp_1426ddc40 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426ddc40 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426ddc40* result;

    void OnHttpError(HttpResp_1426ddc40* resp);
};

extern "C" RawBody_1426ddc40* bnet_HttpResponse_GetErrorMessage(HttpResp_1426ddc40* resp, RawBody_1426ddc40* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_1426ddc40* body, FixedStr_1426ddc40* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_1426ddc40* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426ddc40::OnHttpError(HttpResp_1426ddc40* resp) {
    RawBody_1426ddc40 rawBody;
    RawBody_1426ddc40* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_1426ddc40 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_1426ddc40 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426ddc40* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426ddc40* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_1426ddc40* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_1426ddc40*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426ddc40*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426ddc40
