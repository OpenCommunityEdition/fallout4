#include "f4_common.h"
#include <new>
#include <vector>

// @f4 0x1426859f0
// ??$?0W4Id@Price@VCCS@bnet@@@ToValue@_detail@_impl@bnet@@QEAA@W4Id@Price@VCCS@3@PEAX@Z
namespace f4m_142685a00 {
extern void (*DAT_1465a34c0)(void*);

struct Obj_142674d90
{
    Obj_142674d90(int value);

    ~Obj_142674d90()
    {
        if (allocated)
            DAT_1465a34c0(allocated);
    }

    const char* GetText() const
    {
        if (allocationEnd != allocated)
            return allocated;
        return inlineBuffer;
    }

    char* allocated;
    char* writeHead;
    char* allocationEnd;
    size_t length;
    char inlineBuffer[0x710];
};

// The growing half of the text, emptied as it is made.
struct TextBytes
{
    TextBytes() : length(0), failed(false) { bytes.clear(); }

    std::vector<char> bytes;
    size_t length;
    bool failed;
};

class DynamicTextBuffer_142685a00 : private TextBytes
{
public:
    DynamicTextBuffer_142685a00(int value);
    void detail_FixedString_Append(const char* text, size_t length);

private:
    void Clear()
    {
        length = 0;
        failed = false;
        bytes.clear();
    }

    void Assign(const Obj_142674d90& text)
    {
        Clear();
        const size_t textLength = text.length;
        const char* contents = text.GetText();
        detail_FixedString_Append(contents, textLength);
    }
};

// src: reasoned from the formatted-number buffer twin at 0x1426068e0
DynamicTextBuffer_142685a00::DynamicTextBuffer_142685a00(int value)
{
    Assign(Obj_142674d90(value));
}
}   // namespace f4m_142685a00

// @f4 0x142685ab0
// ??$AddKeyValue@W4Id@Price@VCCS@bnet@@@JsonBuilder@_impl@bnet@@QEAAXPEBDW4Id@Price@VCCS@2@@Z
namespace f4m_142685ac0 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void impl_JsonBuilder_AddSeparator(void* self);
void impl_JsonBuilder_AddKey(void* self, void* a);
void detail_FixedString_Append_2(void* self, const char* s);

struct Text_142685a00;
Text_142685a00 detail_ToValue_ctor(int v, int b);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_142685a00
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_142685a00()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void impl_JsonBuilder_AddKeyValue(void* self, void* a, int v)
{
    impl_JsonBuilder_AddSeparator(self);
    impl_JsonBuilder_AddKey(self, a);
    detail_FixedString_Append_2(self, detail_ToValue_ctor(v, 0).c_str());
}
}   // namespace f4m_142685ac0

// @f4 0x142686430
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_142686440 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append_3(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142686440 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142686440() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142686440 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142686440() : ptr(0), len(0) {}
    ~NetStringBase_142686440() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142686440 : NetStringBase_142686440 {
    wchar_t buf[48];

    NetString48_142686440(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append_3(this, s, l);
    }
    ~NetString48_142686440() {}
};

NetString2000_142686440 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142686440& name, const NetString2000_142686440& val);

struct HttpRequest_142686440 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142686440::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142686440(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142686440

// @f4 0x142686510
// ?ApplyResponse@PurchaseRequest@Wallet@VCCS@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@4@$$QEAVHttpResponse@4@@Z
namespace f4m_142686520 {
struct BNetResponseData_142686520;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142686520;


struct BNetPayload_142686520 {
    uint64_t f0;
    uint64_t f8;
    volatile uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint8_t b30;
    uint8_t rest[0x58 - 0x31];
};

struct BNetScopedData_142686520 {
    BNetPayload_142686520* ptr;
    void (*deleter)(void*);

    BNetScopedData_142686520(BNetPayload_142686520* p);
    ~BNetScopedData_142686520() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142686520 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142686520 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142686520 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142686520 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142686520 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142686520* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142686520(BNetHttpResponse_142686520* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_142686520* self, BNetHttpResponse_142686520* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_142686520* resp);
uint64_t bnet_StatusCodeToVCCSError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_142686520* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_142686520* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_142686520* self, void* ptr) throw(...);
void Wallet_Converter_ConvertPurchaseResult(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_142686520* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142686520** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_142686520**)&other);
}


inline BNetScopedData_142686520::BNetScopedData_142686520(BNetPayload_142686520* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static inline BNetPayload_142686520* AllocPayload_142686520() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_142686520));
    if (mem) {
        BNetPayload_142686520* p = static_cast<BNetPayload_142686520*>(mem);
        uint64_t* q = (uint64_t*)p;
        for (int i = 0; i < 6; ++i) {
            q[i] = 0;
        }
        p->b30 = 0;
        p->f18 = p->f10;
        return p;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142686520::HandleResponse_142686520(BNetHttpResponse_142686520* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToVCCSError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetPayload_142686520* raw = AllocPayload_142686520();
    uint64_t parseErr;
    BNetScopedData_142686520 holder(raw);
    BNetErrorBuf_142686520 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142686520* payload = holder.ptr;
    Wallet_Converter_ConvertPurchaseResult(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142686520* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142686520* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142686520

// @f4 0x142686890
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VPurchaseResult@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_1426868a0 {
struct FixedStr_1426868a0;
extern "C" void detail_FixedString_Append_4(FixedStr_1426868a0* dst, const char* src, size_t len);

struct FixedStr_1426868a0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426868a0& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_4(this, o.buf, o.len);
    }
};

struct RawBody_1426868a0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426868a0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426868a0 msg;
    FixedStr_1426868a0 detail;
};

struct ResultObj_1426868a0 {
    uint8_t pad[0x30];
    ErrorBlock_1426868a0 err;
};

struct HttpResp_1426868a0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426868a0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426868a0* result;

    void OnHttpError(HttpResp_1426868a0* resp);
};

extern "C" RawBody_1426868a0* bnet_HttpResponse_GetErrorMessage(HttpResp_1426868a0* resp, RawBody_1426868a0* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_1426868a0* body, FixedStr_1426868a0* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_1426868a0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426868a0::OnHttpError(HttpResp_1426868a0* resp) {
    RawBody_1426868a0 rawBody;
    RawBody_1426868a0* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_1426868a0 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_1426868a0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426868a0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426868a0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_4(dm, err.msg.buf, mlen);

    FixedStr_1426868a0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_4(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_1426868a0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426868a0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426868a0
