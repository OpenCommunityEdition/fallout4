#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c7c40
// ??0GameAccountAuthenticationRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBD1W4Platform@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c7c50 {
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
char* bnet_GlobalInfo_GetProduct(const void* apContext);     // the context's client settings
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

class GameAccountAuthenticationRequest : public SessionTokenRequest {
public:
    GameAccountAuthenticationRequest(const void* apContext, const char* apUsername, const char* apPassword,
                                     const char* apUnused, const CbBase_1426d9e70& arCallback);
    virtual ~GameAccountAuthenticationRequest();
};

}  // namespace bnet

bool bnet_BaseHttpRequest_HasBNETKey(bnet::GameAccountAuthenticationRequest* apRequest);
void bnet_BaseHttpRequest_AddBEAMKey(bnet::GameAccountAuthenticationRequest* apRequest);
void bnet_BaseHttpRequest_AddPlatform(bnet::GameAccountAuthenticationRequest* apRequest);

// src: reasoned name 0x1426c7c50: the constructor that stores GameAccountAuthenticationRequest's vftable (named in the
// shared map), shaped like SessionAuthRequest's. It posts the username, password, the configured client id and the
// language to /game-account/login.
bnet::GameAccountAuthenticationRequest::GameAccountAuthenticationRequest(const void* apContext, const char* apUsername,
                                                                         const char* apPassword, const char* apUnused,
                                                                         const CbBase_1426d9e70& arCallback)
    : SessionTokenRequest(apContext, "/game-account/login", arCallback) {
    if (!bnet_BaseHttpRequest_HasBNETKey(this) && reinterpret_cast<FixedString512*>(bnet_GlobalInfo_GetProduct(apContext) + 0x1e8)->uiLength == 0) {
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
    if (reinterpret_cast<FixedString512*>(bnet_GlobalInfo_GetProduct(apContext) + 0x1e8)->uiLength != 0)
        impl_JsonBuilder_AddKeyValue(&rJson, "client_id", reinterpret_cast<FixedString512*>(bnet_GlobalInfo_GetProduct(apContext) + 0x1e8)->acBuffer);
    impl_JsonBuilder_AddKeyValue(&rJson, "language", bnet_LanguageEnumToString(RemapCodes8And11(bnet_GlobalInfo_GetLanguage(apContext))));
    impl_JsonBuilder_ObjectEnd(&rJson);
}
}   // namespace f4m_1426c7c50

// @f4 0x1426c7dc0
// ??1GameAccountAuthenticationRequest@bnet@@UEAA@XZ
namespace f4m_1426c7dd0 {
struct Member_1426c7dd0 {
    ~Member_1426c7dd0();   // 0x14260c2a0
};

struct Base_1426c7dd0 {
    virtual ~Base_1426c7dd0();   // 0x14260c030
};

struct HttpRequest_1426c7dd0 : public Base_1426c7dd0 {
    char unk08[0x215d0];
    Member_1426c7dd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c7dd0();
};

// src: PDB 1.10.155
HttpRequest_1426c7dd0::~HttpRequest_1426c7dd0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c7dd0

// @f4 0x1426c7e20
// ??_GGameAccountAuthenticationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c7e30 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c7e30 {
    ~Member_1426c7e30();   // 0x14260c2a0
};

struct Base_1426c7e30 {
    virtual ~Base_1426c7e30();   // 0x14260c030
};

struct HttpRequest_1426c7e30 : public Base_1426c7e30 {
    char unk08[0x215d0];
    Member_1426c7e30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c7e30() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c7e30(HttpRequest_1426c7e30* p, unsigned int flags) {
    p->HttpRequest_1426c7e30::~HttpRequest_1426c7e30();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c7e30
