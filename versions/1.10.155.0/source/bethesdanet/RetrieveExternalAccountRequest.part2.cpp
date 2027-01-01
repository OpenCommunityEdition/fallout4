#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <vector>
#include <stddef.h>

// @f4 0x1426c6ed0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_1426c6ee0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426c6ee0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426c6ee0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426c6ee0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426c6ee0() : ptr(0), len(0) {}
    ~NetStringBase_1426c6ee0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426c6ee0 : NetStringBase_1426c6ee0 {
    wchar_t buf[48];

    NetString48_1426c6ee0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_1426c6ee0() {}
};

NetString2000_1426c6ee0 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_1426c6ee0& name, const NetString2000_1426c6ee0& val);

struct HttpRequest_1426c6ee0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426c6ee0::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_1426c6ee0(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_1426c6ee0

// @f4 0x1426c6fb0
// ?ApplyResponse@RetrieveExternalAccountRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426c6fc0 {
struct BNetResponseData_1426c6fc0;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    BNetResponseData_1426c6fc0* ptr;
    void* pad;
    UniquePtr(UniquePtr&& other) : ptr(other.ptr), pad(other.pad) { other.ptr = 0; other.pad = 0; }
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_1426c6fc0;


struct BNetPayload_1426c6fc0 {
    uint8_t data[0x108];
};

struct BNetScopedData_1426c6fc0 {
    BNetPayload_1426c6fc0* ptr;
    void (*deleter)(void*);

    BNetScopedData_1426c6fc0(BNetPayload_1426c6fc0* p);
    ~BNetScopedData_1426c6fc0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_1426c6fc0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_1426c6fc0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_1426c6fc0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_1426c6fc0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426c6fc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    bnet::UniquePtr<bnet::BaseCallback> result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_1426c6fc0(BNetHttpResponse_1426c6fc0* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_1426c6fc0* self, BNetHttpResponse_1426c6fc0* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_1426c6fc0* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_1426c6fc0* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_1426c6fc0* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
BNetPayload_1426c6fc0* bnet_ExternalAccountInfo_ctor(BNetPayload_1426c6fc0* self);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_1426c6fc0* self, void* ptr) throw(...);
void bnet_UserConverter_CreateExternalAccountInfo(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_1426c6fc0* errBuf);

}

inline BNetScopedData_1426c6fc0::BNetScopedData_1426c6fc0(BNetPayload_1426c6fc0* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetPayload_1426c6fc0* AllocPayload_1426c6fc0() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_1426c6fc0));
    if (mem) {
        return bnet_ExternalAccountInfo_ctor(static_cast<BNetPayload_1426c6fc0*>(mem));
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_1426c6fc0::HandleResponse_1426c6fc0(BNetHttpResponse_1426c6fc0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "account", &node) != 0) {
        this->LogError("\"account\" not found in JSON");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData_1426c6fc0 holder(AllocPayload_1426c6fc0());
    uint64_t parseErr;
    BNetErrorBuf_1426c6fc0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_1426c6fc0* payload = holder.ptr;
    bnet_UserConverter_CreateExternalAccountInfo(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    BNetResponseData_1426c6fc0* res = this->result.ptr;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_1426c6fc0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    this->result.ptr->statusCode = errCode;
    return static_cast<bnet::UniquePtr<bnet::BaseCallback>&&>(this->result);
}
}   // namespace f4m_1426c6fc0

// @f4 0x1426c7370
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VExternalAccountInfo@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_1426c7380 {
struct FixedStr_1426c7380;
extern "C" void detail_FixedString_Append_2(FixedStr_1426c7380* dst, const char* src, size_t len);

struct FixedStr_1426c7380 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426c7380& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_1426c7380 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426c7380 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426c7380 msg;
    FixedStr_1426c7380 detail;
};

struct ResultObj_1426c7380 {
    uint8_t pad[0x30];
    ErrorBlock_1426c7380 err;
};

struct HttpResp_1426c7380 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426c7380 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426c7380* result;

    void OnHttpError(HttpResp_1426c7380* resp);
};

extern "C" RawBody_1426c7380* bnet_HttpResponse_GetErrorMessage(HttpResp_1426c7380* resp, RawBody_1426c7380* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_1426c7380* body, FixedStr_1426c7380* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_1426c7380* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426c7380::OnHttpError(HttpResp_1426c7380* resp) {
    RawBody_1426c7380 rawBody;
    RawBody_1426c7380* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_1426c7380 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_1426c7380 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426c7380* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426c7380* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_1426c7380* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_1426c7380*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426c7380*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426c7380
