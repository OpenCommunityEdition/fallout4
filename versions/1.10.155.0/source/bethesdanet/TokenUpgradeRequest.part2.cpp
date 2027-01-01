#include "f4_common.h"
#include <new>

// @f4 0x1426c3a80
// ??$?0W4SecretQuestion@bnet@@@ToValue@_detail@_impl@bnet@@QEAA@W4SecretQuestion@3@PEAX@Z
namespace f4m_1426c3a90 {
extern void (__cdecl* DAT_1465a34c0)(void*);

namespace bnet
{
    namespace _impl
    {
        template <class T> class StdAllocator {};

        // Heap block of a FixedString (laid out like std::vector<char>).
        struct HeapText
        {
            char* pFirst;
            char* pLast;
            char* pEnd;

            HeapText() : pFirst(0), pLast(0), pEnd(0) {}
            void clear() { pLast = pFirst; }
        };

        // Text with inline storage for N chars; a heap block is used once one is allocated.
        // The storage empties itself as it is made, before the string owns it.
        template <unsigned N>
        struct TextStorage
        {
            HeapText kHeap;
            uint64_t uiSize;
            char aStorage[N];

            TextStorage() : uiSize(0)
            {
                aStorage[0] = 0;
                kHeap.clear();
            }
        };

        template <unsigned N, bool B1, bool B2, class A>
        class FixedString : public TextStorage<N>
        {
        public:
            
            FixedString() {}
            ~FixedString()
            {
                if (this->kHeap.pFirst)
                    DAT_1465a34c0(this->kHeap.pFirst);
            }

            const char* c_str() const { return this->kHeap.pEnd != this->kHeap.pFirst ? this->kHeap.pFirst : this->aStorage; }
            uint64_t size() const { return this->uiSize; }
            void clear()
            {
                this->uiSize = 0;
                this->aStorage[0] = 0;
                this->kHeap.clear();
            }
            FixedString& operator=(const FixedString& arOther);
        };
    }
}

// N = 0x708: the append callee caps inline text at 0x707 chars. The two bool arguments are a guess.
typedef bnet::_impl::FixedString<0x708, true, true, bnet::_impl::StdAllocator<char> > String_1426c3a90;

void detail_FixedString_Append(bnet::_impl::TextStorage<0x708>* apString, const char* apText, uint64_t auiLength);   // append
String_1426c3a90 detail_ToValue_ctor(unsigned int auiValue);                                   // format the value

template <unsigned N, bool B1, bool B2, class A>
inline bnet::_impl::FixedString<N, B1, B2, A>& bnet::_impl::FixedString<N, B1, B2, A>::operator=(const FixedString& arOther)
{
    clear();
    detail_FixedString_Append(this, arOther.c_str(), arOther.size());
    return *this;
}

// src: reasoned name, 0x1426c3a90. Object whose first member is the text of a formatted value.
struct ResultText_1426c3a90 : bnet::_impl::TextStorage<0x708>
{
    ~ResultText_1426c3a90()
    {
        if (kHeap.pFirst)
            DAT_1465a34c0(kHeap.pFirst);
    }
    ResultText_1426c3a90& operator=(const String_1426c3a90& arOther)
    {
        uiSize = 0;
        aStorage[0] = 0;
        kHeap.clear();
        detail_FixedString_Append(this, arOther.c_str(), arOther.size());
        return *this;
    }
};

struct Result_1426c3a90
{
    ResultText_1426c3a90 kText;

    Result_1426c3a90(unsigned int auiValue);
};

Result_1426c3a90::Result_1426c3a90(unsigned int auiValue)
{
    kText = detail_ToValue_ctor(auiValue);
}
}   // namespace f4m_1426c3a90

// @f4 0x1426c3b40
// ??$AddKeyValue@W4SecretQuestion@bnet@@@JsonBuilder@_impl@bnet@@QEAAXPEBDW4SecretQuestion@2@@Z
namespace f4m_1426c3b50 {
// A bnet HTTP request set-up step: prepares the request, attaches the session, then builds a URL string from an id and
// hands it to the request.  Real names unknown (neighbours are bnet HttpRequest code); reasoned names.

namespace bnet
{
    class Session;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the URL builders.
    class UrlString
    {
    public:
        ~UrlString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0x710];// 20
    };

    UrlString detail_ToValue_ctor_2(int aiId, int aiFlags);

    class HttpRequest_1426c3b50
    {
    public:
        void Setup(const Session* apSession, int aiId);
    };

    void impl_JsonBuilder_AddSeparator(HttpRequest_1426c3b50* apThis);
    void impl_JsonBuilder_AddKey(HttpRequest_1426c3b50* apThis, const Session* apSession);
    void detail_FixedString_Append_2(HttpRequest_1426c3b50* apThis, const char* apUrl);

    void HttpRequest_1426c3b50::Setup(const Session* apSession, int aiId)
    {
        impl_JsonBuilder_AddSeparator(this);
        impl_JsonBuilder_AddKey(this, apSession);
        detail_FixedString_Append_2(this, detail_ToValue_ctor_2(aiId, 0).c_str());
    }
}
}   // namespace f4m_1426c3b50

// @f4 0x1426c4300
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_1426c4310 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append_3(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426c4310 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426c4310() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426c4310 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426c4310() : ptr(0), len(0) {}
    ~NetStringBase_1426c4310() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426c4310 : NetStringBase_1426c4310 {
    wchar_t buf[48];

    NetString48_1426c4310(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append_3(this, s, l);
    }
    ~NetString48_1426c4310() {}
};

NetString2000_1426c4310 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_1426c4310& name, const NetString2000_1426c4310& val);

struct HttpRequest_1426c4310 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426c4310::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_1426c4310(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426c4310

// @f4 0x1426c43e0
// ?ApplyResponse@TokenUpgradeRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426c43f0 {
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

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Decodes the token bytes.
    FixedString_1426501b0 bnet_JsonSubString_str() const;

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
    // Reads the named bool child.
    ErrorCode bnet_ElementNode_GetBool(const char* apName, bool* apValue) const;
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
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

}  // namespace bnet

// A token and its kind.
struct Unknown1426c43f0Token {
    Unknown1426c43f0Token(FixedString_1426501b0&& arBytes, int aiKind) : kBytes(static_cast<FixedString_1426501b0&&>(arBytes)), iKind(aiKind) {}
    Unknown1426c43f0Token(Unknown1426c43f0Token&& arOther) : kBytes(static_cast<FixedString_1426501b0&&>(arOther.kBytes)), iKind(arOther.iKind) {}

    FixedString_1426501b0 kBytes;   // 000
    int iKind;                      // 470
};

// A token whose kind comes from an HTTP error code (the SDK's out-of-line constructor).
struct Unknown1426c43f0TokenTemp_FUN_142650350 : Unknown1426c43f0Token {
    Unknown1426c43f0TokenTemp_FUN_142650350(FixedString_1426501b0&& arBytes, int aiError);
};

// The reply's data: the token, its kind and whether the account was upgraded.
struct Unknown1426c43f0Reply : Unknown1426c43f0Token {
    Unknown1426c43f0Reply(Unknown1426c43f0Token&& arToken, const bool& abUpgraded)
        : Unknown1426c43f0Token(static_cast<Unknown1426c43f0Token&&>(arToken)), bUpgraded(abUpgraded) {}

    bool bUpgraded;     // 478
};

// Makes the reply's data on the SDK's heap.
__forceinline Unknown1426c43f0Reply* NewReply(Unknown1426c43f0Token&& arToken, const bool& abUpgraded)
{
    return new (impl_Memory_s_allocator(sizeof(Unknown1426c43f0Reply)))
        Unknown1426c43f0Reply(static_cast<Unknown1426c43f0Token&&>(arToken), abUpgraded);
}

// Hands the reply's data to its owner with the SDK's deleter.
bnet::UniquePtr<Unknown1426c43f0Reply> impl_UniquePtrFactory_Create(Unknown1426c43f0Reply* apReply);

// Where a request's reply goes.
struct Unknown1426c43f0Callback {
    // Stores the reply's data.
    void bnet_Callback_SetData(bnet::UniquePtr<Unknown1426c43f0Reply>&& arReply);

    char acHeader[0x28];
    uint64_t uiResult;      // 28
};

// What a request handler returns.
struct Unknown1426c43f0Result {
    ~Unknown1426c43f0Result();

    void* pData;
};

// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_1426c48e0::OnHttpError)
struct HttpResp_1426c48e0 {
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
Unknown1426c43f0Result impl_UniquePtrFactory_StaticCast(Unknown1426c43f0Callback** appCallback);

// "access_token", "upgraded" and their "not found" messages.
extern const char DAT_143059e50[];
extern const char DAT_143059e60[];
extern const char DAT_1430711a8[];
extern const char DAT_1430711b8[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_1426c48e0::OnHttpError)
class ReqHandler_1426c48e0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Unknown1426c43f0Result MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_1426c48e0* apResp);

    // Handles the upgrade reply.
    Unknown1426c43f0Result bnet_TokenUpgradeRequest_ApplyResponse(HttpResp_1426c48e0* apResp);

    char acData[0x22640];
    Unknown1426c43f0Callback* m_pCallback;      // 22648
    char acData2[0x18];
    int m_iTokenKind;                           // 22668
};

// Handles the upgrade reply: reports HTTP errors, decodes the access token and hands it over with the upgraded flag.
// src: reasoned from the code (bnet SDK request handler)
Unknown1426c43f0Result ReqHandler_1426c48e0::bnet_TokenUpgradeRequest_ApplyResponse(HttpResp_1426c48e0* apResp)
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
    bool bUpgraded = false;
    if (apResp->bnet_HttpResponse_GetData()->bnet_ElementNode_GetBool(DAT_1430711a8, &bUpgraded) != bnet::ElementNode::kOK) {
        SetError(DAT_1430711b8);
        return MakeResult(0x0002000000000005ull);
    }
    m_pCallback->uiResult = uiResult;
    if (bUpgraded) {
        Unknown1426c43f0Token kToken(kAccessToken.bnet_JsonSubString_str(), m_iTokenKind);
        m_pCallback->bnet_Callback_SetData(impl_UniquePtrFactory_Create(NewReply(static_cast<Unknown1426c43f0Token&&>(kToken), bUpgraded)));
    } else {
        Unknown1426c43f0TokenTemp_FUN_142650350 kToken(kAccessToken.bnet_JsonSubString_str(), apResp->bnet_HttpResponse_GetCode());
        m_pCallback->bnet_Callback_SetData(impl_UniquePtrFactory_Create(NewReply(static_cast<Unknown1426c43f0Token&&>(kToken), bUpgraded)));
    }
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_1426c43f0

// @f4 0x1426c48d0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VUpgradeTokenResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_1426c48e0 {
struct FixedStr_1426c48e0;
extern "C" void detail_FixedString_Append_4(FixedStr_1426c48e0* dst, const char* src, size_t len);

struct FixedStr_1426c48e0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426c48e0& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_4(this, o.buf, o.len);
    }
};

struct RawBody_1426c48e0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426c48e0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426c48e0 msg;
    FixedStr_1426c48e0 detail;
};

struct ResultObj_1426c48e0 {
    uint8_t pad[0x30];
    ErrorBlock_1426c48e0 err;
};

struct HttpResp_1426c48e0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426c48e0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426c48e0* result;

    void OnHttpError(HttpResp_1426c48e0* resp);
};

extern "C" RawBody_1426c48e0* bnet_HttpResponse_GetErrorMessage(HttpResp_1426c48e0* resp, RawBody_1426c48e0* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_1426c48e0* body, FixedStr_1426c48e0* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_1426c48e0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426c48e0::OnHttpError(HttpResp_1426c48e0* resp) {
    RawBody_1426c48e0 rawBody;
    RawBody_1426c48e0* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_1426c48e0 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_1426c48e0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426c48e0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426c48e0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_4(dm, err.msg.buf, mlen);

    FixedStr_1426c48e0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_4(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_1426c48e0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426c48e0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426c48e0
