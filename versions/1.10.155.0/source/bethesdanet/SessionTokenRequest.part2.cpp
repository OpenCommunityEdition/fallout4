#include "f4_common.h"
#include <algorithm>
#include <type_traits>
#include <utility>
#include <chrono>
#include <new>

// @f4 0x1426d9d20
// ??$?0VToken@Session@bnet@@@SessionAuthResult@bnet@@QEAA@$$QEAVToken@Session@1@V?$Optional@W4SessionAuthType@bnet@@$00@1@VSessionExternalAccountInfo@1@$$QEAV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_
namespace f4m_1426d9d30 {
struct Block_1425fed30;
struct Record_1425febf0;
struct FixedString_1426a90a0;
void Session_Token_dtor(Block_1425fed30*);
void impl_FixedString_dtor(FixedString_1426a90a0*);
void Session_Token_ctor(Block_1425fed30*, const Block_1425fed30*);
void bnet_SessionExternalAccountInfo_ctor(Record_1425febf0*, const Record_1425febf0*);
void bnet_SessionExternalAccountInfo_dtor(Record_1425febf0*);

struct Block_1425fed30 {
    unsigned __int64 storage[0x100];
    Block_1425fed30(const Block_1425fed30& other) { Session_Token_ctor(this, &other); }
    ~Block_1425fed30() { Session_Token_dtor(this); }
};
struct Record_1425febf0 {
    unsigned __int64 storage[0x26];
    Record_1425febf0(const Record_1425febf0& other) { bnet_SessionExternalAccountInfo_ctor(this, &other); }
    ~Record_1425febf0() { bnet_SessionExternalAccountInfo_dtor(this); }
};

struct OptionalUInt_1425fee50 {
    unsigned int value;
    bool present;
    OptionalUInt_1425fee50(const OptionalUInt_1425fee50& other) : present(other.present) {
        if (other.present) value = other.value;
    }
    ~OptionalUInt_1425fee50() { if (present) present = false; }
};

struct FixedString_1426a90a0 {
    unsigned __int64 storage[9];
    FixedString_1426a90a0(FixedString_1426a90a0&&);
    ~FixedString_1426a90a0() { impl_FixedString_dtor(this); }
};
namespace bnet { namespace _impl {
    template<class T> class StdAllocator;
    namespace _detail {
        template<class T, int N, int A, int B, class Alloc>
        class FixedString {
        public:
            FixedString(FixedString&&);
            ~FixedString();
        private:
            T* begin;
            T* end;
            T* capacityEnd;
            size_t length;
            T inlineData[N];
        };
    }
}}
typedef bnet::_impl::_detail::FixedString<char,64,1,1,bnet::_impl::StdAllocator<char> > LastString;

struct CompositeRecord_1426d9d30 {
    CompositeRecord_1426d9d30(const Block_1425fed30& src, OptionalUInt_1425fee50 opt, Record_1425febf0 rec,
        FixedString_1426a90a0&& a, FixedString_1426a90a0&& b, LastString&& c);
    Block_1425fed30 block;
    Record_1425febf0 record;
    OptionalUInt_1425fee50 option;
    FixedString_1426a90a0 first, second;
    LastString last;
};

CompositeRecord_1426d9d30::CompositeRecord_1426d9d30(const Block_1425fed30& src, OptionalUInt_1425fee50 opt, Record_1425febf0 rec,
    FixedString_1426a90a0&& a, FixedString_1426a90a0&& b, LastString&& c)
    : block(src), record(rec), option(opt), first(std::move(a)),
      second(std::move(b)), last(std::move(c))
{}
}   // namespace f4m_1426d9d30

// @f4 0x1426da1b0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_1426da1c0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426da1c0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426da1c0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426da1c0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426da1c0() : ptr(0), len(0) {}
    ~NetStringBase_1426da1c0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426da1c0 : NetStringBase_1426da1c0 {
    wchar_t buf[48];

    NetString48_1426da1c0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_1426da1c0() {}
};

NetString2000_1426da1c0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_1426da1c0& name, const NetString2000_1426da1c0& val);

struct HttpRequest_1426da1c0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426da1c0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_1426da1c0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426da1c0

// @f4 0x1426da290
// ?ApplyResponse@SessionTokenRequest@bnet@@MEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426da2a0 {
// src: RTTI 0x1426da2a0

extern void (*DAT_1465a34c0)(void*);
extern const char DAT_1430716d8[];
extern const char DAT_143078790[];

namespace bnet {

struct HttpResponse {
    uint8_t unk00[4];
    uint32_t status;
};

struct HandlerQueue {
    uint8_t unk00[0x10];
};

struct HandlerData;
struct RequestResult;
struct AuthBlock;
struct OptionalUInt;
struct ExternalAccountDescriptor;
struct CompositeRecord;

template <size_t N>
struct FixedString {
    char* begin;
    char* end;
    char* capacity;
    size_t length;
    char buffer[N];

    FixedString(const FixedString&);
    const char* c_str() const {
        return (capacity == begin) ? buffer : begin;
    }
    ~FixedString() {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

typedef FixedString<0x20> FixedStringPlatform;
typedef FixedString<0x28> FixedString48;
typedef FixedString<0x40> FixedString64;
typedef FixedString<0x80> FixedString128;

struct FixedStringToken {
    char* begin;
    char* end;
    char* capacity;
    size_t length;
    char buffer[0x7d0];

    FixedStringToken(FixedStringToken&& o);

    ~FixedStringToken() {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

struct String16 {
    void* data;
    uint64_t unk08;
    String16() : data(0), unk08(0) {}

    FixedString128 bnet_JsonSubString_str() const;
    FixedString64 bnet_JsonSubString_str_2() const;
    FixedString48 bnet_JsonSubString_str_3() const;
    FixedStringPlatform bnet_JsonSubString_str_4() const;
    FixedStringToken bnet_JsonSubString_str_5() const;
};

struct OptionalUInt {
    uint32_t value;
    uint8_t hasValue;
    uint8_t unk05[3];

    OptionalUInt() : hasValue(0) {}
    OptionalUInt(const OptionalUInt& other) {
        hasValue = other.hasValue;
        value = other.hasValue ? other.value : value;
    }
    OptionalUInt& operator=(const OptionalUInt& other) {
        if (other.hasValue) {
            new (&value) uint32_t(other.value);
            hasValue = 1;
        }
        return *this;
    }
    ~OptionalUInt() {
        if (hasValue)
            hasValue = 0;
    }
};

struct DateTime {
    int64_t ticks;
    DateTime() : ticks(0) {}
};

struct TextContext {
    void* handler;
    void* json;

    DateTime FUN_1426da040(const char* key) const;
    inline int64_t getTime(const char* key) const {
        DateTime d = FUN_1426da040(key);
        return d.ticks;
    }
};

struct AuthBlock {
    FixedStringToken token;
    int64_t timeToExpire;
    int64_t timeToRefresh;

    AuthBlock(FixedStringToken&& t, int64_t exp, int64_t ref)
        : token(static_cast<FixedStringToken&&>(t)), timeToExpire(exp), timeToRefresh(ref) {}
};

struct ExternalAccountDescriptor {
    uint8_t unk00[0x130];
    ExternalAccountDescriptor(const ExternalAccountDescriptor&);
    ~ExternalAccountDescriptor();
};

struct CompositeRecord {
    uint8_t unk00[0xa30];
    ~CompositeRecord();
};

struct RequestResult {
    HandlerData* data;
    uint64_t code;
    ~RequestResult();
};

struct HandlerData {
    uint8_t unk00[0x10];
    uint8_t ready;
    uint8_t unk11[7];
    HandlerQueue queue;
    uint8_t unk28[0xa18];
    void* token;

    inline void enqueue(const CompositeRecord& rec);
};

class SessionRefreshRequest {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual RequestResult OnResponse(HttpResponse* response);
    virtual RequestResult report(uint64_t code);
    virtual void unk28();
    virtual void log(const char* message);

    uint8_t m_unk08[0x22640];
    HandlerData* m_data;
    uint8_t unk22650[0x18];
    uint8_t m_flag;
};

} // namespace bnet

void bnet_HttpRequest_SetResponseInfo(bnet::SessionRefreshRequest* handler, bnet::HttpResponse* response);
uint32_t bnet_HttpResponse_GetCode(bnet::HttpResponse* response);
void* bnet_StatusCodeToUslError(uint32_t status, uint32_t code);
bool bnet_HttpResponse_HasError(bnet::HttpResponse* response);
void* bnet_HttpResponse_GetData(bnet::HttpResponse* response);
int bnet_ElementNode_GetNode(void* json, const char* key, void** value);
int bnet_ElementNode_GetString(void* json, const char* key, bnet::String16* value);
bnet::OptionalUInt bnet_SessionAuthTypeStringToEnum(const char* str);
bnet::ExternalAccountDescriptor bnet_SessionExternalAccountInfo_ctor_2(
    bnet::FixedString64 sessionType,
    bnet::FixedStringPlatform platform,
    bnet::FixedString48 accountId,
    bnet::FixedString48 secondary);
bnet::ExternalAccountDescriptor bnet_SessionExternalAccountInfo_ctor(const bnet::ExternalAccountDescriptor& src);
bnet::FixedStringToken* detail_FixedString_ctor(bnet::FixedStringToken* dst, bnet::FixedStringToken* src);
bnet::CompositeRecord bnet_SessionAuthResult_ctor(
    const bnet::AuthBlock& auth,
    bnet::OptionalUInt sessionType,
    bnet::ExternalAccountDescriptor accountInfo,
    bnet::FixedString48&& buid,
    bnet::FixedString48&& master,
    bnet::FixedString64&& username);
void bnet_SessionAuthResult_op_assign(bnet::HandlerQueue* queue, const bnet::CompositeRecord* record);
void bnet_SessionAuthResult_dtor(bnet::CompositeRecord* record);
void bnet_SessionExternalAccountInfo_dtor(bnet::ExternalAccountDescriptor* desc);
bnet::RequestResult impl_UniquePtrFactory_StaticCast(bnet::HandlerData** dataSlot);

inline bnet::FixedStringToken::FixedStringToken(FixedStringToken&& o) {
    detail_FixedString_ctor(this, &o);
}

inline bnet::ExternalAccountDescriptor::~ExternalAccountDescriptor() {
    bnet_SessionExternalAccountInfo_dtor(this);
}

inline bnet::CompositeRecord::~CompositeRecord() {
    bnet_SessionAuthResult_dtor(this);
}

inline void bnet::HandlerData::enqueue(const CompositeRecord& rec) {
    ready = 1;
    bnet_SessionAuthResult_op_assign(&queue, &rec);
}

bnet::RequestResult bnet::SessionRefreshRequest::OnResponse(bnet::HttpResponse* response)
{
    bnet_HttpRequest_SetResponseInfo(this, response);
    uint32_t status = response->status;
    uint32_t code = bnet_HttpResponse_GetCode(response);
    void* token = bnet_StatusCodeToUslError(status, code);

    if (bnet_HttpResponse_HasError(response) && m_flag == 0) {
        if (token == 0)
            return report(0x1000000000000ull);
        return report(reinterpret_cast<uint64_t>(token));
    }

    void* platform;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(response), "platform.response", &platform)) {
        log("\"platform.response\" not found in Json");
        return report(0x2000000000005ull);
    }

    String16 sessionToken;
    if (bnet_ElementNode_GetString(platform, "session_token", &sessionToken)) {
        log("\"session_token\" not found in Json");
        return report(0x2000000000005ull);
    }

    String16 buidString;
    if (bnet_ElementNode_GetString(platform, "buid", &buidString)) {
        log("\"buid\" not found in Json");
        return report(0x2000000000005ull);
    }

    String16 masterString;
    bnet_ElementNode_GetString(platform, "master_account_id", &masterString);

    String16 usernameString;
    if (bnet_ElementNode_GetString(platform, "username", &usernameString)) {
        log("\"username\" not found in Json");
        return report(0x2000000000005ull);
    }

    int64_t expire;
    int64_t refresh;
    {
        TextContext textContext = { this, platform };
        expire = textContext.getTime("time_to_expire");
        if (expire == 0)
            return report(0x2000000000005ull);

        refresh = textContext.getTime("time_to_refresh");
        if (refresh == 0)
            return report(0x2000000000005ull);

        if (expire < refresh) {
            log(DAT_1430716d8);
            return report(0x2000000000006ull);
        }
    }

    OptionalUInt sessionType;
    {
        String16 sessionTypeString;
        if (bnet_ElementNode_GetString(platform, "session_type", &sessionTypeString) == 0) {
            sessionType = bnet_SessionAuthTypeStringToEnum(sessionTypeString.bnet_JsonSubString_str().c_str());
        }
    }

    void* external;
    if (bnet_ElementNode_GetNode(platform, "external_account", &external)) {
        log(DAT_143078790);
        return report(0x2000000000005ull);
    }

    String16 externalUsernameString;
    bnet_ElementNode_GetString(external, "external_username", &externalUsernameString);
    String16 externalPlatformString;
    bnet_ElementNode_GetString(external, "external_platform", &externalPlatformString);
    String16 externalAccountIdString;
    bnet_ElementNode_GetString(external, "external_account_id", &externalAccountIdString);
    String16 externalSecondaryString;
    bnet_ElementNode_GetString(external, "external_secondary_id", &externalSecondaryString);

    HandlerData** dataSlot = &m_data;
    (*dataSlot)->token = token;

    (*dataSlot)->enqueue(bnet_SessionAuthResult_ctor(
        AuthBlock(sessionToken.bnet_JsonSubString_str_5(), expire, refresh),
        sessionType,
        bnet_SessionExternalAccountInfo_ctor(bnet_SessionExternalAccountInfo_ctor_2(
            externalUsernameString.bnet_JsonSubString_str_2(),
            externalPlatformString.bnet_JsonSubString_str_4(),
            externalAccountIdString.bnet_JsonSubString_str_3(),
            externalSecondaryString.bnet_JsonSubString_str_3())),
        buidString.bnet_JsonSubString_str_3(),
        masterString.bnet_JsonSubString_str_3(),
        usernameString.bnet_JsonSubString_str_2()));

    return impl_UniquePtrFactory_StaticCast(dataSlot);
}
}   // namespace f4m_1426da2a0

// @f4 0x1426da890
// ?SetResponseInfo@?$HttpRequest@V?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_1426da8a0 {
struct FixedStr_1426da8a0;
extern "C" void detail_FixedString_Append_2(FixedStr_1426da8a0* dst, const char* src, size_t len);

struct FixedStr_1426da8a0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426da8a0& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_1426da8a0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426da8a0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426da8a0 msg;
    FixedStr_1426da8a0 detail;
};

struct ResultObj_1426da8a0 {
    uint8_t pad[0xa48];
    ErrorBlock_1426da8a0 err;
};

struct HttpResp_1426da8a0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426da8a0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426da8a0* result;

    void OnHttpError(HttpResp_1426da8a0* resp);
};

extern "C" RawBody_1426da8a0* bnet_HttpResponse_GetErrorMessage(HttpResp_1426da8a0* resp, RawBody_1426da8a0* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_1426da8a0* body, FixedStr_1426da8a0* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_1426da8a0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426da8a0::OnHttpError(HttpResp_1426da8a0* resp) {
    RawBody_1426da8a0 rawBody;
    RawBody_1426da8a0* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_1426da8a0 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_1426da8a0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426da8a0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426da8a0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_1426da8a0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_1426da8a0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426da8a0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426da8a0
