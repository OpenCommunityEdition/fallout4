#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x141b35780
// _libpadDeviceLock
namespace f4m_141b35790 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65d18[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

int libpadDeviceLock()
{
    if (DAT_145b65ce8 != 0) {
        EnterCriticalSection(DAT_145b65d18);
        return 0;
    }
    return -0x7ffefffe;
}
}   // namespace f4m_141b35790

// @f4 0x141b357b0
// _libpadDeviceUnlock
namespace f4m_141b357c0 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65d18[];

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void libpadDeviceUnlock()
{
    if (DAT_145b65ce8 != 0) {
        LeaveCriticalSection(DAT_145b65d18);
    }
}
}   // namespace f4m_141b357c0

// @f4 0x141b357d0
// _libpadGiantLock
namespace f4m_141b357e0 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65cf0[];

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);

int libpadGiantLock()
{
    if (DAT_145b65ce8 != 0) {
        EnterCriticalSection(DAT_145b65cf0);
        return 0;
    }
    return -0x7ffefffe;
}
}   // namespace f4m_141b357e0

// @f4 0x141b35800
// _libpadGiantUnlock
namespace f4m_141b35810 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65cf0[];

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void libpadGiantUnlock()
{
    if (DAT_145b65ce8 != 0) {
        LeaveCriticalSection(DAT_145b65cf0);
    }
}
}   // namespace f4m_141b35810

// @f4 0x141b35820
// _libpadInitializeUtility
namespace f4m_141b35830 {
extern bool DAT_145b65ce8;
extern unsigned char DAT_145b65cf0[];
extern unsigned char DAT_145b65d18[];

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void libpadInitializeUtility()
{
    if (!DAT_145b65ce8) {
        InitializeCriticalSection(DAT_145b65cf0);
        InitializeCriticalSection(DAT_145b65d18);
    }
    DAT_145b65ce8 = true;
}
}   // namespace f4m_141b35830

// @f4 0x141b35860
// _libpadTerminateUtility
namespace f4m_141b35870 {
extern uint8_t DAT_145b65ce8;
extern unsigned char DAT_145b65cf0[];
extern unsigned char DAT_145b65d18[];

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);

void libpadTerminateUtility()
{
    DAT_145b65ce8 = 0;
    DeleteCriticalSection(DAT_145b65cf0);
    DeleteCriticalSection(DAT_145b65d18);
}
}   // namespace f4m_141b35870

// @f4 0x141b35890
// getCrc32OnBtHid
namespace f4m_141b358a0 {
extern const unsigned int DAT_142e0eae0[256];

// src: reasoned (byte-wise CRC with inverted initial/final value)
unsigned int getCrc32OnBtHid_f(uint8_t seed, const uint8_t* data, int size)
{
    unsigned int crc = DAT_142e0eae0[~(uint64_t)seed & 0xff] ^ 0xffffff;
    for (int count = size - 4; count > 0; count--)
    {
        unsigned int value = *data++;
        crc = DAT_142e0eae0[(value ^ crc) & 0xff] ^ (crc >> 8);
    }
    return ~crc;
}
}   // namespace f4m_141b358a0

// @f4 0x141b358f0
// hasCrcErrorOnBtHid
namespace f4m_141b35900 {
extern uint32_t DAT_142e0eae0[256];

bool hasCrcErrorOnBtHid_f(uint8_t seed, const uint8_t* data, int size)
{
    const uint32_t* table = DAT_142e0eae0;
    uint32_t expected = *(const uint32_t*)(data + size - 4);
    int remaining = size - 4;
    const uint8_t* current = data;
    bool valid = true;

    uint32_t crc = table[(~(uint64_t)seed) & 0xFF] ^ 0x00FFFFFF;
    while (remaining > 0)
    {
        uint64_t byte = *current;
        --remaining;
        crc = table[(crc ^ byte) & 0xFF] ^ (crc >> 8);
        ++current;
    }

    if (expected == ~crc)
        valid = false;

    return valid;
}
}   // namespace f4m_141b35900
