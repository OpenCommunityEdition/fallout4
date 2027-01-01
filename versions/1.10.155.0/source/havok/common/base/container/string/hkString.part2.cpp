#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include <ctype.h>
#include "hkPlanarPrelude.h"

// @f4 0x141654790
// hkString::snprintf   hkstring.cpp:91
namespace f4m_1416547a0 {
extern _locale_t cLocale_f;

int hkString_snprintf(char* buffer, int size, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _vsnprintf_l(buffer, (size_t)size, format, cLocale_f, args);
    va_end(args);
    return result;
}
}   // namespace f4m_1416547a0

// @f4 0x1416547d0
// hkString::vsnprintf   hkstring.cpp:66
namespace f4m_1416547e0 {
extern void* cLocale_f;

int hkString_vsnprintf(char* buffer, int count, const char* format, void* args)
{
    return _vsnprintf_l(buffer, count, format, (_locale_t)cLocale_f, (va_list)args);
}
}   // namespace f4m_1416547e0

// @f4 0x141654800
// hkString::sprintf   hkstring.cpp:100
namespace f4m_141654810 {
extern _locale_t cLocale_f;

int hkString_sprintf(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _vsprintf_l(buffer, format, cLocale_f, args);
    va_end(args);
    return result;
}
}   // namespace f4m_141654810

// @f4 0x141654980
// hkString::strCpy   hkstring.cpp:167
namespace f4m_141654990 {
void hkString_strCpy(int64_t argument1,char *argument2)
{
  char value1;

  argument1 = argument1 - (int64_t)argument2;
  do {
    value1 = *argument2;
    argument2 = argument2 + 1;
    argument2[argument1 + -1] = value1;
  } while (value1 != '\0');
  return;
}
}   // namespace f4m_141654990

// @f4 0x141654a70
// hkString::atoll   hkstring.cpp:212
namespace f4m_141654a80 {
extern _locale_t cLocale_f;

int64_t hkString_atoll(const char* source, int radix)
{
    return _strtoi64_l(source, 0, radix, cLocale_f);
}
}   // namespace f4m_141654a80

// @f4 0x141654a90
// hkString::atoull   hkstring.cpp:217
namespace f4m_141654aa0 {
// src: PC_PDB_2019 0x141654aa0
// hkString::atoull
// Converts a string to an unsigned 64-bit integer in the given base, through the
// C runtime's locale aware conversion.

extern _locale_t const cLocale_f;

namespace hkString
{
    unsigned __int64 atoull(char const* in, int base)
    {
        return _strtoui64_l(in, 0, base, cLocale_f);
    }
}
}   // namespace f4m_141654aa0

// @f4 0x141654ab0
// hkString::atof   hkstring.cpp:222
namespace f4m_141654ac0 {
extern _locale_t cLocale_f;

float hkString_atof(const char* object)
{
    return (float)_strtod_l(object, nullptr, cLocale_f);
}
}   // namespace f4m_141654ac0

// @f4 0x141654af0
// hkString::findAllOccurrences   hkstring.cpp:354
namespace f4m_141654b00 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

namespace hkString
{
    enum ReplaceType
    {
        REPLACE_ONE,
        REPLACE_ALL
    };

    const char* strStr(const char* haystack, const char* needle);

    // Appends the offset of each occurrence of needle in haystack (only the first for REPLACE_ONE).
    // src: PC_PDB_2019 0x141654b00
    hkBool findAllOccurrences(const char* haystack, const char* needle, hkArray<int, hkContainerHeapAllocator>& indices, ReplaceType rtype)
    {
        const size_t needleLen = ::strlen(needle);
        const char* p = strStr(haystack, needle);
        hkBool found = false;
        while (p)
        {
            found = true;
            indices.pushBack(static_cast<int>(p - haystack));
            if (rtype == REPLACE_ONE)
            {
                break;
            }
            p = strStr(p + needleLen, needle);
        }
        return found;
    }
}
}   // namespace f4m_141654b00

// @f4 0x141654c00
// hkString::beginsWith   hkstring.cpp:370
namespace f4m_141654c10 {
bool* hkString_beginsWith(bool* result, const char* a, const char* b)
{
    const char* end = b;
    bool equal = true;

    while (*end != 0)
    {
        if (a[end - b] != *end)
        {
            equal = false;
            break;
        }
        ++end;
    }

    *result = equal;
    return result;
}
}   // namespace f4m_141654c10

// @f4 0x141654c40
// hkString::beginsWithCase   hkstring.cpp:382
namespace f4m_141654c50 {
extern int (*imp_tolower)(int);

struct CompareResult_141654c50
{
    bool equal;
};

CompareResult_141654c50* hkString_beginsWithCase(CompareResult_141654c50* result, const char* a, const char* b)
{
    if (*b != 0)
    {
        const char* pa = a;
        const char* pb = b;
        do
        {
            int ca = imp_tolower(*pa);
            int cb = imp_tolower(*pb);
            if (ca != cb)
            {
                result->equal = false;
                return result;
            }
            ++pa;
            ++pb;
        } while (*pb != 0);
    }

    result->equal = true;
    return result;
}
}   // namespace f4m_141654c50

// @f4 0x141654cb0
// hkString::endsWith   hkstring.cpp:394
namespace f4m_141654cc0 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkString
{
    int strLen(const char* s);

    // Whether a ends with b.
    // src: PC_PDB_2019 0x141654cc0
    hkBool endsWith(const char* a, const char* b)
    {
        int alen = strLen(a);
        int blen = strLen(b);
        if (alen < blen)
        {
            return false;
        }
        int offset = alen - blen;
        for (int i = 0; i < blen; ++i)
        {
            if (a[offset + i] != b[i])
            {
                return false;
            }
        }
        return true;
    }
}
}   // namespace f4m_141654cc0

// @f4 0x141654d40
// hkString::endsWithCase   hkstring.cpp:414
namespace f4m_141654d50 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkString
{
    int strLen(const char* s);

    // Whether a ends with b, ignoring case.
    // src: PC_PDB_2019 0x141654d50
    hkBool endsWithCase(const char* a, const char* b)
    {
        int alen = strLen(a);
        int blen = strLen(b);
        if (alen < blen)
        {
            return false;
        }
        int offset = alen - blen;
        for (int i = 0; i < blen; ++i)
        {
            if (tolower(a[offset + i]) != tolower(b[i]))
            {
                return false;
            }
        }
        return true;
    }
}
}   // namespace f4m_141654d50

// @f4 0x141654ee0
// hkString::strNdup   hkstring.cpp:260
namespace f4m_141654ef0 {
// src: PC_PDB_2019 0x141654ef0 (declaration types; members are read and written at byte offsets)

int32_t hkString_strLen(uint8_t*);
uint8_t* hkMemoryRouter_easyAlloc(uint8_t*, int32_t);
void hkString_strNcpy(uint8_t*, uint8_t*, int32_t);

uint8_t* hkString_strNdup(uint8_t* a0, int32_t a1, uint8_t* a2)
{
    int32_t r0;
    uint8_t* r1;
    r0 = hkString_strLen(a0);
    r1 = hkMemoryRouter_easyAlloc(a2, (int32_t)((((int32_t)r0 > (int32_t)a1) ? (uint32_t)a1 : (uint32_t)r0) + 1));
    hkString_strNcpy(r1, a0, (int32_t)(((int32_t)r0 > (int32_t)a1) ? (uint32_t)a1 : (uint32_t)r0));
    *(uint8_t*)(((uint8_t*)(uint8_t*)(int64_t)(int32_t)(((int32_t)r0 > (int32_t)a1) ? (uint32_t)a1 : (uint32_t)r0) + (int64_t)r1)) = (uint8_t)0x0;
    return r1;
}
}   // namespace f4m_141654ef0

// @f4 0x141654f70
// hkString::strFree   hkstring.cpp:255
namespace f4m_141654f80 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkString_strFree(uint64_t, uint64_t);

void hkString_strFree_2(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkString_strFree((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(value1 + 0x58)));
  return;
}
}   // namespace f4m_141654f80

// @f4 0x141654fa0
// hkString::strDup   hkstring.cpp:274
namespace f4m_141654fb0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkString_strDup(uint64_t, uint64_t);

void hkString_strDup_2(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkString_strDup((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(value1 + 0x58)));
  return;
}
}   // namespace f4m_141654fb0

// @f4 0x141654fd0
// hkString::strNdup   hkstring.cpp:279
namespace f4m_141654fe0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkString_strNdup(void* self, uint32_t index, void* value);

struct ThreadContext_141654fe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* slot;
    void* unk58;
};

void hkString_strNdup_2(void* self, uint32_t index, void* value)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* slot = ((ThreadContext_141654fe0*)tls)->unk58;
    return hkString_strNdup(self, index, slot);
}
}   // namespace f4m_141654fe0

// @f4 0x1416550c0
// hkString::memClear128   hkstring.cpp:463
namespace f4m_1416550d0 {
extern __m128 DAT_143828470;

void hkString_memClear128(uint8_t* dest, int byteCount)
{
    __m128 value = DAT_143828470;
    int count = (byteCount >> 4) - 1;
    if (count >= 0)
    {
        do
        {
            uint8_t* p = dest;
            dest += 16;
            --count;
            _mm_store_ps((float*)p, value);
        } while (count >= 0);
    }
}
}   // namespace f4m_1416550d0

// @f4 0x142ae0930
// `dynamic initializer for 'cLocale''   hkstring.cpp:28
namespace f4m_142ae0940 {
extern const char DAT_142dbf4ac[];
extern _locale_t cLocale_f;

// Creates the "C" locale used for number formatting.
void init_cLocale()
{
    cLocale_f = _create_locale(LC_ALL, DAT_142dbf4ac);
}
}   // namespace f4m_142ae0940
