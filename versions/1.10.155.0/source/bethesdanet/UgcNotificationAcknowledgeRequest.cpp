#include "f4_common.h"
#include <vector>
#include <string.h>

// @f4 0x14263db60
// ??0UgcNotificationAcknowledgeRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14263db70 {
extern void* bnet_UgcNotificationAcknowledgeRequest_ENDPOINT;
extern "C" void* DAT_143056cf8[];

extern void bnet_HttpRequest_ctor(void* self, int type, void* arg3, void* global, int count, uint64_t value, bool flag);
extern void bnet_BaseHttpRequest_AddBNETKey(void* self);
extern void bnet_BaseHttpRequest_AddFingerprint(void* self);
extern void bnet_BaseHttpRequest_AddUserToken(void* self, void* target, bool enabled);
extern void bnet_BaseHttpRequest_AddContentType(void* self, const char* contentType);
extern void impl_JsonBuilder_ObjectBegin(void* builder);
extern void impl_JsonBuilder_AddKeyValue(void* builder, const char* key, void* value);
extern void impl_JsonBuilder_ObjectEnd(void* builder);

namespace bnet
{

class UgcRequestBase
{
public:
    UgcRequestBase(int type, void* arg3, void* global, int count, uint64_t value, bool flag)
    {
        bnet_HttpRequest_ctor(this, type, arg3, global, count, value, flag);
    }
    ~UgcRequestBase();

    void* m_vtable;
    uint8_t m_baseData[0x215d0];
    uint64_t m_params;
};

class UgcNotificationAcknowledgeRequest : public UgcRequestBase
{
public:
    // src: RTTI 0x14263db70
    UgcNotificationAcknowledgeRequest(void* target, void* arg3, void* contentId, uint64_t value);
};

UgcNotificationAcknowledgeRequest::UgcNotificationAcknowledgeRequest(void* target, void* arg3, void* contentId, uint64_t value)
    : UgcRequestBase(6, arg3, bnet_UgcNotificationAcknowledgeRequest_ENDPOINT, 1, value, false)
{
    m_vtable = DAT_143056cf8;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, target, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    impl_JsonBuilder_ObjectBegin(&m_params);
    impl_JsonBuilder_AddKeyValue(&m_params, "content_id", contentId);
    impl_JsonBuilder_ObjectEnd(&m_params);
}

}
}   // namespace f4m_14263db70

// @f4 0x14263dc30
// ??1UgcNotificationAcknowledgeRequest@bnet@@UEAA@XZ
namespace f4m_14263dc40 {
struct Member_14263dc40 {
    ~Member_14263dc40();   // 0x14260c2a0
};

struct Base_14263dc40 {
    virtual ~Base_14263dc40();   // 0x14260c030
};

struct HttpRequest_14263dc40 : public Base_14263dc40 {
    char unk08[0x215d0];
    Member_14263dc40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263dc40();
};

// src: PDB 1.10.155
HttpRequest_14263dc40::~HttpRequest_14263dc40() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263dc40

// @f4 0x14263dc90
// ??_GUgcNotificationAcknowledgeRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263dca0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263dca0 {
    ~Member_14263dca0();   // 0x14260c2a0
};

struct Base_14263dca0 {
    virtual ~Base_14263dca0();   // 0x14260c030
};

struct HttpRequest_14263dca0 : public Base_14263dca0 {
    char unk08[0x215d0];
    Member_14263dca0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263dca0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263dca0(HttpRequest_14263dca0* p, unsigned int flags) {
    p->HttpRequest_14263dca0::~HttpRequest_14263dca0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263dca0

// @f4 0x14263dd10
// ?ApplyResponse@UgcNotificationAcknowledgeRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14263dd20 {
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
void* bnet_UgcNotificationAcknowledgeRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_14263dd20
