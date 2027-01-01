#include "f4_common.h"


// @f4 0x14262e7d0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEA
namespace f4m_14262e7e0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14262e7e0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14262e7e0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14262e7e0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14262e7e0() : ptr(0), len(0) {}
    ~NetStringBase_14262e7e0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14262e7e0 : NetStringBase_14262e7e0 {
    wchar_t buf[48];

    NetString48_14262e7e0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_14262e7e0() {}
};

NetString2000_14262e7e0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_14262e7e0& name, const NetString2000_14262e7e0& val);

struct HttpRequest_14262e7e0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14262e7e0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_14262e7e0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_14262e7e0

// @f4 0x14262e8b0
// ?ApplyResponse@UgcListContentRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14262e8c0 {
struct BNetResponseData_14262e8c0;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14262e8c0;


struct BNetPayload_14262e8c0 {
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x12bce0];
};

struct BNetScopedData_14262e8c0 {
    BNetPayload_14262e8c0* ptr;
    void (*deleter)(void*);

    BNetScopedData_14262e8c0(BNetPayload_14262e8c0* p);
    ~BNetScopedData_14262e8c0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14262e8c0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14262e8c0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14262e8c0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14262e8c0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14262e8c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_14262e8c0* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14262e8c0(BNetHttpResponse_14262e8c0* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_14262e8c0* self, BNetHttpResponse_14262e8c0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_14262e8c0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_14262e8c0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_14262e8c0* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_14262e8c0* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertContentArray(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf_14262e8c0* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_14262e8c0** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_14262e8c0**)&other);
}


inline BNetScopedData_14262e8c0::BNetScopedData_14262e8c0(BNetPayload_14262e8c0* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetPayload_14262e8c0* AllocPayload_14262e8c0() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_14262e8c0));
    if (mem) {
        BNetPayload_14262e8c0* p = static_cast<BNetPayload_14262e8c0*>(mem);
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
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14262e8c0::HandleResponse_14262e8c0(BNetHttpResponse_14262e8c0* resp) {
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

    BNetScopedData_14262e8c0 holder(AllocPayload_14262e8c0());
    uint64_t parseErr = 0;
    BNetErrorBuf_14262e8c0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_14262e8c0* payload = holder.ptr;
    bnet_UgcConverter_ConvertContentArray(node, true, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_14262e8c0* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14262e8c0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_14262e8c0

// @f4 0x14262ebc0
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@V?$FixedVector@VUgcContent@bnet@@$0BJ@$00V?$StdAllocator@VUgcContent@bnet@@@_impl@2@@_impl@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXA
namespace f4m_14262ebd0 {
struct FixedStr_14262ebd0;
extern "C" void detail_FixedString_Append_2(FixedStr_14262ebd0* dst, const char* src, size_t len);

struct FixedStr_14262ebd0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14262ebd0& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_14262ebd0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14262ebd0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14262ebd0 msg;
    FixedStr_14262ebd0 detail;
};

struct ResultObj_14262ebd0 {
    uint8_t pad[0x30];
    ErrorBlock_14262ebd0 err;
};

struct HttpResp_14262ebd0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14262ebd0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14262ebd0* result;

    void OnHttpError(HttpResp_14262ebd0* resp);
};

extern "C" RawBody_14262ebd0* bnet_HttpResponse_GetErrorMessage(HttpResp_14262ebd0* resp, RawBody_14262ebd0* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_14262ebd0* body, FixedStr_14262ebd0* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_14262ebd0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14262ebd0::OnHttpError(HttpResp_14262ebd0* resp) {
    RawBody_14262ebd0 rawBody;
    RawBody_14262ebd0* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_14262ebd0 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_14262ebd0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14262ebd0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14262ebd0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_14262ebd0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_14262ebd0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14262ebd0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14262ebd0
