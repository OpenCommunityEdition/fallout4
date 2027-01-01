#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14263e070
// ??0UgcRateRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBDHAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14263e080 {
extern const char* bnet_UgcRateRequest_ENDPOINT;

struct RequestBase_14260aed0 {
    void bnet_HttpRequest_ctor(int kind, void* session, const char* host, int secure, void* options, bool flag);
};

void bnet_BaseHttpRequest_AddBNETKey(void* request);
void bnet_BaseHttpRequest_AddFingerprint(void* request);
void bnet_BaseHttpRequest_AddUserToken(void* request, const char* url, bool value);
void bnet_BaseHttpRequest_AddContentType(void* request, const char* contentType);
void impl_JsonBuilder_ObjectBegin(void* writer);
void impl_JsonBuilder_AddKeyValue(void* writer, const char* key, const char* value);
void impl_JsonBuilder_AddKeyValue_2(void* writer, const char* key, int value);
void impl_JsonBuilder_ObjectEnd(void* writer);

namespace bnet {

class __declspec(novtable) Request {
public:
    Request(int kind, void* session, const char* host, int secure, void* options, bool flag)
    {
        reinterpret_cast<RequestBase_14260aed0*>(this)->bnet_HttpRequest_ctor(kind, session, host, secure, options, flag);
    }
    virtual ~Request();
    char pad[0x215d0];
    char writer[0x10];
};

class UgcRateRequest : public Request {
public:
    UgcRateRequest(const char* url, void* session, const char* contentId, int rating, void* options);
    virtual ~UgcRateRequest();
};

// src: reasoned name (bnet UgcRateRequest vtable store)
UgcRateRequest::UgcRateRequest(const char* url, void* session, const char* contentId, int rating, void* options)
    : Request(6, session, bnet_UgcRateRequest_ENDPOINT, 1, options, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, url, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    impl_JsonBuilder_ObjectBegin(writer);
    impl_JsonBuilder_AddKeyValue(writer, "content_id", contentId);
    impl_JsonBuilder_AddKeyValue_2(writer, "rating", rating);
    impl_JsonBuilder_ObjectEnd(writer);
}

}
}   // namespace f4m_14263e080

// @f4 0x14263e160
// ??1UgcRateRequest@bnet@@UEAA@XZ
namespace f4m_14263e170 {
struct Member_14263e170 {
    ~Member_14263e170();   // 0x14260c2a0
};

struct Base_14263e170 {
    virtual ~Base_14263e170();   // 0x14260c030
};

struct HttpRequest_14263e170 : public Base_14263e170 {
    char unk08[0x215d0];
    Member_14263e170 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263e170();
};

// src: PDB 1.10.155
HttpRequest_14263e170::~HttpRequest_14263e170() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263e170

// @f4 0x14263e1c0
// ??_GUgcRateRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263e1d0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263e1d0 {
    ~Member_14263e1d0();   // 0x14260c2a0
};

struct Base_14263e1d0 {
    virtual ~Base_14263e1d0();   // 0x14260c030
};

struct HttpRequest_14263e1d0 : public Base_14263e1d0 {
    char unk08[0x215d0];
    Member_14263e1d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263e1d0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263e1d0(HttpRequest_14263e1d0* p, unsigned int flags) {
    p->HttpRequest_14263e1d0::~HttpRequest_14263e1d0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263e1d0

// @f4 0x14263e240
// ?ApplyResponse@UgcRateRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14263e250 {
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
void* bnet_UgcRateRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_14263e250
