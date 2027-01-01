#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x14293791c
// __isa_available_init   cpu_disp.c:53
namespace f4m_14293792c {
extern int isa_available;   // __isa_available
extern int isa_enabled;   // __isa_enabled
extern int favor;   // __favor

// src: PC_PDB_2019 0x14293792c (the CRT's instruction-set detection for its optimised routines)
extern "C" int __cdecl __isa_available_init()
{
    int CPUInfo[4];
    int FeatureInformation;
    unsigned int Family;

    isa_enabled = 2;
    isa_available = 1;

    __cpuid(CPUInfo, 1);
    FeatureInformation = CPUInfo[2];
    if (FeatureInformation & (1 << 20))
    {
        isa_available = 2;
        isa_enabled = 6;
        if (FeatureInformation & (1 << 28))
        {
            isa_available = 3;
            isa_enabled = 0xe;
        }
    }

    __cpuidex(CPUInfo, 7, 0);
    if (CPUInfo[1] & (1 << 9))
    {
        favor |= 2;
    }

    __cpuid(CPUInfo, 0);
    if (CPUInfo[1] == 0x756e6547 && CPUInfo[3] == 0x49656e69 && CPUInfo[2] == 0x6c65746e)
    {
        __cpuid(CPUInfo, 1);
        Family = CPUInfo[0] & 0x0FFF3FF0;
        if (Family == 0x106c0 || Family == 0x20660 || Family == 0x20670 ||
            Family == 0x30650 || Family == 0x30660 || Family == 0x30670)
        {
            favor |= 1;
        }
    }
    return 0;
}
}   // namespace f4m_14293792c
