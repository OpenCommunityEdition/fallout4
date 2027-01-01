#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c77a0
// ??0GameAccountLinkConflictResolveRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@1AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c77b0 {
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
class GameAccountLinkConflictResolveRequest : public SessionTokenRequest
{
public:
    GameAccountLinkConflictResolveRequest(const void* context,
                                          const SessionToken& selectedToken,
                                          const SessionToken& rejectedToken,
                                          const CbBase_1426d9e70& callback);
    virtual ~GameAccountLinkConflictResolveRequest();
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

// src: RTTI and the game account link resolution endpoint
bnet::GameAccountLinkConflictResolveRequest::GameAccountLinkConflictResolveRequest(
    const void* context, const SessionToken& selectedToken, const SessionToken& rejectedToken,
    const CbBase_1426d9e70& callback)
    : SessionTokenRequest(context, "/game-account/link/resolve", callback)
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
}   // namespace f4m_1426c77b0

// @f4 0x1426c7910
// ??1GameAccountLinkConflictResolveRequest@bnet@@UEAA@XZ
namespace f4m_1426c7920 {
struct Member_1426c7920 {
    ~Member_1426c7920();   // 0x14260c2a0
};

struct Base_1426c7920 {
    virtual ~Base_1426c7920();   // 0x14260c030
};

struct HttpRequest_1426c7920 : public Base_1426c7920 {
    char unk08[0x215d0];
    Member_1426c7920 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c7920();
};

// src: PDB 1.10.155
HttpRequest_1426c7920::~HttpRequest_1426c7920() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c7920

// @f4 0x1426c7970
// ??_GGameAccountLinkConflictResolveRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c7980 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c7980 {
    ~Member_1426c7980();   // 0x14260c2a0
};

struct Base_1426c7980 {
    virtual ~Base_1426c7980();   // 0x14260c030
};

struct HttpRequest_1426c7980 : public Base_1426c7980 {
    char unk08[0x215d0];
    Member_1426c7980 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c7980() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c7980(HttpRequest_1426c7980* p, unsigned int flags) {
    p->HttpRequest_1426c7980::~HttpRequest_1426c7980();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c7980
