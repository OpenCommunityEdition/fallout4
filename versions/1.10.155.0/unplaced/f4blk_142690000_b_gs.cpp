#include "f4_common.h"
#include <new>
#include <utility>


// 1.10.163: 0x14269bca0
namespace f4m_14269bca0 {
struct FixedStr_14269bca0;
extern "C" void FUN_1425fc510(FixedStr_14269bca0* dst, const char* src, size_t len);

struct FixedStr_14269bca0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14269bca0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14269bca0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14269bca0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14269bca0 msg;
    FixedStr_14269bca0 detail;
};

struct ResultObj_14269bca0 {
    uint8_t pad[0x30];
    ErrorBlock_14269bca0 err;
};

struct HttpResp_14269bca0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14269bca0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14269bca0* result;

    void OnHttpError(HttpResp_14269bca0* resp);
};

extern "C" RawBody_14269bca0* FUN_142682790(HttpResp_14269bca0* resp, RawBody_14269bca0* out);
extern "C" void FUN_142608120(RawBody_14269bca0* body, FixedStr_14269bca0* out);
extern "C" uint32_t FUN_142682670(HttpResp_14269bca0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14269bca0::OnHttpError(HttpResp_14269bca0* resp) {
    RawBody_14269bca0 rawBody;
    RawBody_14269bca0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14269bca0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14269bca0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14269bca0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14269bca0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14269bca0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14269bca0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14269bca0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14269bca0
