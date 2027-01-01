#include "f4_common.h"
#include <new>
#include <emmintrin.h>

// @f4 0x14265ce50
// ??0VerifyFingerprintRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@PEBD2AEBV?$Callback@_NVHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14265ce60 {
struct CbBase_142625850;
extern "C" void (*DAT_1465a34c0)(void*);
extern "C" void* bnet_VerifyFingerprintRequest_ENDPOINT;
extern "C" uint8_t DAT_14305c518;

namespace bnet {
class HttpResponseInfo;
template <class R, class A> class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int a, const void* b, const void* c, unsigned int d, const CbBase_142625850& e, bool f);
    virtual ~HttpRequest();
    uint8_t unk08[0x215d0];
    uint8_t payload[0x28];
};

class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo> > {
public:
    VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, void* arg5, const CbBase_142625850& arg9);
};
}

extern "C++" {
struct DynFixedString_14265cfc0
{
    char* begin;
    uint64_t unk08;
    char* end;
    uint64_t unk18;
    char inlineData[0xfb0];
    char* GetText() { char* t = begin; if (end == t) t = inlineData; return t; }
    ~DynFixedString_14265cfc0()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            _mm_store_si128((__m128i*)&begin, _mm_setzero_si128());
            end = 0;
        }
    }
};
}

const void* bnet_GlobalInfo_GetFingerprint(const void* arg);
DynFixedString_14265cfc0 bnet_AccountUtil_GenerateVerifyFingerprintUrl(void* global, const void* arg);
void bnet_BaseHttpRequest_AddBNETorBEAMKey(bnet::VerifyFingerprintRequest* request);
void bnet_BaseHttpRequest_AddFingerprint(bnet::VerifyFingerprintRequest* request);
void bnet_BaseHttpRequest_AddContentType(bnet::VerifyFingerprintRequest* request, const char* type);
void bnet_BaseHttpRequest_AddUserToken(bnet::VerifyFingerprintRequest* request, void* arg);
void impl_JsonBuilder_ObjectBegin(uint8_t* data);
void impl_JsonBuilder_AddKeyValue(uint8_t* data, const uint8_t* source, void* arg);
void impl_JsonBuilder_ObjectEnd(uint8_t* data);

// src: PC_PDB_2019 0x14265ce60
bnet::VerifyFingerprintRequest::VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, void* arg5, const CbBase_142625850& arg9)
    : HttpRequest<Callback<bool, HttpResponseInfo> >(1, arg2, bnet_AccountUtil_GenerateVerifyFingerprintUrl(bnet_VerifyFingerprintRequest_ENDPOINT, bnet_GlobalInfo_GetFingerprint(arg2)).GetText(), 1, arg9, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_BaseHttpRequest_AddUserToken(this, arg3);
    impl_JsonBuilder_ObjectBegin(payload);
    impl_JsonBuilder_AddKeyValue(payload, &DAT_14305c518, arg4);
    impl_JsonBuilder_AddKeyValue(payload, reinterpret_cast<const uint8_t*>("location"), arg5);
    impl_JsonBuilder_ObjectEnd(payload);
}
}   // namespace f4m_14265ce60

// @f4 0x14265cfb0
// ??0VerifyFingerprintRequest@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@PEBDAEBV?$Callback@_NVHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14265cfc0 {
struct CbBase_142625850;
extern "C" void (*DAT_1465a34c0)(void*);
extern "C" void* bnet_VerifyFingerprintRequest_ENDPOINT;
extern "C" uint8_t DAT_14305c518;

namespace bnet {
class HttpResponseInfo;
template <class R, class A> class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int a, const void* b, const void* c, unsigned int d, const CbBase_142625850& e, bool f);
    virtual ~HttpRequest();
    uint8_t unk08[0x215d0];
    uint8_t payload[0x28];
};

class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo> > {
public:
    VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, const CbBase_142625850& arg9);
};
}

extern "C++" {
struct DynFixedString_14265cfc0
{
    char* begin;
    uint64_t unk08;
    char* end;
    uint64_t unk18;
    char inlineData[0xfb0];
    char* GetText() { char* t = begin; if (end == t) t = inlineData; return t; }
    ~DynFixedString_14265cfc0()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            _mm_store_si128((__m128i*)&begin, _mm_setzero_si128());
            end = 0;
        }
    }
};
}

const void* bnet_GlobalInfo_GetFingerprint(const void* arg);
DynFixedString_14265cfc0 bnet_AccountUtil_GenerateVerifyFingerprintUrl(void* global, const void* arg);
void bnet_BaseHttpRequest_AddBNETorBEAMKey(bnet::VerifyFingerprintRequest* request);
void bnet_BaseHttpRequest_AddFingerprint(bnet::VerifyFingerprintRequest* request);
void bnet_BaseHttpRequest_AddContentType(bnet::VerifyFingerprintRequest* request, const char* type);
void bnet_BaseHttpRequest_AddUserToken(bnet::VerifyFingerprintRequest* request, void* arg);
void impl_JsonBuilder_ObjectBegin(uint8_t* data);
void impl_JsonBuilder_AddKeyValue(uint8_t* data, const uint8_t* source, void* arg);
void impl_JsonBuilder_ObjectEnd(uint8_t* data);

// src: PC_PDB_2019 0x14265cfc0
bnet::VerifyFingerprintRequest::VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, const CbBase_142625850& arg9)
    : HttpRequest<Callback<bool, HttpResponseInfo> >(1, arg2, bnet_AccountUtil_GenerateVerifyFingerprintUrl(bnet_VerifyFingerprintRequest_ENDPOINT, bnet_GlobalInfo_GetFingerprint(arg2)).GetText(), 1, arg9, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_BaseHttpRequest_AddUserToken(this, arg3);
    impl_JsonBuilder_ObjectBegin(payload);
    impl_JsonBuilder_AddKeyValue(payload, &DAT_14305c518, arg4);
    impl_JsonBuilder_ObjectEnd(payload);
}
}   // namespace f4m_14265cfc0
