#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14174e160
// hkCriticalSection::hkCriticalSection   hkwin32criticalsection.cpp:23
namespace f4m_14174e170 {
int hkHardwareInfo_calcNumHardwareThreads();

CRITICAL_SECTION* hkCriticalSection_ctor(CRITICAL_SECTION* section, DWORD spinCount)
{
    DWORD count = spinCount;
    if (count == 0)
        count = hkHardwareInfo_calcNumHardwareThreads() * 1000;
    InitializeCriticalSectionAndSpinCount(section, count);
    return section;
}
}   // namespace f4m_14174e170
