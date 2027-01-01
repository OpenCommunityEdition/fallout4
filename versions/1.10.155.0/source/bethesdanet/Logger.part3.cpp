#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7080
// ??0?$FixedString@$0CI@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1425a7090 {
struct impl_FixedString_ctor;
void detail_FixedString_Append(impl_FixedString_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct impl_FixedString_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	impl_FixedString_ctor();
};

impl_FixedString_ctor::impl_FixedString_ctor() :
	bFlag(false)
{
	detail_FixedString_Append(this);
}
}   // namespace f4m_1425a7090

// @f4 0x1425a70c0
// ??0?$FixedString@D$0CI@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1425a70d0 {
struct detail_FixedString_ctor;
void detail_FixedString_Append(detail_FixedString_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct detail_FixedString_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	detail_FixedString_ctor();
};

detail_FixedString_ctor::detail_FixedString_ctor() :
	bFlag(false)
{
	detail_FixedString_Append(this);
}
}   // namespace f4m_1425a70d0

// @f4 0x1425a7120
// ??0?$FixedWString@$0CI@$0A@$0A@V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425a7130 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned short u10;
};

struct Member1_Result0
{
	char data[0x8];
};

struct Result0
{
	char pad00[0x1];
	Member1_Result0 k1;
};

Result0* impl_StringUtil_CodePointLength(unsigned __int64);
void impl_FixedWString_Set(Object*, unsigned __int64, void*);

Object* impl_FixedWString_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	Result0* r0 = impl_StringUtil_CodePointLength(auiArg1);
	impl_FixedWString_Set(apThis, auiArg1, &r0->k1);
	return apThis;
}
}   // namespace f4m_1425a7130

// @f4 0x1425a7170
// ??4?$FixedWString@$0CI@$0A@$0A@V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_1425a7180 {
struct Object;

uint64_t impl_StringUtil_CodePointLength(const char* source);
void impl_FixedWString_Set(Object* object, const char* source, uint64_t count);

Object* impl_FixedWString_op_assign(Object* object, const char* source)
{
    uint64_t count = impl_StringUtil_CodePointLength(source);
    impl_FixedWString_Set(object, source, count + 1);
    return object;
}
}   // namespace f4m_1425a7180

// @f4 0x1425a7920
// ?format@?$FixedString@D$0GE@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1425a7930 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1425a7930

// @f4 0x1425a7950
// ?format@?$FixedString@_W$0GE@$0A@$0A@V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEB_WZZ
namespace f4m_1425a7960 {
void detail_FixedString_vFormat_2(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format_2(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat_2(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1425a7960

// @f4 0x1425a79f0
// ?resize@?$FixedString@_W$0CI@$0A@$0A@V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_1425a7a00 {
// A wide string with a fixed inline buffer of 39 characters plus the terminator.
struct FixedWideString_1425a7a00 {
    void* pHeap;
    size_t length;
    wchar_t buffer[40];
};

// Sets the length, clamped to the buffer: growing clears the new characters, shrinking terminates early.
void detail_FixedString_resize(FixedWideString_1425a7a00* self, size_t newLength)
{
    const size_t clamped = std::min(newLength, size_t(39));
    if (clamped > 39) {
        memcpy(0, self->buffer, self->length + 1);
    } else if (clamped > self->length) {
        memset(&self->buffer[self->length], 0, clamped - self->length + 1);
    } else {
        self->buffer[clamped] = 0;
    }
    self->length = clamped;
}
}   // namespace f4m_1425a7a00

// @f4 0x1425a7b40
// ?vFormat@?$FixedString@D$0GE@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAHPEBDPEAD@Z
namespace f4m_1425a7b50 {
int impl_StringUtil_vsnprintf(void* object, int count, void* source, void* extra);

struct Result
{
    uint8_t unknown000[8];
    uint64_t value;
    uint8_t unknown010;
};

int detail_FixedString_vFormat(Result* result, void* source, void* extra)
{
    int status = impl_StringUtil_vsnprintf(0, 0, source, extra);
    if (status < 0)
    {
        return status;
    }

    int index = impl_StringUtil_vsnprintf(&result->unknown010, 0x64, source, extra);
    if (index < 0 || (uint64_t)index > 0x63)
    {
        result->value = 0x63;
        return -1;
    }

    result->value = index;
    return index;
}
}   // namespace f4m_1425a7b50

// @f4 0x1425a7bc0
// ?vFormat@?$FixedString@_W$0GE@$0A@$0A@V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAHPEB_WPEAD@Z
namespace f4m_1425a7bd0 {
int impl_StringUtil_vsnwprintf(void* object, int count, void* source, void* extra);

struct Result
{
    uint8_t unknown000[8];
    uint64_t value;
    uint8_t unknown010;
};

int detail_FixedString_vFormat_2(Result* result, void* source, void* extra)
{
    int status = impl_StringUtil_vsnwprintf(0, 0, source, extra);
    if (status < 0)
    {
        return status;
    }

    int index = impl_StringUtil_vsnwprintf(&result->unknown010, 0x64, source, extra);
    if (index < 0 || (uint64_t)index > 0x63)
    {
        result->value = 0x63;
        return -1;
    }

    result->value = index;
    return index;
}
}   // namespace f4m_1425a7bd0
