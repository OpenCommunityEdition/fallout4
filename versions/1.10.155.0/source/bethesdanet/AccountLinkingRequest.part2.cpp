#include "f4_common.h"
#include <new>

// @f4 0x142650400
// ??0AccountLinkingRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBUExternalAuthInfo@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_142650410 {
struct CbBase_142650240;
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
struct LinkDetails {
    unsigned char prefix[8];
    unsigned platform;
    unsigned char alignment[4];
    const char* first;
    const char* last;
    const char* limit;
    size_t length;
    char inlineToken[1];
    const char* Token() const { return limit == first ? inlineToken : first; }
};
RequestString bnet_AccountUtil_GenerateLinkAccountUrl(const char* route, const LinkDetails* details);
extern const char* DAT_1438b92f8;
struct RequestBodyWriter {
    void impl_JsonBuilder_ObjectBegin();
    void impl_JsonBuilder_AddKeyValue(const char* name, const char* value);
    void impl_JsonBuilder_ObjectBegin_2(const char* name);
    void impl_JsonBuilder_ObjectEnd();
};

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class AccountLinkingResult;
typedef UniquePtr<AccountLinkingResult> AccountLinkingCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<AccountLinkingCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142650240&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char*);
    void bnet_BaseHttpRequest_AddUserToken(const void*);
    void bnet_BaseHttpRequest_AddBEAMPlatform();
};
typedef HttpRequest<Callback<AccountLinkingCallbackValue,HttpResponseInfo> > AccountLinkingBase;
class AccountLinkingRequest : public AccountLinkingBase {
public:
    AccountLinkingRequest(const void* service, const void* session, const LinkDetails* details, int, const CbBase_142650240& callback);
private:
    unsigned char storage[0x215d8 - sizeof(AccountLinkingBase)];
    RequestBodyWriter writer;
};
// src: bnet::AccountLinkingRequest RTTI, bound HTTP base and nested JSON token field.
AccountLinkingRequest::AccountLinkingRequest(const void* service, const void* session, const LinkDetails* details, int, const CbBase_142650240& callback)
    : AccountLinkingBase(1, service, bnet_AccountUtil_GenerateLinkAccountUrl(DAT_1438b92f8, details).Data(), 2, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    bnet_BaseHttpRequest_AddUserToken(session);
    bnet_BaseHttpRequest_AddBEAMPlatform();
    const char* token = details->Token();
    writer.impl_JsonBuilder_ObjectBegin();
    writer.impl_JsonBuilder_ObjectBegin_2("payload");
    writer.impl_JsonBuilder_AddKeyValue("token", token);
    writer.impl_JsonBuilder_ObjectEnd();
    writer.impl_JsonBuilder_ObjectEnd();
}
}
}   // namespace f4m_142650410

// @f4 0x142650890
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_1426508a0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426508a0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426508a0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426508a0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426508a0() : ptr(0), len(0) {}
    ~NetStringBase_1426508a0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426508a0 : NetStringBase_1426508a0 {
    wchar_t buf[48];

    NetString48_1426508a0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_1426508a0() {}
};

NetString2000_1426508a0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_1426508a0& name, const NetString2000_1426508a0& val);

struct HttpRequest_1426508a0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426508a0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_1426508a0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426508a0

// @f4 0x142650b60
// ?ApplyResponse@AccountLinkingRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142650b70 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

// Decoded token bytes.  src: f4decomp_symbols.json (FixedString_1426501b0 move constructor)
struct FixedString_1426501b0 {
    FixedString_1426501b0(FixedString_1426501b0&& arOther);
    ~FixedString_1426501b0() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    uint64_t m_auiBuffer[0x450 / 8];
};

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString(FixedString&& arOther);
    ~FixedString() throw()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
        }
    }

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    size_t m_uiSize;
    T m_acBuffer[Capacity];
};

}  // namespace _detail
}  // namespace _impl

typedef _impl::_detail::FixedString<char, 0x400, 1, 1, _impl::StdAllocator<char> > MessageString;

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Decodes the token bytes.
    FixedString_1426501b0 bnet_JsonSubString_str() const;
    // Unescapes the text.
    MessageString bnet_JsonSubString_str_2() const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named string child.
    ErrorCode bnet_ElementNode_GetString(const char* apName, StringRef* apValue) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr() throw()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

}  // namespace bnet

// The token kind of an HTTP error code.
inline int TokenKind(int aiError)
{
    switch (aiError) {
    case 0x4f4c:
        return 5;
    case 0x4f4d:
        return 4;
    case 0x4f4e:
        return 3;
    default:
        return 0;
    }
}

// A token and its kind.
struct Unknown142650b70Token {
    Unknown142650b70Token(FixedString_1426501b0&& arBytes, int aiError) : kBytes(static_cast<FixedString_1426501b0&&>(arBytes)), iKind(TokenKind(aiError)) {}
    Unknown142650b70Token(Unknown142650b70Token&& arOther) : kBytes(static_cast<FixedString_1426501b0&&>(arOther.kBytes)), iKind(arOther.iKind) {}

    FixedString_1426501b0 kBytes;   // 000
    int iKind;                      // 470
};

// The reply's data: the token, its kind and the message.
struct Unknown142650b70Reply : Unknown142650b70Token {
    Unknown142650b70Reply(Unknown142650b70Token&& arToken, bnet::MessageString&& arMessage)
        : Unknown142650b70Token(static_cast<Unknown142650b70Token&&>(arToken)), kMessage(static_cast<bnet::MessageString&&>(arMessage)) {}

    bnet::MessageString kMessage;   // 478
};

// Makes the reply's data on the SDK's heap.
inline Unknown142650b70Reply* NewReply(Unknown142650b70Token&& arToken, bnet::MessageString&& arMessage)
{
    return new (impl_Memory_s_allocator(sizeof(Unknown142650b70Reply)))
        Unknown142650b70Reply(static_cast<Unknown142650b70Token&&>(arToken), static_cast<bnet::MessageString&&>(arMessage));
}

// Hands the reply's data to its owner with the SDK's deleter.
bnet::UniquePtr<Unknown142650b70Reply> impl_UniquePtrFactory_Create(Unknown142650b70Reply* apReply);

// Where a request's reply goes.
struct Unknown142650b70Callback {
    // Stores the reply's data.
    void bnet_Callback_SetData(bnet::UniquePtr<Unknown142650b70Reply>&& arReply);

    char acHeader[0x28];
    uint64_t uiResult;      // 28
};

// What a request handler returns.
struct Unknown142650b70Result {
    ~Unknown142650b70Result();

    void* pData;
};

// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142651050::OnHttpError)
struct HttpResp_142651050 {
    // The HTTP-level error code.
    int bnet_HttpResponse_GetCode();
    // Whether the request failed.
    bool bnet_HttpResponse_HasError();
    // The parsed reply.
    const bnet::ElementNode* bnet_HttpResponse_GetData();

    int iUnk00;
    int iStatus;    // 04
};

// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToUslError(int aiStatus, int aiError);
// The result of a finished request.
Unknown142650b70Result impl_UniquePtrFactory_StaticCast(Unknown142650b70Callback** appCallback);

// "access_token", "message" and their "not found" messages.
extern const char DAT_143059e50[];
extern const char DAT_143059e60[];
extern const char DAT_142d12238[];
extern const char DAT_143059e88[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142651050::OnHttpError)
class ReqHandler_142651050 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Unknown142650b70Result MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142651050* apResp);

    // Handles the token reply.
    Unknown142650b70Result bnet_AccountLinkingRequest_ApplyResponse(HttpResp_142651050* apResp);

    char acData[0x22640];
    Unknown142650b70Callback* m_pCallback;      // 22648
};

// Handles the token reply: reports HTTP errors, decodes the access token and hands it over with the message.
// src: reasoned from the code (bnet SDK request handler)
Unknown142650b70Result ReqHandler_142651050::bnet_AccountLinkingRequest_ApplyResponse(HttpResp_142651050* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    bnet::StringRef kAccessToken;
    if (apResp->bnet_HttpResponse_GetData()->bnet_ElementNode_GetString(DAT_143059e50, &kAccessToken) != bnet::ElementNode::kOK) {
        SetError(DAT_143059e60);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::StringRef kMessage;
    if (apResp->bnet_HttpResponse_GetData()->bnet_ElementNode_GetString(DAT_142d12238, &kMessage) != bnet::ElementNode::kOK) {
        SetError(DAT_143059e88);
        return MakeResult(0x0002000000000005ull);
    }
    Unknown142650b70Token kToken(kAccessToken.bnet_JsonSubString_str(), apResp->bnet_HttpResponse_GetCode());
    m_pCallback->uiResult = uiResult;
    m_pCallback->bnet_Callback_SetData(impl_UniquePtrFactory_Create(NewReply(static_cast<Unknown142650b70Token&&>(kToken), kMessage.bnet_JsonSubString_str_2())));
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_142650b70

// @f4 0x142651040
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VAccountLinkingResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_142651050 {
struct FixedStr_142651050;
extern "C" void detail_FixedString_Append_2(FixedStr_142651050* dst, const char* src, size_t len);

struct FixedStr_142651050 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142651050& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_142651050 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142651050 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142651050 msg;
    FixedStr_142651050 detail;
};

struct ResultObj_142651050 {
    uint8_t pad[0x30];
    ErrorBlock_142651050 err;
};

struct HttpResp_142651050 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142651050 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142651050* result;

    void OnHttpError(HttpResp_142651050* resp);
};

extern "C" RawBody_142651050* bnet_HttpResponse_GetErrorMessage(HttpResp_142651050* resp, RawBody_142651050* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_142651050* body, FixedStr_142651050* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_142651050* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142651050::OnHttpError(HttpResp_142651050* resp) {
    RawBody_142651050 rawBody;
    RawBody_142651050* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_142651050 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_142651050 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142651050* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142651050* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_142651050* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_142651050*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142651050*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142651050
