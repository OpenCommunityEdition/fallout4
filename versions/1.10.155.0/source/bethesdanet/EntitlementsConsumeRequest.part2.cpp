#include "f4_common.h"
#include <string.h>
#include <vector>

// @f4 0x142672850
// ??0ConsumeRequest@Entitlements@bnet@@QEAA@AEBVUser@2@AEBVGlobalInfo@2@HPEBDAEBV?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@2@@Z
namespace f4m_142672860 {

struct CbBase_142672640;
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
RequestString FUN_1426740a0(unsigned product);
struct RequestBodyWriter {
    void impl_JsonBuilder_ObjectBegin();
    void impl_JsonBuilder_AddKeyValue(const char* name, const char* value);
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
namespace Entitlements { class ConsumeResponse; }
typedef Entitlements::ConsumeResponse ConsumeRequestResult;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ConsumeRequestResult,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142672640&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void*);
    void bnet_BaseHttpRequest_AddContentType(const char*);
};
typedef HttpRequest<Callback<ConsumeRequestResult,HttpResponseInfo> > ConsumeRequestBase;
namespace Entitlements {
class ConsumeRequest : public ConsumeRequestBase {
public:
    ConsumeRequest(const void* options, const void* service, unsigned product, const char* consumptionSource, const CbBase_142672640& callback);
private:
    unsigned char storage[0x215d8 - sizeof(ConsumeRequestBase)];
    RequestBodyWriter writer;
};
// src: entitlement request RTTI and the optional consumptionSource JSON field.
ConsumeRequest::ConsumeRequest(const void* options, const void* service, unsigned product, const char* consumptionSource, const CbBase_142672640& callback)
    : ConsumeRequestBase(4, service, FUN_1426740a0(product).Data(), 2, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddUserToken(options);
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    if (consumptionSource && strlen(consumptionSource)) {
        writer.impl_JsonBuilder_ObjectBegin();
        writer.impl_JsonBuilder_AddKeyValue("consumptionSource", consumptionSource);
        writer.impl_JsonBuilder_ObjectEnd();
    }
}
}
}
}   // namespace f4m_142672860

// @f4 0x142673b10
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_142673b20 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142673b20 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142673b20() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142673b20 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142673b20() : ptr(0), len(0) {}
    ~NetStringBase_142673b20() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142673b20 : NetStringBase_142673b20 {
    wchar_t buf[48];

    NetString48_142673b20(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142673b20() {}
};

NetString2000_142673b20 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142673b20& name, const NetString2000_142673b20& val);

struct HttpRequest_142673b20 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142673b20::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142673b20(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142673b20

// @f4 0x142673d30
// ?ApplyResponse@ConsumeRequest@Entitlements@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@3@$$QEAVHttpResponse@3@@Z
namespace f4m_142673d40 {
// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

template <class T> class UniquePtr;

class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};

namespace _impl {

// A string with inline room; longer text goes to the heap part (layout only).  src: bnet SDK (mangled names)
template <size_t Capacity>
struct StringData {
    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A string with a fixed buffer (layout only).
template <size_t Capacity>
struct TextBuffer {
    TextBuffer() : m_uiSize(0) { m_acBuffer[0] = 0; }

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A fixed vector's header and its inline room (layout only).
template <size_t FixedBytes>
struct VectorData {
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
    size_t m_uiSize;
    uint64_t m_auiFixed[FixedBytes / 8];
};

}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode bnet_ElementNode_GetNode(const char* apName, const ElementNode** appChild) const;
};

}  // namespace bnet

// The product details of a reply.  src: layout from its constructor (EntitlementsType_Entitlement_ctor)
struct Unknown142673d40Details {
    uint64_t uiUnk000;                              // 000
    bnet::_impl::StringData<0x38> kUnk008;          // 008
    bnet::_impl::StringData<0xd0> kUnk060;          // 060
    bnet::_impl::StringData<0x40> kUnk150;          // 150
    bnet::_impl::StringData<0x40> kUnk1b0;          // 1b0
    bnet::_impl::StringData<0x40> kUnk210;          // 210
    bnet::_impl::StringData<0x38> kUnk270;          // 270
    bnet::_impl::StringData<0x50> kUnk2c8;          // 2c8
    bnet::_impl::TextBuffer<0x100> kUnk338;         // 338
    uint64_t uiUnk448;                              // 448
    bnet::_impl::VectorData<0x20> kUnk450;          // 450
    bnet::_impl::VectorData<0x20> kUnk490;          // 490
};

// A product of a reply.  src: f4decomp_symbols.json (Object_142672d70 destructor), layout from its constructor
struct Object_142672d70 {
    ~Object_142672d70();

    uint64_t auiUnk000[2];                          // 000
    bnet::_impl::StringData<0x38> kUnk010;          // 010
    Unknown142673d40Details kDetails;               // 068
    bnet::_impl::StringData<0x30> kUnk538;          // 538
    bnet::_impl::StringData<0x28> kUnk588;          // 588
    bnet::_impl::StringData<0x28> kUnk5d0;          // 5d0
    bnet::_impl::TextBuffer<0x100> kUnk618;         // 618
};

// The product, built by the SDK's out-of-line constructor.
struct Unknown142673d40Product_FUN_142672740 : Object_142672d70 {
    Unknown142673d40Product_FUN_142672740();
};

// Copies a product (its out-of-line assignment).
void EntitlementsType_BaseMapping_op_assign(Object_142672d70* apProduct, const Object_142672d70* apOther);

// A product name string.
struct Unknown142673d40Name {
    Unknown142673d40Name() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~Unknown142673d40Name()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    Unknown142673d40Name& operator=(const Unknown142673d40Name& arOther)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        m_pLast = m_pFirst;
        detail_FixedString_Append_2(arOther.c_str(), arOther.m_uiSize);
        return *this;
    }

    size_t capacity() const { return m_pEnd - m_pFirst; }
    const char* c_str() const { return capacity() != 0 ? m_pFirst : m_acBuffer; }

    // Appends text.
    void detail_FixedString_Append_2(const char* apText, size_t auiLength);

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

// A product id string.
struct Unknown142673d40Id {
    Unknown142673d40Id() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~Unknown142673d40Id()
    {
        if (m_pFirst) {
            DAT_1465a34c0(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    Unknown142673d40Id& operator=(const Unknown142673d40Id& arOther)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        m_pLast = m_pFirst;
        detail_FixedString_Append_3(arOther.c_str(), arOther.m_uiSize);
        return *this;
    }

    size_t capacity() const { return m_pEnd - m_pFirst; }
    const char* c_str() const { return capacity() != 0 ? m_pFirst : m_acBuffer; }

    // Appends text.
    void detail_FixedString_Append_3(const char* apText, size_t auiLength);

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

// The reply's data: the product, a flag and two strings.
struct Unknown142673d40Info {
    __forceinline ~Unknown142673d40Info() {}

    Unknown142673d40Info& operator=(const Unknown142673d40Info& arOther)
    {
        EntitlementsType_BaseMapping_op_assign(&kProduct, &arOther.kProduct);
        bUnk728 = arOther.bUnk728;
        kName = arOther.kName;
        kId = arOther.kId;
        return *this;
    }

    Unknown142673d40Product_FUN_142672740 kProduct;     // 000
    bool bUnk728;                                       // 728
    Unknown142673d40Name kName;                         // 730
    Unknown142673d40Id kId;                             // 778
};

// A value that may be unset.
template <class T>
struct Unknown142673d40Optional {
    Unknown142673d40Optional& operator=(const T& arValue)
    {
        bSet = true;
        tValue = arValue;
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown142673d40Callback {
    char acHeader[0x10];
    Unknown142673d40Optional<Unknown142673d40Info> kData;   // 010
    uint64_t uiResult;                                      // 7d8
};

typedef bnet::_impl::TextBuffer<0x200> Unknown142673d40ErrorText;

// Parses a product element.
void Entitlements_Converter_ConvertConsumeResponse(const bnet::ElementNode* apNode, Unknown142673d40Info* apInfo, uint64_t* apError,
    Unknown142673d40ErrorText* apErrorText, bool abUnk);

// What a request handler returns.


// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler_142674300::OnHttpError)
struct HttpResp_142674300 {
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
bnet::UniquePtr<bnet::BaseCallback> impl_UniquePtrFactory_StaticCast(Unknown142673d40Callback** appCallback);

// "platform.response" and its "not found" message.
extern const char DAT_143052be8[];
extern const char DAT_143052c00[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler_142674300::OnHttpError)
class ReqHandler_142674300 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp_142674300* apResp);

    // Handles the product reply.
    bnet::UniquePtr<bnet::BaseCallback> Entitlements_ConsumeRequest_ApplyResponse(HttpResp_142674300* apResp);

    char acData[0x22640];
    Unknown142673d40Callback* m_pCallback;      // 22648
};

// Handles the product reply: reports HTTP errors, parses the product and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler_142674300::Entitlements_ConsumeRequest_ApplyResponse(HttpResp_142674300* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    const bnet::ElementNode* pResponse;
    if (apResp->bnet_HttpResponse_GetData()->bnet_ElementNode_GetNode(DAT_143052be8, &pResponse) != bnet::ElementNode::kOK) {
        SetError(DAT_143052c00);
        return MakeResult(0x0002000000000005ull);
    }
    Unknown142673d40Info kInfo;
    uint64_t uiError = 0;
    Unknown142673d40ErrorText kErrorText;
    Entitlements_Converter_ConvertConsumeResponse(pResponse, &kInfo, &uiError, &kErrorText, false);
    if (uiError != 0) {
        SetError(kErrorText.m_acBuffer);
        return MakeResult(uiError);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = kInfo;
    return impl_UniquePtrFactory_StaticCast(&m_pCallback);
}
}   // namespace f4m_142673d40

// @f4 0x1426740a0
// ?BuildUrl@?A0xf8c57b32@Entitlements@bnet@@YA?AVUrl@3@H@Z
namespace f4m_1426740b0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);
extern const char DAT_142c4c18c[];

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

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
    NumberText& detail_FixedString_format(const char* format, ...);
};

namespace bnet
{
namespace Entitlements
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ConsumeMappingFile
{
// src: PDB 1.10.155 0x1426740b0
Url BuildUrl(int mappingId)
{
    Url url("/entitlements/entitlement-mappings");
    bnet_Url_AppendPath(&url, NumberText().detail_FixedString_format(DAT_142c4c18c, mappingId).Data());
    bnet_Url_AppendPath(&url, "consume");
    return url;
}
}
}
}
}   // namespace f4m_1426740b0

// @f4 0x1426742f0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@VConsumeResponse@Entitlements@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_142674300 {
struct FixedStr_142674300;
extern "C" void detail_FixedString_Append_4(FixedStr_142674300* dst, const char* src, size_t len);

struct FixedStr_142674300 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142674300& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_4(this, o.buf, o.len);
    }
};

struct RawBody_142674300 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142674300 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142674300 msg;
    FixedStr_142674300 detail;
};

struct ResultObj_142674300 {
    uint8_t pad[0x7e0];
    ErrorBlock_142674300 err;
};

struct HttpResp_142674300 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142674300 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142674300* result;

    void OnHttpError(HttpResp_142674300* resp);
};

extern "C" RawBody_142674300* bnet_HttpResponse_GetErrorMessage(HttpResp_142674300* resp, RawBody_142674300* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_142674300* body, FixedStr_142674300* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_142674300* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142674300::OnHttpError(HttpResp_142674300* resp) {
    RawBody_142674300 rawBody;
    RawBody_142674300* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_142674300 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_142674300 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142674300* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142674300* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_4(dm, err.msg.buf, mlen);

    FixedStr_142674300* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_4(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_142674300*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142674300*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142674300
