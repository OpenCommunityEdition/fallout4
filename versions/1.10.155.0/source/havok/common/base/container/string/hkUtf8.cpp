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

// @f4 0x141896980
// hkArrayUtil::constructWithCopy<wchar_t>   hkarrayutil.inl:33
namespace f4m_141896990 {
// hkArrayUtil_constructWithCopy: 30 bytes.
// Real name (PC_PDB_2019): hkArrayUtil::constructWithCopy<wchar_t>
// Declaration: static void hkArrayUtil::constructWithCopy<wchar_t>(wchar_t* t, int n, wchar_t const& tcopy, hkTrait::TraitBool<0>)
// Decorated: ??$constructWithCopy@_W@hkArrayUtil@@SAXPEA_WHAEB_WU?$TraitBool@$0A@@hkTrait@@@Z
// Original source file: Havok/Common/Base/Container/String/hkUtf8.cpp
// Tag it: // src: PC_PDB_2019 0x141896990   (pack.json "pdb" has the layouts of the classes involved)
// Copies *tcopy into each of n wchar_t elements of t.

// hkTrait::TraitBool<0> (size 1, no fields) - from PDB 1.10.155; defined here
// as it is not part of the shared headers included by f4check.
namespace hkTrait
{
    template<int N>
    struct TraitBool
    {
    };
}

void __fastcall hkArrayUtil_constructWithCopy(wchar_t *t, int n, wchar_t const& tcopy, hkTrait::TraitBool<0>)
{
    __int64 v4 = n;
    if (n > 0)
    {
        do
        {
            if (t != nullptr)
                *t = tcopy;
            ++t;
            --v4;
        }
        while (v4 != 0);
    }
}
}   // namespace f4m_141896990

// @f4 0x1418969a0
// hkAddByteOffsetConst<wchar_t>   hkbasetypes.h:57
namespace f4m_1418969b0 {
// hkAddByteOffsetConst_f: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_f(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_1418969b0

// @f4 0x1418969b0
// hkArray<wchar_t,hkContainerTempAllocator>::hkArray<wchar_t,hkContainerTempAllocator>   hkarray.h:308
namespace f4m_1418969c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1418969c0

// @f4 0x1418969d0
// hkArrayBase<wchar_t>::hkArrayBase<wchar_t>   hkarray.inl:114
namespace f4m_1418969e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_1418969e0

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

// @f4 0x141896a00
// hkArrayBase<wchar_t>::_pushBack   hkarray.inl:274
namespace f4m_141896a10 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e1240 (the real name: void hkArrayBase<struct hknpMotionPropertiesId>::hkArrayBase_pushBack(class hkMemoryAllocator &,struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void hkArrayBase_pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e1240); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::hkArrayBase_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionPropertiesId>::hkArrayBase_pushBack(hkMemoryAllocator& alloc, const hknpMotionPropertiesId& t);
}   // namespace f4m_141896a10

// @f4 0x141896a60
// hkArrayBase<wchar_t>::_reserve   hkarray.inl:76
namespace f4m_141896a70 {
struct HashSlot_141896a70
{
    uint32_t value;
};

struct HashTable_141896a70
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141896a70* slot, void* key, HashTable_141896a70* table, int capacity, int mode);

HashSlot_141896a70* hkArrayBase_reserve(HashTable_141896a70* table, HashSlot_141896a70* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141896a70

// @f4 0x141896ad0
// hkArray<wchar_t,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_141896ae0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e27b0 (the real name: void hkArray<struct hknpMotionPropertiesId,struct hkContainerTempAllocator>::hkArray_pushBack(struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void hkArray_pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e27b0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::hkArray_pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::hkArray_pushBack(const hknpMotionPropertiesId& e);
}   // namespace f4m_141896ae0

// @f4 0x141896b30
// hkArray<wchar_t,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_141896b40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_141896b40 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_141896b40 {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141896b40
template <>
hkResult hkArray<Elem_141896b40, Alloc_141896b40>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141896b40::get(), this, newCap, static_cast<int>(sizeof(Elem_141896b40)));
    }
    return hkResult(0);
}
}   // namespace f4m_141896b40
