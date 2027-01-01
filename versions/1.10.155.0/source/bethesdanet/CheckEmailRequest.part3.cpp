#include "f4_common.h"
#include <stdint.h>

// @f4 0x14265e7c0
// ??1CheckEmailRequest@bnet@@UEAA@XZ
namespace f4m_14265e7d0 {
struct Member_14265e7d0 {
    ~Member_14265e7d0();   // 0x14260c2a0
};

struct Base_14265e7d0 {
    virtual ~Base_14265e7d0();   // 0x14260c030
};

struct HttpRequest_14265e7d0 : public Base_14265e7d0 {
    char unk08[0x215d0];
    Member_14265e7d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265e7d0();
};

// src: PDB 1.10.155
HttpRequest_14265e7d0::~HttpRequest_14265e7d0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265e7d0

// @f4 0x14265e820
// ??_GCheckEmailRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14265e830 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14265e830 {
    ~Member_14265e830();   // 0x14260c2a0
};

struct Base_14265e830 {
    virtual ~Base_14265e830();   // 0x14260c030
};

struct HttpRequest_14265e830 : public Base_14265e830 {
    char unk08[0x215d0];
    Member_14265e830 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265e830() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265e830(HttpRequest_14265e830* p, unsigned int flags) {
    p->HttpRequest_14265e830::~HttpRequest_14265e830();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14265e830

// @f4 0x14265e8a0
// ?ApplyResponse@CheckEmailRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14265e8b0 {
struct HttpResp_14264ce70
{
    int uiUnknown00; // meaning unknown
    int httpStatus;
};

namespace bnet
{
    enum BNetError : uint64_t;

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
    };

    class ResendVerificationCallback : public BaseCallback
    {
    public:
        uint64_t operationId;
        bool m_dataSet;
        bool valid;
        BNetError result;
    };

    // Owner of a callback; moving it hands over the object and its deleter.
    template<class T> struct UniquePtr
    {
        T* pObject;
        void (*pDeleter)(void*);
        template<class U> UniquePtr(UniquePtr<U>&& kOther)
        {
            pObject = kOther.pObject;
            pDeleter = kOther.pDeleter;
            kOther.pObject = 0;
            kOther.pDeleter = 0;
        }
        ~UniquePtr()
        {
            if (pDeleter)
                pDeleter(pObject);
            pObject = 0;
        }
    };

    typedef UniquePtr<BaseCallback> CallbackOwner;

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedStorage
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N]; // Inline elements used until the container grows.
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;
    };

    struct HttpHeader
    {
        FixedStorage<wchar_t, 48> name;
        FixedStorage<wchar_t, 4048> value;
    };

    struct JsonLevel
    {
        int kind;
        bool needsComma;
    };

    class BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
        // Slot 8 reads the error recorded by the request. Method names are inferred.
        virtual BNetError GetError();
        virtual void UnknownVirtual10();
        virtual CallbackOwner HandleResponse(HttpResp_14264ce70& response, void* pUnknown) = 0;
        virtual CallbackOwner FinishWithError(BNetError result) = 0;
        virtual const char* UnknownVirtual28(int httpStatus, int platformStatus);
        virtual void UnknownVirtual30(const char* pMessage);

        OptionalValue<unsigned> service;
        OptionalValue<FixedStorage<char, 128> > host;
        uint16_t port;
        OptionalValue<FixedStorage<char, 128> > uiUnknownC0; // meaning unknown
        void* connectionProvider;
        uint64_t uiUnknown170; // meaning unknown
        void* session;
        void* connection;
        bool secure;
        uint64_t connectionResult;
        unsigned uiUnknown198; // meaning unknown
        FixedStorage<wchar_t, 2000> url;
        FixedStorage<const wchar_t*, 3> acceptedTypes;
        FixedStorage<HttpHeader, 16> headers;
        bool uiUnknown215B8; // meaning unknown
        const void* context;
        bool uiUnknown215C8; // meaning unknown
        bool uiUnknown215C9; // meaning unknown
        int64_t deadline;
    };

    template<class C> class HttpRequest : public BaseHttpRequest
    {
    public:
        virtual CallbackOwner FinishWithError(BNetError result);
        FixedStorage<char, 4096> json;
        FixedStorage<JsonLevel, 6> levels;
        UniquePtr<C> callbackOwner;
    };

    class CheckEmailRequest : public HttpRequest<ResendVerificationCallback>
    {
    public:
        virtual CallbackOwner HandleResponse(HttpResp_14264ce70& response, void* pUnknown);
    };
}

// Placeholder class from the symbol map; its handler works on the request object itself.
struct ReqHandler_14264ce70
{
    void OnHttpError(HttpResp_14264ce70* pResponse);
};
int bnet_HttpResponse_GetCode(HttpResp_14264ce70* pResponse);
bnet::BNetError bnet_StatusCodeToUslError(int httpStatus, int platformStatus);
bool bnet_HttpResponse_HasError(HttpResp_14264ce70* pResponse);
void* bnet_HttpResponse_GetData(HttpResp_14264ce70* pResponse);
int bnet_ElementNode_GetBool(void* pJson, const char* pKey, bool* pValue);

// src: RTTI bnet::CheckEmailRequest, virtual slot 3 (method name inferred from the sibling request classes)
bnet::CallbackOwner bnet::CheckEmailRequest::HandleResponse(HttpResp_14264ce70& response, void* pUnknown)
{
    reinterpret_cast<ReqHandler_14264ce70*>(this)->OnHttpError(&response);
    int httpStatus = response.httpStatus;
    BNetError result = bnet_StatusCodeToUslError(httpStatus, bnet_HttpResponse_GetCode(&response));
    if (bnet_HttpResponse_HasError(&response) && result != (BNetError)0x400000000001dULL && result != (BNetError)0x4000000000020ULL)
    {
        ResendVerificationCallback* current = callbackOwner.pObject;
        current->m_dataSet = true;
        current->valid = false;
        return FinishWithError(result);
    }
    bool valid;
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(&response), "valid", &valid))
    {
        UnknownVirtual30("\"status\" not found in JSON");
        ResendVerificationCallback* current = callbackOwner.pObject;
        current->m_dataSet = true;
        current->valid = false;
        return FinishWithError((BNetError)0x2000000000005ULL);
    }
    ResendVerificationCallback* current = callbackOwner.pObject;
    current->m_dataSet = true;
    current->valid = valid;
    callbackOwner.pObject->result = (BNetError)0;
    return static_cast<UniquePtr<ResendVerificationCallback>&&>(callbackOwner);
}
}   // namespace f4m_14265e8b0

// @f4 0x14265e9e0
// ?BuildUrl@?A0xbe0166bd@bnet@@YA?AVUrl@2@PEBD@Z
namespace f4m_14265e9f0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CheckEmailFile
{
// src: PDB 1.10.155 0x14265e9f0
Url BuildUrl(const char* email)
{
    Url url("/accounts/check_email");
    bnet_Url_AppendPath(&url, email);
    return url;
}
}
}
}   // namespace f4m_14265e9f0
