#include "f4_common.h"
#include <vector>


// 1.10.163: 0x142671a80
namespace f4m_142671a80 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);
extern const char DAT_142c4c18c[];

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

extern void (*DAT_1465a34c0)(void*);

// A number formatted as text.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[32];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    NumberText& FUN_1425e5c50(const char* format, ...);
};

namespace bnet
{
namespace Entitlements
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ProductEntitlementsFile
{
// src: PDB 1.10.155 0x142671a80
Url BuildUrl(int productId)
{
    Url url("/entitlements/products/");
    FUN_142684860(&url, NumberText().FUN_1425e5c50(DAT_142c4c18c, productId).Data());
    FUN_142684860(&url, "entitlements");
    return url;
}
}
}
}
}   // namespace f4m_142671a80

// 1.10.163: 0x142671d10
namespace f4m_142671d10 {
struct FixedStr_142671d10;
extern "C" void FUN_1425fc510(FixedStr_142671d10* dst, const char* src, size_t len);

struct FixedStr_142671d10 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142671d10& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142671d10 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142671d10 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142671d10 msg;
    FixedStr_142671d10 detail;
};

struct ResultObj_142671d10 {
    uint8_t pad[0x30];
    ErrorBlock_142671d10 err;
};

struct HttpResp_142671d10 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142671d10 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142671d10* result;

    void OnHttpError(HttpResp_142671d10* resp);
};

extern "C" RawBody_142671d10* FUN_142682790(HttpResp_142671d10* resp, RawBody_142671d10* out);
extern "C" void FUN_142608120(RawBody_142671d10* body, FixedStr_142671d10* out);
extern "C" uint32_t FUN_142682670(HttpResp_142671d10* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142671d10::OnHttpError(HttpResp_142671d10* resp) {
    RawBody_142671d10 rawBody;
    RawBody_142671d10* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142671d10 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142671d10 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142671d10* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142671d10* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142671d10* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142671d10*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142671d10*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142671d10
