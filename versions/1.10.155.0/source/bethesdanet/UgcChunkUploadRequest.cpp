#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <xutility>

// @f4 0x142698740
// ??1UgcChunkUploadRequest@bnet@@UEAA@XZ
namespace f4m_142698750 {
struct Member_142698750 {
    ~Member_142698750();   // 0x14260c2a0
};

struct Base_142698750 {
    virtual ~Base_142698750();   // 0x14260c030
};

struct HttpRequest_142698750 : public Base_142698750 {
    char unk08[0x215d0];
    Member_142698750 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_142698750();
};

// src: PDB 1.10.155
HttpRequest_142698750::~HttpRequest_142698750() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142698750

// @f4 0x1426987a0
// ??_GUgcChunkUploadRequest@bnet@@UEAAPEAXI@Z
namespace f4m_1426987b0 {

void FreeDefaultAlignedAllocation(void* block);

struct HttpRequestBase {
    virtual ~HttpRequestBase();

    char pad08[0x215d0];
};

struct JsonBuilder {
    ~JsonBuilder();

    char data[0x1070];
};

struct Target : HttpRequestBase {
    virtual ~Target()
    {
        if (callbackFunction)
            callbackFunction(callbackArgument);
        callbackArgument = 0;
    }

    JsonBuilder jsonBuilder;             // +0x215d8
    void* callbackArgument;              // +0x22648
    void (*callbackFunction)(void*);     // +0x22650
};

Target* FUN_1426987a0(Target* self, int flag)
{
    self->Target::~Target();
    if (flag & 1)
        FreeDefaultAlignedAllocation(self);
    return self;
}

}   // namespace f4m_1426987b0

// @f4 0x142698820
// ?ApplyResponse@UgcChunkUploadRequest@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@2@$$QEAVHttpResponse@2@@Z
namespace f4m_142698830 {
namespace bnet {

struct HttpResponse {
    uint32_t unk00;
    uint32_t statusCode;
};

struct UploadState {
    char pad00[0x10];
    bool started;
    char pad11[7];
    uint64_t uploadId;
    uint64_t result;
};

struct JsonValue;
struct ResultCode;

class UgcChunkedUploadInitiationRequest {
public:
    virtual void callback0();
    virtual void callback1();
    virtual void callback2();
    virtual void callback3();
    virtual void SetResult(ResultCode* result, uint64_t value);
    virtual void callback5();
    virtual void SetError(const char* message);

    ResultCode* bnet_UgcChunkUploadRequest_ApplyResponse(ResultCode* result, HttpResponse* response, uint64_t extra);

    char field_8[0x22640];
    UploadState* state;
};

} // namespace bnet

extern "C" void bnet_HttpRequest_SetResponseInfo(bnet::UgcChunkedUploadInitiationRequest* request, bnet::HttpResponse* response, bnet::HttpResponse* source, uint64_t context, int flags);
extern "C" int bnet_HttpResponse_GetCode(bnet::HttpResponse* response);
extern "C" uint64_t bnet_StatusCodeToUslError(uint32_t status, int code);
extern "C" char bnet_HttpResponse_HasError(bnet::HttpResponse* response);
extern "C" bnet::JsonValue* bnet_HttpResponse_GetData(bnet::HttpResponse* response);
extern "C" int bnet_ElementNode_GetNode(bnet::JsonValue* json, const char* name, bnet::JsonValue** out);
extern "C" int bnet_ElementNode_GetUnsignedLongLong(bnet::JsonValue* json, const char* name, uint64_t* out);
extern "C" void impl_UniquePtrFactory_StaticCast(bnet::ResultCode* result, bnet::UploadState** slot);

extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_14306aa18[];
extern const char DAT_14306ada8[];

// src: PDB 1.10.155
bnet::ResultCode* bnet::UgcChunkedUploadInitiationRequest::bnet_UgcChunkUploadRequest_ApplyResponse(ResultCode* result, HttpResponse* response, uint64_t extra)
{
    uint64_t context = extra;
    bnet_HttpRequest_SetResponseInfo(this, response, response, context, 0);
    uint32_t status = response->statusCode;
    uint64_t handle = bnet_StatusCodeToUslError(status, bnet_HttpResponse_GetCode(response));
    if (bnet_HttpResponse_HasError(response)) {
        SetResult(result, handle);
        return result;
    }
    JsonValue* platform;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(response), DAT_143052be8, &platform)) {
        SetError(DAT_143052c00);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    uint64_t outValue;
    if (bnet_ElementNode_GetUnsignedLongLong(platform, DAT_14306aa18, &outValue)) {
        SetError(DAT_14306ada8);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    UploadState** slot = &state;
    (*slot)->result = handle;
    UploadState* current = *slot;
    current->started = true;
    current->uploadId = outValue;
    impl_UniquePtrFactory_StaticCast(result, slot);
    return result;
}
}   // namespace f4m_142698830

// @f4 0x142698940
// ?GetBody@UgcChunkUploadRequest@bnet@@UEBAPEBEXZ
namespace f4m_142698950 {
struct Obj {
    char m_pad_0x0[0x22668];
    void* m_value;
};

void* bnet_UgcChunkUploadRequest_GetBody(Obj* self) { return self->m_value; }
}   // namespace f4m_142698950

// @f4 0x142698950
// ?GetBodySize@UgcChunkUploadRequest@bnet@@UEBA_KXZ
namespace f4m_142698960 {
struct Obj {
    char m_pad_0x0[0x22670];
    void* m_value;
};

void* bnet_UgcChunkUploadRequest_GetBodySize(Obj* self) { return self->m_value; }
}   // namespace f4m_142698960

// @f4 0x142698960
// ?format@?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEB_WZZ
namespace f4m_142698970 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142698970

// @f4 0x142698990
// ?reserve@?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426989a0 {
uint64_t std_vector_Reallocate(uint64_t, uint64_t);
uint64_t bnet_Logger_Log(uint32_t, uint64_t, uint64_t);

extern uint64_t bnet_Logger_s_logFct;
extern unsigned char DAT_142c67f50[];
extern uint32_t bnet_Logger_s_minSeverity;
extern uint32_t bnet_Logger_s_maxDetail;
extern unsigned char DAT_14303b180[];
extern unsigned char DAT_1430383c0[];

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[8];
    uint64_t field10;
};

void detail_FixedString_reserve(const ObservedLayout1* typed1, uint64_t arg2)
{
    if (!(arg2 <= 0xfd0)) {
        const uint64_t value231 = bnet_Logger_s_logFct;
        if (!(value231 == 0)) {
            const uint32_t value391 = bnet_Logger_s_minSeverity;
            if (!(static_cast<int32_t>(value391) > static_cast<int32_t>(4))) {
                const uint32_t value481 = bnet_Logger_s_maxDetail;
                if (!(static_cast<int32_t>(value481) < static_cast<int32_t>(0))) {
                    bnet_Logger_Log(4, reinterpret_cast<uintptr_t>(DAT_1430383c0), reinterpret_cast<uintptr_t>(DAT_14303b180));
                }
            }
        }
        const uint64_t value811 = typed1->field10;
        const uint64_t value851 = typed1->field0;
        if (!(static_cast<uint64_t>((static_cast<int64_t>((value811 - value851)) >> 1)) >= arg2)) {
            if (!(arg2 <= 0x7fffffffffffffffULL)) {
                std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
            } else {
                std_vector_Reallocate(reinterpret_cast<uintptr_t>(typed1), arg2);
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_1426989a0

// @f4 0x142698a30
// ?reserve@?$vector@_WV?$StdAllocator@_W@_impl@bnet@@@std@@QEAAX_K@Z
namespace f4m_142698a40 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_142698a40 {
    uint16_t* first;
    uint16_t* last;
    uint16_t* end;
};
void std_vector_Reallocate(Vector_142698a40* vector, size_t count);

// Reserves room for count 16-bit elements.
void std_vector_reserve(Vector_142698a40* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_142698a40

// @f4 0x142698a70
// ?vFormat@?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAHPEB_WPEAD@Z
namespace f4m_142698a80 {
// Formats into a caller buffer of count characters (count 0 only measures).
int impl_StringUtil_vsnwprintf(wchar_t* buffer, size_t count, const wchar_t* format, va_list args);

struct WideFixedString
{
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
    size_t length;
    wchar_t local[0xfd0];

    size_t Capacity() const { return end - first; }
    size_t MaxLength() const { return Capacity() != 0 ? Capacity() - 1 : 0xfcf; }
    wchar_t* Data() { return Capacity() != 0 ? first : local; }

    void detail_FixedString_reserve(size_t count);
    int detail_FixedString_vFormat(const wchar_t* format, va_list args);
};

int WideFixedString::detail_FixedString_vFormat(const wchar_t* format, va_list args)
{
    int result = impl_StringUtil_vsnwprintf(0, 0, format, args);
    if (result >= 0)
    {
        size_t required = result;
        if (required > MaxLength())
        {
            detail_FixedString_reserve(required + 1);
        }
        result = impl_StringUtil_vsnwprintf(Data(), MaxLength() + 1, format, args);
        if (result >= 0 && static_cast<size_t>(result) <= MaxLength())
        {
            length = result;
        }
        else
        {
            length = MaxLength();
            result = -1;
        }
    }
    return result;
}
}   // namespace f4m_142698a80
