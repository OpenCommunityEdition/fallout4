#include "f4_common.h"
#include <ctype.h>
#include <stdint.h>

// @f4 0x1426c8140
// ??0GameAccountExternalLinkRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBUExternalAuthInfo@1@W4Platform@1@V?$Optional@W4Language@bnet@@$00@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInf
namespace f4m_1426c8150 {
struct CbBase_1426d9e70;
struct WRef { void* p; };
struct ErrorText { char* data; size_t length; char local[16]; };
struct SessionError { char state[0xc60]; ErrorText message; };
bool bnet_BaseHttpRequest_HasBNETKey(void*);
size_t impl_StringUtil_CodePointLength(const char*);
void detail_FixedString_Append(ErrorText*,const char*,size_t);
void bnet_BaseHttpRequest_AddBEAMKey(void*);
void bnet_BaseHttpRequest_AddPlatform(void*);
void impl_JsonBuilder_ObjectBegin(void*);
void impl_JsonBuilder_AddKeyValue(void*,const char*,const char*);
void impl_JsonBuilder_ObjectEnd(void*);
int bnet_GetUnlocalizedLanguage(int);
const char* bnet_LanguageEnumToString(int);
extern const char DAT_14305c608[], DAT_14305c60c[], DAT_142c4bb83[];
extern unsigned char DAT_143072038[];
struct ExternalCredentials { void* provider; unsigned scheme; const char* token; size_t length; const char* inlineMarker; size_t capacity; char inlineToken[16]; };
struct OptionalLanguage { int code; bool present; OptionalLanguage(const OptionalLanguage& other):code(other.code),present(other.present) {} ~OptionalLanguage() { if (present) present=false; } };
namespace bnet {
class SessionTokenRequest {
public:
    SessionTokenRequest(const void*,const void*,const CbBase_1426d9e70&);
    virtual ~SessionTokenRequest();
protected:
    char requestData[0x215d0];
    char payload[0x1070];
    SessionError* error;
    char responseData[16];
    unsigned __int64 status;
};
// What 0x14264bc40 returns for the session: only its OAuth client id (a char array at +0x1f8) is read here.
struct SessionConfig_1426c8150 { char pad[0x1f8]; char clientId[1]; };
SessionConfig_1426c8150* bnet_GlobalInfo_GetProduct(const void* session);
void bnet_BaseHttpRequest_AddUserToken(void* request, const void* extra);
extern const char DAT_1430705d8[];          // "Missing OAuth client id"
extern const char DAT_1430720a8[];          // "/game-account/external-link"
extern unsigned char DAT_143072148[];       // GameAccountExternalLinkRequest's vtable

// The external-link request: the external-login request's body plus a flag set when it is built, and an extra
// argument handed to 0x14267ebd0. The client id comes from the session instead of a parameter.
class GameAccountExternalLinkRequest_1426c8150 : public SessionTokenRequest {
public:
    GameAccountExternalLinkRequest_1426c8150(const void* session, const void* extra, const ExternalCredentials& credentials, const void*, OptionalLanguage language, const CbBase_1426d9e70& callback);
    bool built;
};
GameAccountExternalLinkRequest_1426c8150::GameAccountExternalLinkRequest_1426c8150(const void* session, const void* extra, const ExternalCredentials& credentials, const void*, OptionalLanguage language, const CbBase_1426d9e70& callback)
: SessionTokenRequest(session,DAT_1430720a8,callback) {
    *(void**)this = (void*)DAT_143072148;
    SessionConfig_1426c8150* config = bnet_GlobalInfo_GetProduct(session);
    const char* clientId = config->clientId;
    if (bnet_BaseHttpRequest_HasBNETKey(this) || *clientId) {
        built = true;
        bnet_BaseHttpRequest_AddBEAMKey(this);
        bnet_BaseHttpRequest_AddPlatform(this);
        bnet_BaseHttpRequest_AddUserToken(this, extra);
        WRef writer={(void*)payload};
        impl_JsonBuilder_ObjectBegin(writer.p);
        const char* scheme;
        switch(credentials.scheme) {
        case 0: scheme=DAT_14305c608; break;
        case 1: scheme=DAT_14305c60c; break;
        case 2: scheme="steam"; break;
        case 3: scheme="google"; break;
        default: scheme=DAT_142c4bb83; break;
        }
        impl_JsonBuilder_AddKeyValue(writer.p,"scheme",scheme);
        impl_JsonBuilder_AddKeyValue(writer.p,"token",credentials.inlineMarker==credentials.token ? credentials.inlineToken : credentials.token);
        if (clientId && *clientId) impl_JsonBuilder_AddKeyValue(writer.p,"client_id",clientId);
        if (language.present) impl_JsonBuilder_AddKeyValue(writer.p,"language",bnet_LanguageEnumToString(bnet_GetUnlocalizedLanguage(language.code)));
        impl_JsonBuilder_ObjectEnd(writer.p);
    } else {
        status = 0x1000000000002ull;
        ErrorText& message=error->message;
        if (!message.length) {
            message.length=0;
            message.local[0]=0;
            detail_FixedString_Append(&message,DAT_1430705d8,impl_StringUtil_CodePointLength(DAT_1430705d8));
        }
    }
}
}
}   // namespace f4m_1426c8150

// @f4 0x1426c8330
// ??1GameAccountExternalLinkRequest@bnet@@UEAA@XZ
namespace f4m_1426c8340 {
struct Member_1426c8340 {
    ~Member_1426c8340();   // 0x14260c2a0
};

struct Base_1426c8340 {
    virtual ~Base_1426c8340();   // 0x14260c030
};

struct HttpRequest_1426c8340 : public Base_1426c8340 {
    char unk08[0x215d0];
    Member_1426c8340 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c8340();
};

// src: PDB 1.10.155
HttpRequest_1426c8340::~HttpRequest_1426c8340() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c8340

// @f4 0x1426c8390
// ??_GGameAccountExternalLinkRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c83a0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c83a0 {
    ~Member_1426c83a0();   // 0x14260c2a0
};

struct Base_1426c83a0 {
    virtual ~Base_1426c83a0();   // 0x14260c030
};

struct HttpRequest_1426c83a0 : public Base_1426c83a0 {
    char unk08[0x215d0];
    Member_1426c83a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c83a0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c83a0(HttpRequest_1426c83a0* p, unsigned int flags) {
    p->HttpRequest_1426c83a0::~HttpRequest_1426c83a0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c83a0
