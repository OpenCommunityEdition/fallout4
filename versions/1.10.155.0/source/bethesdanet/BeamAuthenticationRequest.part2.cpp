#include "f4_common.h"
#include <new>

// @f4 0x1426de010
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_1426de020 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426de020 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426de020() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426de020 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426de020() : ptr(0), len(0) {}
    ~NetStringBase_1426de020() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426de020 : NetStringBase_1426de020 {
    wchar_t buf[48];

    NetString48_1426de020(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_1426de020() {}
};

NetString2000_1426de020 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_1426de020& name, const NetString2000_1426de020& val);

struct HttpRequest_1426de020 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426de020::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_1426de020(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426de020

// @f4 0x1426de0f0
// ?ApplyResponse@BeamAuthenticationRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426de100 {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

// An owned object of any type and its deleter.  src: f4decomp_symbols.json (HandlePair_1426526b0)
struct Handle_1426526b0 {
    typedef void (*Deleter)(void*);

    Handle_1426526b0() : pObject(0), pDeleter(0) {}
    // Takes over the other's object (an auto_ptr-style copy).
    Handle_1426526b0(Handle_1426526b0& arOther) : pObject(arOther.pObject), pDeleter(arOther.pDeleter)
    {
        arOther.pObject = 0;
        arOther.pDeleter = 0;
    }
    void* pObject;
    Deleter pDeleter;
};

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        clear();
        _Tidy();
    }

    bool UsesFixed() const { return m_pFirst == m_pLast; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void _Tidy()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    TextBuffer() : m_uiSize(0) { m_acBuffer[0] = 0; }

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr : public Handle_1426526b0 {
public:
    UniquePtr() {}
    ~UniquePtr()
    {
        if (pDeleter) {
            pDeleter(pObject);
        }
    }

    UniquePtr& operator=(UniquePtr&& arOther)
    {
        Swap(arOther);
        arOther.reset();
        return *this;
    }

    void Swap(UniquePtr& arOther)
    {
        Deleter pOldDeleter = pDeleter;
        pDeleter = arOther.pDeleter;
        arOther.pDeleter = pOldDeleter;
        void* pOldObject = pObject;
        pObject = arOther.pObject;
        arOther.pObject = pOldObject;
    }

    void reset()
    {
        if (pDeleter) {
            pDeleter(pObject);
        }
        pObject = 0;
    }
};
class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};


}  // namespace bnet

// Two owned objects.  src: f4decomp_symbols.json
struct HandlePair_1426526b0 {
    HandlePair_1426526b0(Handle_1426526b0 aFirst, Handle_1426526b0 aSecond);

    Handle_1426526b0 kFirst;
    Handle_1426526b0 kSecond;
};

// The legal documents of a reply.
struct Unknown1426de100Documents;
// The signed-in account of a reply.
struct Unknown1426de100Account;

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 5, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > Unknown1426de100Nodes;
typedef bnet::_impl::TextBuffer<0x200> Unknown1426de100ErrorText;

// Reads the legal documents.
bnet::UniquePtr<Unknown1426de100Documents> bnet_LegalConverter_CreateLegalDocs(const Unknown1426de100Nodes& arNodes, uint64_t* apError,
    Unknown1426de100ErrorText* apErrorText);
// Reads a sign-in reply: the access token and the account.
bnet::UniquePtr<Unknown1426de100Account> bnet_UserConverter_CreateBeamUserData(const bnet::ElementNode* apRoot, int aiKind, uint64_t* apError,
    Unknown1426de100ErrorText* apErrorText);

// Where a request's reply goes: the parsed data and the result.
struct Unknown1426de100Callback {
    void SetData(bnet::UniquePtr<HandlePair_1426526b0>&& arData)
    {
        bHasData = true;
        spData = static_cast<bnet::UniquePtr<HandlePair_1426526b0>&&>(arData);
    }

    char acHeader[0x10];
    bool bHasData;                                  // 10
    bnet::UniquePtr<HandlePair_1426526b0> spData;   // 18
    uint64_t uiResult;                              // 28
};

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_1426de500::OnHttpError)
struct HttpResp_1426de500 {
    // The HTTP-level error code.
    int bnet_HttpResponse_GetCode();
    // Whether the request failed.
    bool bnet_HttpResponse_HasError();
    // The parsed reply.
    const bnet::ElementNode* bnet_HttpResponse_GetData();

    int iUnk00;
    int iStatus;    // 04
};

// Wraps a new pair in a unique pointer.
bnet::UniquePtr<HandlePair_1426526b0> impl_UniquePtrFactory_Create(HandlePair_1426526b0* apPair);
// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToUslError(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> impl_UniquePtrFactory_StaticCast(Unknown1426de100Callback** appCallback);

// "legal_documents".
extern const char DAT_143079228[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_1426de500::OnHttpError)
class ReqHandler_1426de500 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_1426de500* apResp);

    // Handles the sign-in reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_BeamAuthenticationRequest_ApplyResponse(HttpResp_1426de500* apResp);

    char acData[0x22640];
    Unknown1426de100Callback* m_pCallback;      // 22648
};

// Handles the sign-in reply: reports HTTP errors, reads the optional legal documents and the account, and hands
// both over.  src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_1426de500::bnet_BeamAuthenticationRequest_ApplyResponse(HttpResp_1426de500* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    bnet::UniquePtr<Unknown1426de100Documents> spDocuments;
    Unknown1426de100Nodes kNodes;
    Unknown1426de100ErrorText kDocumentsError;
    if (apResp->bnet_HttpResponse_GetData()->GetElementNodeArray(DAT_143079228, kNodes) == bnet::ElementNode::kOK) {
        uint64_t uiError = 0;
        spDocuments = bnet_LegalConverter_CreateLegalDocs(kNodes, &uiError, &kDocumentsError);
        if (uiError != 0) {
            SetError(kDocumentsError.m_acBuffer);
            return MakeResult(uiError);
        }
    }
    bnet::UniquePtr<Unknown1426de100Account> spAccount;
    Unknown1426de100ErrorText kAccountError;
    {
        uint64_t uiError;
        spAccount = bnet_UserConverter_CreateBeamUserData(apResp->bnet_HttpResponse_GetData(), apResp->bnet_HttpResponse_GetCode(), &uiError, &kAccountError);
        if (uiError != 0) {
            SetError(kAccountError.m_acBuffer);
            return MakeResult(uiError);
        }
    }
    m_pCallback->SetData(impl_UniquePtrFactory_Create(
        new (impl_Memory_s_allocator(sizeof(HandlePair_1426526b0))) HandlePair_1426526b0(
            spAccount, spDocuments)));
    m_pCallback->uiResult = uiResult;
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_1426de100

// @f4 0x1426de4f0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_1426de500 {
struct FixedStr_1426de500;
extern "C" void detail_FixedString_Append_2(FixedStr_1426de500* dst, const char* src, size_t len);

struct FixedStr_1426de500 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426de500& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_1426de500 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426de500 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426de500 msg;
    FixedStr_1426de500 detail;
};

struct ResultObj_1426de500 {
    uint8_t pad[0x30];
    ErrorBlock_1426de500 err;
};

struct HttpResp_1426de500 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426de500 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426de500* result;

    void OnHttpError(HttpResp_1426de500* resp);
};

extern "C" RawBody_1426de500* bnet_HttpResponse_GetErrorMessage(HttpResp_1426de500* resp, RawBody_1426de500* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_1426de500* body, FixedStr_1426de500* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_1426de500* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426de500::OnHttpError(HttpResp_1426de500* resp) {
    RawBody_1426de500 rawBody;
    RawBody_1426de500* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_1426de500 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_1426de500 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426de500* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426de500* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_1426de500* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_1426de500*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426de500*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426de500
