#include "f4_common.h"
#include <memory>
#include <new>

// @f4 0x142624990
// ??0UgcArgLessRequest@bnet@@QEAA@AEBVInternalUser@1@AEBVGlobalInfo@1@PEBD2W4HttpMethod@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_1426249a0 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143052d48[];
extern unsigned char DAT_143052db8[];
void impl_JsonBuilder_AddKeyValue(__int64, __int64, __int64);
void bnet_HttpRequest_ctor(__int64, int, __int64, __int64, int, __int64, unsigned char);
void impl_JsonBuilder_ObjectBegin(__int64);
void impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken(__int64, __int64);

struct M0_1426249a0_FUN_14260bd40 { __int64 d[1]; M0_1426249a0_FUN_14260bd40(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_1426249a0_FUN_14260bd40(); };
struct C_1426249a0 {
    M0_1426249a0_FUN_14260bd40 m0;
    C_1426249a0(__int64 value, __int64 arg2, __int64 value2, __int64 arg4, int arg5, __int64 arg6);
};
C_1426249a0::C_1426249a0(__int64 value, __int64 arg2, __int64 value2, __int64 arg4, int arg5, __int64 arg6)
    : m0(6, arg2, arg4, arg5, arg6, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143052d48;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_BaseHttpRequest_AddUserToken(self, value);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)DAT_1430501f8);
    impl_JsonBuilder_ObjectBegin(self + 136664);
    impl_JsonBuilder_AddKeyValue(self + 136664, (__int64)DAT_143052db8, value2);
    impl_JsonBuilder_ObjectEnd(self + 136664);
}
}   // namespace f4m_1426249a0

// @f4 0x142624a60
// ??1UgcArgLessRequest@bnet@@UEAA@XZ
namespace f4m_142624a70 {
struct Member_142624a70 {
    ~Member_142624a70();   // 0x14260c2a0
};

struct Base_142624a70 {
    virtual ~Base_142624a70();   // 0x14260c030
};

struct HttpRequest_142624a70 : public Base_142624a70 {
    char unk08[0x215d0];
    Member_142624a70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142624a70();
};

// src: PDB 1.10.155
HttpRequest_142624a70::~HttpRequest_142624a70() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142624a70

// @f4 0x142624ac0
// ??_GUgcArgLessRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142624ad0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142624ad0 {
    ~Member_142624ad0();   // 0x14260c2a0
};

struct Base_142624ad0 {
    virtual ~Base_142624ad0();   // 0x14260c030
};

struct HttpRequest_142624ad0 : public Base_142624ad0 {
    char unk08[0x215d0];
    Member_142624ad0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142624ad0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142624ad0(HttpRequest_142624ad0* p, unsigned int flags) {
    p->HttpRequest_142624ad0::~HttpRequest_142624ad0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142624ad0

// @f4 0x142624b40
// ?ApplyResponse@UgcArgLessRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142624b50 {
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
void* bnet_UgcArgLessRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_142624b50
