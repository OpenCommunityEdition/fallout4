#include "f4_common.h"


// @f4 0x142627820
// ??$AddHeader@AEAY0BB@$$CB_WAEAPEBD@BaseHttpRequest@bnet@@QEAAXAEAY0BB@$$CB_WAEAPEBD@Z
namespace f4m_142627830 {
// src: reasoned name (pushes a named text entry onto a writer's element stack)
typedef void (*FreeFunc)(void*);
extern FreeFunc DAT_1465a34c0;

struct TextBuffer
{
    char* pBegin;
    char* pCur;
    char* pEnd;
    unsigned __int64 uiCount;
    unsigned short usFlags;

    TextBuffer() : pBegin(0), pEnd(0), uiCount(0), usFlags(0) { pCur = 0; }
    ~TextBuffer() throw() { if (pBegin) DAT_1465a34c0(pBegin); }
    void Clear() { uiCount = 0; usFlags = 0; pCur = pBegin; }
    char pad[0x80 - 0x22];
};

struct Element
{
    TextBuffer kName;
    TextBuffer kValue;
    char kStorage[0x2040 - 0x100];
};

struct ElementStack
{
    Element* pCur;
    Element* pBegin;
    Element* pEnd;
    unsigned __int64 uiIndex;
    Element kInline;

    Element* Top() { if (pCur != pBegin) return pCur - 1 + uiIndex; return &kInline - 1 + uiIndex; }
};

struct StringRef { const char* pString; };

void impl_FixedVector_push_back(ElementStack* pStack, Element* pElement);
void detail_FixedString_Append(TextBuffer* pBuffer, const char* pText);
unsigned __int64 impl_StringUtil_CodePointLength(const char* pText);
void impl_FixedWString_Set(TextBuffer* pBuffer, const char* pText, unsigned __int64 uiLength);

struct ElementWriter
{
    char pad[0x1198];
    ElementStack kStack;

    void bnet_BaseHttpRequest_AddHeader(const char* pName, const StringRef& kValue);
};

void ElementWriter::bnet_BaseHttpRequest_AddHeader(const char* pName, const StringRef& kValue)
{
    {
        Element kElement;
        impl_FixedVector_push_back(&kStack, &kElement);
    }
    Element* pTop = kStack.Top();
    pTop->kName.Clear();
    detail_FixedString_Append(&pTop->kName, pName);
    pTop = kStack.Top();
    const char* pText = kValue.pString;
    impl_FixedWString_Set(&pTop->kValue, pText, impl_StringUtil_CodePointLength(pText) + 1);
}
}   // namespace f4m_142627830

// @f4 0x142627980
// ??$AddHeader@AEAY0L@$$CB_WAEAPEBD@BaseHttpRequest@bnet@@QEAAXAEAY0L@$$CB_WAEAPEBD@Z
namespace f4m_142627990 {
// src: reasoned name (pushes a named text entry onto a writer's element stack)
typedef void (*FreeFunc)(void*);
extern FreeFunc DAT_1465a34c0;

struct TextBuffer
{
    char* pBegin;
    char* pCur;
    char* pEnd;
    unsigned __int64 uiCount;
    unsigned short usFlags;

    TextBuffer() : pBegin(0), pEnd(0), uiCount(0), usFlags(0) { pCur = 0; }
    ~TextBuffer() throw() { if (pBegin) DAT_1465a34c0(pBegin); }
    void Clear() { uiCount = 0; usFlags = 0; pCur = pBegin; }
    char pad[0x80 - 0x22];
};

struct Element
{
    TextBuffer kName;
    TextBuffer kValue;
    char kStorage[0x2040 - 0x100];
};

struct ElementStack
{
    Element* pCur;
    Element* pBegin;
    Element* pEnd;
    unsigned __int64 uiIndex;
    Element kInline;

    Element* Top() { if (pCur != pBegin) return pCur - 1 + uiIndex; return &kInline - 1 + uiIndex; }
};

struct StringRef { const char* pString; };

void impl_FixedVector_push_back(ElementStack* pStack, Element* pElement);
void detail_FixedString_Append(TextBuffer* pBuffer, const char* pText);
unsigned __int64 impl_StringUtil_CodePointLength(const char* pText);
void impl_FixedWString_Set(TextBuffer* pBuffer, const char* pText, unsigned __int64 uiLength);

struct ElementWriter
{
    char pad[0x1198];
    ElementStack kStack;

    void bnet_BaseHttpRequest_AddHeader_2(const char* pName, const StringRef& kValue);
};

void ElementWriter::bnet_BaseHttpRequest_AddHeader_2(const char* pName, const StringRef& kValue)
{
    {
        Element kElement;
        impl_FixedVector_push_back(&kStack, &kElement);
    }
    Element* pTop = kStack.Top();
    pTop->kName.Clear();
    detail_FixedString_Append(&pTop->kName, pName);
    pTop = kStack.Top();
    const char* pText = kValue.pString;
    impl_FixedWString_Set(&pTop->kValue, pText, impl_StringUtil_CodePointLength(pText) + 1);
}
}   // namespace f4m_142627990

// @f4 0x1426282a0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_1426282b0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength_2(const wchar_t* s);
}
void detail_FixedString_Append_2(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426282b0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426282b0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426282b0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426282b0() : ptr(0), len(0) {}
    ~NetStringBase_1426282b0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426282b0 : NetStringBase_1426282b0 {
    wchar_t buf[48];

    NetString48_1426282b0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength_2(s);
        detail_FixedString_Append_2(this, s, l);
    }
    ~NetString48_1426282b0() {}
};

NetString2000_1426282b0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader_3(void* req, const NetString48_1426282b0& name, const NetString2000_1426282b0& val);

struct HttpRequest_1426282b0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426282b0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader_3(this, NetString48_1426282b0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426282b0

// @f4 0x142628a00
// ?SetResponseInfo@?$HttpRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_142628a10 {
struct FixedStr_142628a10;
extern "C" void detail_FixedString_Append_3(FixedStr_142628a10* dst, const char* src, size_t len);

struct FixedStr_142628a10 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142628a10& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_3(this, o.buf, o.len);
    }
};

struct RawBody_142628a10 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142628a10 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142628a10 msg;
    FixedStr_142628a10 detail;
};

struct ResultObj_142628a10 {
    uint8_t pad[0x20];
    ErrorBlock_142628a10 err;
};

struct HttpResp_142628a10 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142628a10 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142628a10* result;

    void OnHttpError(HttpResp_142628a10* resp);
};

extern "C" RawBody_142628a10* bnet_HttpResponse_GetErrorMessage(HttpResp_142628a10* resp, RawBody_142628a10* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_142628a10* body, FixedStr_142628a10* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_142628a10* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142628a10::OnHttpError(HttpResp_142628a10* resp) {
    RawBody_142628a10 rawBody;
    RawBody_142628a10* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_142628a10 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_142628a10 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142628a10* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142628a10* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_3(dm, err.msg.buf, mlen);

    FixedStr_142628a10* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_3(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_142628a10*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142628a10*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142628a10
