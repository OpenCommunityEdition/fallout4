#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14263f570
// ??0UgcUpdateReleaseNoteRequest@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@PEBD22V?$Optional@PEBD$00@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14263f580 {
struct OptionalCharPtr {
    const char* value;
    bool has;
    OptionalCharPtr();
    OptionalCharPtr(const OptionalCharPtr&);
    ~OptionalCharPtr() { if (has) has = false; }
};

// src: PC_PDB_2019 0x14260aed0
struct _FUN_14260aed0
{
    _FUN_14260aed0(unsigned, const void*, const void*, unsigned, const void*, bool);
    virtual ~_FUN_14260aed0();
};

// The first declared-only destructor gives the construction an unwind state.
struct UnwindBase_14263f580 { ~UnwindBase_14263f580(); };

namespace bnet {
// src: PC_PDB_2019 0x14263f580
struct UgcUpdateReleaseNoteRequest : UnwindBase_14263f580, _FUN_14260aed0
{
    unsigned char pad[0x215d0];
    struct Params {} params;
    UgcUpdateReleaseNoteRequest(const void* user, const void* global, const char* contentId,
                                const char* noteId, const char* note, OptionalCharPtr version,
                                const void* callback);
};
}

extern "C" void bnet_BaseHttpRequest_AddBNETKey(void*);
extern "C" void bnet_BaseHttpRequest_AddFingerprint(void*);
extern "C" void bnet_BaseHttpRequest_AddContentType(void*, const char*);
extern "C" void bnet_BaseHttpRequest_AddUserToken(void*, const void*, bool);
extern "C" void impl_JsonBuilder_ObjectBegin(void*);
extern "C" void impl_JsonBuilder_AddKeyValue(void*, const char*, const void*);
extern "C" unsigned bnet_ConversionUtil_ToInt(const void*);
extern "C" void impl_JsonBuilder_AddKeyValue_2(void*, const char*, unsigned);
extern "C" void impl_JsonBuilder_ObjectEnd(void*);
extern unsigned char DAT_143057368[];

bnet::UgcUpdateReleaseNoteRequest::UgcUpdateReleaseNoteRequest(
    const void* user, const void* global, const char* contentId,
    const char* noteId, const char* note, OptionalCharPtr version, const void* callback)
    : UnwindBase_14263f580(),
      _FUN_14260aed0(6, global, "/ugc-content/update-release-note", 2, callback, false)
{
    __nop();
    *(void**)this = DAT_143057368;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_BaseHttpRequest_AddUserToken(this, user, true);
    void* params = &this->params;
    impl_JsonBuilder_ObjectBegin(params);
    impl_JsonBuilder_AddKeyValue(params, "content_id", contentId);
    impl_JsonBuilder_AddKeyValue_2(params, "note_id", bnet_ConversionUtil_ToInt(noteId));
    impl_JsonBuilder_AddKeyValue(params, "note", note);
    if (version.has)
        impl_JsonBuilder_AddKeyValue(params, "version_name", version.value);
    impl_JsonBuilder_ObjectEnd(params);
    __nop();
}
}   // namespace f4m_14263f580

// @f4 0x14263f6a0
// ??1UgcUpdateReleaseNoteRequest@bnet@@UEAA@XZ
namespace f4m_14263f6b0 {
struct Member_14263f6b0 {
    ~Member_14263f6b0();   // 0x14260c2a0
};

struct Base_14263f6b0 {
    virtual ~Base_14263f6b0();   // 0x14260c030
};

struct HttpRequest_14263f6b0 : public Base_14263f6b0 {
    char unk08[0x215d0];
    Member_14263f6b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263f6b0();
};

// src: PDB 1.10.155
HttpRequest_14263f6b0::~HttpRequest_14263f6b0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263f6b0

// @f4 0x14263f700
// ??_GUgcUpdateReleaseNoteRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263f710 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263f710 {
    ~Member_14263f710();   // 0x14260c2a0
};

struct Base_14263f710 {
    virtual ~Base_14263f710();   // 0x14260c030
};

struct HttpRequest_14263f710 : public Base_14263f710 {
    char unk08[0x215d0];
    Member_14263f710 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263f710() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263f710(HttpRequest_14263f710* p, unsigned int flags) {
    p->HttpRequest_14263f710::~HttpRequest_14263f710();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263f710

// @f4 0x14263f780
// ?ApplyResponse@UgcUpdateReleaseNoteRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14263f790 {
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
void* bnet_UgcUpdateReleaseNoteRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_14263f790
