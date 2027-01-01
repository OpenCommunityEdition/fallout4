#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14265d0f0
// ??1VerifyFingerprintRequest@bnet@@UEAA@XZ
namespace f4m_14265d100 {
struct Member_14265d100 {
    ~Member_14265d100();   // 0x14260c2a0
};

struct Base_14265d100 {
    virtual ~Base_14265d100();   // 0x14260c030
};

struct HttpRequest_14265d100 : public Base_14265d100 {
    char unk08[0x215d0];
    Member_14265d100 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265d100();
};

// src: PDB 1.10.155
HttpRequest_14265d100::~HttpRequest_14265d100() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265d100

// @f4 0x14265d150
// ??_GVerifyFingerprintRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14265d160 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14265d160 {
    ~Member_14265d160();   // 0x14260c2a0
};

struct Base_14265d160 {
    virtual ~Base_14265d160();   // 0x14260c030
};

struct HttpRequest_14265d160 : public Base_14265d160 {
    char unk08[0x215d0];
    Member_14265d160 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265d160() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265d160(HttpRequest_14265d160* p, unsigned int flags) {
    p->HttpRequest_14265d160::~HttpRequest_14265d160();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14265d160

// @f4 0x14265d1d0
// ?ApplyResponse@VerifyFingerprintRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14265d1e0 {
struct HttpResp_14264ce70
{
    int responseKind; // inferred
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

    class HttpResponseInfo;
    template<class T, class Info> class Callback : public BaseCallback
    {
    public:
        uint64_t operationId;
        bool hasData;
        T added;
        BNetError result;
    };

    // The owner carries both the callback and its deleter.
    template<class T> struct UniquePtr
    {
        T* pObject;
        void (*pDeleter)(void*);
        ~UniquePtr();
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

    class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo>>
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

bnet::CallbackOwner impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::Callback<bool, bnet::HttpResponseInfo> >& owner);

// src: RTTI bnet::VerifyFingerprintRequest, slot 3. Method name inferred from CheckEmailRequest.
bnet::CallbackOwner bnet::VerifyFingerprintRequest::HandleResponse(HttpResp_14264ce70& response, void* pUnknown)
{
    reinterpret_cast<ReqHandler_14264ce70*>(this)->OnHttpError(&response);
    int httpStatus = response.httpStatus;
    BNetError result = bnet_StatusCodeToUslError(httpStatus, bnet_HttpResponse_GetCode(&response));
    if (bnet_HttpResponse_HasError(&response))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        return FinishWithError(result);
    }

    bool added = false;
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(&response), "added", &added))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        UnknownVirtual30("\"added\" not found in Json");
        return FinishWithError((BNetError)0x2000000000005ULL);
    }

    callbackOwner.pObject->result = result;
    Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
    current->hasData = true;
    current->added = added;
    return impl_UniquePtrFactory_StaticCast(callbackOwner);
}
}   // namespace f4m_14265d1e0

// @f4 0x14265d2e0
// ?GetAdditionalInfo@VerifyFingerprintRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_14265d2f0 {
struct AddFingerprintRequest;
struct Object2;

struct AddFingerprintRequest
{
    uint8_t pad0[0x22648];
    Object2* m22648;
};

struct Object2
{
    uint8_t pad0[0x248];
    unsigned char m248;
};

extern char DAT_14305b070[];
extern char DAT_14305b020[];
extern char DAT_14305afa0[];

const char* bnet_BaseHttpRequest_GetAdditionalInfo(AddFingerprintRequest*, int, void*);

const char* bnet_VerifyFingerprintRequest_GetAdditionalInfo(AddFingerprintRequest* apArg1, int apArg2, void* apArg3)
{
    bool is199 = false;
    switch (apArg2)
    {
    case 0x190:
        return DAT_14305afa0;
    case 0x191:
        return DAT_14305b020;
    case 0x199:
        is199 = true;
        break;
    }
    if (is199)
    {
        return DAT_14305b070;
    }
    if (apArg1->m22648 != 0)
    {
        return (const char*)((uint8_t*)apArg1->m22648 + 0x248);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(apArg1, apArg2, apArg3);
}
}   // namespace f4m_14265d2f0
