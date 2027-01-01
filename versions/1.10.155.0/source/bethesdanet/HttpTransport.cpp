#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <algorithm>
#include <stdarg.h>
#include <cstdarg>
#include <new>

// @f4 0x1426d8870
// ??$append@$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@?$FixedString@D$0BAAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_imp
namespace f4m_1426d8880 {
struct BnetBuffer_1426d8880;
void detail_FixedString_Append(BnetBuffer_1426d8880* self, const char* data, size_t size);
struct BnetBuffer_1426d8880 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_1426d8880& Append(const BnetBuffer_1426d8880& o);
};
BnetBuffer_1426d8880& BnetBuffer_1426d8880::Append(const BnetBuffer_1426d8880& o) { size_t n = o.size; detail_FixedString_Append(this, o.Data(), n); return *this; }
}   // namespace f4m_1426d8880

// @f4 0x1426d88a0
// ??$append@$0HNA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@?$FixedString@D$0BAAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV?$FixedString@D$0HNA@$0A@$0A@V?$StdAllocator@D@
namespace f4m_1426d88b0 {
struct Source_1426d88b0 {
    char pad00[8];
    void* value;      // 08
    char member[1];   // 10
};
void detail_FixedString_Append(void* result, void* member, void* value);

// Builds the result from the source's member at +0x10 and value at +8.
void* detail_FixedString_append(void* result, Source_1426d88b0* source)
{
    detail_FixedString_Append(result, source->member, source->value);
    return result;
}
}   // namespace f4m_1426d88b0

// @f4 0x1426d88c0
// ??$append@$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@?$FixedString@D$0BAAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@AEBV?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_imp
namespace f4m_1426d88d0 {
struct BnetBuffer_1426d88d0;
void detail_FixedString_Append(BnetBuffer_1426d88d0* self, const char* data, size_t size);
struct BnetBuffer_1426d88d0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_1426d88d0& Append(const BnetBuffer_1426d88d0& o);
};
BnetBuffer_1426d88d0& BnetBuffer_1426d88d0::Append(const BnetBuffer_1426d88d0& o) { size_t n = o.size; detail_FixedString_Append(this, o.Data(), n); return *this; }
}   // namespace f4m_1426d88d0

// @f4 0x1426d8930
// ??8?$FixedString@_W$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEBA_NPEB_W@Z
namespace f4m_1426d8940 {
// Compares a 16-bit character string, terminator included, with the text this buffer holds
// (heap storage when it has any, otherwise the inline buffer). Returns true when they are equal.
size_t impl_StringUtil_CodePointLength(const uint16_t* text);
int impl_StringUtil_Compare(const uint16_t* left, const uint16_t* right, size_t count);

struct WideTextBuffer
{
    uint16_t* first;
    uint16_t* unk08;
    uint16_t* last;
    size_t length;
    uint16_t local[1];

    size_t Size() const { return last - first; }
    const uint16_t* GetText() const { return Size() > 0 ? first : local; }
    bool detail_FixedString_op_equals(const uint16_t* text) const;
};

bool WideTextBuffer::detail_FixedString_op_equals(const uint16_t* text) const
{
    return impl_StringUtil_Compare(GetText(), text, std::min(length + 1, impl_StringUtil_CodePointLength(text) + 1)) == 0;
}
}   // namespace f4m_1426d8940

// @f4 0x1426d89a0
// ??8?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEBA_NPEB_W@Z
namespace f4m_1426d89b0 {
// Compares a 16-bit character string, terminator included, with the text this buffer holds
// (heap storage when it has any, otherwise the inline buffer). Returns true when they are equal.
size_t impl_StringUtil_CodePointLength(const uint16_t* text);
int impl_StringUtil_Compare(const uint16_t* left, const uint16_t* right, size_t count);

struct WideTextBuffer
{
    uint16_t* first;
    uint16_t* unk08;
    uint16_t* last;
    size_t length;
    uint16_t local[1];

    size_t Size() const { return last - first; }
    const uint16_t* GetText() const { return Size() > 0 ? first : local; }
    bool detail_FixedString_op_equals_2(const uint16_t* text) const;
};

bool WideTextBuffer::detail_FixedString_op_equals_2(const uint16_t* text) const
{
    return impl_StringUtil_Compare(GetText(), text, std::min(length + 1, impl_StringUtil_CodePointLength(text) + 1)) == 0;
}
}   // namespace f4m_1426d89b0

// @f4 0x1426d8b60
// ?Compare@?$FixedString@_W$0DA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@AEBAHPEB_W@Z
namespace f4m_1426d8b70 {
// src: reasoned layout for a wide string with inline storage
struct WideStringBuffer {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* storageEnd;
    size_t capacity;
    wchar_t inlineBuffer[1];

    size_t allocatedCapacity() const
    {
        return static_cast<size_t>(storageEnd - begin);
    }

    wchar_t* data()
    {
        if (allocatedCapacity() > 0) {
            return begin;
        }
        return inlineBuffer;
    }
};

size_t impl_StringUtil_CodePointLength(const wchar_t* source);
void impl_StringUtil_Compare(wchar_t* destination, const wchar_t* source, size_t count);

void detail_FixedString_Compare(WideStringBuffer* buffer, const wchar_t* source)
{
    return impl_StringUtil_Compare(buffer->data(), source, std::min(buffer->capacity + 1, impl_StringUtil_CodePointLength(source) + 1));
}
}   // namespace f4m_1426d8b70

// @f4 0x1426d8bd0
// ?Compare@?$FixedString@_W$0PNA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@AEBAHPEB_W@Z
namespace f4m_1426d8be0 {
// src: reasoned layout for a wide string with inline storage
struct WideStringBuffer {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* storageEnd;
    size_t capacity;
    wchar_t inlineBuffer[1];

    size_t allocatedCapacity() const
    {
        return static_cast<size_t>(storageEnd - begin);
    }

    wchar_t* data()
    {
        if (allocatedCapacity() > 0) {
            return begin;
        }
        return inlineBuffer;
    }
};

size_t impl_StringUtil_CodePointLength(const wchar_t* source);
void impl_StringUtil_Compare(wchar_t* destination, const wchar_t* source, size_t count);

void detail_FixedString_Compare_2(WideStringBuffer* buffer, const wchar_t* source)
{
    return impl_StringUtil_Compare(buffer->data(), source, std::min(buffer->capacity + 1, impl_StringUtil_CodePointLength(source) + 1));
}
}   // namespace f4m_1426d8be0

// @f4 0x1426d8c40
// ?DoStart@HttpTransport@bnet@@MEAAXXZ
namespace f4m_1426d8c50 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);

void bnet_HttpTransport_DoStart(int64_t *argument1)



{

  int64_t *value1;

  int64_t value2;

  

  value1 = (int64_t *)argument1[9];

  if ((char)value1[0x42b9] != '\0') {

                    

                    

    (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x20)))((uint64_t)(argument1), (uint64_t)(0x2000000000001));

    return;

  }

  (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x10)))((uint64_t)(value1));

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 8)))((uint64_t)(value1));

  if (value2 != 0) {

    (*reinterpret_cast<const StoredCallback4*>((*argument1 + 0x20)))((uint64_t)(argument1), (uint64_t)(value2));

  }

  return;

}
}   // namespace f4m_1426d8c50

// @f4 0x1426d8cb0
// ?GetDataMapHeap@HttpTransport@bnet@@KAPEAVAcquirableFreeLessHeap@2@XZ
namespace f4m_1426d8cc0 {
extern char* bnet_g_bnet;

// Address of the member at +0x1a670 of the object the global at 0x1466a3978 points to.
void* bnet_HttpTransport_GetDataMapHeap()
{
    return bnet_g_bnet + 0x1A670;
}
}   // namespace f4m_1426d8cc0

// @f4 0x1426d8cc0
// ?GetProgress@HttpTransport@bnet@@UEBAMXZ
namespace f4m_1426d8cd0 {
class Object_1426d8cd0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsSet();  // slot 5
};
extern float DAT_142c48d60;

// 1 (the constant at 0x142c48d60) when the object 0x18 bytes before is set, otherwise 0.
float bnet_HttpTransport_GetProgress(char* member)
{
    Object_1426d8cd0* object = reinterpret_cast<Object_1426d8cd0*>(member - 0x18);
    return object->IsSet() ? DAT_142c48d60 : 0.0f;
}
}   // namespace f4m_1426d8cd0

// @f4 0x1426d9860
// ?format@?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1426d9870 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426d9870

// @f4 0x1426d9890
// ?format@?$FixedString@D$0HNA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1426d98a0 {
void detail_FixedString_vFormat_2(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format_2(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat_2(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426d98a0

// @f4 0x1426d98c0
// ?format@?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1426d98d0 {
void detail_FixedString_vFormat_3(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format_3(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat_3(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426d98d0

// @f4 0x1426d9910
// ?reserve@?$FixedString@D$0HNA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426d9920 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_1426d9920 {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log(int level, const char* file, const char* message);
void std_vector_Reallocate(Bytes_1426d9920* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x7d0.
void detail_FixedString_reserve(Bytes_1426d9920* bytes, size_t count)
{
    if (count > 0x7d0) {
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
}   // namespace f4m_1426d9920

// @f4 0x1426d99b0
// ?reserve@?$FixedString@D$0IAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426d99c0 {
// A growable byte buffer with its begin, end and capacity pointers.
// src: reasoned name
struct GrowableBuffer {
    char* m_begin;  // +0x00
    char* m_end;    // +0x08
    char* m_capacity;  // +0x10
};

// FixedString warning state.  src: reasoned name
extern "C" void* bnet_Logger_s_logFct;
extern "C" int32_t bnet_Logger_s_minSeverity;
extern "C" int32_t bnet_Logger_s_maxDetail;

// Warning format and message.  src: string in the executable
extern "C" char DAT_1430383c0[];
extern "C" char DAT_14303b180[];

// Reports a FixedString warning.  src: reasoned name
extern "C" void bnet_Logger_Log(int32_t kind, const char* format, const char* message);

// Reallocates the buffer for the requested byte count.  src: reasoned name
extern "C" void std_vector_Reallocate(GrowableBuffer* self, size_t count);

// The standard library's length-error reporter.  src: CRT
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

// Grows the buffer so it can hold count bytes; small requests stay inline.
// src: reasoned name
void ReserveBuffer(GrowableBuffer* self, size_t count)
{
    if (count <= 0x800)
        return;

    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log(4, DAT_1430383c0, DAT_14303b180);

    if ((size_t)(self->m_capacity - self->m_begin) < count) {
        if (count > (size_t)-1)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(self, count);
    }
}
}   // namespace f4m_1426d99c0

// @f4 0x1426d9b70
// ?vFormat@?$FixedString@D$0HNA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAHPEBDPEAD@Z
namespace f4m_1426d9b80 {
struct Range_1426d9b80 {
    uint64_t unk00;
    uint64_t value;
    uint64_t unk10;
};

int impl_StringUtil_vsnprintf(void* unused, int start, void* end, void* value);

int detail_FixedString_vFormat_2(Range_1426d9b80* range, void* end, void* value)
{
    int last = impl_StringUtil_vsnprintf(0, 0, end, value);
    if (last >= 0)
    {
        last = impl_StringUtil_vsnprintf(&range->unk10, 0x7d0, end, value);
        if (last >= 0 && (unsigned __int64)(__int64)last <= 0x7cf)
        {
            range->value = (__int64)last;
            return last;
        }
        range->value = 0x7cf;
        last = -1;
    }
    return last;
}
}   // namespace f4m_1426d9b80
