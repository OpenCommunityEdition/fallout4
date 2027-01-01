#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c2750
// ??0SessionAnonymousAccountCreateRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c2760 {
// src: RTTI (??_7SessionAnonymousAccountCreateRequest@bnet@@6B@) + the "/create-anonymous-account" string.
// Builds the HTTP request that creates an anonymous Bethesda.net account: the JSON body carries the session's
// language and, when the session has one, its client id.

namespace bnet
{
    class Session;
    class AnonymousAccountCallback;

    struct SessionConfig
    {
        char unk000[0x1f8];
        char acClientId[0x40];  // 1f8
    };

    class JsonWriter;
    void impl_JsonBuilder_ObjectBegin(JsonWriter* apThis);                                         // begins the body object
    void impl_JsonBuilder_AddKeyValue(JsonWriter* apThis, const char* apName, const char* apValue); // adds a string member
    void impl_JsonBuilder_ObjectEnd(JsonWriter* apThis);                                         // ends the body object

    int bnet_GlobalInfo_GetLanguage(const Session* apSession);                     // the session's language id
    const char* bnet_LanguageEnumToString(int aeLanguage);                       // the language id's code
    const SessionConfig* bnet_GlobalInfo_GetProduct(const Session* apSession);    // the session's configuration

    class BaseHttpRequest;
    class HttpRequestAnonymousAccount_FUN_1426d9f70;
    void bnet_BaseHttpRequest_AddPlatform(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    class __declspec(novtable) HttpRequestAnonymousAccount_FUN_1426d9f70 : public BaseHttpRequest
    {
    public:
        HttpRequestAnonymousAccount_FUN_1426d9f70(const Session* apSession, const char* apPath, const AnonymousAccountCallback& akCallback);

        char m_acRequest[0x215d8 - 0x8];
    };

    class SessionAnonymousAccountCreateRequest : public HttpRequestAnonymousAccount_FUN_1426d9f70
    {
    public:
        SessionAnonymousAccountCreateRequest(const Session* apSession, const AnonymousAccountCallback& akCallback);
        virtual ~SessionAnonymousAccountCreateRequest();

        JsonWriter& Body() { return *(JsonWriter*)m_acBody; }

        char m_acBody[0x40];  // 215d8
    };

    SessionAnonymousAccountCreateRequest::SessionAnonymousAccountCreateRequest(const Session* apSession,
        const AnonymousAccountCallback& akCallback) :
        HttpRequestAnonymousAccount_FUN_1426d9f70(apSession, "/create-anonymous-account", akCallback)
    {
        bnet_BaseHttpRequest_AddPlatform(this);
        impl_JsonBuilder_ObjectBegin(&Body());
        impl_JsonBuilder_AddKeyValue(&Body(), "language", bnet_LanguageEnumToString(bnet_GlobalInfo_GetLanguage(apSession)));
        if (bnet_GlobalInfo_GetProduct(apSession)->acClientId[0])
            impl_JsonBuilder_AddKeyValue(&Body(), "client_id", bnet_GlobalInfo_GetProduct(apSession)->acClientId);
        impl_JsonBuilder_ObjectEnd(&Body());
    }
}
}   // namespace f4m_1426c2760

// @f4 0x1426c2820
// ??1SessionAnonymousAccountCreateRequest@bnet@@UEAA@XZ
namespace f4m_1426c2830 {
struct Member_1426c2830 {
    ~Member_1426c2830();   // 0x14260c2a0
};

struct Base_1426c2830 {
    virtual ~Base_1426c2830();   // 0x14260c030
};

struct HttpRequest_1426c2830 : public Base_1426c2830 {
    char unk08[0x215d0];
    Member_1426c2830 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c2830();
};

// src: PDB 1.10.155
HttpRequest_1426c2830::~HttpRequest_1426c2830() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c2830

// @f4 0x1426c2880
// ??_GSessionAnonymousAccountCreateRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c2890 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c2890 {
    ~Member_1426c2890();   // 0x14260c2a0
};

struct Base_1426c2890 {
    virtual ~Base_1426c2890();   // 0x14260c030
};

struct HttpRequest_1426c2890 : public Base_1426c2890 {
    char unk08[0x215d0];
    Member_1426c2890 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c2890() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c2890(HttpRequest_1426c2890* p, unsigned int flags) {
    p->HttpRequest_1426c2890::~HttpRequest_1426c2890();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c2890
