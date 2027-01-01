#include "f4_common.h"


// @f4 0x1426c4b60
// ??1AccountUnlinkingRequest@bnet@@UEAA@XZ
namespace f4m_1426c4b70 {
struct Member_1426c4b70 {
    ~Member_1426c4b70();   // 0x14260c2a0
};

struct Base_1426c4b70 {
    virtual ~Base_1426c4b70();   // 0x14260c030
};

struct HttpRequest_1426c4b70 : public Base_1426c4b70 {
    char unk08[0x215d0];
    Member_1426c4b70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c4b70();
};

// src: PDB 1.10.155
HttpRequest_1426c4b70::~HttpRequest_1426c4b70() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c4b70

// @f4 0x1426c4bc0
// ??_GAccountUnlinkingRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426c4bd0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_1426c4bd0 {
    ~Member_1426c4bd0();   // 0x14260c2a0
};

struct Base_1426c4bd0 {
    virtual ~Base_1426c4bd0();   // 0x14260c030
};

struct HttpRequest_1426c4bd0 : public Base_1426c4bd0 {
    char unk08[0x215d0];
    Member_1426c4bd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426c4bd0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c4bd0(HttpRequest_1426c4bd0* p, unsigned int flags) {
    p->HttpRequest_1426c4bd0::~HttpRequest_1426c4bd0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_1426c4bd0

// @f4 0x1426c4c40
// ?ApplyResponse@AccountUnlinkingRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_1426c4c50 {
namespace bnet
{
struct HttpResponse;
struct ErrorInfo;

struct RequestResultData {
    char unknown00[0x18];
    ErrorInfo* error;
};

struct RequestResult;
void impl_UniquePtrFactory_StaticCast(RequestResult* out, const RequestResult* source);

struct RequestResult {
    RequestResultData* data;

    RequestResult(const RequestResult& other) { impl_UniquePtrFactory_StaticCast(this, &other); }
};

struct AccountUnlinkingRequest;

void bnet_HttpRequest_SetResponseInfo(AccountUnlinkingRequest* request, HttpResponse* response, HttpResponse* responseAgain, void* extra, int flags);
int bnet_HttpResponse_GetCode(HttpResponse* response);
ErrorInfo* bnet_StatusCodeToUslError(int status, int code);
bool bnet_HttpResponse_HasError(HttpResponse* response);

struct AccountUnlinkingRequest {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual RequestResult HandleSuccess(ErrorInfo* error);

    RequestResult OnResponse(HttpResponse* response, void* extra);

    char unknown08[0x22640];
    RequestResult result;
};

struct HttpResponse {
    uint32_t unknown00;
    int status;
};

// src: RTTI bnet::AccountUnlinkingRequest (vtable slot 3), reasoned name: handles the HTTP response
RequestResult AccountUnlinkingRequest::OnResponse(HttpResponse* response, void* extra)
{
    bnet_HttpRequest_SetResponseInfo(this, response, response, extra, 0);
    int status = response->status;
    int code = bnet_HttpResponse_GetCode(response);
    ErrorInfo* error = bnet_StatusCodeToUslError(status, code);
    if (bnet_HttpResponse_HasError(response))
        return HandleSuccess(error);
    result.data->error = error;
    return result;
}
}
}   // namespace f4m_1426c4c50

// @f4 0x1426c4ce0
// ?GetAdditionalInfo@AccountUnlinkingRequest@bnet@@MEBAPEBDHH@Z
namespace f4m_1426c4cf0 {
struct Object_6c4cf0;
struct Object2_6c4cf0;

struct Object_6c4cf0
{
    uint8_t pad0[0x22648];
    Object2_6c4cf0* m22648;
};

struct Object2_6c4cf0
{
    uint8_t pad0[0x248];
    unsigned char m248;
};

const char* bnet_BaseHttpRequest_GetAdditionalInfo(Object_6c4cf0*, int, void*);

const void* bnet_AccountUnlinkingRequest_GetAdditionalInfo(Object_6c4cf0* apArg1, int apArg2, void* apArg3)
{
    bool is194 = false;
    switch (apArg2)
    {
    case 0x191:
        return "Possible causes:\012    - Invalid or missing X-Client-API-key header\012    - Invalid X-Access-Token header\012";
    case 0x194:
        is194 = true;
        break;
    }
    if (is194)
    {
        return "Possible causes:\012    - External Authentication scheme not linked\012";
    }
    if (apArg1->m22648 != 0)
    {
        return &apArg1->m22648->m248;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1426c4cf0
