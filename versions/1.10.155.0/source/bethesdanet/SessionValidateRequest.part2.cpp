#include "f4_common.h"


// @f4 0x14265faf0
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_14265fb00 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14265fb00 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14265fb00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14265fb00 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14265fb00() : ptr(0), len(0) {}
    ~NetStringBase_14265fb00() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14265fb00 : NetStringBase_14265fb00 {
    wchar_t buf[48];

    NetString48_14265fb00(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_14265fb00() {}
};

NetString2000_14265fb00 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_14265fb00& name, const NetString2000_14265fb00& val);

struct HttpRequest_14265fb00 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14265fb00::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_14265fb00(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_14265fb00

// @f4 0x14265fbd0
// ?ApplyResponse@SessionValidateRequest@bnet@@MEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14265fbe0 {
struct BNetResponseData_14265fbe0;


namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    BNetResponseData_14265fbe0* ptr;
    void* pad;
    UniquePtr(UniquePtr&& other) : ptr(other.ptr), pad(other.pad) { other.ptr = 0; other.pad = 0; }
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_14265fbe0;


struct BNetPayload_14265fbe0 {
    uint8_t data[0x2a0];
};

struct BNetScopedData_14265fbe0 {
    BNetPayload_14265fbe0* ptr;
    void (*deleter)(void*);

    BNetScopedData_14265fbe0(BNetPayload_14265fbe0* p);
    ~BNetScopedData_14265fbe0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_14265fbe0 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_14265fbe0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_14265fbe0 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_14265fbe0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_14265fbe0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    bnet::UniquePtr<bnet::BaseCallback> result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_14265fbe0(BNetHttpResponse_14265fbe0* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void __fastcall bnet_HttpRequest_SetResponseInfo(BNetHandler_14265fbe0* self, BNetHttpResponse_14265fbe0* resp);
uint32_t __fastcall bnet_HttpResponse_GetCode(BNetHttpResponse_14265fbe0* resp);
uint64_t __fastcall bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool __fastcall bnet_HttpResponse_HasError(BNetHttpResponse_14265fbe0* resp);
void* __fastcall bnet_HttpResponse_GetData(BNetHttpResponse_14265fbe0* resp);
int __fastcall bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
BNetPayload_14265fbe0* __fastcall bnet_SessionValidateResult_ctor(BNetPayload_14265fbe0* self);
__declspec(noalias) void __fastcall impl_UniquePtrFactory_Create(BNetScopedData_14265fbe0* self, void* ptr) throw(...);
void __fastcall bnet_SessionValidateConverter_CreateValidateSessionData(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_14265fbe0* errBuf);
}

inline BNetScopedData_14265fbe0::BNetScopedData_14265fbe0(BNetPayload_14265fbe0* p) {
    impl_UniquePtrFactory_Create(this, p);
}

static inline BNetPayload_14265fbe0* AllocPayload_14265fbe0() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_14265fbe0));
    if (mem) {
        return bnet_SessionValidateResult_ctor(static_cast<BNetPayload_14265fbe0*>(mem));
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_14265fbe0::HandleResponse_14265fbe0(BNetHttpResponse_14265fbe0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        if (!errCode) {
            return this->MakeError(0x1000000000000ULL);
        }
        return this->MakeError(errCode);
    }

    BNetScopedData_14265fbe0 holder(AllocPayload_14265fbe0());
    uint64_t parseErr;
    BNetErrorBuf_14265fbe0 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetPayload_14265fbe0* payload = holder.ptr;
    bnet_SessionValidateConverter_CreateValidateSessionData(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    BNetResponseData_14265fbe0* res = this->result.ptr;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_14265fbe0* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    this->result.ptr->statusCode = errCode;
    return static_cast<bnet::UniquePtr<bnet::BaseCallback>&&>(this->result);
}
}   // namespace f4m_14265fbe0

// @f4 0x14265ff40
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VSessionValidateResult@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_14265ff50 {
struct FixedStr_14265ff50;
extern "C" void detail_FixedString_Append_2(FixedStr_14265ff50* dst, const char* src, size_t len);

struct FixedStr_14265ff50 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14265ff50& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_14265ff50 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14265ff50 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14265ff50 msg;
    FixedStr_14265ff50 detail;
};

struct ResultObj_14265ff50 {
    uint8_t pad[0x30];
    ErrorBlock_14265ff50 err;
};

struct HttpResp_14265ff50 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14265ff50 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14265ff50* result;

    void OnHttpError(HttpResp_14265ff50* resp);
};

extern "C" RawBody_14265ff50* bnet_HttpResponse_GetErrorMessage(HttpResp_14265ff50* resp, RawBody_14265ff50* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_14265ff50* body, FixedStr_14265ff50* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_14265ff50* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14265ff50::OnHttpError(HttpResp_14265ff50* resp) {
    RawBody_14265ff50 rawBody;
    RawBody_14265ff50* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_14265ff50 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_14265ff50 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14265ff50* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14265ff50* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_14265ff50* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_14265ff50*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14265ff50*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14265ff50
