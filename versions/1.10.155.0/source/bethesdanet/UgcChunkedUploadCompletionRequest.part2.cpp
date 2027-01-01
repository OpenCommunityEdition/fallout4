#include "f4_common.h"
#include <cstdarg>
#include <type_traits>
#include <stdint.h>
#include <new>

// @f4 0x142697720
// ??0UgcChunkedUploadCompletionRequest@bnet@@QEAA@AEBVInternalUser@1@AEBVGlobalInfo@1@_KPEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_142697730 {
extern void* bnet_UgcChunkedUploadCompletionRequest_ENDPOINT;
extern void bnet_BaseHttpRequest_AddBNETKey(void* req);
extern void bnet_BaseHttpRequest_AddFingerprint(void* req);
extern void bnet_BaseHttpRequest_AddUserToken(void* req, void* url);
extern void bnet_BaseHttpRequest_AddContentType(void* req, const char* contentType);
extern void impl_JsonBuilder_ObjectBegin(void* json);
extern void impl_JsonBuilder_AddKeyValue(void* json, const char* key, void* value);
extern void impl_JsonBuilder_AddKeyValue_2(void* json, const char* key, void* value);
extern void impl_JsonBuilder_ObjectEnd(void* json);

namespace bnet_HttpRequest_ctor {
struct HttpRequestBase {
    uint8_t data[0x215d0];
    HttpRequestBase(int method, void* arg2, void* host, int flag1, void* arg5, bool flag2);
    virtual ~HttpRequestBase();
};
} // namespace bnet_HttpRequest_ctor

namespace bnet {

class UgcChunkedUploadCompletionRequest : public bnet_HttpRequest_ctor::HttpRequestBase {
public:
    uint8_t jsonBuilder[0x10];

    // src: RTTI 0x142697730
    UgcChunkedUploadCompletionRequest(
        void* url,
        void* context,
        void* uploadId,
        void* checksum,
        void* callback);
    virtual ~UgcChunkedUploadCompletionRequest();
};

UgcChunkedUploadCompletionRequest::UgcChunkedUploadCompletionRequest(
    void* url,
    void* context,
    void* uploadId,
    void* checksum,
    void* callback)
    : HttpRequestBase(6, context, bnet_UgcChunkedUploadCompletionRequest_ENDPOINT, 1, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken(this, url);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    impl_JsonBuilder_ObjectBegin(jsonBuilder);
    impl_JsonBuilder_AddKeyValue(jsonBuilder, "upload_id", uploadId);
    impl_JsonBuilder_AddKeyValue_2(jsonBuilder, "checksum", checksum);
    impl_JsonBuilder_ObjectEnd(jsonBuilder);
}

} // namespace bnet
}   // namespace f4m_142697730

// @f4 0x142697810
// ??1UgcChunkedUploadCompletionRequest@bnet@@UEAA@XZ
namespace f4m_142697820 {
struct Member_142697820 {
    ~Member_142697820();   // 0x14260c2a0
};

struct Base_142697820 {
    virtual ~Base_142697820();   // 0x14260c030
};

struct HttpRequest_142697820 : public Base_142697820 {
    char unk08[0x215d0];
    Member_142697820 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142697820();
};

// src: PDB 1.10.155
HttpRequest_142697820::~HttpRequest_142697820() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142697820

// @f4 0x142697870
// ??_GUgcChunkedUploadCompletionRequest@bnet@@UEAAPEAXI@Z
namespace f4m_142697880 {

void FreeDefaultAlignedAllocation(void* ptr);

namespace bnet
{
struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};

struct JsonBuilder {
    ~JsonBuilder();

    char data[0x1070];
};

struct Request : HttpRequestBase {
    virtual ~Request()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};
}

// src: reasoned 0x142697880
void* FUN_142697870(bnet::Request* obj, int flags)
{
    obj->bnet::Request::~Request();
    if (flags & 1)
        FreeDefaultAlignedAllocation(obj);
    return obj;
}

}   // namespace f4m_142697880

// @f4 0x1426978f0
// ?ApplyResponse@UgcChunkedUploadCompletionRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142697900 {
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
void* bnet_UgcChunkedUploadCompletionRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_142697900
