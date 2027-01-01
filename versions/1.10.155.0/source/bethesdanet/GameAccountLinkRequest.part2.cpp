#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c74e0
// ??0GameAccountLinkRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBW4AuthScheme@1@PEBDAEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c74f0 {
struct CbBase_1426d9e70 { virtual ~CbBase_1426d9e70(); };
struct JsonWriter { void BeginObject(); };

namespace bnet {
class GlobalInfo; class User;
enum AuthScheme { AUTH_UNKNOWN = 0, AUTH_1, AUTH_2, AUTH_3 };
class SessionAuthResult; class HttpResponseInfo;
template<class T, class U> class Callback : public CbBase_1426d9e70 {};
struct SessionTokenRequest {
    SessionTokenRequest(void const*, void const*, CbBase_1426d9e70 const&);
    virtual ~SessionTokenRequest();
};
struct ErrorDetail { char pad0[8]; unsigned __int64 errorCode; unsigned char flag; };
struct ErrBox { ErrorDetail* p; };
struct ErrorState { char pad0[0xc60]; ErrorDetail detail; };
struct Account { char pad0[0x1f0]; unsigned __int64 clientIdLen; char clientId[8]; };

extern "C" char const DAT_142c4bb83[];
extern "C" char const DAT_14305c608[];
extern "C" char const DAT_14305c60c[];
extern "C" bool bnet_BaseHttpRequest_HasBNETKey(void*);
extern "C" Account* bnet_GlobalInfo_GetProduct(void const*);
extern "C" char const* impl_StringUtil_CodePointLength(char const*);
extern "C" void detail_FixedString_Append(ErrorDetail*, char const*, char const*);
extern "C" void bnet_BaseHttpRequest_AddBEAMKey(void*);
extern "C" void bnet_BaseHttpRequest_AddPlatform(void*);
extern "C" void bnet_BaseHttpRequest_AddUserToken(void*, void const*, int);
extern "C" void impl_JsonBuilder_AddKeyValue(JsonWriter*, char const*, void const*);
extern "C" char const* bnet_User_GetSessionId(void const*);
extern "C" void impl_JsonBuilder_ObjectEnd(JsonWriter*);

class GameAccountLinkRequest : public SessionTokenRequest {
public:
    GameAccountLinkRequest(GlobalInfo const&, User const&, AuthScheme const&, char const*, Callback<SessionAuthResult, HttpResponseInfo> const&);
    virtual ~GameAccountLinkRequest();
private:
    char pad0[0x215d0];
    JsonWriter writer;
    char pad1[0x1068];
    ErrorState* errorState;
    char pad2[0x10];
    unsigned __int64 status;
    unsigned char flag;
};

// src: PDB 1.10.155
GameAccountLinkRequest::GameAccountLinkRequest(GlobalInfo const& info, User const& user, AuthScheme const& scheme, char const* token, Callback<SessionAuthResult, HttpResponseInfo> const& cb)
    : SessionTokenRequest(&info, "/game-account/link", cb)
{
    if (!bnet_BaseHttpRequest_HasBNETKey(this) && bnet_GlobalInfo_GetProduct(&info)->clientIdLen == 0)
    {
        status = 0x1000000000002ull;
        ErrBox eb = { &errorState->detail };
        if (eb.p->errorCode == 0)
        {
            eb.p->errorCode = 0;
            eb.p->flag = 0;
            detail_FixedString_Append(eb.p, "Missing OAuth client id", impl_StringUtil_CodePointLength("Missing OAuth client id"));
        }
    }
    else
    {
        flag = 1;
        if (!bnet_BaseHttpRequest_HasBNETKey(this))
            bnet_BaseHttpRequest_AddBEAMKey(this);
        bnet_BaseHttpRequest_AddPlatform(this);
        bnet_BaseHttpRequest_AddUserToken(this, token, 0);
        writer.BeginObject();
        char const* s;
        switch (scheme) {
            case AUTH_UNKNOWN: s = DAT_14305c608; break;
            case AUTH_1: s = DAT_14305c60c; break;
            case AUTH_2: s = "steam"; break;
            case AUTH_3: s = "google"; break;
            default: s = DAT_142c4bb83; break;
        }
        impl_JsonBuilder_AddKeyValue(&writer, "scheme", s);
        impl_JsonBuilder_AddKeyValue(&writer, "target_session_token", bnet_User_GetSessionId(&user));
        if (bnet_GlobalInfo_GetProduct(&info)->clientIdLen != 0)
            impl_JsonBuilder_AddKeyValue(&writer, "client_id", &bnet_GlobalInfo_GetProduct(&info)->clientId);
        impl_JsonBuilder_ObjectEnd(&writer);
    }
}

} // namespace bnet
}   // namespace f4m_1426c74f0

// @f4 0x1426c76b0
// ??1GameAccountLinkRequest@bnet@@UEAA@XZ
namespace f4m_1426c76c0 {
struct Member_1426c76c0 {
    ~Member_1426c76c0();   // 0x14260c2a0
};

struct Base_1426c76c0 {
    virtual ~Base_1426c76c0();   // 0x14260c030
};

struct HttpRequest_1426c76c0 : public Base_1426c76c0 {
    char unk08[0x215d0];
    Member_1426c76c0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c76c0();
};

// src: PDB 1.10.155
HttpRequest_1426c76c0::~HttpRequest_1426c76c0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c76c0

// @f4 0x1426c7710
// ??_GGameAccountLinkRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c7720 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c7720 {
    ~Member_1426c7720();   // 0x14260c2a0
};

struct Base_1426c7720 {
    virtual ~Base_1426c7720();   // 0x14260c030
};

struct HttpRequest_1426c7720 : public Base_1426c7720 {
    char unk08[0x215d0];
    Member_1426c7720 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c7720() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c7720(HttpRequest_1426c7720* p, unsigned int flags) {
    p->HttpRequest_1426c7720::~HttpRequest_1426c7720();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c7720
