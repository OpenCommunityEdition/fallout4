#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdio.h>
#include <windows.h>

// @f4 0x141896370
// hkUtf8::strLen   hkutf8.cpp:56
namespace f4m_141896380 {
int hkUtf8_strLen(const char* str)
{
    int count = 0;
    uint8_t c = (uint8_t)*str;
    while (c != 0)
    {
        if ((c & 0xc0) != 0x80)
            ++count;
        ++str;
        c = (uint8_t)*str;
    }
    return count;
}
}   // namespace f4m_141896380

// @f4 0x1418963a0
// hkUtf8::utf8FromWide   hkutf8.cpp:69
namespace f4m_1418963b0 {
int hkUtf8_utf8FromWide(uint8_t* out, uint16_t ch)
{
    if (ch <= 0x7f)
    {
        out[0] = (uint8_t)ch;
        return 1;
    }

    if (ch <= 0x7ff)
    {
        out[0] = (uint8_t)((ch >> 6) | 0xc0);
        out[1] = (uint8_t)((ch & 0x3f) | 0x80);
        return 2;
    }

    out[0] = (uint8_t)((ch >> 12) | 0xe0);
    out[1] = (uint8_t)(((ch >> 6) & 0x3f) | 0x80);
    out[2] = (uint8_t)((ch & 0x3f) | 0x80);
    return 3;
}
}   // namespace f4m_1418963b0

// @f4 0x141896400
// hkUtf8::utf8FromWide   hkutf8.cpp:114
namespace f4m_141896410 {
namespace hkUtf8
{
int utf8FromWide(char* const utf8, wchar_t c);

// src: PC_PDB_2019 0x141896410
int utf8FromWide(char* dst, int dstSize, wchar_t const* src, int srcCount)
{
    if (dstSize)
        *dst = 0;
    int len = 0;
    for (unsigned int i = 0; src[i] != 0 && i < (unsigned int)srcCount; ++i)
    {
        char buf[4];
        int charLen = utf8FromWide(buf, src[i]);
        if (len + charLen < dstSize)
        {
            for (int j = 0; j < charLen; ++j)
                dst[len + j] = buf[j];
            dst[len + charLen] = 0;
        }
        len += charLen;
    }
    return len + 1;
}
}
}   // namespace f4m_141896410

// @f4 0x1418964d0
// hkUtf8::wideFromUtf8   hkutf8.cpp:142
namespace f4m_1418964e0 {
namespace hkUtf8
{
    class Iterator
    {
    public:
        Iterator(const char* s) : m_cur(s), m_char(-1) {}
        bool advance(int* numBytes = 0);
        const char* m_cur;
        int m_char;
    };

    int wideFromUtf8(wchar_t* dst, int dstCap, const char* src, int srcCount);
}

// src: PC_PDB_2019 0x1418964e0
int hkUtf8::wideFromUtf8(wchar_t* dst, int dstCap, const char* src, int srcCount)
{
    int n = 0;
    Iterator it(src);
    while (it.advance())
    {
        if (n < dstCap)
            dst[n] = (wchar_t)it.m_char;
        n++;
    }
    if (n < dstCap)
        dst[n] = 0;
    else if (dstCap != 0)
        dst[dstCap - 1] = 0;
    return n + 1;
}
}   // namespace f4m_1418964e0

// @f4 0x141896660
// hkUtf8::WideFromUtf8::WideFromUtf8   hkutf8.cpp:277
namespace f4m_141896670 {
struct Object;

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);
void hkArrayUtil_reserveMore(void*, Object*, int);
__declspec(noalias) int hkUtf8_strLen(const char* __restrict);
bool hkUtf8_Iterator_advance(void*, int);

struct Iterator
{
    const char* m_utf8;
    int m_current;
};

struct Object
{
    wchar_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    __forceinline void reserve(int n)
    {
        int cap = getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int dummy;
            hkArrayUtil_reserve(&dummy, hkContainerTempAllocator_s_alloc, this, n < cap2 ? cap2 : n, 2);
        }
    }

    __forceinline void popBack()
    {
        m_size--;
    }
};

struct WideFromUtf8
{
    Object m_wide;

    WideFromUtf8* hkUtf8_WideFromUtf8_ctor(const char* __restrict s);
};

WideFromUtf8* WideFromUtf8::hkUtf8_WideFromUtf8_ctor(const char* __restrict s)
{
    m_wide.m_capacityAndFlags = 0x80000000;
    m_wide.m_data = 0;
    m_wide.m_size = 0;
    if (s)
    {
        m_wide.reserve(hkUtf8_strLen(s) + 1);
        Iterator it;
        it.m_utf8 = s;
        it.m_current = -1;
        while (hkUtf8_Iterator_advance(&it, 0))
        {
            if (m_wide.m_size == (m_wide.m_capacityAndFlags & 0x3fffffff))
            {
                hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, &m_wide, 2);
            }
            wchar_t* p = m_wide.m_data + m_wide.m_size;
            if (p)
            {
                *p = (wchar_t)it.m_current;
            }
            m_wide.m_size++;
        }
        if (m_wide.m_size == (m_wide.m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, &m_wide, 2);
        }
        wchar_t* p = m_wide.m_data + m_wide.m_size;
        if (p)
        {
            *p = 0;
        }
        m_wide.m_size++;
        m_wide.popBack();
    }
    return this;
}
}   // namespace f4m_141896670

// @f4 0x1418968e0
// hkUtf8::decodeLead<2>   hkutf8.cpp:171
namespace f4m_1418968f0 {
// src: PC_PDB_2019 0x1418968f0
bool hkUtf8_decodeLead(unsigned char value, unsigned int* out) {
    if ((value & 0xE0) == 0xC0) {
        *out = value & 0xFFFFFF1F;
        return true;
    }
    return false;
}
}   // namespace f4m_1418968f0

// @f4 0x141896900
// hkUtf8::decodeLead<3>   hkutf8.cpp:171
namespace f4m_141896910 {
bool hkUtf8_decodeLead_2(unsigned char code, unsigned int* out) {
    if ((code & 0xF0) == 0xE0) {
        *out = code & ~0xF0;
        return true;
    }
    return false;
}
}   // namespace f4m_141896910

// @f4 0x141896920
// hkUtf8::decodeLead<4>   hkutf8.cpp:171
namespace f4m_141896930 {
// src: PC_PDB_2019 0x141896930
bool hkUtf8_decodeLead_3(unsigned char value, unsigned int* out) {
    if ((value & 0xF8) == 0xF0) {
        *out = value & 0xFFFFFF07;
        return true;
    }
    return false;
}
}   // namespace f4m_141896930

// @f4 0x141896940
// hkUtf8::decodeLead<5>   hkutf8.cpp:171
namespace f4m_141896950 {
// src: PC_PDB_2019 0x141896950
bool hkUtf8_decodeLead_4(unsigned char value, unsigned int* out) {
    if ((value & 0xFC) == 0xF8) {
        *out = value & 0xFFFFFF03;
        return true;
    }
    return false;
}
}   // namespace f4m_141896950

// @f4 0x141896960
// hkUtf8::decodeLead<6>   hkutf8.cpp:171
namespace f4m_141896970 {
// src: PC_PDB_2019 0x141896970
bool hkUtf8_decodeLead_5(unsigned char value, unsigned int* out) {
    if ((value & 0xFE) == 0xFC) {
        *out = value & 0xFFFFFF01;
        return true;
    }
    return false;
}
}   // namespace f4m_141896970

// @f4 0x1418969f0
// hkUtf8::Iterator::Iterator   hkutf8.h:112
namespace f4m_141896a00 {
// src: PC_PDB_2019 0x141896a00
//
// hkUtf8::Iterator::Iterator: starts a walk over a UTF-8 string at its first
// byte, with the cached code point cleared.

namespace hkUtf8
{
class Iterator
{
public:
	Iterator(const char* s);

	const unsigned char* m_utf8;   // +0
	unsigned int m_current;        // +8
};

Iterator::Iterator(const char* s) : m_utf8((const unsigned char*)s), m_current(0xFFFFFFFF)
{
}
}
}   // namespace f4m_141896a00
