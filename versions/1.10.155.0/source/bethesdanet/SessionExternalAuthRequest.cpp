#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1426c3640
// ??0SessionExternalAuthRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBUExternalAuthInfo@1@PEBDW4Platform@1@V?$Optional@W4Language@bnet@@$00@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c3650 {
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
int bnet_GlobalInfo_GetLanguage(const void*);
int RemapCodes8And11(int);
const char* bnet_LanguageEnumToString(int);
extern const char DAT_14305c608[], DAT_14305c60c[], DAT_142c4bb83[];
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
class SessionExternalAuthRequest : public SessionTokenRequest {
public:
    SessionExternalAuthRequest(const void*, const ExternalCredentials&,const char*,const void*,OptionalLanguage,const CbBase_1426d9e70&);
};
// src: RTTI bnet::SessionExternalAuthRequest
SessionExternalAuthRequest::SessionExternalAuthRequest(const void* session,const ExternalCredentials& credentials,const char* clientId,const void*,OptionalLanguage language,const CbBase_1426d9e70& callback)
: SessionTokenRequest(session,"/external-login",callback) {
    if (bnet_BaseHttpRequest_HasBNETKey(this) || *clientId) {
        bnet_BaseHttpRequest_AddBEAMKey(this);
        bnet_BaseHttpRequest_AddPlatform(this);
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
        if (language.present) impl_JsonBuilder_AddKeyValue(writer.p,"language",bnet_LanguageEnumToString(RemapCodes8And11(language.code)));
        impl_JsonBuilder_ObjectEnd(writer.p);
    } else {
        status = 0x1000000000002ull;
        ErrorText& message=error->message;
        if (!message.length) {
            message.length=0;
            message.local[0]=0;
            detail_FixedString_Append(&message,"Missing OAuth client id",impl_StringUtil_CodePointLength("Missing OAuth client id"));
        }
    }
}
}
}   // namespace f4m_1426c3650

// @f4 0x1426c3800
// ??1SessionExternalAuthRequest@bnet@@UEAA@XZ
namespace f4m_1426c3810 {
struct Member_1426c3810 {
    ~Member_1426c3810();   // 0x14260c2a0
};

struct Base_1426c3810 {
    virtual ~Base_1426c3810();   // 0x14260c030
};

struct HttpRequest_1426c3810 : public Base_1426c3810 {
    char unk08[0x215d0];
    Member_1426c3810 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c3810();
};

// src: PDB 1.10.155
HttpRequest_1426c3810::~HttpRequest_1426c3810() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c3810

// @f4 0x1426c3860
// ??_GSessionExternalAuthRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c3870 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c3870 {
    ~Member_1426c3870();   // 0x14260c2a0
};

struct Base_1426c3870 {
    virtual ~Base_1426c3870();   // 0x14260c030
};

struct HttpRequest_1426c3870 : public Base_1426c3870 {
    char unk08[0x215d0];
    Member_1426c3870 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c3870() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c3870(HttpRequest_1426c3870* p, unsigned int flags) {
    p->HttpRequest_1426c3870::~HttpRequest_1426c3870();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c3870
