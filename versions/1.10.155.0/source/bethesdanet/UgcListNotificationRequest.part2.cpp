#include "f4_common.h"
#include <algorithm>
#include <vector>

// @f4 0x1426386a0
// ??0UgcListNotificationRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@HAEBV?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@b
namespace f4m_1426386b0 {
struct CbBase_142638520;
extern void (*DAT_1465a34c0)(void*);
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, unsigned N, bool Expand, bool Terminate, class Allocator>
class FixedString {
public:
    char* first;
    char* last;
    char* end;
    size_t length;
    C local[N];
    const char* Data() const { return end == first ? local : first; }
    ~FixedString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
}
typedef _detail::FixedString<char, 1024, true, true, StdAllocator<char> > UgcPath;
} }
namespace bnet { _impl::UgcPath GetUgcNotificationPath(int); }

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcNotification;
typedef _impl::FixedVector<UgcNotification, 20, true, _impl::StdAllocator<UgcNotification> > Notifications;
typedef UniquePtr<Notifications> NotificationsCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<NotificationsCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142638520&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* options, bool enabled);
};
typedef HttpRequest<Callback<NotificationsCallbackValue,HttpResponseInfo> > NotificationsRequestBase;
class UgcListNotificationRequest : public NotificationsRequestBase {
public:
    UgcListNotificationRequest(const void* options, const void* service, int kind, const CbBase_142638520& callback);
};

// src: bnet::UgcListNotificationRequest RTTI and the bound HTTP base constructor.
UgcListNotificationRequest::UgcListNotificationRequest(const void* options, const void* service, int kind, const CbBase_142638520& callback)
    : NotificationsRequestBase(6, service, GetUgcNotificationPath(kind).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(options, true);
}
}
}   // namespace f4m_1426386b0

// @f4 0x142638d70
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@
namespace f4m_142638d80 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142638d80 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142638d80() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142638d80 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142638d80() : ptr(0), len(0) {}
    ~NetStringBase_142638d80() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142638d80 : NetStringBase_142638d80 {
    wchar_t buf[48];

    NetString48_142638d80(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142638d80() {}
};

NetString2000_142638d80 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142638d80& name, const NetString2000_142638d80& val);

struct HttpRequest_142638d80 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142638d80::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142638d80(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142638d80

// @f4 0x142638e50
// ?ApplyResponse@UgcListNotificationRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142638e60 {
struct BNetResponseData_142638e60;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142638e60;


struct BNetPayload_142638e60 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x2800];
};

struct BNetScopedData_142638e60 {
    BNetPayload_142638e60* ptr;
    void (*deleter)(void*);

    BNetScopedData_142638e60(BNetPayload_142638e60* p);
    ~BNetScopedData_142638e60() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142638e60 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142638e60 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142638e60 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142638e60 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142638e60 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142638e60* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142638e60(BNetHttpResponse_142638e60* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_142638e60* self, BNetHttpResponse_142638e60* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_142638e60* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_142638e60* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_142638e60* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_142638e60* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertNotificationArray(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_142638e60* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142638e60** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_142638e60**)&other);
}


inline BNetScopedData_142638e60::BNetScopedData_142638e60(BNetPayload_142638e60* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetPayload_142638e60* AllocPayload_142638e60() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_142638e60));
    if (mem) {
        BNetPayload_142638e60* p = static_cast<BNetPayload_142638e60*>(mem);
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
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142638e60::HandleResponse_142638e60(BNetHttpResponse_142638e60* resp) {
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

    BNetScopedData_142638e60 holder(AllocPayload_142638e60());
    uint64_t parseErr = 0;
    BNetErrorBuf_142638e60 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142638e60* payload = holder.ptr;
    bnet_UgcConverter_ConvertNotificationArray(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142638e60* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142638e60* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142638e60

// @f4 0x1426392f0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcNotification@bnet@@$0BE@$00V?$StdAllocator@VUgcNotification@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bn
namespace f4m_142639300 {
struct FixedStr_142639300;
extern "C" void detail_FixedString_Append_2(FixedStr_142639300* dst, const char* src, size_t len);

struct FixedStr_142639300 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142639300& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_142639300 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142639300 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142639300 msg;
    FixedStr_142639300 detail;
};

struct ResultObj_142639300 {
    uint8_t pad[0x30];
    ErrorBlock_142639300 err;
};

struct HttpResp_142639300 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142639300 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142639300* result;

    void OnHttpError(HttpResp_142639300* resp);
};

extern "C" RawBody_142639300* bnet_HttpResponse_GetErrorMessage(HttpResp_142639300* resp, RawBody_142639300* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_142639300* body, FixedStr_142639300* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_142639300* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142639300::OnHttpError(HttpResp_142639300* resp) {
    RawBody_142639300 rawBody;
    RawBody_142639300* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_142639300 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_142639300 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142639300* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142639300* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_142639300* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_142639300*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142639300*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142639300
