#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417c6060
// hkMemUtil::memCpy   hkmemutil.cpp:64
namespace f4m_1417c6070 {
namespace hkMemUtil
{
    // Copies nbytes bytes from src to dst.
    // src: PC_PDB_2019 0x1417c6070
    void memCpy(void* dst, void const* src, int nbytes)
    {
        memcpy(dst, src, nbytes);
    }
}
}   // namespace f4m_1417c6070

// @f4 0x1417c6070
// hkMemUtil::memCpyBackwards   hkmemutil.cpp:74
namespace f4m_1417c6080 {
namespace hkMemUtil { void memCpyBackwards(void* dst, const void* src, int nbytes); }

// src: PC_PDB_2019 0x1417c6080
void hkMemUtil::memCpyBackwards(void* dst, const void* src, int nbytes)
{
    char* dp = (char*)dst;
    const char* sp = (const char*)src;
    if ((nbytes & ~7) && !(nbytes & 7) && !((unsigned long long)dp & 7) && !((unsigned long long)sp & 7)) {
        unsigned long long* d = (unsigned long long*)dp;
        const unsigned long long* s = (const unsigned long long*)sp;
        long long n = nbytes;
        int idx = (int)((unsigned long long)n >> 3) - 1;
        if ((unsigned)nbytes >= 8u) {
            unsigned long long c = (unsigned)nbytes >> 3;
            do {
                d[(unsigned)idx] = s[(unsigned)idx];
                --idx;
            } while (--c);
        }
        dp += (n & ~7LL);
        sp += (n & ~7LL);
        nbytes = 0;
    }
    if ((nbytes & ~3) && !(nbytes & 3) && !((unsigned long long)dp & 3) && !((unsigned long long)sp & 3)) {
        unsigned int* d = (unsigned int*)dp;
        const unsigned int* s = (const unsigned int*)sp;
        long long n = nbytes;
        int idx = (int)((unsigned long long)n >> 2) - 1;
        if ((unsigned)nbytes >= 4u) {
            unsigned long long c = (unsigned)nbytes >> 2;
            do {
                d[(unsigned)idx] = s[(unsigned)idx];
                --idx;
            } while (--c);
        }
        dp += (n & ~3LL);
        sp += (n & ~3LL);
        nbytes = 0;
    }
    if ((nbytes & ~1) && !(nbytes & 1) && !((unsigned long long)dp & 1) && !((unsigned long long)sp & 1)) {
        unsigned short* d = (unsigned short*)dp;
        const unsigned short* s = (const unsigned short*)sp;
        long long n = nbytes;
        int idx = (int)((unsigned long long)n >> 1) - 1;
        if ((unsigned)nbytes >= 2u) {
            unsigned long long c = (unsigned)nbytes >> 1;
            do {
                d[(unsigned)idx] = s[(unsigned)idx];
                --idx;
            } while (--c);
        }
        dp += (n & ~1LL);
        sp += (n & ~1LL);
        nbytes = 0;
    }
    char* d = dp;
    const char* s = sp;
    int idx = nbytes - 1;
    if ((unsigned)nbytes >= 1u) {
        unsigned long long c = (unsigned)nbytes;
        do {
            d[(unsigned)idx] = s[(unsigned)idx];
            --idx;
        } while (--c);
    }
}
}   // namespace f4m_1417c6080

// @f4 0x1417c61d0
// hkMemUtil::memMove   hkmemutil.cpp:107
namespace f4m_1417c61e0 {
void hkMemUtil_memCpyBackwards(void* dest, void* src, int size);

void hkMemUtil_memMove(void* dest, void* src, int size)
{
    if (dest > src)
        return hkMemUtil_memCpyBackwards(dest, src, size);
    if (dest < src)
        memmove(dest, src, size);
}
}   // namespace f4m_1417c61e0

// @f4 0x1417c61f0
// hkMemUtil::memSet   hkmemutil.cpp:69
namespace f4m_1417c6200 {
void memset(void*, void*, uint64_t) throw();
void hkMemUtil_memSet(void* apArg1, void* apArg2, uint32_t apArg3)
{
    memset(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1417c6200

// @f4 0x1417c6200
// memCopyBackwards<8>   hkmemutil.cpp:49
namespace f4m_1417c6210 {
void memCopyBackwards_f(uint64_t* dest, const uint64_t* src, int32_t byteCount)
{
    size_t n = byteCount;
    uint32_t index = (uint32_t)(n >> 3) - 1;

    if ((uint32_t)byteCount < 8u)
        return;

    size_t count = (uint32_t)byteCount >> 3;

    do
    {
        dest[index] = src[index];
        --index;
    } while (--count != 0);
}
}   // namespace f4m_1417c6210

// @f4 0x1417c6240
// memCopyBackwards<4>   hkmemutil.cpp:49
namespace f4m_1417c6250 {
void memCopyBackwards_2(uint32_t* dest, const uint32_t* src, int count)
{
    uint32_t index = (uint32_t)(((uint64_t)count >> 2) - 1);
    if ((uint32_t)count < 4)
        return;
    uint64_t remaining = (uint64_t)(uint32_t)count >> 2;
    do {
        dest[index] = src[index];
        --index;
    } while (--remaining != 0);
}
}   // namespace f4m_1417c6250

// @f4 0x1417c6280
// memCopyBackwards<2>   hkmemutil.cpp:49
namespace f4m_1417c6290 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void memCopyBackwards_3(void* dst, const void* src, int nbytes)
{
    uint32_t index = (uint32_t)((uint64_t)nbytes >> 1) - 1;
    if ((uint32_t)nbytes < 2)
        return;
    uint64_t count = (uint64_t)(uint32_t)nbytes >> 1;
    const uint16_t* source = (const uint16_t*)src;
    uint16_t* words = (uint16_t*)dst;
    do
    {
        words[index] = source[index];
        --index;
    } while (--count != 0);
}
}   // namespace f4m_1417c6290

// @f4 0x1417c62c0
// memCopyBackwards<1>   hkmemutil.cpp:49
namespace f4m_1417c62d0 {
// src: PC_PDB_2019 0x1417c62d0
template <int N>
void memCopyBackwards(unsigned char* dst, unsigned char* src, unsigned int nbytes)
{
    unsigned int last = nbytes - 1;
    if (nbytes >= 1)
    {
        unsigned __int64 count = nbytes;
        do
        {
            dst[last] = src[last];
            last = last - 1;
            --count;
        } while (count != 0);
    }
}

template void memCopyBackwards<1>(unsigned char*, unsigned char*, unsigned int);
}   // namespace f4m_1417c62d0
