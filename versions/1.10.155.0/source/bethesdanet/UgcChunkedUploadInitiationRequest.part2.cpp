#include "f4_common.h"
#include <emmintrin.h>
#include <stdlib.h>

// @f4 0x142697e10
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_142697e20 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142697e20 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142697e20() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142697e20 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142697e20() : ptr(0), len(0) {}
    ~NetStringBase_142697e20() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142697e20 : NetStringBase_142697e20 {
    wchar_t buf[48];

    NetString48_142697e20(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142697e20() {}
};

NetString2000_142697e20 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142697e20& name, const NetString2000_142697e20& val);

struct HttpRequest_142697e20 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142697e20::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142697e20(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142697e20

// @f4 0x142698130
// ?SetResponseInfo@?$HttpRequest@V?$Callback@_KVHttpResponseInfo@bnet@@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_142698140 {
struct FixedStr_142698140;
extern "C" void detail_FixedString_Append_2(FixedStr_142698140* dst, const char* src, size_t len);

struct FixedStr_142698140 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142698140& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_142698140 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142698140 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142698140 msg;
    FixedStr_142698140 detail;
};

struct ResultObj_142698140 {
    uint8_t pad[0x28];
    ErrorBlock_142698140 err;
};

struct HttpResp_142698140 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142698140 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142698140* result;

    void OnHttpError(HttpResp_142698140* resp);
};

extern "C" RawBody_142698140* bnet_HttpResponse_GetErrorMessage(HttpResp_142698140* resp, RawBody_142698140* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_142698140* body, FixedStr_142698140* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_142698140* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142698140::OnHttpError(HttpResp_142698140* resp) {
    RawBody_142698140 rawBody;
    RawBody_142698140* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_142698140 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_142698140 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142698140* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142698140* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_142698140* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_142698140*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142698140*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142698140
