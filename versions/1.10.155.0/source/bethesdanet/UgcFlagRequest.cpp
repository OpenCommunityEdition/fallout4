#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>

// @f4 0x14262e000
// ??0UgcFlagRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD22W4AbuseType@UgcType@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14262e010 {
extern unsigned char DAT_142d12238[];
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143052db8[];
extern unsigned char DAT_143054660[];
extern unsigned char DAT_143054748[];
extern unsigned char DAT_1430547b8[];
extern unsigned char DAT_1430547c8[];
void impl_JsonBuilder_AddKeyValue(__int64, __int64, __int64);
void bnet_HttpRequest_ctor(__int64, int, __int64, __int64, int, __int64, unsigned char);
void impl_JsonBuilder_AddKeyValue_2(__int64, __int64, int);
void impl_JsonBuilder_ObjectBegin(__int64);
void impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken(__int64, __int64, unsigned char);

struct M0_14262e010_FUN_14260bd40 { __int64 d[1]; M0_14262e010_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14262e010_FUN_14260bd40(); };
struct C_14262e010 {
    M0_14262e010_FUN_14260bd40 m0;
    C_14262e010(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 value4, int value5, __int64 arg7);
};
C_14262e010::C_14262e010(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 value4, int value5, __int64 arg7)
    : m0(6, arg2, (__int64)DAT_143054660, 1, arg7, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143054748;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_BaseHttpRequest_AddUserToken(self, value, 1);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)DAT_1430501f8);
    __int64 value6 = self + 136664;
    impl_JsonBuilder_ObjectBegin(value6);
    impl_JsonBuilder_AddKeyValue(value6, (__int64)DAT_143052db8, value2);
    impl_JsonBuilder_AddKeyValue(value6, (__int64)DAT_1430547c8, value3);
    impl_JsonBuilder_AddKeyValue(value6, (__int64)DAT_142d12238, value4);
    impl_JsonBuilder_AddKeyValue_2(value6, (__int64)DAT_1430547b8, (unsigned int)value5);
    impl_JsonBuilder_ObjectEnd(value6);
}
}   // namespace f4m_14262e010

// @f4 0x14262e110
// ??0UgcFlagRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD2W4AbuseType@UgcType@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14262e120 {
extern void* DAT_143054748[];

namespace bnet {

struct JsonWriter {
    void impl_JsonBuilder_ObjectBegin();
    void impl_JsonBuilder_AddKeyValue(const char* key, const void* value);
    void impl_JsonBuilder_AddKeyValue_2(const char* key, int value);
    void impl_JsonBuilder_ObjectEnd();
};

namespace bnet_HttpRequest_ctor {

struct Request {
    Request(int method, const void* host, const char* path, int flags, const void* extra, bool b);
    ~Request();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken(const void* auth, bool b);
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
    char pad[0x215d8];
    JsonWriter json;
};

}

struct UgcFlagRequest : bnet_HttpRequest_ctor::Request {
    UgcFlagRequest(const void* auth, const void* host, const void* contentId, const void* message, int abuseType, const void* extra);
};

// src: RTTI
UgcFlagRequest::UgcFlagRequest(const void* auth, const void* host, const void* contentId, const void* message, int abuseType, const void* extra)
    : Request(6, host, "/ugc-content/flag", 1, extra, false)
{
    *reinterpret_cast<void***>(this) = DAT_143054748;
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken(auth, true);
    bnet_BaseHttpRequest_AddContentType("application/json");
    json.impl_JsonBuilder_ObjectBegin();
    json.impl_JsonBuilder_AddKeyValue("content_id", contentId);
    json.impl_JsonBuilder_AddKeyValue("message", message);
    json.impl_JsonBuilder_AddKeyValue_2("abuse_type", abuseType);
    json.impl_JsonBuilder_ObjectEnd();
}

}
}   // namespace f4m_14262e120

// @f4 0x14262e220
// ??1UgcFlagRequest@bnet@@UEAA@XZ
namespace f4m_14262e230 {
struct Member_14262e230 {
    ~Member_14262e230();   // 0x14260c2a0
};

struct Base_14262e230 {
    virtual ~Base_14262e230();   // 0x14260c030
};

struct HttpRequest_14262e230 : public Base_14262e230 {
    char unk08[0x215d0];
    Member_14262e230 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14262e230();
};

// src: PDB 1.10.155
HttpRequest_14262e230::~HttpRequest_14262e230() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262e230

// @f4 0x14262e280
// ??_GUgcFlagRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14262e290 {
void FreeDefaultAlignedAllocation(void* p);
void impl_JsonBuilder_dtor(void* p);
void bnet_BaseHttpRequest_dtor(void* p);

namespace bnet_std {
struct void_t {};
}

namespace bnet {

class HttpResponseInfo {};

template <typename R, typename A>
class Callback {
public:
    void* pObj;
    void (*pDestroy)(void*);
};

class __declspec(novtable) HttpRequestBase {
public:
    virtual ~HttpRequestBase() {
        bnet_BaseHttpRequest_dtor(this);
    }
    uint8_t pad08[0x215d0];
};

class HttpRequestMember {
public:
    uint8_t data[0x1070];
    ~HttpRequestMember() {
        impl_JsonBuilder_dtor(this);
    }
};

template <typename CallbackT>
class HttpRequest : public HttpRequestBase {
public:
    HttpRequestMember member;
    CallbackT callback;

    virtual ~HttpRequest() {
        if (callback.pDestroy) {
            callback.pDestroy(callback.pObj);
        }
        callback.pObj = 0;
    }

    static void operator delete(void* p) {
        FreeDefaultAlignedAllocation(p);
    }
};

}  // namespace bnet

// src: RTTI (scalar deleting destructor of bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>>)
void* FUN_14262e280(
    bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >* self,
    unsigned int flags) {
    self->bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::~HttpRequest();
    if (flags & 1) {
        bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::operator delete(self);
    }
    return self;
}
}   // namespace f4m_14262e290

// @f4 0x14262e300
// ?ApplyResponse@UgcFlagRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14262e310 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void bnet_HttpRequest_SetResponseInfo(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t bnet_HttpResponse_GetCode(Input* input);
void* bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
char bnet_HttpResponse_HasError(Input* input);
void impl_UniquePtrFactory_StaticCast(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* bnet_UgcFlagRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
{
    bnet_HttpRequest_SetResponseInfo(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = bnet_HttpResponse_GetCode(input);
    void* value = bnet_StatusCodeToUslError(first, second);
    if (bnet_HttpResponse_HasError(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        impl_UniquePtrFactory_StaticCast(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_14262e310
