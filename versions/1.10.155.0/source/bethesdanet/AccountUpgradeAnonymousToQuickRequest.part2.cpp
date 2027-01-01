#include "f4_common.h"
#include <type_traits>
#include <new>

// @f4 0x1426675f0
// ??$Push@H@JsonBuilder@_impl@bnet@@QEAAXH@Z
namespace f4m_142667600 {
extern "C" {
    extern void (*DAT_1465a34c0)(void*);
    void impl_JsonBuilder_AddSeparator(void* ctx);
}

struct FixedString1800 {
    char* data;
    char* end;
    char* alloc;
    size_t size;
    char buf[1800];

    ~FixedString1800() {
        if (data) {
            DAT_1465a34c0(data);
        }
    }
    const char* c_str() const {
        return (alloc == data) ? buf : data;
    }
};

FixedString1800 detail_ToValue_ctor(uint32_t id);
void detail_FixedString_Append(void* ctx, const char* path);

// src: reasoned name 0x142667600
void BnetFetchById(void* ctx, uint32_t id)
{
    impl_JsonBuilder_AddSeparator(ctx);
    detail_FixedString_Append(ctx, detail_ToValue_ctor(id).c_str());
}
}   // namespace f4m_142667600

// @f4 0x142667b10
// ??0AccountUpgradeAnonymousToQuickRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBVAccountQuickCreationInfo@1@AEBV?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHtt
namespace f4m_142667b20 {
// src: reasoned from the request descriptor and callback arguments.
extern const void* DAT_1438ba7a0;
struct CbBase_142667a20;

extern const char DAT_1430383c0[];
extern const char DAT_1430501f8[]; // src: "application/json"
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void* bnet_Logger_s_logFct;
extern void (*DAT_1465a34c0)(void*);

// src: reasoned from the code remapping before language serialization.
int RemapCodes8And11(int language);
const char* bnet_CountryEnumToString(int country);
const char* bnet_LanguageEnumToString(int language);
size_t impl_StringUtil_CodePointLength(const char* text);

// src: reasoned from the call for each document ID.
void BnetFetchById(void* writer, unsigned int documentId);

// src: known JsonWriter symbol.
class JsonWriter
{
public:
    void BeginObject();
};

namespace bnet
{
namespace _impl
{
template <class T> class StdAllocator;
template <size_t Capacity, int A, int B, class Allocator> class FixedString;
}
class HttpResponseInfo;
struct GlobalInfo;
enum Platform { kPlatformUnknown };
template <class T> class UniquePtr;
template <class Result, class Response> class Callback;

// src: RTTI.
template <class CallbackType>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* route,
                unsigned int flags, const CbBase_142667a20& callback, bool deferred);
    virtual ~HttpRequest();

private:
    // src: request state owned by the base constructor and destructor.
    std::aligned_storage<0x215d0, 8>::type requestState;
};

// src: Logger::Log symbol and the fixed string diagnostic.
enum LoggerSeverity { kWarning = 4 };
class BdkMemoryLogT;
class Logger
{
public:
    template <class LogType>
    static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl
{
// src: inline storage fallback and the fixed string diagnostic.
template <size_t Capacity>
class InlineString
{
public:
    const char* c_str() const
    {
        const char* text = first;
        if (capacityEnd == text)
            text = buffer;
        return text;
    }

    char* first;
    char* last;
    char* capacityEnd;
    size_t length;
    char buffer[Capacity];
};

// src: inline document ID storage and vector iteration.
class LegalDocumentIds
{
public:
    const unsigned int* begin() const
    {
        return heapBegin != heapEnd ? heapBegin : buffer;
    }

    const unsigned int* end() const
    {
        if (heapBegin != heapEnd)
            return heapBegin + size;
        return buffer + size;
    }

    unsigned int* heapBegin;
    unsigned int* heapEnd;
    unsigned int* capacityEnd;
    size_t size;
    unsigned int buffer[16];
};

// src: JsonBuilder::AddSeparator symbol.
class JsonBuilder : public JsonWriter
{
public:
    void AddSeparator();
    void Append(const InlineString<1800>& value);
};

// src: boolean serialization and ownership of its temporary string buffer.
class JsonValueText
{
public:
    ~JsonValueText()
    {
        if (text.first)
            DAT_1465a34c0(text.first);
    }

    InlineString<1800> text;
};
}

// src: AccountQuickCreationInfo symbols and serialized field names.
class AccountQuickCreationInfo
{
public:
    _impl::InlineString<96> email;
    int country;
    int language;
    bool newsOffersOptIn;
    bool coppaCompliant;
    _impl::InlineString<64> username;
    _impl::LegalDocumentIds legalDocuments;
    bool verifyEmailFirst;
};

typedef Callback<_impl::FixedString<2000, 1, 1, _impl::StdAllocator<char> >, HttpResponseInfo> UpgradeCallback;

// src: RTTI.
class AccountUpgradeAnonymousToQuickRequest : public HttpRequest<UpgradeCallback>
{
public:
    AccountUpgradeAnonymousToQuickRequest(GlobalInfo& context, const void* session,
                                          const AccountQuickCreationInfo& account,
                                          const CbBase_142667a20& callback);
    ~AccountUpgradeAnonymousToQuickRequest();

private:
    _impl::JsonBuilder json;
};
}

void bnet_BaseHttpRequest_AddFingerprint(bnet::AccountUpgradeAnonymousToQuickRequest* request);
void bnet_BaseHttpRequest_AddContentType(bnet::AccountUpgradeAnonymousToQuickRequest* request, const char* contentType);
void bnet_BaseHttpRequest_AddPlatform(bnet::AccountUpgradeAnonymousToQuickRequest* request);
const char* bnet_User_GetSessionId(const void* session);   // the session token text
void impl_JsonBuilder_AddKeyValue(bnet::_impl::JsonBuilder* writer, const char* key, const char* value);
void impl_JsonBuilder_AddKeyValue_2(bnet::_impl::JsonBuilder* writer, const char* key, bool value);
void impl_JsonBuilder_ArrayBegin(bnet::_impl::JsonBuilder* writer, const char* key);
void impl_JsonBuilder_ArrayEnd(bnet::_impl::JsonBuilder* writer);
void impl_JsonBuilder_AddKey(bnet::_impl::JsonBuilder* writer, const char* key);
bnet::_impl::JsonValueText detail_ToValue_ctor_2(bool value);
void detail_FixedString_Append_2(bnet::_impl::JsonBuilder* writer, const char* text, size_t length);
void impl_JsonBuilder_ObjectEnd(bnet::_impl::JsonBuilder* writer);

// src: fixed string diagnostic and JSON text append.
inline void bnet::_impl::JsonBuilder::Append(const InlineString<1800>& value)
{
    const char* text = value.c_str();
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kWarning && bnet_Logger_s_maxDetail >= 0)
            Logger::Log<BdkMemoryLogT>(kWarning, DAT_1430383c0, "Appending FixedString with nullptr");
    }
    else
    {
        detail_FixedString_Append_2(this, text, impl_StringUtil_CodePointLength(text));
    }
}

namespace bnet
{
// src: RTTI vtable name; 0x142667b20, the anonymous-to-quick upgrade sibling of BeamQuickCreationRequest
AccountUpgradeAnonymousToQuickRequest::AccountUpgradeAnonymousToQuickRequest(GlobalInfo& context,
                                                 const void* session,
                                                 const AccountQuickCreationInfo& account,
                                                 const CbBase_142667a20& callback)
    : HttpRequest<UpgradeCallback>(2, &context, DAT_1438ba7a0, 1, callback, false)
{
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, DAT_1430501f8);
    bnet_BaseHttpRequest_AddPlatform(this);

    _impl::JsonBuilder& writer = json;
    writer.BeginObject();
    impl_JsonBuilder_AddKeyValue(&writer, "session_token", bnet_User_GetSessionId(session));
    impl_JsonBuilder_AddKeyValue(&writer, "email_address", account.email.c_str());
    impl_JsonBuilder_AddKeyValue(&writer, "country", bnet_CountryEnumToString(account.country));
    impl_JsonBuilder_AddKeyValue(&writer, "language", bnet_LanguageEnumToString(RemapCodes8And11(account.language)));
    impl_JsonBuilder_AddKeyValue_2(&writer, "coppa_compliant", account.coppaCompliant);
    impl_JsonBuilder_AddKeyValue_2(&writer, "news_offers_opt_in", account.newsOffersOptIn);

    if (account.username.length > 0)
        impl_JsonBuilder_AddKeyValue(&writer, "username", account.username.c_str());

    if (account.legalDocuments.size != 0)
    {
        impl_JsonBuilder_ArrayBegin(&writer, "legal_document_ids");
        const unsigned int* document = account.legalDocuments.begin();
        const unsigned int* end = account.legalDocuments.end();
        for (; document != end; ++document)
            BnetFetchById(&writer, *document);
        impl_JsonBuilder_ArrayEnd(&writer);
    }

    const bool verifyEmailFirst = account.verifyEmailFirst;
    writer.AddSeparator();
    impl_JsonBuilder_AddKey(&writer, "verify_email_first");
    writer.Append(detail_ToValue_ctor_2(verifyEmailFirst).text);
    impl_JsonBuilder_ObjectEnd(&writer);
}
}
}   // namespace f4m_142667b20

// @f4 0x1426680c0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_1426680d0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength_2(const wchar_t* s);
}
void detail_FixedString_Append_3(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426680d0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426680d0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426680d0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426680d0() : ptr(0), len(0) {}
    ~NetStringBase_1426680d0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426680d0 : NetStringBase_1426680d0 {
    wchar_t buf[48];

    NetString48_1426680d0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength_2(s);
        detail_FixedString_Append_3(this, s, l);
    }
    ~NetString48_1426680d0() {}
};

NetString2000_1426680d0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_1426680d0& name, const NetString2000_1426680d0& val);

struct HttpRequest_1426680d0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426680d0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_1426680d0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426680d0

// @f4 0x1426681a0
// ?ApplyResponse@AccountUpgradeAnonymousToQuickRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426681b0 {
struct BNetResponseData_1426681b0;

struct BNetResultPtr_1426681b0 {
    void* ptr;
    void* pad;
    BNetResultPtr_1426681b0(const BNetResultPtr_1426681b0& other);
    ~BNetResultPtr_1426681b0();
};

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
}

struct BNetParsed_1426681b0 {
    void* ptr;
    uint8_t pad08[2024];
    ~BNetParsed_1426681b0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct BNetJsonVal_1426681b0 {
    uint64_t f0;
    uint64_t f8;
    BNetJsonVal_1426681b0() : f0(0), f8(0) {}
    BNetParsed_1426681b0 bnet_JsonSubString_str() throw(...);
};

struct BNetResponseData_1426681b0 {
    uint8_t pad0[2056];
    uint64_t statusCode;
};

struct BNetHttpResponse_1426681b0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426681b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr_1426681b0 MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426681b0* result;

    BNetResultPtr_1426681b0 HandleResponse_1426681b0(BNetHttpResponse_1426681b0* resp);
};

extern "C" {
void bnet_HttpRequest_SetResponseInfo(BNetHandler_1426681b0* self, BNetHttpResponse_1426681b0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_1426681b0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_1426681b0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_1426681b0* resp);
int bnet_ElementNode_GetString(void* json, const char* key, BNetJsonVal_1426681b0* outVal);
void bnet_Callback_SetData(BNetResponseData_1426681b0* dst, const BNetParsed_1426681b0& src) throw(...);
void impl_UniquePtrFactory_StaticCast(BNetResultPtr_1426681b0* out, BNetResponseData_1426681b0** src) throw(...);
}

inline BNetResultPtr_1426681b0::BNetResultPtr_1426681b0(const BNetResultPtr_1426681b0& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_1426681b0**)&other);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
BNetResultPtr_1426681b0 BNetHandler_1426681b0::HandleResponse_1426681b0(BNetHttpResponse_1426681b0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetJsonVal_1426681b0 val;
    if (bnet_ElementNode_GetString(bnet_HttpResponse_GetData(resp), "platform.response", &val) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    this->result->statusCode = errCode;
    bnet_Callback_SetData(this->result, val.bnet_JsonSubString_str());
    return *reinterpret_cast<BNetResultPtr_1426681b0*>(&this->result);
}
}   // namespace f4m_1426681b0

// @f4 0x142668430
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$FixedString@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@VHttpResponseInfo@3@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_142668440 {
struct FixedStr_142668440;
extern "C" void detail_FixedString_Append_4(FixedStr_142668440* dst, const char* src, size_t len);

struct FixedStr_142668440 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142668440& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_4(this, o.buf, o.len);
    }
};

struct RawBody_142668440 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142668440 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142668440 msg;
    FixedStr_142668440 detail;
};

struct ResultObj_142668440 {
    uint8_t pad[0x810];
    ErrorBlock_142668440 err;
};

struct HttpResp_142668440 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142668440 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142668440* result;

    void OnHttpError(HttpResp_142668440* resp);
};

extern "C" RawBody_142668440* bnet_HttpResponse_GetErrorMessage(HttpResp_142668440* resp, RawBody_142668440* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_142668440* body, FixedStr_142668440* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_142668440* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142668440::OnHttpError(HttpResp_142668440* resp) {
    RawBody_142668440 rawBody;
    RawBody_142668440* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_142668440 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_142668440 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142668440* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142668440* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_4(dm, err.msg.buf, mlen);

    FixedStr_142668440* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_4(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_142668440*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142668440*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142668440
