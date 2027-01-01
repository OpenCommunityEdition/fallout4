#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c2520
// ??0AnonymousAuthRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBD1W4Platform@1@AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_1426c2530 {
// src: RTTI (??_7AnonymousAuthRequest@bnet@@6B@) + the "/login/anonymous" string.
// Builds the anonymous login request: the JSON body carries the account id, the client id when there is one, and the
// session's language. Without a client id (and no ready session) the request fails at once with an error message.

int RemapCodes8And11(int aiCode);

namespace bnet
{
    class Session;
    class AnonymousAuthCallback;

    // bnet::BNetError is 64 bits wide.
    enum BNetError : __int64
    {
        BNET_ERROR_MISSING_CLIENT_ID = 0x1000000000002
    };

    size_t impl_StringUtil_CodePointLength(const char* apString);     // string length

    // bnet::_impl::FixedString as used for error messages (reduced)
    class MessageString
    {
    public:
        bool empty() const { return m_uiLength == 0; }
        void clear()
        {
            m_uiLength = 0;
            m_acBuffer[0] = 0;
        }
        void detail_FixedString_Append(const char* apText, size_t auiLength);   // assigns the text

        void* m_pHeap;           // 00
        uint64_t m_uiLength;     // 08
        char m_acBuffer[0x10];   // 10
    };

    // A request's error details (only the message string).
    struct ErrorInfo
    {
        char unk000[0xc60];
        MessageString kMessage;  // c60
    };

    class JsonWriter;
    void impl_JsonBuilder_ObjectBegin(JsonWriter* apThis);                                         // begins the body object
    void impl_JsonBuilder_AddKeyValue(JsonWriter* apThis, const char* apName, const char* apValue); // adds a string member
    void impl_JsonBuilder_ObjectEnd(JsonWriter* apThis);                                         // ends the body object

    int bnet_GlobalInfo_GetLanguage(const Session* apSession);                     // the session's language id
    const char* bnet_LanguageEnumToString(int aeLanguage);                       // the language id's code

    class BaseHttpRequest;
    class HttpRequestAnonymousAuth_FUN_1426d9f70;
    void bnet_BaseHttpRequest_AddPlatform(BaseHttpRequest* apThis);
    bool bnet_BaseHttpRequest_HasBNETKey(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    class __declspec(novtable) HttpRequestAnonymousAuth_FUN_1426d9f70 : public BaseHttpRequest
    {
    public:
        HttpRequestAnonymousAuth_FUN_1426d9f70(const Session* apSession, const char* apPath, const AnonymousAuthCallback& akCallback);

        char m_acRequest[0x215d8 - 0x8];
    };

    class AnonymousAuthRequest : public HttpRequestAnonymousAuth_FUN_1426d9f70
    {
    public:
        AnonymousAuthRequest(const Session* apSession, const char* apAccountId, const char* apClientId,
            const char* apUnused, const AnonymousAuthCallback& akCallback);
        virtual ~AnonymousAuthRequest();

        JsonWriter& Body() { return *(JsonWriter*)m_acBody; }

        void Fail(BNetError aeError, const char* apMessage)
        {
            m_eError = aeError;
            ErrorInfo* pInfo = m_pErrorInfo;
            if (pInfo->kMessage.empty())
            {
                pInfo->kMessage.clear();
                pInfo->kMessage.detail_FixedString_Append(apMessage, impl_StringUtil_CodePointLength(apMessage));
            }
        }

        char m_acBody[0x22648 - 0x215d8];   // 215d8
        ErrorInfo* m_pErrorInfo;            // 22648
        char unk22650[0x10];
        BNetError m_eError;                 // 22660
    };

    AnonymousAuthRequest::AnonymousAuthRequest(const Session* apSession, const char* apAccountId,
        const char* apClientId, const char* apUnused, const AnonymousAuthCallback& akCallback) :
        HttpRequestAnonymousAuth_FUN_1426d9f70(apSession, "/login/anonymous", akCallback)
    {
        if (!bnet_BaseHttpRequest_HasBNETKey(this) && !*apClientId)
        {
            Fail(BNET_ERROR_MISSING_CLIENT_ID, "Missing OAuth client id");
            return;
        }
        bnet_BaseHttpRequest_AddPlatform(this);
        impl_JsonBuilder_ObjectBegin(&Body());
        impl_JsonBuilder_AddKeyValue(&Body(), "account_id", apAccountId);
        if (apClientId && *apClientId)
            impl_JsonBuilder_AddKeyValue(&Body(), "client_id", apClientId);
        impl_JsonBuilder_AddKeyValue(&Body(), "language", bnet_LanguageEnumToString(RemapCodes8And11(bnet_GlobalInfo_GetLanguage(apSession))));
        impl_JsonBuilder_ObjectEnd(&Body());
    }
}
}   // namespace f4m_1426c2530

// @f4 0x1426c2670
// ??1AnonymousAuthRequest@bnet@@UEAA@XZ
namespace f4m_1426c2680 {
struct Member_1426c2680 {
    ~Member_1426c2680();   // 0x14260c2a0
};

struct Base_1426c2680 {
    virtual ~Base_1426c2680();   // 0x14260c030
};

struct HttpRequest_1426c2680 : public Base_1426c2680 {
    char unk08[0x215d0];
    Member_1426c2680 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c2680();
};

// src: PDB 1.10.155
HttpRequest_1426c2680::~HttpRequest_1426c2680() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c2680

// @f4 0x1426c26d0
// ??_GAnonymousAuthRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c26e0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c26e0 {
    ~Member_1426c26e0();   // 0x14260c2a0
};

struct Base_1426c26e0 {
    virtual ~Base_1426c26e0();   // 0x14260c030
};

struct HttpRequest_1426c26e0 : public Base_1426c26e0 {
    char unk08[0x215d0];
    Member_1426c26e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c26e0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c26e0(HttpRequest_1426c26e0* p, unsigned int flags) {
    p->HttpRequest_1426c26e0::~HttpRequest_1426c26e0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c26e0
