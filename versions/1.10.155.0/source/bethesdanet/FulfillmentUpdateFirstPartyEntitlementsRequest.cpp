#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <memory>
#include <stdint.h>
#include <cstdint>

// @f4 0x14268a6b0
// ??0UpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@QEAA@PEBDAEBVGlobalInfo@3@W4Platform@3@0AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Z
namespace f4m_14268a6c0 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143068960[];
extern unsigned char DAT_143068a38[];
extern unsigned char DAT_143068aa8[];
void impl_JsonBuilder_AddKeyValue(__int64, __int64, __int64);
void bnet_HttpRequest_ctor(__int64, int, __int64, __int64, int, __int64, unsigned char);
void impl_JsonBuilder_ObjectBegin(__int64);
void impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken(__int64, __int64, int);
void bnet_BaseHttpRequest_AddVCCSPlatform(__int64);

struct M0_14268a6c0_FUN_14260bd40 { __int64 d[1]; M0_14268a6c0_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14268a6c0_FUN_14260bd40(); };
struct C_14268a6c0 {
    M0_14268a6c0_FUN_14260bd40 m0;
    C_14268a6c0(__int64 value, __int64 arg2, __int64 arg3, __int64 value2, __int64 arg5);
};
C_14268a6c0::C_14268a6c0(__int64 value, __int64 arg2, __int64 arg3, __int64 value2, __int64 arg5)
    : m0(10, arg2, (__int64)DAT_143068960, 1, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143068a38;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_BaseHttpRequest_AddUserToken(self, value, 0);
    bnet_BaseHttpRequest_AddVCCSPlatform(self);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)DAT_1430501f8);
    impl_JsonBuilder_ObjectBegin(self + 136664);
    impl_JsonBuilder_AddKeyValue(self + 136664, (__int64)DAT_143068aa8, value2);
    impl_JsonBuilder_ObjectEnd(self + 136664);
}
}   // namespace f4m_14268a6c0

// @f4 0x14268a780
// ??0UpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@QEAA@PEBDAEBVGlobalInfo@3@W4Platform@3@AEBUExternalAuthInfo@3@0AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Z
namespace f4m_14268a790 {
// Fulfillment_UpdateFirstPartyEntitlementRequest_ctor: constructor of UpdateFirstPartyEntitlementRequest (src: PDB RTTI)

extern "C" {
    void Fulfillment_UpdateFirstPartyEntitlementRequest_Init(void*, void*, void*, unsigned int, void*, void*) throw(...);
    extern char DAT_143068a38[];
}

// Base ctor binds to the raw bnet_HttpRequest_ctor symbol via the namespace placeholder trick.
namespace bnet_HttpRequest_ctor {
struct Base {
    void* pad;
    Base(unsigned int, void*, char const*, unsigned int, void*, unsigned char) throw(...);
    ~Base();
};
}


struct UpdateFirstPartyEntitlementRequest : bnet_HttpRequest_ctor::Base
{
    void* vftable;
    void* m;

    UpdateFirstPartyEntitlementRequest(void*, void*, unsigned int, void*, void*, void*);
};

UpdateFirstPartyEntitlementRequest::UpdateFirstPartyEntitlementRequest(
    void* p1, void* p2, unsigned int p3, void* p4, void* p5, void* p6)
    : Base(10, p2, "/fulfillment/update_first_party_entitlements", 1, p6, 0)
{
    *(void**)this = DAT_143068a38;
    Fulfillment_UpdateFirstPartyEntitlementRequest_Init(this, p2, p1, p3, p4, p5);
}
}   // namespace f4m_14268a790

// @f4 0x14268a830
// ??1UpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@UEAA@XZ
namespace f4m_14268a840 {
struct Member_14268a840 {
    ~Member_14268a840();   // 0x14260c2a0
};

struct Base_14268a840 {
    virtual ~Base_14268a840();   // 0x14260c030
};

struct HttpRequest_14268a840 : public Base_14268a840 {
    char unk08[0x215d0];
    Member_14268a840 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268a840();
};

// src: PDB 1.10.155
HttpRequest_14268a840::~HttpRequest_14268a840() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268a840

// @f4 0x14268a890
// ??_GUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@UEAAPEAXI@Z
namespace f4m_14268a8a0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14268a8a0 {
    ~Member_14268a8a0();   // 0x14260c2a0
};

struct Base_14268a8a0 {
    virtual ~Base_14268a8a0();   // 0x14260c030
};

struct HttpRequest_14268a8a0 : public Base_14268a8a0 {
    char unk08[0x215d0];
    Member_14268a8a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14268a8a0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14268a8a0(HttpRequest_14268a8a0* p, unsigned int flags) {
    p->HttpRequest_14268a8a0::~HttpRequest_14268a8a0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14268a8a0

// @f4 0x14268a910
// ?ApplyResponse@UpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@MEAA?AV?$UniquePtr@VBaseCallback@bnet@@@4@$$QEAVHttpResponse@4@@Z
namespace f4m_14268a920 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, void*);
    uint8_t pad8[0x22640];
    unsigned char m22648; // +0x22648
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void* impl_UniquePtrFactory_StaticCast(void*, Object3*);
void* bnet_HttpRequest_SetResponseInfo(void*, void*, void*, void*, int);
void* bnet_StatusCodeToVCCSError(int, int);
int bnet_HttpResponse_GetCode(void*);
unsigned char bnet_HttpResponse_HasError(void*);

void* Fulfillment_UpdateFirstPartyEntitlementRequest_ApplyResponse(Object2* apArg1, void* apArg2, Object* apArg3, void* apArg4)
{
    bnet_HttpRequest_SetResponseInfo(apArg1, apArg3, apArg3, apArg4, 0);
    int value2 = apArg3->m4;
    int result2 = bnet_HttpResponse_GetCode(apArg3);
    void* result3 = bnet_StatusCodeToVCCSError(value2, result2);
    unsigned char result4 = bnet_HttpResponse_HasError(apArg3);
    if (result4 != 0)
    {
        apArg1->vf4(apArg2, result3);
    }
    else
    {
        Object3* sub = (Object3*)&apArg1->m22648;
        sub->m0->m18 = 0;
        impl_UniquePtrFactory_StaticCast(apArg2, sub);
    }
    return apArg2;
}
}   // namespace f4m_14268a920

// @f4 0x14268a9b0
// ?Init@UpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@AEAAXAEBVGlobalInfo@4@PEBDW4Platform@4@PEBUExternalAuthInfo@4@1@Z
namespace f4m_14268a9c0 {
// src: symbol AddVCCSPlatform and the request writer's member offset.
class BaseHttpRequest
{
public:
    void AddVCCSPlatform();

private:
    std::aligned_storage<0x215d8, 8>::type requestState;
};

// src: symbol BeginObject.
class JsonWriter
{
public:
    void BeginObject();
};

struct AuthToken;

// src: JSON writer owned by the request.
struct EntitlementRequest : BaseHttpRequest
{
    void Fulfillment_UpdateFirstPartyEntitlementRequest_Init(const void*, const char* endpoint, const void*,
                       const AuthToken* auth, const char* apiKey);
    JsonWriter json;
};

// src: the token uses allocated text when its range is nonempty.
struct AuthToken
{
    std::aligned_storage<0x10, 8>::type tokenState;
    const char* textBegin;
    const char* textCapacityEnd;
    const char* textEnd;
    const char* inlineCapacityEnd;
    char inlineText;

    const char* Text() const
    {
        const ptrdiff_t reservedLength = textEnd - textBegin;
        return reservedLength ? textBegin : &inlineText;
    }
};

extern "C" const char DAT_1430501f8[]; // src: string "application/json".
extern "C" const char DAT_143068aa8[]; // src: string "api_key".
extern "C" const char DAT_143059e48[]; // src: string "token".
extern "C" void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* request);
extern "C" void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* request);
extern "C" void bnet_BaseHttpRequest_AddUserToken(BaseHttpRequest* request, const char* endpoint, int flags);
extern "C" void bnet_BaseHttpRequest_AddContentType(BaseHttpRequest* request, const char* contentType);
extern "C" void impl_JsonBuilder_AddKeyValue(JsonWriter* writer, const char* key, const char* value);
extern "C" void impl_JsonBuilder_ObjectEnd(JsonWriter* writer);

// src: address placeholder for request setup that writes the token and API key.
void EntitlementRequest::Fulfillment_UpdateFirstPartyEntitlementRequest_Init(const void*, const char* endpoint,
                   const void*, const AuthToken* auth, const char* apiKey)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, endpoint, 0);
    AddVCCSPlatform();
    bnet_BaseHttpRequest_AddContentType(this, DAT_1430501f8);

    while (!auth)
    {
        json.BeginObject();
        impl_JsonBuilder_AddKeyValue(&json, DAT_143068aa8, apiKey);
        return impl_JsonBuilder_ObjectEnd(&json);
    }

    const char* token = auth->Text();
    json.BeginObject();
    impl_JsonBuilder_AddKeyValue(&json, DAT_143059e48, token);
    impl_JsonBuilder_AddKeyValue(&json, DAT_143068aa8, apiKey);
    return impl_JsonBuilder_ObjectEnd(&json);
}
}   // namespace f4m_14268a9c0

// @f4 0x14268aaa0
// ?SetBody@UpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@AEAAXPEBD0@Z
namespace f4m_14268aab0 {
struct Object;

struct Member215d8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x215d8];
	Member215d8_Object k215d8;
};

extern char DAT_143059e48[];
extern char DAT_143068aa8[];
void impl_JsonBuilder_ObjectBegin(void*);
void impl_JsonBuilder_AddKeyValue(void*, void*, unsigned __int64);
void impl_JsonBuilder_ObjectEnd(void*);

void Fulfillment_UpdateFirstPartyEntitlementRequest_SetBody(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	impl_JsonBuilder_ObjectBegin(&apThis->k215d8);
	impl_JsonBuilder_AddKeyValue(&apThis->k215d8, DAT_143059e48, auiArg1);
	impl_JsonBuilder_AddKeyValue(&apThis->k215d8, DAT_143068aa8, auiArg2);
	impl_JsonBuilder_ObjectEnd(&apThis->k215d8);
}
}   // namespace f4m_14268aab0

// @f4 0x14268ab00
// ?SetBody@UpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@AEAAXPEBD@Z
namespace f4m_14268ab10 {
struct Object;

struct Member215d8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x215d8];
	Member215d8_Object k215d8;
};

extern char DAT_143068aa8[];
void impl_JsonBuilder_ObjectBegin(void*);
void impl_JsonBuilder_AddKeyValue(void*, void*, unsigned __int64);
void impl_JsonBuilder_ObjectEnd(void*);

void Fulfillment_UpdateFirstPartyEntitlementRequest_SetBody_2(Object* apThis, unsigned __int64 auiArg1)
{
	impl_JsonBuilder_ObjectBegin(&apThis->k215d8);
	impl_JsonBuilder_AddKeyValue(&apThis->k215d8, DAT_143068aa8, auiArg1);
	impl_JsonBuilder_ObjectEnd(&apThis->k215d8);
}
}   // namespace f4m_14268ab10
