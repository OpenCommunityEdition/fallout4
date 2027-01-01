#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x14265efb0
// ??1ResendVerificationRequest@bnet@@UEAA@XZ
namespace f4m_14265efc0 {
struct Member_14265efc0 {
    ~Member_14265efc0();   // 0x14260c2a0
};

struct Base_14265efc0 {
    virtual ~Base_14265efc0();   // 0x14260c030
};

struct HttpRequest_14265efc0 : public Base_14265efc0 {
    char unk08[0x215d0];
    Member_14265efc0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265efc0();
};

// src: PDB 1.10.155
HttpRequest_14265efc0::~HttpRequest_14265efc0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265efc0

// @f4 0x14265f010
// ??_GResendVerificationRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14265f020 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14265f020 {
    ~Member_14265f020();   // 0x14260c2a0
};

struct Base_14265f020 {
    virtual ~Base_14265f020();   // 0x14260c030
};

struct HttpRequest_14265f020 : public Base_14265f020 {
    char unk08[0x215d0];
    Member_14265f020 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265f020() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265f020(HttpRequest_14265f020* p, unsigned int flags) {
    p->HttpRequest_14265f020::~HttpRequest_14265f020();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14265f020

// @f4 0x14265f090
// ?ApplyResponse@ResendVerificationRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14265f0a0 {
uint64_t bnet_StatusCodeToUslError(uint32_t, uint32_t);
uint32_t bnet_HttpResponse_GetCode(int64_t);
uint64_t bnet_HttpResponse_GetData(int64_t);
char bnet_HttpResponse_HasError(int64_t);
int bnet_ElementNode_GetBool(uint64_t, const char *, bool *);

struct Result_FUN_14265f0a0 {
    int64_t data;
    int64_t extra;

    Result_FUN_14265f0a0(Result_FUN_14265f0a0 &other)
    {
        data = other.data;
        extra = other.extra;
        other.data = 0;
        other.extra = 0;
    }
};

class Handler_FUN_14265f0a0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual Result_FUN_14265f0a0 Finish(uint64_t code);
    virtual void Unk_05();
    virtual void ReportError(const char *message);

    uint8_t bnet_HttpRequest_SetResponseInfo(int64_t, int64_t, uint64_t, uint32_t);
    Result_FUN_14265f0a0 bnet_ResendVerificationRequest_ApplyResponse(int64_t a3, uint64_t a4);
};

Result_FUN_14265f0a0 Handler_FUN_14265f0a0::bnet_ResendVerificationRequest_ApplyResponse(int64_t a3, uint64_t a4)
{
    uint32_t v1;
    uint32_t v3;
    uint64_t v5;
    bool resent;

    bnet_HttpRequest_SetResponseInfo(a3,a3,a4,0);
    v1 = *(uint32_t *)(a3 + 4);
    v3 = bnet_HttpResponse_GetCode(a3);
    v5 = bnet_StatusCodeToUslError(v1,v3);
    if (bnet_HttpResponse_HasError(a3) != '\0') {
        return Finish(v5);
    }
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(a3),"resent",&resent) != 0) {
        ReportError("\"resent\" not found in JSON");
        return Finish(0x2000000000005);
    }
    if (!resent) {
        return Finish(0x4000000000030);
    }
    Result_FUN_14265f0a0 *pending = (Result_FUN_14265f0a0 *)((uint8_t *)this + 0x22648);
    *(uint64_t *)(pending->data + 0x18) = v5;
    return *pending;
}
}   // namespace f4m_14265f0a0

// @f4 0x14265f1b0
// ?BuildUrl@?A0x96e38446@bnet@@YA?AVUrl@2@PEBD@Z
namespace f4m_14265f1c0 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ResendVerification
{
// src: PDB 1.10.155 0x14265f1c0
Url BuildUrl(const char* account)
{
    Url url("/accounts/resend_verification");
    bnet_Url_AppendPath(&url, account);
    return url;
}
}
}
}   // namespace f4m_14265f1c0
