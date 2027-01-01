#include "f4_common.h"


// @f4 0x1426c2900
// ??0SessionQuickCreateRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVAccountQuickCreationInfo@1@W4Platform@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c2910 {
struct CbBase_1426d9e70 {
    uint64_t unk00;
};

class JsonWriter {
public:
    void BeginObject();
    void EndObject();
};

int RemapCodes8And11(int code);
void BnetFetchById(void* writer, unsigned int id);

extern void (*DAT_1465a34c0)(const char*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];

struct BnetString_1426c2910 {
    const char* data;
    uint64_t unk08;
    const char* marker;
    uint64_t length;
    char inlineData[0x10];

    const char* c_str() const {
        const char* v = data;
        if (marker == v) {
            return inlineData;
        }
        return v;
    }
};

struct BnetFixedString_1426c2910 {
    const char* data;
    uint64_t unk08;
    const char* marker;
    uint64_t length;
    char inlineData[0x710];

    ~BnetFixedString_1426c2910() {
        const char* p = data;
        if (p != 0) {
            DAT_1465a34c0(p);
        }
    }

    const char* c_str() const {
        const char* v = data;
        if (marker == v) {
            return inlineData;
        }
        return v;
    }
};

struct BnetIdVector_1426c2910 {
    const uint32_t* data;
    const uint32_t* marker;
    uint64_t unk10;
    uint64_t count;
    uint32_t inlineData[0x10];

    const uint32_t* begin() const {
        if (data != marker) {
            return data;
        }
        return inlineData;
    }

    const uint32_t* end() const {
        if (data != marker) {
            return data + count;
        }
        return inlineData + count;
    }
};

struct BnetQuickCreateData {
    BnetString_1426c2910 emailAddress;
    uint8_t unk30[0x50];
    uint32_t country;
    uint32_t language;
    bool newsOffersOptIn;
    bool coppaCompliant;
    uint8_t unk8a[6];
    BnetString_1426c2910 username;
    uint8_t unkc0[0x30];
    BnetIdVector_1426c2910 legalDocumentIds;
    bool verifyEmailFirst;
};

struct BnetClient_1426c2910 {
    uint8_t unk00[0x1f8];
    char clientId[0x40];
};

void impl_JsonBuilder_AddKeyValue(void* writer, const char* key, const char* value);
const char* bnet_CountryEnumToString(uint32_t code);
const char* bnet_LanguageEnumToString(int code);
void impl_JsonBuilder_AddKeyValue_2(void* writer, const char* key, bool value);
BnetClient_1426c2910* bnet_GlobalInfo_GetProduct(const void* client);
void impl_JsonBuilder_ArrayBegin(void* writer, const char* key);
void impl_JsonBuilder_ArrayEnd(void* writer);
void impl_JsonBuilder_AddKey(void* writer, const char* key);
BnetFixedString_1426c2910 detail_ToValue_ctor(bool value);
size_t impl_StringUtil_CodePointLength(const char* str);
void detail_FixedString_Append(void* writer, const char* value, size_t length);
void impl_JsonBuilder_ObjectEnd(void* writer);
void bnet_BaseHttpRequest_AddBEAMKey(void* self);
void bnet_BaseHttpRequest_AddBEAMPlatform(void* self);

namespace bnet {

enum LoggerSeverity {
    LS_Error = 4
};

class BdkMemoryLogT {};

class Logger {
public:
    template <class Tag>
    static void Log(LoggerSeverity sev, const char* fmt, ...);
};

} // namespace bnet

__forceinline void WriteFixedStr(JsonWriter* w, const BnetFixedString_1426c2910& s) {
    const char* text = s.c_str();
    if (text == 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::LS_Error, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    } else {
        detail_FixedString_Append(w, text, impl_StringUtil_CodePointLength(text));
    }
}

namespace bnet {

namespace _impl {
class JsonBuilder {
public:
    void AddSeparator();
};
}

class SessionTokenRequest {
public:
    SessionTokenRequest(const void* client, const void* url, const CbBase_1426d9e70& cb);
    virtual ~SessionTokenRequest();
};

class SessionQuickCreateRequest : public SessionTokenRequest {
public:
    SessionQuickCreateRequest(
        const void* client,
        const BnetQuickCreateData* data,
        const void* unused,
        const CbBase_1426d9e70& cb);

    uint8_t unk08[0x215d0];
    JsonWriter writer;
};

} // namespace bnet

bnet::SessionQuickCreateRequest::SessionQuickCreateRequest(
    const void* client,
    const BnetQuickCreateData* data,
    const void* unused,
    const CbBase_1426d9e70& cb)
    : SessionTokenRequest(client, "/create-quick-account", cb)
{
    (void)unused;
    bnet_BaseHttpRequest_AddBEAMKey(this);
    bnet_BaseHttpRequest_AddBEAMPlatform(this);

    JsonWriter* w = &writer;
    w->BeginObject();

    impl_JsonBuilder_AddKeyValue(w, "email_address", data->emailAddress.c_str());
    impl_JsonBuilder_AddKeyValue(w, "country", bnet_CountryEnumToString(data->country));
    impl_JsonBuilder_AddKeyValue(w, "language", bnet_LanguageEnumToString(RemapCodes8And11(static_cast<int>(data->language))));
    impl_JsonBuilder_AddKeyValue_2(w, "coppa_compliant", data->coppaCompliant);
    impl_JsonBuilder_AddKeyValue_2(w, "news_offers_opt_in", data->newsOffersOptIn);

    if (bnet_GlobalInfo_GetProduct(client)->clientId[0] != 0) {
        impl_JsonBuilder_AddKeyValue(w, "client_id", bnet_GlobalInfo_GetProduct(client)->clientId);
    }

    if (data->username.length > 0) {
        impl_JsonBuilder_AddKeyValue(w, "username", data->username.c_str());
    }

    if (data->legalDocumentIds.count != 0) {
        impl_JsonBuilder_ArrayBegin(w, "legal_document_ids");
        const uint32_t* it = data->legalDocumentIds.begin();
        const uint32_t* end = data->legalDocumentIds.end();
        while (it != end) {
            BnetFetchById(w, *it);
            ++it;
        }
        impl_JsonBuilder_ArrayEnd(w);
    }

    bool verifyFirst = data->verifyEmailFirst;
    reinterpret_cast<bnet::_impl::JsonBuilder*>(w)->AddSeparator();
    impl_JsonBuilder_AddKey(w, "verify_email_first");
    WriteFixedStr(w, detail_ToValue_ctor(verifyFirst));
    impl_JsonBuilder_ObjectEnd(w);
}
}   // namespace f4m_1426c2910
