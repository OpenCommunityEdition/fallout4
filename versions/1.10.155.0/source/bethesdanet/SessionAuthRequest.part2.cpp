#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c2c80
// ??0SessionAuthRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBD11W4Platform@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c2c90 {
struct CbBase_1426d9e70;

class JsonWriter {
public:
    void BeginObject();
};

// A string with its characters in place: the length at +8 and room for 511 characters from +0x10.
struct FixedString512 {
    void* unk00;
    size_t uiLength;
    char acBuffer[0x200];

    void Clear() {
        uiLength = 0;
        acBuffer[0] = '\0';
    }
    void Assign(const char* apText);
};

size_t impl_StringUtil_CodePointLength(const char* apText);                                      // length of a C string (0 when empty)
void detail_FixedString_Append(FixedString512* apString, const char* apText, size_t auiLength); // appends to a FixedString

inline void FixedString512::Assign(const char* apText) {
    Clear();
    detail_FixedString_Append(this, apText, impl_StringUtil_CodePointLength(apText));
}

void impl_JsonBuilder_AddKeyValue(JsonWriter* apWriter, const char* apKey, const char* apValue);   // writes "key": "value"
void impl_JsonBuilder_ObjectEnd(JsonWriter* apWriter);
int bnet_GlobalInfo_GetLanguage(const void* apContext);       // the context's language
int RemapCodes8And11(int aiLanguage);
const char* bnet_LanguageEnumToString(int aiLanguage);      // the language's code

namespace bnet {

class SessionTokenRequest {
public:
    SessionTokenRequest(const void* apContext, const void* apPath, const CbBase_1426d9e70& arCallback);
    virtual ~SessionTokenRequest();

protected:
    // Fields of the HTTP request base that this constructor uses; the layout before them is not known yet.
    JsonWriter& Json() { return *reinterpret_cast<JsonWriter*>(reinterpret_cast<char*>(this) + 0x215d8); }
    char* ResponseInfo() { return *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x22648); }
    uint64_t& Result() { return *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x22660); }
};

class SessionAuthRequest : public SessionTokenRequest {
public:
    SessionAuthRequest(const void* apContext, const char* apUsername, const char* apPassword, const char* apClientId,
                       const char* apUnused, const CbBase_1426d9e70& arCallback);
    virtual ~SessionAuthRequest();
};

}  // namespace bnet

bool bnet_BaseHttpRequest_HasBNETKey(bnet::SessionAuthRequest* apRequest);
void bnet_BaseHttpRequest_AddBEAMKey(bnet::SessionAuthRequest* apRequest);
void bnet_BaseHttpRequest_AddPlatform(bnet::SessionAuthRequest* apRequest);

// src: reasoned name 0x1426c2c90: the constructor that stores SessionAuthRequest's vftable (named in the shared map),
// shaped like its sibling SessionExternalAuthRequest's. It posts the username, password, client id and language to /login.
bnet::SessionAuthRequest::SessionAuthRequest(const void* apContext, const char* apUsername, const char* apPassword,
                                             const char* apClientId, const char* apUnused,
                                             const CbBase_1426d9e70& arCallback)
    : SessionTokenRequest(apContext, "/login", arCallback) {
    if (!bnet_BaseHttpRequest_HasBNETKey(this) && *apClientId == '\0') {
        Result() = 0x1000000000002;
        if (reinterpret_cast<FixedString512*>(ResponseInfo() + 0xc60)->uiLength == 0)
            reinterpret_cast<FixedString512*>(ResponseInfo() + 0xc60)->Assign("Missing OAuth client id");
        return;
    }
    bnet_BaseHttpRequest_AddBEAMKey(this);
    bnet_BaseHttpRequest_AddPlatform(this);
    JsonWriter& rJson = Json();
    rJson.BeginObject();
    impl_JsonBuilder_AddKeyValue(&rJson, "username", apUsername);
    impl_JsonBuilder_AddKeyValue(&rJson, "password", apPassword);
    if (apClientId && *apClientId)
        impl_JsonBuilder_AddKeyValue(&rJson, "client_id", apClientId);
    impl_JsonBuilder_AddKeyValue(&rJson, "language", bnet_LanguageEnumToString(RemapCodes8And11(bnet_GlobalInfo_GetLanguage(apContext))));
    impl_JsonBuilder_ObjectEnd(&rJson);
}
}   // namespace f4m_1426c2c90

// @f4 0x1426c2e00
// ??1SessionAuthRequest@bnet@@UEAA@XZ
namespace f4m_1426c2e10 {
struct Member_1426c2e10 {
    ~Member_1426c2e10();   // 0x14260c2a0
};

struct Base_1426c2e10 {
    virtual ~Base_1426c2e10();   // 0x14260c030
};

struct HttpRequest_1426c2e10 : public Base_1426c2e10 {
    char unk08[0x215d0];
    Member_1426c2e10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c2e10();
};

// src: PDB 1.10.155
HttpRequest_1426c2e10::~HttpRequest_1426c2e10() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c2e10

// @f4 0x1426c2e60
// ??_GSessionAuthRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c2e70 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c2e70 {
    ~Member_1426c2e70();   // 0x14260c2a0
};

struct Base_1426c2e70 {
    virtual ~Base_1426c2e70();   // 0x14260c030
};

struct HttpRequest_1426c2e70 : public Base_1426c2e70 {
    char unk08[0x215d0];
    Member_1426c2e70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c2e70() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c2e70(HttpRequest_1426c2e70* p, unsigned int flags) {
    p->HttpRequest_1426c2e70::~HttpRequest_1426c2e70();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c2e70
