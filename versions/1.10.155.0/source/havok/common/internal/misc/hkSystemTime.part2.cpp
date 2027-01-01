#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <time.h>
#include <intrin.h>

// @f4 0x141932660
// hkGetSystemTime   hksystemtime.cpp:102
namespace f4m_141932670 {
// src: PC_PDB_2019 0x141932670
extern "C" unsigned __int64 hkGetSystemTime()
{
    return (unsigned __int64)_time64(0);
}
}   // namespace f4m_141932670

// @f4 0x141932670
// time   time.inl:132
namespace f4m_141932680 {
extern void (*imp_time64)(void);

void time_f(void)
{
    imp_time64();
    return;
}
}   // namespace f4m_141932680
