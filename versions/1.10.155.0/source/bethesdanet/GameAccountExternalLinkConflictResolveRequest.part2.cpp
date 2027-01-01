#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c79f0
// ??0GameAccountExternalLinkConflictResolveRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@1AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c7a00 {
struct CbBase_1426d9e70;

// src: RTTI
class JsonWriter
{
public:
    void BeginObject();

private:
    std::aligned_storage<8, 8>::type state;
};

// src: reasoned from the OAuth client identifier access
struct OAuthClientSettings
{
    std::aligned_storage<0x1f8, 8>::type settings;
    char clientId[1];
};

// src: reasoned from the empty message check and assignment
struct ErrorMessage
{
    char* buffer;
    size_t length;
    char firstCharacter;
};

// src: reasoned from the request's error message access
struct RequestError
{
    std::aligned_storage<0xc60, 8>::type details;
    ErrorMessage message;
};

namespace bnet
{
// src: reasoned from the selected and rejected token strings
class SessionToken;

// src: reasoned from the missing client identifier path
enum class RequestStatus : uint64_t
{
    MissingOAuthClientId = 0x1000000000002ULL
};

// src: RTTI
class SessionTokenRequest
{
public:
    SessionTokenRequest(const void* context, const void* endpoint,
                        const CbBase_1426d9e70& callback);
    virtual ~SessionTokenRequest();

protected:
    std::aligned_storage<0x215d0, 8>::type requestState;
    JsonWriter json;
    std::aligned_storage<0x1068, 8>::type responseState;
    RequestError* error;
    std::aligned_storage<0x10, 8>::type resultState;
    RequestStatus status;
};

// src: RTTI
class GameAccountExternalLinkConflictResolveRequest : public SessionTokenRequest
{
public:
    GameAccountExternalLinkConflictResolveRequest(const void* context,
                                          const SessionToken& selectedToken,
                                          const SessionToken& rejectedToken,
                                          const CbBase_1426d9e70& callback);
    virtual ~GameAccountExternalLinkConflictResolveRequest();
};
}

OAuthClientSettings* bnet_GlobalInfo_GetProduct(const void* context);
bool bnet_BaseHttpRequest_HasBNETKey(bnet::SessionTokenRequest* request);
void bnet_BaseHttpRequest_AddBEAMKey(bnet::SessionTokenRequest* request);
void bnet_BaseHttpRequest_AddPlatform(bnet::SessionTokenRequest* request);
const char* bnet_User_GetSessionId(const bnet::SessionToken& token);
void impl_JsonBuilder_AddKeyValue(JsonWriter* writer, const char* name, const char* value);
void impl_JsonBuilder_ObjectEnd(JsonWriter* writer);
size_t impl_StringUtil_CodePointLength(const char* text);
void detail_FixedString_Append(ErrorMessage* message, const char* text, size_t length);

// src: RTTI and the game account external link resolution endpoint
bnet::GameAccountExternalLinkConflictResolveRequest::GameAccountExternalLinkConflictResolveRequest(
    const void* context, const SessionToken& selectedToken, const SessionToken& rejectedToken,
    const CbBase_1426d9e70& callback)
    : SessionTokenRequest(context, "/game-account/external-link/resolve", callback)
{
    const char* clientId = bnet_GlobalInfo_GetProduct(context)->clientId;
    if (!bnet_BaseHttpRequest_HasBNETKey(this) && !clientId[0])
    {
        status = RequestStatus::MissingOAuthClientId;
        ErrorMessage& message = error->message;
        if (!message.length)
        {
            message.length = 0;
            message.firstCharacter = '\0';
            const char* text = "Missing OAuth client id";
            detail_FixedString_Append(&message, text, impl_StringUtil_CodePointLength(text));
        }
    }
    else
    {
        if (!bnet_BaseHttpRequest_HasBNETKey(this))
            bnet_BaseHttpRequest_AddBEAMKey(this);
        bnet_BaseHttpRequest_AddPlatform(this);
        json.BeginObject();
        impl_JsonBuilder_AddKeyValue(&json, "selected_token", bnet_User_GetSessionId(selectedToken));
        impl_JsonBuilder_AddKeyValue(&json, "rejected_token", bnet_User_GetSessionId(rejectedToken));
        if (clientId && clientId[0])
            impl_JsonBuilder_AddKeyValue(&json, "client_id", clientId);
        impl_JsonBuilder_ObjectEnd(&json);
    }
}
}   // namespace f4m_1426c7a00

// @f4 0x1426c7b60
// ??1GameAccountExternalLinkConflictResolveRequest@bnet@@UEAA@XZ
namespace f4m_1426c7b70 {
struct Member_1426c7b70 {
    ~Member_1426c7b70();   // 0x14260c2a0
};

struct Base_1426c7b70 {
    virtual ~Base_1426c7b70();   // 0x14260c030
};

struct HttpRequest_1426c7b70 : public Base_1426c7b70 {
    char unk08[0x215d0];
    Member_1426c7b70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c7b70();
};

// src: PDB 1.10.155
HttpRequest_1426c7b70::~HttpRequest_1426c7b70() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c7b70

// @f4 0x1426c7bc0
// ??_GGameAccountExternalLinkConflictResolveRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c7bd0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c7bd0 {
    ~Member_1426c7bd0();   // 0x14260c2a0
};

struct Base_1426c7bd0 {
    virtual ~Base_1426c7bd0();   // 0x14260c030
};

struct HttpRequest_1426c7bd0 : public Base_1426c7bd0 {
    char unk08[0x215d0];
    Member_1426c7bd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c7bd0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c7bd0(HttpRequest_1426c7bd0* p, unsigned int flags) {
    p->HttpRequest_1426c7bd0::~HttpRequest_1426c7bd0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c7bd0
