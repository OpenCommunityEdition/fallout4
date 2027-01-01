#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c1b40
// ??0BeamQuickCreationRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVAccountQuickCreationInfo@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c1b50 {
// src: reasoned from the request descriptor and callback arguments.
extern const void* DAT_1438bc478;
struct CbBase_1426c1a50;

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
class BeamUserData;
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
                unsigned int flags, const CbBase_1426c1a50& callback, bool deferred);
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
class FixedString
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
    void Append(const FixedString<1800>& value);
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

    FixedString<1800> text;
};
}

// src: AccountQuickCreationInfo symbols and serialized field names.
class AccountQuickCreationInfo
{
public:
    _impl::FixedString<96> email;
    int country;
    int language;
    bool newsOffersOptIn;
    bool coppaCompliant;
    _impl::FixedString<64> username;
    _impl::LegalDocumentIds legalDocuments;
    bool verifyEmailFirst;
};

typedef Callback<UniquePtr<BeamUserData>, HttpResponseInfo> BeamUserCallback;

// src: RTTI.
class BeamQuickCreationRequest : public HttpRequest<BeamUserCallback>
{
public:
    BeamQuickCreationRequest(GlobalInfo& context, const AccountQuickCreationInfo& account,
                             Platform platform, const CbBase_1426c1a50& callback);
    ~BeamQuickCreationRequest();

private:
    _impl::JsonBuilder json;
};
}

void bnet_BaseHttpRequest_AddBNETorBEAMKey(bnet::BeamQuickCreationRequest* request);
void bnet_BaseHttpRequest_AddFingerprint(bnet::BeamQuickCreationRequest* request);
void bnet_BaseHttpRequest_AddContentType(bnet::BeamQuickCreationRequest* request, const char* contentType);
void bnet_BaseHttpRequest_AddBEAMPlatform(bnet::BeamQuickCreationRequest* request);
void impl_JsonBuilder_AddKeyValue(bnet::_impl::JsonBuilder* writer, const char* key, const char* value);
void impl_JsonBuilder_AddKeyValue_2(bnet::_impl::JsonBuilder* writer, const char* key, bool value);
void impl_JsonBuilder_ArrayBegin(bnet::_impl::JsonBuilder* writer, const char* key);
void impl_JsonBuilder_ArrayEnd(bnet::_impl::JsonBuilder* writer);
void impl_JsonBuilder_AddKey(bnet::_impl::JsonBuilder* writer, const char* key);
bnet::_impl::JsonValueText detail_ToValue_ctor(bool value);
void detail_FixedString_Append(bnet::_impl::JsonBuilder* writer, const char* text, size_t length);
void impl_JsonBuilder_ObjectEnd(bnet::_impl::JsonBuilder* writer);

// src: fixed string diagnostic and JSON text append.
inline void bnet::_impl::JsonBuilder::Append(const FixedString<1800>& value)
{
    const char* text = value.c_str();
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kWarning && bnet_Logger_s_maxDetail >= 0)
            Logger::Log<BdkMemoryLogT>(kWarning, DAT_1430383c0, "Appending FixedString with nullptr");
    }
    else
    {
        detail_FixedString_Append(this, text, impl_StringUtil_CodePointLength(text));
    }
}

namespace bnet
{
BeamQuickCreationRequest::BeamQuickCreationRequest(GlobalInfo& context,
                                                 const AccountQuickCreationInfo& account,
                                                 Platform, const CbBase_1426c1a50& callback)
    : HttpRequest<BeamUserCallback>(1, &context, DAT_1438bc478, 1, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, DAT_1430501f8);
    bnet_BaseHttpRequest_AddBEAMPlatform(this);

    _impl::JsonBuilder& writer = json;
    writer.BeginObject();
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
    writer.Append(detail_ToValue_ctor(verifyEmailFirst).text);
    impl_JsonBuilder_ObjectEnd(&writer);
}
}
}   // namespace f4m_1426c1b50

// @f4 0x1426c1fc0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_1426c1fd0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength_2(const wchar_t* s);
}
void detail_FixedString_Append_2(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426c1fd0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426c1fd0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426c1fd0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426c1fd0() : ptr(0), len(0) {}
    ~NetStringBase_1426c1fd0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426c1fd0 : NetStringBase_1426c1fd0 {
    wchar_t buf[48];

    NetString48_1426c1fd0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength_2(s);
        detail_FixedString_Append_2(this, s, l);
    }
    ~NetString48_1426c1fd0() {}
};

NetString2000_1426c1fd0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_1426c1fd0& name, const NetString2000_1426c1fd0& val);

struct HttpRequest_1426c1fd0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426c1fd0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_1426c1fd0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426c1fd0

// @f4 0x1426c20a0
// ?ApplyResponse@BeamQuickCreationRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426c20b0 {
struct BNetResponseData_1426c20b0;
struct BNetErrorBuf_1426c20b0;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    T* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_1426c20b0;

struct BNetScopedData_1426c20b0 {
    void* ptr;
    void (*deleter)(void*);

    ~BNetScopedData_1426c20b0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_1426c20b0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_1426c20b0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_1426c20b0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_1426c20b0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426c20b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr_1426c20b0 MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426c20b0* result;

    BNetResultPtr_1426c20b0 HandleResponse_1426c20b0(BNetHttpResponse_1426c20b0* resp);
};

extern "C" {
void bnet_HttpRequest_SetResponseInfo(BNetHandler_1426c20b0* self, BNetHttpResponse_1426c20b0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_1426c20b0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_1426c20b0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_1426c20b0* resp);
void impl_UniquePtrFactory_StaticCast(void* out, void** src) throw(...);
}

extern BNetScopedData_1426c20b0 bnet_UserConverter_CreateBeamUserData(void* json, uint32_t sub, uint64_t* errCode, BNetErrorBuf_1426c20b0* errBuf) throw(...);

template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (void**)&other);
}

// Parses a BNet JSON response payload, stores it in the result holder, and logs any parse error.
// src: reasoned name
BNetResultPtr_1426c20b0 BNetHandler_1426c20b0::HandleResponse_1426c20b0(BNetHttpResponse_1426c20b0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    uint64_t parseErr = 0;
    BNetErrorBuf_1426c20b0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    uint32_t sub2 = bnet_HttpResponse_GetCode(resp);
    BNetScopedData_1426c20b0 holder = bnet_UserConverter_CreateBeamUserData(bnet_HttpResponse_GetData(resp), sub2, &parseErr, &errBuf);

    this->result->statusCode = errCode;
    BNetResponseData_1426c20b0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    void* tmpPtr = res->data.ptr;
    res->data.ptr = holder.ptr;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;

    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }
    return *reinterpret_cast<BNetResultPtr_1426c20b0*>(&this->result);
}
}   // namespace f4m_1426c20b0

// @f4 0x1426c23a0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VBeamUserData@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_1426c23b0 {
struct FixedStr_1426c23b0;
extern "C" void detail_FixedString_Append_3(FixedStr_1426c23b0* dst, const char* src, size_t len);

struct FixedStr_1426c23b0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426c23b0& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_3(this, o.buf, o.len);
    }
};

struct RawBody_1426c23b0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426c23b0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426c23b0 msg;
    FixedStr_1426c23b0 detail;
};

struct ResultObj_1426c23b0 {
    uint8_t pad[0x30];
    ErrorBlock_1426c23b0 err;
};

struct HttpResp_1426c23b0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426c23b0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426c23b0* result;

    void OnHttpError(HttpResp_1426c23b0* resp);
};

extern "C" RawBody_1426c23b0* bnet_HttpResponse_GetErrorMessage(HttpResp_1426c23b0* resp, RawBody_1426c23b0* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_1426c23b0* body, FixedStr_1426c23b0* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_1426c23b0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426c23b0::OnHttpError(HttpResp_1426c23b0* resp) {
    RawBody_1426c23b0 rawBody;
    RawBody_1426c23b0* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_1426c23b0 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_1426c23b0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426c23b0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426c23b0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_3(dm, err.msg.buf, mlen);

    FixedStr_1426c23b0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_3(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_1426c23b0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426c23b0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426c23b0
