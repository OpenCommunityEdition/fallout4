#include "f4_common.h"
#include <new>
#include <vector>

// @f4 0x142684ee0
// ??0BalanceRequest@Wallet@VCCS@bnet@@QEAA@AEBVUser@3@AEBVGlobalInfo@3@W4Platform@3@PEBDAEBV?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_142684ef0 {
extern "C" {
extern void (*DAT_1465a34c0)(void*);
}

struct VccsUrlString {
    char* ptr;
    char* end;
    char* cap;
    uint64_t pad;
    char inlineBuf[0xFB0];

    ~VccsUrlString() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            end = 0;
            cap = 0;
        }
    }

    const char* c_str() const {
        return (cap == ptr) ? inlineBuf : ptr;
    }
};

VccsUrlString FUN_142685620(const void* a1);

struct _FUN_142684db0 {
    _FUN_142684db0(int method, const void* a2, const char* url, int a4, const void* a5, bool a6);
    virtual ~_FUN_142684db0();
};

class BaseHttpRequest {
public:
    void AddVCCSPlatform();
};

void bnet_BaseHttpRequest_AddBNETKey(void* self);
void bnet_BaseHttpRequest_AddUserToken(void* self, const void* a1);
void bnet_BaseHttpRequest_AddFingerprint(void* self);

namespace bnet {
namespace VCCS {
namespace Wallet {

// src: RTTI 0x142684ef0
class BalanceRequest : public _FUN_142684db0 {
public:
    virtual ~BalanceRequest();
    BalanceRequest(const void* a1, const void* a2, const void* a3, const void* a4, const void* a5);
};

BalanceRequest::BalanceRequest(const void* a1, const void* a2, const void* a3, const void* a4, const void* a5)
    : _FUN_142684db0(10, a2, FUN_142685620(a4).c_str(), 0, a5, false)
{
    (void)a3;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddUserToken(this, a1);
    reinterpret_cast<BaseHttpRequest*>(this)->AddVCCSPlatform();
    bnet_BaseHttpRequest_AddFingerprint(this);
}

}
}
}
}   // namespace f4m_142684ef0

// @f4 0x142684fe0
// ??0BalanceRequest@Wallet@VCCS@bnet@@QEAA@AEBVUser@3@AEBVGlobalInfo@3@W4Platform@3@W4Id@Currency@23@AEBV?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@3@@Z
namespace f4m_142684ff0 {
extern void (*DAT_1465a34c0)(void* memory);

// src: BuildWalletBalancePath return type and the layout of its path storage.
class DynFixedString_142684670
{
public:
    ~DynFixedString_142684670()
    {
        if (heapBegin)
        {
            DAT_1465a34c0(heapBegin);
            heapBegin = 0;
            heapEnd = 0;
            heapCapacityEnd = 0;
        }
    }

    const char* c_str() const
    {
        return heapCapacityEnd == heapBegin ? inlineText : heapBegin;
    }

private:
    char* heapBegin;
    char* heapEnd;
    char* heapCapacityEnd;
    __declspec(align(16)) char inlineText[4016];
};

// src: Wallet balance path builder symbol.
DynFixedString_142684670 BuildWalletBalancePath(int walletId);

// src: HTTP request constructor symbol.
struct CbBase_142625850;

// src: Base HTTP request platform header symbol.
class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
    void AddVCCSPlatform();
};

namespace bnet
{
class HttpResponseInfo;

template <class T>
class UniquePtr;

template <class Result, class Response>
class Callback;

// src: HTTP request constructor symbol.
template <class ResponseCallback>
class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* path,
                unsigned int flags, const CbBase_142625850& callback, bool useCache);
    virtual ~HttpRequest();
};

namespace CCS
{
namespace Wallet
{
class Balance;
}
}

namespace VCCS
{
namespace Wallet
{
typedef HttpRequest<Callback<UniquePtr<CCS::Wallet::Balance>, HttpResponseInfo> > BalanceHttpRequest;

// src: RTTI and the wallet balance constructor overload.
class BalanceRequest : public BalanceHttpRequest
{
public:
    BalanceRequest(const void* requestOptions, const void* context, const void*,
                   int walletId, const CbBase_142625850& callback);
    virtual ~BalanceRequest();
};
}
}
}

void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* request);
void bnet_BaseHttpRequest_AddUserToken(BaseHttpRequest* request, const void* requestOptions);
void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* request);

// src: RTTI and the wallet balance constructor overload.
bnet::VCCS::Wallet::BalanceRequest::BalanceRequest(const void* requestOptions, const void* context,
                                                   const void*, int walletId,
                                                   const CbBase_142625850& callback)
    : BalanceHttpRequest(10, context, BuildWalletBalancePath(walletId).c_str(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddUserToken(this, requestOptions);
    AddVCCSPlatform();
    bnet_BaseHttpRequest_AddFingerprint(this);
}
}   // namespace f4m_142684ff0

// @f4 0x142685340
// ?AddUserAgentHeader@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVGlobalInfo@2@@Z
namespace f4m_142685350 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long impl_StringUtil_CodePointLength(const wchar_t* s);
}
void detail_FixedString_Append(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142685350 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142685350() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142685350 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142685350() : ptr(0), len(0) {}
    ~NetStringBase_142685350() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142685350 : NetStringBase_142685350 {
    wchar_t buf[48];

    NetString48_142685350(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = impl_StringUtil_CodePointLength(s);
        detail_FixedString_Append(this, s, l);
    }
    ~NetString48_142685350() {}
};

NetString2000_142685350 bnet_MakeUserAgentValue(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48_142685350& name, const NetString2000_142685350& val);

struct HttpRequest_142685350 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142685350::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48_142685350(DAT_143050698), bnet_MakeUserAgentValue(globalInfo));
}
}   // namespace f4m_142685350

// @f4 0x142685420
// ?ApplyResponse@BalanceRequest@Wallet@VCCS@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@4@$$QEAVHttpResponse@4@@Z
namespace f4m_142685430 {
struct BNetResponseData_142685430;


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

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr_142685430;


struct BNetPayload_142685430 {
    uint64_t f0;
    volatile uint64_t f8;
    volatile uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint8_t f28;
    uint8_t pad29[0x4f];
    uint32_t f78;
    uint32_t f7c;

    BNetPayload_142685430() {
        f8 = 0;
        f10 = 0;
        f18 = 0;
        f20 = 0;
        f28 = 0;
        f10 = f8;
        f78 = 0;
    }
};

struct BNetScopedData_142685430 {
    BNetPayload_142685430* ptr;
    void (*deleter)(void*);

    BNetScopedData_142685430(BNetPayload_142685430* p);
    ~BNetScopedData_142685430() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf_142685430 {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData_142685430 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData_142685430 data;
    uint64_t statusCode;
};

struct BNetHttpResponse_142685430 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_142685430 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_142685430* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse_142685430(BNetHttpResponse_142685430* resp);
};

extern "C" {
extern void* (*impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo(BNetHandler_142685430* self, BNetHttpResponse_142685430* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse_142685430* resp);
uint64_t bnet_StatusCodeToVCCSError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse_142685430* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse_142685430* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void impl_UniquePtrFactory_Create(BNetScopedData_142685430* self, void* ptr) throw(...);
void Wallet_Converter_ConvertBalance(void* node, void* dst, uint64_t* errCode, BNetErrorBuf_142685430* errBuf);
void impl_UniquePtrFactory_StaticCast(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData_142685430** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_142685430**)&other);
}


inline BNetScopedData_142685430::BNetScopedData_142685430(BNetPayload_142685430* p) {
    impl_UniquePtrFactory_Create(this, p);
}



static __forceinline BNetPayload_142685430* AllocPayload_142685430() {
    void* mem = impl_Memory_s_allocator(sizeof(BNetPayload_142685430));
    if (mem) {
        return new (mem) BNetPayload_142685430();
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler_142685430::HandleResponse_142685430(BNetHttpResponse_142685430* resp) {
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

    BNetScopedData_142685430 holder(AllocPayload_142685430());
    uint64_t parseErr;
    BNetErrorBuf_142685430 errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload_142685430* payload = holder.ptr;
    Wallet_Converter_ConvertBalance(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData_142685430* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload_142685430* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace f4m_142685430

// @f4 0x142685680
// ?BuildUrl@?A0x2a33fa64@Wallet@VCCS@bnet@@YA?AVUrl@4@W4Id@Currency@34@@Z
namespace f4m_142685690 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);
extern const char DAT_142c4c18c[];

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

extern void (*DAT_1465a34c0)(void*);

// A number formatted as text.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[32];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* Data() const { return limit == first ? local : first; }
    NumberText& detail_FixedString_format(const char* format, ...);
};

namespace bnet
{
namespace VCCS
{
namespace Currency
{
enum Id : int;
}
}
}

namespace bnet
{
namespace VCCS
{
namespace Wallet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WalletBalanceFile
{
// src: PDB 1.10.155 0x142685690
Url BuildUrl(Currency::Id currencyId)
{
    Url url("/wallet/balance");
    bnet_Url_AppendQuery(&url, "currency_id", NumberText().detail_FixedString_format(DAT_142c4c18c, currencyId).Data());
    return url;
}
}
}
}
}
}   // namespace f4m_142685690

// @f4 0x142685870
// ?SetResponseInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@VBalance@Wallet@VCCS@bnet@@@bnet@@VHttpResponseInfo@2@@bnet@@@bnet@@IEAAXAEBVHttpResponse@2@@Z
namespace f4m_142685880 {
struct FixedStr_142685880;
extern "C" void detail_FixedString_Append_2(FixedStr_142685880* dst, const char* src, size_t len);

struct FixedStr_142685880 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142685880& o) {
        len = 0;
        buf[0] = 0;
        detail_FixedString_Append_2(this, o.buf, o.len);
    }
};

struct RawBody_142685880 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142685880 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142685880 msg;
    FixedStr_142685880 detail;
};

struct ResultObj_142685880 {
    uint8_t pad[0x30];
    ErrorBlock_142685880 err;
};

struct HttpResp_142685880 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142685880 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142685880* result;

    void OnHttpError(HttpResp_142685880* resp);
};

extern "C" RawBody_142685880* bnet_HttpResponse_GetErrorMessage(HttpResp_142685880* resp, RawBody_142685880* out);
extern "C" void bnet_JsonSubString_CopyTo(RawBody_142685880* body, FixedStr_142685880* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp_142685880* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142685880::OnHttpError(HttpResp_142685880* resp) {
    RawBody_142685880 rawBody;
    RawBody_142685880* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr_142685880 bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo(bodyPtr, &bodyStr);

    ErrorBlock_142685880 err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142685880* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142685880* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    detail_FixedString_Append_2(dm, err.msg.buf, mlen);

    FixedStr_142685880* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    detail_FixedString_Append_2(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler_142685880*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142685880*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142685880
