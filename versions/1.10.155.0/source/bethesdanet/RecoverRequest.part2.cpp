#include "f4_common.h"
#include <stdint.h>

// @f4 0x14265ea40
// ??0RecoverPasswordRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14265ea50 {
namespace bnet_HttpRequest_ctor {

struct JsonWriter {
    uint8_t ucPad00[0x08];
};

class HttpRequestBase {
public:
    uint8_t ucPad08[0x215d0];
    JsonWriter kWriter;

    HttpRequestBase(
        uint32_t auiMethod,
        const char* apHost,
        const char* apPath,
        uint32_t auiFlag1,
        const char* apToken,
        bool abFlag2);
    virtual ~HttpRequestBase();
};

}  // namespace bnet_HttpRequest_ctor

void bnet_BaseHttpRequest_AddBNETorBEAMKey(bnet_HttpRequest_ctor::HttpRequestBase* apThis);
void bnet_BaseHttpRequest_AddContentType(bnet_HttpRequest_ctor::HttpRequestBase* apThis, const char* apContentType);
void impl_JsonBuilder_ObjectBegin(bnet_HttpRequest_ctor::JsonWriter* apWriter);
void impl_JsonBuilder_AddKeyValue(bnet_HttpRequest_ctor::JsonWriter* apWriter, const char* apKey, const char* apValue);
void impl_JsonBuilder_ObjectEnd(bnet_HttpRequest_ctor::JsonWriter* apWriter);

namespace bnet {

// src: RTTI ??_7RecoverPasswordRequest@bnet@@6B@
class RecoverPasswordRequest : public bnet_HttpRequest_ctor::HttpRequestBase {
public:
    RecoverPasswordRequest(const char* apHost, const char* apUsername, const char* apToken);
    virtual ~RecoverPasswordRequest();
};

RecoverPasswordRequest::RecoverPasswordRequest(
    const char* apHost,
    const char* apUsername,
    const char* apToken)
    : HttpRequestBase(1, apHost, "/accounts/recover/password", 1, apToken, false) {
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    impl_JsonBuilder_ObjectBegin(&kWriter);
    impl_JsonBuilder_AddKeyValue(&kWriter, "username", apUsername);
    impl_JsonBuilder_ObjectEnd(&kWriter);
}

}  // namespace bnet
}   // namespace f4m_14265ea50

// @f4 0x14265eaf0
// ??0RecoverUsernameRequest@bnet@@QEAA@AEBVGlobalInfo@1@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14265eb00 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet_HttpRequest_ctor {

struct JsonWriter {
    uint8_t ucPad00[0x08];
};

class HttpRequestBase {
public:
    uint8_t ucPad08[0x215d0];
    JsonWriter kWriter;

    HttpRequestBase(
        uint32_t auiMethod,
        const char* apHost,
        const char* apPath,
        uint32_t auiFlag1,
        const char* apToken,
        bool abFlag2);
    virtual ~HttpRequestBase();
};

}  // namespace bnet_HttpRequest_ctor

void bnet_BaseHttpRequest_AddBNETorBEAMKey(bnet_HttpRequest_ctor::HttpRequestBase* apThis);
void bnet_BaseHttpRequest_AddContentType(bnet_HttpRequest_ctor::HttpRequestBase* apThis, const char* apContentType);
void impl_JsonBuilder_ObjectBegin(bnet_HttpRequest_ctor::JsonWriter* apWriter);
void impl_JsonBuilder_AddKeyValue(bnet_HttpRequest_ctor::JsonWriter* apWriter, const char* apKey, const char* apValue);
void impl_JsonBuilder_ObjectEnd(bnet_HttpRequest_ctor::JsonWriter* apWriter);

namespace bnet {

// src: RTTI ??_7RecoverPasswordRequest@bnet@@6B@
class RecoverUsernameRequest : public bnet_HttpRequest_ctor::HttpRequestBase {
public:
    RecoverUsernameRequest(const char* apHost, const char* apUsername, const char* apToken);
    virtual ~RecoverUsernameRequest();
};

RecoverUsernameRequest::RecoverUsernameRequest(
    const char* apHost,
    const char* apUsername,
    const char* apToken)
    : HttpRequestBase(1, apHost, "/accounts/recover/username", 1, apToken, false) {
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    impl_JsonBuilder_ObjectBegin(&kWriter);
    impl_JsonBuilder_AddKeyValue(&kWriter, "email_address", apUsername);
    impl_JsonBuilder_ObjectEnd(&kWriter);
}

}  // namespace bnet
}   // namespace f4m_14265eb00

// @f4 0x14265eba0
// ??1RecoverPasswordRequest@bnet@@UEAA@XZ
namespace f4m_14265ebb0 {
struct Member_14265ebb0 {
    ~Member_14265ebb0();   // 0x14260c2a0
};

struct Base_14265ebb0 {
    virtual ~Base_14265ebb0();   // 0x14260c030
};

struct HttpRequest_14265ebb0 : public Base_14265ebb0 {
    char unk08[0x215d0];
    Member_14265ebb0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265ebb0();
};

// src: PDB 1.10.155
HttpRequest_14265ebb0::~HttpRequest_14265ebb0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265ebb0

// @f4 0x14265ec00
// ??1RecoverUsernameRequest@bnet@@UEAA@XZ
namespace f4m_14265ec10 {
struct Member_14265ec10 {
    ~Member_14265ec10();   // 0x14260c2a0
};

struct Base_14265ec10 {
    virtual ~Base_14265ec10();   // 0x14260c030
};

struct HttpRequest_14265ec10 : public Base_14265ec10 {
    char unk08[0x215d0];
    Member_14265ec10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265ec10();
};

// src: PDB 1.10.155
HttpRequest_14265ec10::~HttpRequest_14265ec10() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265ec10

// @f4 0x14265ec60
// ??_GRecoverPasswordRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14265ec70 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14265ec70 {
    ~Member_14265ec70();   // 0x14260c2a0
};

struct Base_14265ec70 {
    virtual ~Base_14265ec70();   // 0x14260c030
};

struct HttpRequest_14265ec70 : public Base_14265ec70 {
    char unk08[0x215d0];
    Member_14265ec70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265ec70() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265ec70(HttpRequest_14265ec70* p, unsigned int flags) {
    p->HttpRequest_14265ec70::~HttpRequest_14265ec70();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14265ec70

// @f4 0x14265ece0
// ??_GRecoverUsernameRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14265ecf0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14265ecf0 {
    ~Member_14265ecf0();   // 0x14260c2a0
};

struct Base_14265ecf0 {
    virtual ~Base_14265ecf0();   // 0x14260c030
};

struct HttpRequest_14265ecf0 : public Base_14265ecf0 {
    char unk08[0x215d0];
    Member_14265ecf0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14265ecf0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265ecf0(HttpRequest_14265ecf0* p, unsigned int flags) {
    p->HttpRequest_14265ecf0::~HttpRequest_14265ecf0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14265ecf0

// @f4 0x14265ed60
// ?ApplyResponse@RecoverPasswordRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14265ed70 {
// src: RTTI (bnet::RecoverPasswordRequest, virtual function slot 3)

struct bnet_RecoverPasswordResult {
    void* object;
    void* owner;
};

struct bnet_RecoverPasswordSource {
    uint8_t unknown00[4];
    uint32_t field04;
};

struct bnet_RecoverPasswordResponse {
    uint8_t unknown00[0x18];
    uint64_t handle;
};

class bnet_RecoverPasswordRequest {
public:
    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void SendResult(bnet_RecoverPasswordResult* result, uint64_t handle);

    uint8_t unknown00[0x22648 - 8];
    bnet_RecoverPasswordResponse* response;
    bnet_RecoverPasswordResponse* owner;
};

void bnet_HttpRequest_SetResponseInfo(bnet_RecoverPasswordRequest* self, bnet_RecoverPasswordSource* source,
                   bnet_RecoverPasswordSource* source2, void* context, int flags);
uint32_t bnet_HttpResponse_GetCode(bnet_RecoverPasswordSource* source);
uint64_t bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
bool bnet_HttpResponse_HasError(bnet_RecoverPasswordSource* source);

bnet_RecoverPasswordResult* bnet_RecoverPasswordRequest_ApplyResponse(bnet_RecoverPasswordRequest* self,
                                          bnet_RecoverPasswordResult* result,
                                          bnet_RecoverPasswordSource* source,
                                          void* context)
{
    bnet_HttpRequest_SetResponseInfo(self, source, source, context, 0);

    uint32_t id = source->field04;
    uint32_t value = bnet_HttpResponse_GetCode(source);
    uint64_t handle = bnet_StatusCodeToUslError(id, value);

    if (bnet_HttpResponse_HasError(source)) {
        self->SendResult(result, handle);
    } else {
        self->response->handle = handle;
        result->object = self->response;
        result->owner = self->owner;
        self->response = 0;
        self->owner = 0;
    }

    return result;
}
}   // namespace f4m_14265ed70

// @f4 0x14265ee20
// ?ApplyResponse@RecoverUsernameRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_14265ee30 {
// src: RTTI (bnet::RecoverPasswordRequest, virtual function slot 3)

struct bnet_RecoverPasswordResult {
    void* object;
    void* owner;
};

struct bnet_RecoverPasswordSource {
    uint8_t unknown00[4];
    uint32_t field04;
};

struct bnet_RecoverPasswordResponse {
    uint8_t unknown00[0x18];
    uint64_t handle;
};

class bnet_RecoverPasswordRequest {
public:
    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void SendResult(bnet_RecoverPasswordResult* result, uint64_t handle);

    uint8_t unknown00[0x22648 - 8];
    bnet_RecoverPasswordResponse* response;
    bnet_RecoverPasswordResponse* owner;
};

void bnet_HttpRequest_SetResponseInfo(bnet_RecoverPasswordRequest* self, bnet_RecoverPasswordSource* source,
                   bnet_RecoverPasswordSource* source2, void* context, int flags);
uint32_t bnet_HttpResponse_GetCode(bnet_RecoverPasswordSource* source);
uint64_t bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
bool bnet_HttpResponse_HasError(bnet_RecoverPasswordSource* source);

bnet_RecoverPasswordResult* bnet_RecoverUsernameRequest_ApplyResponse(bnet_RecoverPasswordRequest* self,
                                          bnet_RecoverPasswordResult* result,
                                          bnet_RecoverPasswordSource* source,
                                          void* context)
{
    bnet_HttpRequest_SetResponseInfo(self, source, source, context, 0);

    uint32_t id = source->field04;
    uint32_t value = bnet_HttpResponse_GetCode(source);
    uint64_t handle = bnet_StatusCodeToUslError(id, value);

    if (bnet_HttpResponse_HasError(source)) {
        self->SendResult(result, handle);
    } else {
        self->response->handle = handle;
        result->object = self->response;
        result->owner = self->owner;
        self->response = 0;
        self->owner = 0;
    }

    return result;
}
}   // namespace f4m_14265ee30
