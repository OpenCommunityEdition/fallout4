#include "f4_common.h"
#include <new>

// @f4 0x142621c90
// ??0UgcBrowseRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDAEBVUgcBrowseInfo@1@2AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@1@@Z
namespace f4m_142621ca0 {
// bnet request classes; layouts and names from the 1.10.155 PDB. // src: PDB 1.10.155
struct UgcBrowseInfo;
struct GlobalInfo;
struct User;
struct Callback
{
    void* m_vptr;
};

extern const unsigned char DAT_143052b78[];
extern void (*DAT_1465a34c0)(void*);

// The dynamic character buffer of a bnet::_impl::FixedString: three pointers, freed through the allocator hook.
struct CharBuffer
{
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;

    __int64 capacity() const { return m_capacityEnd - m_begin; }

    ~CharBuffer()
    {
        if (m_begin)
        {
            DAT_1465a34c0(m_begin);
            m_begin = 0;
            m_end = 0;
            m_capacityEnd = 0;
        }
    }
};

// bnet::_impl::_detail::FixedString<char, 4000, 1, 0, bnet::_impl::StdAllocator<char> >
struct FixedString4000
{
    CharBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[4000];

    char* c_str()
    {
        return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin;
    }
};

struct Url
{
    FixedString4000 m_url;
    bool m_queryStarted;
    char m_querySeparator;

    char* c_str() { return m_url.c_str(); }
};

// The HttpRequest base constructor. // src: PDB 1.10.155
struct _FUN_142621a40
{
    void* m_vptr;
    _FUN_142621a40(int server, GlobalInfo& info, char* url, int method, Callback& callback, bool flag);
    ~_FUN_142621a40();
};

struct UgcBrowseRequest : _FUN_142621a40
{
    UgcBrowseRequest(User& user, GlobalInfo& info, char* a3, UgcBrowseInfo& browseInfo, char* a5, Callback& callback);
};

Url bnet_UgcUtil_GenerateBrowseUrlByAuthor(char* a1, UgcBrowseInfo& a2, char* a3);
void bnet_BaseHttpRequest_AddBNETKey(_FUN_142621a40* self);
void bnet_BaseHttpRequest_AddFingerprint(_FUN_142621a40* self);
void bnet_BaseHttpRequest_AddUserToken(_FUN_142621a40* self, User& user, bool flag);
void bnet_BaseHttpRequest_AddLanguage(_FUN_142621a40* self);

UgcBrowseRequest::UgcBrowseRequest(User& user, GlobalInfo& info, char* a3, UgcBrowseInfo& browseInfo, char* a5, Callback& callback)
    : _FUN_142621a40(6, info, bnet_UgcUtil_GenerateBrowseUrlByAuthor(a3, browseInfo, a5).c_str(), 0, callback, 0)
{
    *(void**)this = (void*)DAT_143052b78;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, user, true);
    bnet_BaseHttpRequest_AddLanguage(this);
}
}   // namespace f4m_142621ca0

// @f4 0x142621d90
// ??0UgcBrowseRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDPEBVUgcPageFilterInfo@_detail@1@PEBVUgcFilterInfo@51@PEBVUgcAuthorFilterInfo@51@AEBV?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bn
namespace f4m_142621da0 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

struct SmallString {
    char* heapBegin;
    char* heapCap;
    char* heapEnd;
    size_t length;
    char inlineBuf[4016];

    const char* c_str() const {
        return (heapEnd != heapBegin) ? heapBegin : inlineBuf;
    }

    ~SmallString() {
        if (heapBegin) {
            DAT_1465a34c0(heapBegin);
            heapBegin = 0;
            heapCap = 0;
            heapEnd = 0;
        }
    }
};

}  // namespace bnet

bnet::SmallString bnet_UgcUtil_GenerateBrowseUrl(void* endpoint, void* query, void* filter, void* paging);
void bnet_BaseHttpRequest_AddBNETKey(void* self);
void bnet_BaseHttpRequest_AddFingerprint(void* self);
void bnet_BaseHttpRequest_AddUserToken(void* self, void* bodyData, bool owned);
void bnet_BaseHttpRequest_AddLanguage(void* self);

namespace bnet_HttpRequest_ctor {
class HttpRequestBase {
public:
    HttpRequestBase(int requestType, void* clientContext, const char* url, uint32_t timeoutMs, void* responseCallback, bool useCache);
    virtual ~HttpRequestBase();
};
}  // namespace bnet_HttpRequest_ctor

namespace bnet {

// src: RTTI (??_7UgcBrowseRequest@bnet@@6B@)
class UgcBrowseRequest : public f4m_142621da0::bnet_HttpRequest_ctor::HttpRequestBase {
public:
    UgcBrowseRequest(
        void* bodyData,
        void* clientContext,
        void* endpoint,
        void* query,
        void* filter,
        void* paging,
        void* responseCallback);
};

UgcBrowseRequest::UgcBrowseRequest(
    void* bodyData,
    void* clientContext,
    void* endpoint,
    void* query,
    void* filter,
    void* paging,
    void* responseCallback)
    : f4m_142621da0::bnet_HttpRequest_ctor::HttpRequestBase(6, clientContext, bnet_UgcUtil_GenerateBrowseUrl(endpoint, query, filter, paging).c_str(), 0, responseCallback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, bodyData, true);
    bnet_BaseHttpRequest_AddLanguage(this);
}

}  // namespace bnet
}   // namespace f4m_142621da0

// @f4 0x1426230f0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VUgcPagedContentListResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_142623100 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142623100 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142623100() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142623100 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142623100() : ptr(0), len(0) {}
    ~NetStringBase_142623100() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142623100 : NetStringBase_142623100 {
    wchar_t buf[48];

    NetString48_142623100(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142623100() {}
};

NetString2000_142623100 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142623100& name, const NetString2000_142623100& val);

struct HttpRequest_142623100 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142623100::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142623100(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142623100

// @f4 0x1426231d0
// ?ApplyResponse@UgcBrowseRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426231e0 {
struct BNetResponseData_1426231e0;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_1426231e0;


struct BNetPayload_1426231e0 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x12bce0];
};

struct BNetScopedData_1426231e0 {
    BNetPayload_1426231e0* ptr;
    void (*deleter)(void*);

    BNetScopedData_1426231e0(BNetPayload_1426231e0* p);
    BNetScopedData_1426231e0(BNetScopedData_1426231e0& d) : ptr(d.ptr), deleter(d.deleter) {
        d.ptr = 0;
        d.deleter = 0;
    }
    ~BNetScopedData_1426231e0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetPagedBox_1426231e0 {
    BNetScopedData_1426231e0 data;
    uint64_t page;
    uint64_t pageResultsCount;
    uint64_t totalResultsCount;

    __forceinline BNetPagedBox_1426231e0(BNetScopedData_1426231e0& d, uint64_t p, uint64_t prc, uint64_t trc)
        : data(d), page(p), pageResultsCount(prc), totalResultsCount(trc) {}
};

struct BNetScopedBox_1426231e0 {
    BNetPagedBox_1426231e0* ptr;
    void (*deleter)(void*);

    __forceinline BNetScopedBox_1426231e0(BNetScopedBox_1426231e0*& out, BNetPagedBox_1426231e0* p);
    ~BNetScopedBox_1426231e0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_1426231e0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_1426231e0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_1426231e0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_1426231e0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426231e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426231e0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_1426231e0(BNetHttpResponse_1426231e0* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_1426231e0* self, BNetHttpResponse_1426231e0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_1426231e0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_1426231e0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_1426231e0* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
int bnet_ElementNode_GetSizeType(void* json, const char* key, uint64_t* outVal);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_1426231e0* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertContentArray(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf_1426231e0* errBuf);
__declspec(noalias) BNetScopedBox_1426231e0* impl_UniquePtrFactory_Create_2(BNetScopedBox_1426231e0* self, void* ptr) throw(...);
void bnet_Callback_SetData(BNetResponseData_1426231e0* res, BNetScopedBox_1426231e0* box) throw(...);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_1426231e0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_1426231e0**)&other);
}


inline BNetScopedData_1426231e0::BNetScopedData_1426231e0(BNetPayload_1426231e0* p) {
    impl_UniquePtrFactory_Create(this, p);
}

inline BNetScopedBox_1426231e0::BNetScopedBox_1426231e0(BNetScopedBox_1426231e0*& out, BNetPagedBox_1426231e0* p) {
    out = impl_UniquePtrFactory_Create_2(this, p);
}



static __forceinline BNetPayload_1426231e0* AllocPayload_1426231e0() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_1426231e0));
    if (mem) {
        BNetPayload_1426231e0* p = static_cast<BNetPayload_1426231e0*>(mem);
        p->f0 = 0;
        p->f8 = 0;
        p->f10 = 0;
        p->f18 = 0;
        return p;
    }
    return 0;
}

// Parses a paged BNet JSON response payload and stores the paged result wrapper.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_1426231e0::HandleResponse_1426231e0(BNetHttpResponse_1426231e0* resp) {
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

    BNetScopedData_1426231e0 holder(AllocPayload_1426231e0());
    uint64_t parseErr = 0;
    BNetErrorBuf_1426231e0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_1426231e0* payload = holder.ptr;
    bnet_UgcConverter_ConvertContentArray(node, true, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    uint64_t page;
    uint64_t pageResultsCount;
    if (bnet_ElementNode_GetSizeType(node, "page_results_count", &pageResultsCount) != 0) {
        this->LogError("\"page_result_count\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }
    if (bnet_ElementNode_GetSizeType(node, "page", &page) != 0) {
        this->LogError("\"page\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }
    uint64_t totalResultsCount = 0;
    if (bnet_ElementNode_GetSizeType(node, "total_results_count", &totalResultsCount) != 0) {
        this->LogError("\"total_results_count\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    this->result->statusCode = errCode;
    void* boxMem = impl_Memory_s_allocator(sizeof(BNetPagedBox_1426231e0));
    BNetPagedBox_1426231e0* box = boxMem
        ? new (boxMem) BNetPagedBox_1426231e0(holder, page, pageResultsCount, totalResultsCount)
        : 0;
    {
        BNetScopedBox_1426231e0* boxPtr;
        BNetScopedBox_1426231e0 boxHolder(boxPtr, box);
        bnet_Callback_SetData(this->result, boxPtr);
    }
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_1426231e0
