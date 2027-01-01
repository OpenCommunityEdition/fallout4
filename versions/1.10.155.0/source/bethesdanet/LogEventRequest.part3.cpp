#include "f4_common.h"
#include <new>
#include <vector>
#include <stdarg.h>
#include <cstdint>
#include <cstdarg>
#include <stdint.h>

// @f4 0x142676f60
// ??1LogEventRequest@EventLog@bnet@@UEAA@XZ
namespace f4m_142676f70 {
namespace bnet_std { struct void_t; }
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();
        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
        char pad2[0x22668 - 0x22658];
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    class HttpRequestOwner_FUN_142676f70 : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >
    {
    public:
        void EventLog_LogEventRequest_dtor();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_FUN_142676f70::EventLog_LogEventRequest_dtor()
    {
        if (extraBegin)
        {
            DAT_1465a34c0(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace f4m_142676f70

// @f4 0x142676ff0
// ??_GLogEventRequest@EventLog@bnet@@UEAAPEAXI@Z
namespace f4m_142677000 {
void EventLog_LogEventRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142676ff0(void* apArg1, int apArg2)
{
    EventLog_LogEventRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142677000

// @f4 0x142677020
// ?ApplyResponse@LogEventRequest@EventLog@bnet@@UEAA?AV?$UniquePtr@VBaseCallback@bnet@@@3@$$QEAVHttpResponse@3@@Z
namespace f4m_142677030 {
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
void* EventLog_LogEventRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
}   // namespace f4m_142677030

// @f4 0x142677100
// ?BuildUrl@?A0xf7f32a45@EventLog@bnet@@YA?AVUrl@3@PEBD0@Z
namespace f4m_142677110 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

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
namespace EventLog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CollectLogDataFile
{
// src: PDB 1.10.155 0x142677110
Url BuildUrl(const char* signatureHash, const char* productId)
{
    Url url("/log/v3/collect_logdata");
    bnet_Url_AppendQuery(&url, "signature_hash", signatureHash);
    if (productId && *productId)
        bnet_Url_AppendQuery(&url, "product_id", productId);
    return url;
}
}
}
}
}   // namespace f4m_142677110

// @f4 0x142677350
// ?GetEndpoint@LogEventRequest@EventLog@bnet@@UEBAPEB_WXZ
namespace f4m_142677360 {
struct WideStringStorage
{
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t unk18;
    wchar_t inlineBuffer[1];

    ptrdiff_t capacity() const { return limit - begin; }
};

struct RequestStorage
{
    unsigned char unk00[0x22668];
    WideStringStorage text;
};

// src: inferred from the wide-character buffer and its capacity
const wchar_t* EventLog_LogEventRequest_GetEndpoint(const RequestStorage* request)
{
    const WideStringStorage& text = request->text;
    return static_cast<size_t>(text.capacity()) > 0 ? text.begin : text.inlineBuffer;
}
}   // namespace f4m_142677360

// @f4 0x142677370
// ?IsUsingDynamicBuffer@?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEBA_NXZ
namespace f4m_142677380 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool detail_FixedString_IsUsingDynamicBuffer() const;
};

// True once the cursor has moved from where it started.
bool Cursor::detail_FixedString_IsUsingDynamicBuffer() const
{
    return current - start != 0;
}
}   // namespace f4m_142677380

// @f4 0x142677380
// ?Reset@?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@IEAAXXZ
namespace f4m_142677390 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void detail_FixedString_Reset(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_142677390

// @f4 0x1426773a0
// ?c_str@?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBAPEBDXZ
namespace f4m_1426773b0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* detail_FixedString_c_str(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1426773b0

// @f4 0x1426773b0
// ?capacity@?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBA_KXZ
namespace f4m_1426773c0 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr13(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x13;
}
}   // namespace f4m_1426773c0

// @f4 0x1426773d0
// ?data@?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAPEADXZ
namespace f4m_1426773e0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* detail_FixedString_data(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1426773e0

// @f4 0x1426773e0
// ?format@?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1426773f0 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426773f0

// @f4 0x142677410
// ?reserve@?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_142677420 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142683cf0 {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log(int level, const char* file, const char* message);
void std_vector_Reallocate(Bytes_142683cf0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x14.
void detail_FixedString_reserve(Bytes_142683cf0* bytes, size_t count)
{
    if (count > 0x14) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate(bytes, count);
        }
    }
}
}   // namespace f4m_142677420

// @f4 0x1426774a0
// ?vFormat@?$FixedString@D$0BE@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAHPEBDPEAD@Z
namespace f4m_1426774b0 {
extern int impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426774b0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x14];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x13);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void detail_FixedString_reserve(DynFixedString_1426774b0* self, size_t needed);

int DynFixedString_1426774b0::FormatV(const char* fmt, va_list args) {
    int needed = impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            detail_FixedString_reserve(this, neededSize + 1);
        }
        int written = impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426774b0
