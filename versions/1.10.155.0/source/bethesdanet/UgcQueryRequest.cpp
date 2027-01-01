#include "f4_common.h"
#include <vector>
#include <string.h>

// @f4 0x14263de60
// ??0UgcQueryRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDW4HttpMethod@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14263de70 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143056e88[];
void bnet_HttpRequest_ctor(__int64, int, __int64, __int64, int, __int64, unsigned char);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken(__int64, __int64, unsigned char);

struct M0_14263de70_FUN_14260bd40 { __int64 d[1]; M0_14263de70_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_14263de70_FUN_14260bd40(); };
struct C_14263de70 {
    M0_14263de70_FUN_14260bd40 m0;
    C_14263de70(__int64 value, __int64 arg2, __int64 arg3, int arg4, __int64 arg5);
};
C_14263de70::C_14263de70(__int64 value, __int64 arg2, __int64 arg3, int arg4, __int64 arg5)
    : m0(6, arg2, arg3, arg4, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143056e88;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_BaseHttpRequest_AddUserToken(self, value, 1);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)DAT_1430501f8);
}
}   // namespace f4m_14263de70

// @f4 0x14263def0
// ??1UgcQueryRequest@bnet@@UEAA@XZ
namespace f4m_14263df00 {
struct Member_14263df00 {
    ~Member_14263df00();   // 0x14260c2a0
};

struct Base_14263df00 {
    virtual ~Base_14263df00();   // 0x14260c030
};

struct HttpRequest_14263df00 : public Base_14263df00 {
    char unk08[0x215d0];
    Member_14263df00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263df00();
};

// src: PDB 1.10.155
HttpRequest_14263df00::~HttpRequest_14263df00() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263df00

// @f4 0x14263df50
// ??_GUgcQueryRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263df60 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263df60 {
    ~Member_14263df60();   // 0x14260c2a0
};

struct Base_14263df60 {
    virtual ~Base_14263df60();   // 0x14260c030
};

struct HttpRequest_14263df60 : public Base_14263df60 {
    char unk08[0x215d0];
    Member_14263df60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263df60() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263df60(HttpRequest_14263df60* p, unsigned int flags) {
    p->HttpRequest_14263df60::~HttpRequest_14263df60();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263df60

// @f4 0x14263dfd0
// ?ApplyResponse@UgcQueryRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14263dfe0 {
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
void* bnet_UgcQueryRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_14263dfe0
