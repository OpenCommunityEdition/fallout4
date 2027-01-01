#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14263fc40
// ??1RefreshEntitlementRequest@Ugc@bnet@@UEAA@XZ
namespace f4m_14263fc50 {
struct Member_14263fc50 {
    ~Member_14263fc50();   // 0x14260c2a0
};

struct Base_14263fc50 {
    virtual ~Base_14263fc50();   // 0x14260c030
};

struct HttpRequest_14263fc50 : public Base_14263fc50 {
    char unk08[0x215d0];
    Member_14263fc50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263fc50();
};

// src: PDB 1.10.155
HttpRequest_14263fc50::~HttpRequest_14263fc50() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263fc50

// @f4 0x14263fca0
// ??_GRefreshEntitlementRequest@Ugc@bnet@@UEAAPEAXI@Z
namespace f4m_14263fcb0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263fcb0 {
    ~Member_14263fcb0();   // 0x14260c2a0
};

struct Base_14263fcb0 {
    virtual ~Base_14263fcb0();   // 0x14260c030
};

struct HttpRequest_14263fcb0 : public Base_14263fcb0 {
    char unk08[0x215d0];
    Member_14263fcb0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263fcb0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263fcb0(HttpRequest_14263fcb0* p, unsigned int flags) {
    p->HttpRequest_14263fcb0::~HttpRequest_14263fcb0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263fcb0

// @f4 0x14263fd20
// ?ApplyResponse@RefreshEntitlementRequest@Ugc@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@3@$$QEAVHttpResponse@3@@Z
namespace f4m_14263fd30 {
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
void* Ugc_RefreshEntitlementRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_14263fd30
