#include "f4_common.h"


// @f4 0x14263c730
// ??0UgcListFeaturedContentRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBDAEBUListFeaturedParams@Ugc@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_i
namespace f4m_14263c740 {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    QueryString FUN_14263cde0(const Session* apSession, const char* apEndpoint, const UgcListFeaturedContentOptions& akOptions);

    class BaseHttpRequest;
    class HttpRequestUgcContentList_FUN_14262e470;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void bnet_BaseHttpRequest_AddLanguage(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList_FUN_14262e470 : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList_FUN_14262e470(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag);
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList_FUN_14262e470
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
            const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
        const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList_FUN_14262e470(6, apSession, FUN_14263cde0(apSession, apEndpoint, akOptions).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddLanguage(this);
    }
}
}   // namespace f4m_14263c740

// @f4 0x14263c810
// ??0UgcListFeaturedContentRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBDAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHt
namespace f4m_14263c820 {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    int bnet_GetCurrentPlatform();
    QueryString FUN_14263cec0(const Session* apSession, const char* apEndpoint, int aePlatform);

    class BaseHttpRequest;
    class HttpRequestUgcContentList_FUN_14262e470;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void bnet_BaseHttpRequest_AddLanguage(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList_FUN_14262e470 : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList_FUN_14262e470(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag);
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList_FUN_14262e470
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
            const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const Session* apSession, const char* apEndpoint,
        const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList_FUN_14262e470(6, apSession, FUN_14263cec0(apSession, apEndpoint, bnet_GetCurrentPlatform()).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddLanguage(this);
    }
}
}   // namespace f4m_14263c820

// @f4 0x14263c900
// ??0UgcListFeaturedContentRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDAEBUListFeaturedParams@Ugc@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcConten
namespace f4m_14263c910 {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    QueryString FUN_14263cde0(const Session* apSession, const char* apEndpoint, const UgcListFeaturedContentOptions& akOptions);

    class BaseHttpRequest;
    class HttpRequestUgcContentList_FUN_14262e470;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void bnet_BaseHttpRequest_AddLanguage(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList_FUN_14262e470 : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList_FUN_14262e470(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag);
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList_FUN_14262e470
    {
    public:
        UgcListFeaturedContentRequest(const char* apBody, const Session* apSession, const char* apEndpoint,
            const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const char* apBody, const Session* apSession,
        const char* apEndpoint, const UgcListFeaturedContentOptions& akOptions, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList_FUN_14262e470(6, apSession, FUN_14263cde0(apSession, apEndpoint, akOptions).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddUserToken(this, apBody, true);
        bnet_BaseHttpRequest_AddLanguage(this);
    }
}
}   // namespace f4m_14263c910

// @f4 0x14263ca00
// ??0UgcListFeaturedContentRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@
namespace f4m_14263ca10 {
// src: RTTI (??_7UgcListFeaturedContentRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list featured content" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    struct UgcListFeaturedContentOptions;

    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the query builders.
    class QueryString
    {
    public:
        ~QueryString()
        {
            if (m_pHeapBegin)
            {
                DAT_1465a34c0(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0xFB0];// 20
    };

    int bnet_GetCurrentPlatform();
    QueryString FUN_14263cec0(const Session* apSession, const char* apEndpoint, int aePlatform);

    class BaseHttpRequest;
    class HttpRequestUgcContentList_FUN_14262e470;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken(BaseHttpRequest* apThis, const char* apBody, bool abFlag);
    void bnet_BaseHttpRequest_AddLanguage(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    // HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>, HttpResponseInfo>>
    class __declspec(novtable) HttpRequestUgcContentList_FUN_14262e470 : public BaseHttpRequest
    {
    public:
        HttpRequestUgcContentList_FUN_14262e470(int aeKind, const Session* apSession, const char* apUrl, int aiFlags,
            const UgcContentListCallback& akCallback, bool abFlag);
    };

    class UgcListFeaturedContentRequest : public HttpRequestUgcContentList_FUN_14262e470
    {
    public:
        UgcListFeaturedContentRequest(const char* apBody, const Session* apSession, const char* apEndpoint,
            const UgcContentListCallback& akCallback);
        virtual ~UgcListFeaturedContentRequest();
    };

    UgcListFeaturedContentRequest::UgcListFeaturedContentRequest(const char* apBody, const Session* apSession,
        const char* apEndpoint, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList_FUN_14262e470(6, apSession, FUN_14263cec0(apSession, apEndpoint, bnet_GetCurrentPlatform()).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddUserToken(this, apBody, true);
        bnet_BaseHttpRequest_AddLanguage(this);
    }
}
}   // namespace f4m_14263ca10

// @f4 0x14263cbe0
// ?ApplyResponse@UgcListFeaturedContentRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14263cbf0 {
struct BNetResponseData_14263cbf0;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    void* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14263cbf0;


struct BNetPayload_14263cbf0 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x12bce0];
};

struct BNetScopedData_14263cbf0 {
    BNetPayload_14263cbf0* ptr;
    void (*deleter)(void*);

    BNetScopedData_14263cbf0(BNetPayload_14263cbf0* p);
    ~BNetScopedData_14263cbf0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14263cbf0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14263cbf0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14263cbf0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14263cbf0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14263cbf0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_14263cbf0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14263cbf0(BNetHttpResponse_14263cbf0* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_14263cbf0* self, BNetHttpResponse_14263cbf0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_14263cbf0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_14263cbf0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_14263cbf0* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_14263cbf0* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertContentArray(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf_14263cbf0* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_14263cbf0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_14263cbf0**)&other);
}


inline BNetScopedData_14263cbf0::BNetScopedData_14263cbf0(BNetPayload_14263cbf0* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetPayload_14263cbf0* AllocPayload_14263cbf0() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_14263cbf0));
    if (mem) {
        BNetPayload_14263cbf0* p = static_cast<BNetPayload_14263cbf0*>(mem);
        p->f0 = 0;
        p->f8 = 0;
        p->f10 = 0;
        p->f18 = 0;
        return p;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14263cbf0::HandleResponse_14263cbf0(BNetHttpResponse_14263cbf0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_14263cbf0 holder(AllocPayload_14263cbf0());
    uint64_t parseErr = 0;
    BNetErrorBuf_14263cbf0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_14263cbf0* payload = holder.ptr;
    bnet_UgcConverter_ConvertContentArray(node, true, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_14263cbf0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14263cbf0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_14263cbf0
