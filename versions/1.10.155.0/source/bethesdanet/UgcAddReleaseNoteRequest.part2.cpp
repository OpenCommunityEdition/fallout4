#include "f4_common.h"
#include <intrin.h>

// @f4 0x14263eaf0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_14263eb00 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14263eb00 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14263eb00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14263eb00 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14263eb00() : ptr(0), len(0) {}
    ~NetStringBase_14263eb00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14263eb00 : NetStringBase_14263eb00 {
    wchar_t buf[48];

    NetString48_14263eb00(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_14263eb00() {}
};

NetString2000_14263eb00 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_14263eb00& name, const NetString2000_14263eb00& val);

struct HttpRequest_14263eb00 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14263eb00::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_14263eb00(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_14263eb00

// @f4 0x14263edc0
// ?ApplyResponse@UgcAddReleaseNoteRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14263edd0 {
// bnet_UgcAddReleaseNoteRequest_ApplyResponse: bnet::UgcAddReleaseNoteRequest, virtual function slot 3.

namespace bnet
{
typedef unsigned long long ErrorCode;

inline ErrorCode MakeErrorCode(unsigned int auiCategory, unsigned int auiCode)
{
    return ((unsigned long long)auiCategory << 32) | auiCode;
}

template <class T> class UniquePtr;
class BaseCallback;
template <> class UniquePtr<BaseCallback>
{
public:
    void* pImpl;
    ~UniquePtr();
};
typedef UniquePtr<BaseCallback> Result;

struct JsonValue
{
    int iType;
    unsigned int uiCode;
};

struct ReleaseNote
{
    void* pFirst;
    char data[0x328];
};

void bnet_UgcReleaseNote_dtor(ReleaseNote* apNote);                                // ~ReleaseNote
ReleaseNote* bnet_UgcReleaseNote_op_assign(ReleaseNote* apNote, const ReleaseNote* apOther);  // ReleaseNote::operator=

struct ParseInfo
{
    unsigned long long uiLine;
    unsigned long long uiColumn;
    char szMessage[0x200];
};

struct ReleaseNoteData
{
    char pad0[0x10];
    bool bValid;               // 10
    ReleaseNote kNote;         // 18
    ErrorCode kRequestError;   // 348
};

inline void DestroyElement(ReleaseNote* apElement)
{
    if (apElement)
        bnet_UgcReleaseNote_dtor(apElement);
}

}  // namespace bnet

extern "C" void (*DAT_1465a34c0)(void*);

namespace bnet
{
template <class T, unsigned int N>
struct InlineVector
{
    InlineVector() : pBegin(0), pEnd(0), uiCapacity(0), uiSize(0) {}
    __forceinline ~InlineVector()
    {
        Clear();
        if (pBegin)
        {
            T* pLast = pEnd;
            for (T* p = pBegin; p != pLast; ++p)
                DestroyElement(p);
            DAT_1465a34c0(pBegin);
        }
    }

    __forceinline void Clear()
    {
        if (pBegin == pEnd)
        {
            T* pStorage = (T*)kStorage;
            for (unsigned long long i = 0; i < uiSize; ++i)
                bnet_UgcReleaseNote_dtor(&pStorage[i]);
        }
        else
        {
            T* p = pBegin;
            T* pLast = pEnd;
            do
            {
                DestroyElement(p);
                ++p;
            } while (p != pLast);
            pEnd = pBegin;
        }
        uiSize = 0;
    }

    T* Data() { return pBegin != pEnd ? pBegin : (T*)kStorage; }

    T* pBegin;
    T* pEnd;
    unsigned long long uiCapacity;
    unsigned long long uiSize;
    char kStorage[sizeof(T) * N];
};

uint32_t bnet_HttpResponse_GetCode(JsonValue* apJson);
ErrorCode bnet_StatusCodeToUslError(unsigned int auiCode, uint32_t auiKind);
bool bnet_HttpResponse_HasError(JsonValue* apJson);
void* bnet_HttpResponse_GetData(JsonValue* apJson);
int bnet_ElementNode_GetNode(void* apObject, const char* apKey, void** appValue);
void bnet_UgcConverter_ConvertReleaseNoteArray(void* apValue, InlineVector<ReleaseNote, 10>* apNotes, ErrorCode* apError, ParseInfo* apInfo);

struct ReleaseNoteData;
Result impl_UniquePtrFactory_StaticCast(ReleaseNoteData* const& apData);

class UgcAddReleaseNoteRequest
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual Result bnet_UgcAddReleaseNoteRequest_ApplyResponse(JsonValue* apJson);
    virtual Result MakeResult(ErrorCode akError);  // 20
    virtual void Unk_05();
    virtual void Log(const char* apMessage);  // 30

    void bnet_HttpRequest_SetResponseInfo(JsonValue* apJson);

    char pad8[0x22648 - 0x8];
    ReleaseNoteData* pData;  // 22648
};

Result UgcAddReleaseNoteRequest::bnet_UgcAddReleaseNoteRequest_ApplyResponse(JsonValue* apJson)
{
    bnet_HttpRequest_SetResponseInfo(apJson);
    unsigned int uiCode = apJson->uiCode;
    ErrorCode kRequestError = bnet_StatusCodeToUslError(uiCode, bnet_HttpResponse_GetCode(apJson));
    if (bnet_HttpResponse_HasError(apJson))
        return MakeResult(kRequestError);

    void* pResponse;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(apJson), "platform.response", &pResponse))
    {
        Log("\"platform.response\" not found in Json");
        return MakeResult(MakeErrorCode(0x20000, 5));
    }

    InlineVector<ReleaseNote, 10> kNotes;
    ErrorCode kParseError;
    ParseInfo kInfo;
    kInfo.uiColumn = 0;
    kInfo.szMessage[0] = 0;
    bnet_UgcConverter_ConvertReleaseNoteArray(pResponse, &kNotes, &kParseError, &kInfo);
    if (kParseError)
    {
        Log(kInfo.szMessage);
        return MakeResult(kParseError);
    }
    if (kNotes.uiSize != 1)
    {
        Log("Expected only one release note in response");
        return MakeResult(MakeErrorCode(0x20000, 6));
    }

    ReleaseNote* pNote = kNotes.Data();
    ReleaseNoteData* pReleaseData = pData;
    pReleaseData->bValid = true;
    bnet_UgcReleaseNote_op_assign(&pReleaseData->kNote, pNote);
    pData->kRequestError = kRequestError;
    return impl_UniquePtrFactory_StaticCast(pData);
}
}  // namespace bnet
}   // namespace f4m_14263edd0

// @f4 0x14263f370
// ?SetResponseInfo@?$HttpRequest@V?$Callback@VUgcReleaseNote@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_14263f380 {
struct FixedStr_14263f380;
extern "C" void detail_FixedString_Append_2(FixedStr_14263f380* dst, const char* src, size_t len);

struct FixedStr_14263f380 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14263f380& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_14263f380 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14263f380 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14263f380 msg;
    FixedStr_14263f380 detail;
};

struct ResultObj_14263f380 {
    uint8_t pad[0x350];
    ErrorBlock_14263f380 err;
};

struct HttpResp_14263f380 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14263f380 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14263f380* result;

    void OnHttpError(HttpResp_14263f380* resp);
};

extern "C" RawBody_14263f380* bnet_HttpResponse_GetErrorMessage(HttpResp_14263f380* resp, RawBody_14263f380* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_14263f380* body, FixedStr_14263f380* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_14263f380* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14263f380::OnHttpError(HttpResp_14263f380* resp) {
    RawBody_14263f380 rawBody;
    RawBody_14263f380* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_14263f380 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_14263f380 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14263f380* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14263f380* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_14263f380* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_14263f380*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14263f380*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14263f380
