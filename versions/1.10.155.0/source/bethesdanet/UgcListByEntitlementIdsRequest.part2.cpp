#include "f4_common.h"
#include <vector>

// @f4 0x14263d130
// ??0UgcListByEntitlementIdsRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBV?$ArrayView@W4EntitlementId@Fulfillment@VCCS@bnet@@@1@AEBVUgcBrowseInfo@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@
namespace f4m_14263d140 {
// src: RTTI (??_7UgcListByEntitlementIdsRequest@bnet@@6B@; bases HttpRequest<Callback<UniquePtr<FixedVector<UgcContent,25>>,
// HttpResponseInfo>> and BaseHttpRequest). Builds the "list by entitlement ids" query URL into a temporary, hands it to the
// HttpRequest base (request kind 6), then fills the request.

namespace bnet
{
    class Session;
    class UgcContentListCallback;
    // A view of the entitlement ids (passed by value).
    struct EntitlementIdList
    {
        const uint64_t* pIds;
        uint64_t        uiCount;
    };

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

    QueryString FUN_14263d9f0(EntitlementIdList akIds, const char* apEndpoint);

    class BaseHttpRequest;
    class HttpRequestUgcContentList_FUN_14262e470;
    void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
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

    class UgcListByEntitlementIdsRequest : public HttpRequestUgcContentList_FUN_14262e470
    {
    public:
        UgcListByEntitlementIdsRequest(const Session* apSession, EntitlementIdList akIds, const char* apEndpoint,
            const UgcContentListCallback& akCallback);
        virtual ~UgcListByEntitlementIdsRequest();
    };

    UgcListByEntitlementIdsRequest::UgcListByEntitlementIdsRequest(const Session* apSession, EntitlementIdList akIds,
        const char* apEndpoint, const UgcContentListCallback& akCallback) :
        HttpRequestUgcContentList_FUN_14262e470(6, apSession, FUN_14263d9f0(akIds, apEndpoint).c_str(), 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddLanguage(this);
    }
}
}   // namespace f4m_14263d140

// @f4 0x14263d220
// ??0UgcListByEntitlementIdsRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@AEBV?$ArrayView@W4EntitlementId@Fulfillment@VCCS@bnet@@@1@AEBVUgcBrowseInfo@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcCo
namespace f4m_14263d230 {
extern void* DAT_143056bd8[];
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

struct IdList {
    const void* data;
    unsigned long long count;
};

struct PathBuffer {
    char* begin;
    char* end;
    char* capacity;
    char pad[8];
    char inlineData[0xfb0];
    const char* c_str() const { return capacity == begin ? inlineData : begin; }
    ~PathBuffer()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

PathBuffer FUN_14263d9f0(IdList ids, const void* entitlements);

namespace bnet_HttpRequest_ctor {

struct Request {
    Request(int method, const void* host, const char* path, int flags, const void* extra, bool b);
    ~Request();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* auth, bool b);
    void bnet_BaseHttpRequest_AddLanguage();
};

}

struct UgcListByEntitlementIdsRequest : bnet_HttpRequest_ctor::Request {
    UgcListByEntitlementIdsRequest(const void* auth, const void* host, IdList ids, const void* entitlements, const void* extra);
};

// src: RTTI
UgcListByEntitlementIdsRequest::UgcListByEntitlementIdsRequest(const void* auth, const void* host, IdList ids, const void* entitlements, const void* extra)
    : Request(6, host, FUN_14263d9f0(ids, entitlements).c_str(), 0, extra, false)
{
    *reinterpret_cast<void***>(this) = DAT_143056bd8;
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(auth, true);
    bnet_BaseHttpRequest_AddLanguage();
}

}
}   // namespace f4m_14263d230

// @f4 0x14263d7b0
// ?ApplyResponse@UgcListByEntitlementIdsRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14263d7c0 {
struct BNetResponseData_14263d7c0;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14263d7c0;


struct BNetPayload_14263d7c0 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x12bce0];
};

struct BNetScopedData_14263d7c0 {
    BNetPayload_14263d7c0* ptr;
    void (*deleter)(void*);

    BNetScopedData_14263d7c0(BNetPayload_14263d7c0* p);
    ~BNetScopedData_14263d7c0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14263d7c0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14263d7c0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14263d7c0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14263d7c0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14263d7c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_14263d7c0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14263d7c0(BNetHttpResponse_14263d7c0* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_14263d7c0* self, BNetHttpResponse_14263d7c0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_14263d7c0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_14263d7c0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_14263d7c0* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_14263d7c0* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertContentArray(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf_14263d7c0* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_14263d7c0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_14263d7c0**)&other);
}


inline BNetScopedData_14263d7c0::BNetScopedData_14263d7c0(BNetPayload_14263d7c0* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetPayload_14263d7c0* AllocPayload_14263d7c0() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_14263d7c0));
    if (mem) {
        BNetPayload_14263d7c0* p = static_cast<BNetPayload_14263d7c0*>(mem);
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
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14263d7c0::HandleResponse_14263d7c0(BNetHttpResponse_14263d7c0* resp) {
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

    BNetScopedData_14263d7c0 holder(AllocPayload_14263d7c0());
    uint64_t parseErr = 0;
    BNetErrorBuf_14263d7c0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_14263d7c0* payload = holder.ptr;
    bnet_UgcConverter_ConvertContentArray(node, true, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_14263d7c0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14263d7c0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_14263d7c0

// @f4 0x14263d9f0
// ?BuildUrl@?A0x7384d225@bnet@@YA?AVUrl@2@V?$ArrayView@W4EntitlementId@Fulfillment@VCCS@bnet@@@2@AEBVUgcBrowseInfo@2@@Z
namespace f4m_14263da00 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const bnet_Url_dtor& other);
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
namespace _detail
{
class UgcFilterInfo
{
public:
    uint8_t unk0000[0x1258];
};

class UgcAuthorFilterInfo
{
public:
    uint8_t unk00[0x60];
};

class UgcPageFilterInfo
{
public:
    int sort;
    int order;
    int page;
    int numberResults;
};
}

class UgcBrowseInfo : public _detail::UgcFilterInfo, public _detail::UgcAuthorFilterInfo, public _detail::UgcPageFilterInfo
{
};
}

// Text joined from the ids; it frees its heap block.
struct IdListText
{
    void* first;
    uint8_t unk08[0x228];
    ~IdListText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
};

// bnet::ArrayView<bnet::VCCS::Fulfillment::EntitlementId>
struct EntitlementIdView
{
    const void* first;
    const void* last;
    EntitlementIdView(const EntitlementIdView& other) : first(other.first), last(other.last) {}
    // The ids as one text.
    IdListText FUN_14263d420() const;
};

// bnet::UgcUtil::GenerateBrowseUrl
Url bnet_UgcUtil_GenerateBrowseUrl(const char* basePath, const bnet::_detail::UgcPageFilterInfo* pageFilter,
                  const bnet::_detail::UgcFilterInfo* filter, const bnet::_detail::UgcAuthorFilterInfo* authorFilter);
void bnet_Url_AppendQuery(Url* url, const char* key, const IdListText& value);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WorkshopListFile
{
// src: PDB 1.10.155 0x14263da00
Url BuildUrl(EntitlementIdView entitlementIds, const UgcBrowseInfo& info)
{
    Url url = bnet_UgcUtil_GenerateBrowseUrl("/ugc-workshop/list", &info, &info, &info);
    EntitlementIdView ids(entitlementIds);
    IdListText text = ids.FUN_14263d420();
    bnet_Url_AppendQuery(&url, "entitlement_ids", text);
    return url;
}
}
}
}   // namespace f4m_14263da00
