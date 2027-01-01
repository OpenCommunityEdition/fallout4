#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1426c3400
// ??0BeamExternalAuthenticationRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBUExternalAuthInfo@1@W4Platform@1@AEBV?$Callback@V?$UniquePtr@VBeamAuthResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c3410 {
struct ExternalCredentials {
    void* provider;
    unsigned scheme;
    const char* token;
    size_t length;
    const char* inlineMarker;
    size_t capacity;
    char inlineToken[16];
};
extern void* DAT_1438bc720;
extern const char DAT_14305c608[], DAT_14305c60c[], DAT_142c4bb83[];
void bnet_BaseHttpRequest_AddPlatform(void*);
int bnet_GlobalInfo_GetLanguage(void*);
int RemapCodes8And11(int);
void impl_JsonBuilder_ObjectBegin(void*);
void impl_JsonBuilder_AddKeyValue(void*,const char*,const char*);
void impl_JsonBuilder_ObjectBegin_2(void*,const char*);
void impl_JsonBuilder_ObjectEnd(void*);
const char* bnet_LanguageEnumToString(int);
bool bnet_GlobalInfo_HasDefaultLegalDocumentFormat(void*);
const char* bnet_GlobalInfo_GetDefaultLegalDocumentFormat(void*);
namespace bnet {
class BeamAuthenticationRequest {
public:
    BeamAuthenticationRequest(void*,void*,void*);
    virtual ~BeamAuthenticationRequest();
protected:
    char requestState[0x215d0];
    char payload;
};
class BeamExternalAuthenticationRequest : public BeamAuthenticationRequest {
public:
    BeamExternalAuthenticationRequest(void*, const ExternalCredentials&, void*, void*);
};
// src: RTTI BeamExternalAuthenticationRequest
BeamExternalAuthenticationRequest::BeamExternalAuthenticationRequest(void* session, const ExternalCredentials& credentials, void*, void* context)
 : BeamAuthenticationRequest(session,DAT_1438bc720,context) {
    bnet_BaseHttpRequest_AddPlatform(this);
    int language = RemapCodes8And11(bnet_GlobalInfo_GetLanguage(session));
    impl_JsonBuilder_ObjectBegin(&payload);
    const char* scheme;
    switch(credentials.scheme) {
    case 0: scheme = DAT_14305c608; break;
    case 1: scheme = DAT_14305c60c; break;
    case 2: scheme = "steam"; break;
    case 3: scheme = "google"; break;
    default: scheme = DAT_142c4bb83; break;
    }
    impl_JsonBuilder_AddKeyValue(&payload,"scheme",scheme);
    impl_JsonBuilder_ObjectBegin_2(&payload,"payload");
    impl_JsonBuilder_AddKeyValue(&payload,"token",credentials.inlineMarker == credentials.token ? credentials.inlineToken : credentials.token);
    impl_JsonBuilder_ObjectEnd(&payload);
    impl_JsonBuilder_AddKeyValue(&payload,"language",bnet_LanguageEnumToString(RemapCodes8And11(language)));
    if (bnet_GlobalInfo_HasDefaultLegalDocumentFormat(session)) impl_JsonBuilder_AddKeyValue(&payload,"format",bnet_GlobalInfo_GetDefaultLegalDocumentFormat(session));
    impl_JsonBuilder_ObjectEnd(&payload);
}
}
}   // namespace f4m_1426c3410

// @f4 0x1426c3560
// ??1BeamExternalAuthenticationRequest@bnet@@UEAA@XZ
namespace f4m_1426c3570 {
struct Member_1426c3570 {
    ~Member_1426c3570();   // 0x14260c2a0
};

struct Base_1426c3570 {
    virtual ~Base_1426c3570();   // 0x14260c030
};

struct HttpRequest_1426c3570 : public Base_1426c3570 {
    char unk08[0x215d0];
    Member_1426c3570 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c3570();
};

// src: PDB 1.10.155
HttpRequest_1426c3570::~HttpRequest_1426c3570() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c3570

// @f4 0x1426c35c0
// ??_GBeamExternalAuthenticationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c35d0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c35d0 {
    ~Member_1426c35d0();   // 0x14260c2a0
};

struct Base_1426c35d0 {
    virtual ~Base_1426c35d0();   // 0x14260c030
};

struct HttpRequest_1426c35d0 : public Base_1426c35d0 {
    char unk08[0x215d0];
    Member_1426c35d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c35d0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c35d0(HttpRequest_1426c35d0* p, unsigned int flags) {
    p->HttpRequest_1426c35d0::~HttpRequest_1426c35d0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c35d0
