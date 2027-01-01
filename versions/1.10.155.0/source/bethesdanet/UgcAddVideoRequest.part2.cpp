#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>

// @f4 0x142628ee0
// ??0UgcAddVideoRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD2AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_142628ef0 {
struct Headers_142628ef0 { char pad[1]; };

namespace bnet {
struct UgcRequestBase_FUN_14260aed0 {
    UgcRequestBase_FUN_14260aed0(int kind, void* p, const char* path, int flag, void* extra, bool b);
    virtual void v0();
    virtual ~UgcRequestBase_FUN_14260aed0();
    char pad[0x215d8 - 8];
    Headers_142628ef0 headers;
};

void bnet_BaseHttpRequest_AddBNETKey(void* r);
void bnet_BaseHttpRequest_AddFingerprint(void* r);
void bnet_BaseHttpRequest_AddUserToken(void* r, void* url, bool b);
void bnet_BaseHttpRequest_AddContentType(void* r, const char* ct);
void impl_JsonBuilder_ObjectBegin(Headers_142628ef0* h);
void impl_JsonBuilder_AddKeyValue(Headers_142628ef0* h, const char* name, void* value);
void impl_JsonBuilder_ObjectEnd(Headers_142628ef0* h);

// src: RTTI
struct UgcAddVideoRequest : UgcRequestBase_FUN_14260aed0 {
    UgcAddVideoRequest(void* url, void* p, void* contentId, void* videoUrl, void* extra);
    virtual ~UgcAddVideoRequest();
};

UgcAddVideoRequest::UgcAddVideoRequest(void* url, void* p, void* contentId, void* videoUrl, void* extra)
    : UgcRequestBase_FUN_14260aed0(6, p, "/ugc-content/media/add-video", 1, extra, true)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, url, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    impl_JsonBuilder_ObjectBegin(&headers);
    impl_JsonBuilder_AddKeyValue(&headers, "content_id", contentId);
    impl_JsonBuilder_AddKeyValue(&headers, "video_url", videoUrl);
    impl_JsonBuilder_ObjectEnd(&headers);
}
}
}   // namespace f4m_142628ef0

// @f4 0x142628fd0
// ??1UgcAddVideoRequest@bnet@@UEAA@XZ
namespace f4m_142628fe0 {
struct Member_142628fe0 {
    ~Member_142628fe0();   // 0x14260c2a0
};

struct Base_142628fe0 {
    virtual ~Base_142628fe0();   // 0x14260c030
};

struct HttpRequest_142628fe0 : public Base_142628fe0 {
    char unk08[0x215d0];
    Member_142628fe0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142628fe0();
};

// src: PDB 1.10.155
HttpRequest_142628fe0::~HttpRequest_142628fe0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142628fe0

// @f4 0x142629030
// ??_GUgcAddVideoRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142629040 {
extern "C" {
    void op_delete(void* p);
}

struct Member_142629040 {
    ~Member_142629040();   // 0x14260c2a0
};

struct Base_142629040 {
    virtual ~Base_142629040();   // 0x14260c030
};

struct HttpRequest_142629040 : public Base_142629040 {
    char unk08[0x215d0];
    Member_142629040 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142629040() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142629040(HttpRequest_142629040* p, unsigned int flags) {
    p->HttpRequest_142629040::~HttpRequest_142629040();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_142629040

// @f4 0x1426290b0
// ?ApplyResponse@UgcAddVideoRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426290c0 {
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
void* bnet_UgcAddVideoRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_1426290c0
