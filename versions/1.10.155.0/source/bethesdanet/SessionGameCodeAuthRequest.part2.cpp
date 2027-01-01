#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1426c38f0
// ??0GameCodeAuthRequest@Session@bnet@@QEAA@AEBVGlobalInfo@2@PEBD1AEBV?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@2@@Z
namespace f4m_1426c3900 {
struct GlobalInfo;

struct JsonBuilder
{
    char m_json[4096];
    char m_editionStack[24];
};

struct _FUN_1426d9f70
{
    const void* const* vftable;
    char gap_08[0x215d0];

    ~_FUN_1426d9f70();
    _FUN_1426d9f70(GlobalInfo* info, const char* url, void* callback);
};

struct GameCodeAuthRequest : _FUN_1426d9f70
{
    JsonBuilder m_builder;

    GameCodeAuthRequest(GlobalInfo& info, char* code, char* clientId, void* callback);
};

extern const void* const DAT_143070e08[];

void impl_JsonBuilder_ObjectBegin(JsonBuilder* builder);
void impl_JsonBuilder_AddKeyValue(JsonBuilder* builder, const char* key, const char* value);
void impl_JsonBuilder_ObjectEnd(JsonBuilder* builder);

// src: RTTI
GameCodeAuthRequest::GameCodeAuthRequest(GlobalInfo& info, char* code, char* clientId, void* callback)
    : _FUN_1426d9f70(&info, "/game-code-login", callback)
{
    vftable = DAT_143070e08;
    impl_JsonBuilder_ObjectBegin(&m_builder);
    impl_JsonBuilder_AddKeyValue(&m_builder, "code", code);

    if (clientId != 0 && *clientId != 0)
        impl_JsonBuilder_AddKeyValue(&m_builder, "client_id", clientId);

    impl_JsonBuilder_ObjectEnd(&m_builder);
}
}   // namespace f4m_1426c3900

// @f4 0x1426c39a0
// ??1GameCodeAuthRequest@Session@bnet@@UEAA@XZ
namespace f4m_1426c39b0 {
struct Member_1426c39b0 {
    ~Member_1426c39b0();   // 0x14260c2a0
};

struct Base_1426c39b0 {
    virtual ~Base_1426c39b0();   // 0x14260c030
};

struct HttpRequest_1426c39b0 : public Base_1426c39b0 {
    char unk08[0x215d0];
    Member_1426c39b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c39b0();
};

// src: PDB 1.10.155
HttpRequest_1426c39b0::~HttpRequest_1426c39b0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c39b0

// @f4 0x1426c3a00
// ??_GGameCodeAuthRequest@Session@bnet@@UEAAPEAXI@Z
namespace f4m_1426c3a10 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c3a10 {
    ~Member_1426c3a10();   // 0x14260c2a0
};

struct Base_1426c3a10 {
    virtual ~Base_1426c3a10();   // 0x14260c030
};

struct HttpRequest_1426c3a10 : public Base_1426c3a10 {
    char unk08[0x215d0];
    Member_1426c3a10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c3a10() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c3a10(HttpRequest_1426c3a10* p, unsigned int flags) {
    p->HttpRequest_1426c3a10::~HttpRequest_1426c3a10();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c3a10
