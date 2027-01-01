#include "f4_common.h"


// @f4 0x142656100
// ??0IsAccountLinkableRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@W4AuthScheme@1@W4Platform@1@AEBV?$Callback@_NVHttpResponseInfo@bnet@@@1@@Z
namespace f4m_142656110 {
struct CbBase_142625850;
struct RequestOptions;

extern const char* DAT_1438b9908;
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

enum Platform
{
};

class HttpResponseInfo;

template <class RESULT, class INFO>
class Callback;

// A request path built on the stack with an inline buffer; frees its heap block when it has one.
class Request
{
public:
    ~Request()
    {
        if (pBegin)
        {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pCapacity = 0;
            pEnd = 0;
        }
    }
    const char* c_str() const { return pEnd == pBegin ? InlineData : pBegin; }

    char* pBegin;            // 0x00
    char* pCapacity;         // 0x08
    char* pEnd;              // 0x10
    void* pAllocator;        // 0x18
    char InlineData[0xfb0];  // 0x20
};

Request MakePlatformRequest(const char* apPath, Platform aePlatform);

class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
};

template <class CALLBACK>
class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(unsigned int auiMethod, const void* apContext, const void* apPath, unsigned int auiFlags, const CbBase_142625850& arCallback, bool abFlag);
    virtual ~HttpRequest();

    unsigned char Data[0x48];
};

class IsAccountLinkableRequest : public HttpRequest<Callback<bool, HttpResponseInfo> >
{
public:
    IsAccountLinkableRequest(const void* apContext, const RequestOptions* apOptions, Platform aePlatform, const void* apUnused, const CbBase_142625850& arCallback);

    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const RequestOptions* apOptions);
    void bnet_BaseHttpRequest_AddBEAMPlatform();
};

// src: RTTI 0x142656110 (vftable ??_7IsAccountLinkableRequest@bnet@@6B@; base ctor and MakePlatformRequest from their decorated names)
IsAccountLinkableRequest::IsAccountLinkableRequest(const void* apContext, const RequestOptions* apOptions, Platform aePlatform, const void* apUnused, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<bool, HttpResponseInfo> >(1, apContext, MakePlatformRequest(DAT_1438b9908, aePlatform).c_str(), 0, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(apOptions);
    bnet_BaseHttpRequest_AddBEAMPlatform();
}

}
}   // namespace f4m_142656110

// @f4 0x1426562d0
// ?ApplyResponse@IsAccountLinkableRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426562e0 {
struct BNetResponseData_1426562e0;

struct BNetResultPtr_1426562e0 {
    void* ptr;
    void* pad;
    BNetResultPtr_1426562e0(const BNetResultPtr_1426562e0& other);
    ~BNetResultPtr_1426562e0();
};

extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
}

struct BNetParsed_1426562e0 {
    const char* p0;
    uint64_t pad08;
    const char* p10;
    uint64_t pad18;
    char buf20[0x80];
    ~BNetParsed_1426562e0() {
        if (p0) {
            DAT_1465a34c0((void*)p0);
        }
    }
    const char* CStr() const {
        if (p10 == p0) {
            return buf20;
        }
        return p0;
    }
};

struct BNetJsonVal_1426562e0 {
    uint64_t f0;
    uint64_t f8;
    BNetJsonVal_1426562e0() : f0(0), f8(0) {}
    BNetParsed_1426562e0 bnet_JsonSubString_str() throw(...);
};

struct BNetResponseData_1426562e0 {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t canLink;
};

struct BNetHttpResponse_1426562e0 {
    uint32_t f0;
    uint32_t statusCode;
};

struct BNetHandler_1426562e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr_1426562e0 MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData_1426562e0* result;

    BNetResultPtr_1426562e0 HandleResponse_1426562e0(BNetHttpResponse_1426562e0* resp);
};

extern "C" {
void __fastcall bnet_HttpRequest_SetResponseInfo(BNetHandler_1426562e0* self, BNetHttpResponse_1426562e0* resp);
uint32_t __fastcall bnet_HttpResponse_GetCode(BNetHttpResponse_1426562e0* resp);
uint64_t __fastcall bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool __fastcall bnet_HttpResponse_HasError(BNetHttpResponse_1426562e0* resp);
void* __fastcall bnet_HttpResponse_GetData(BNetHttpResponse_1426562e0* resp);
int __fastcall bnet_ElementNode_GetBool(void* json, const char* key, uint8_t* outBool);
int __fastcall bnet_ElementNode_GetString(void* json, const char* key, BNetJsonVal_1426562e0* outVal);
void __fastcall impl_UniquePtrFactory_StaticCast(BNetResultPtr_1426562e0* out, BNetResponseData_1426562e0** src) throw(...);
}

inline BNetResultPtr_1426562e0::BNetResultPtr_1426562e0(const BNetResultPtr_1426562e0& other) {
    impl_UniquePtrFactory_StaticCast(this, (BNetResponseData_1426562e0**)&other);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
BNetResultPtr_1426562e0 BNetHandler_1426562e0::HandleResponse_1426562e0(BNetHttpResponse_1426562e0* resp) {
    bnet_HttpRequest_SetResponseInfo(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetResponseData_1426562e0* initRes = this->result;
    initRes->hasData = 1;
    initRes->canLink = 0;
    uint8_t canLink = 0;
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(resp), "can_link", &canLink) != 0) {
        this->LogError("\"can_link\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetJsonVal_1426562e0 val;
    if (bnet_ElementNode_GetString(bnet_HttpResponse_GetData(resp), "message", &val) == 0) {
        this->LogError(val.bnet_JsonSubString_str().CStr());
    }

    BNetResponseData_1426562e0* res = this->result;
    res->hasData = 1;
    res->canLink = canLink;
    return *reinterpret_cast<BNetResultPtr_1426562e0*>(&this->result);
}
}   // namespace f4m_1426562e0
