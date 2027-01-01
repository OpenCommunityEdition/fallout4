#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"
#include <Windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142926f60
// BSSystemMonitor::CreateThreads   bssystemmonitor.cpp:243
namespace f4m_142926f70 {
extern uint8_t SocketThreadNameC_f[];
extern uint8_t MemOpsThreadNameC_f[];
extern void BSThread_Initialize(uint64_t, uint64_t, uint64_t);
extern void BSThread_SetThreadPriority(uint64_t, uint32_t);
extern uint64_t BSFixedString_QString(uint64_t);

void BSSystemMonitor_CreateThreads(int64_t argument1)
{
  uint64_t value1;

  value1 = BSFixedString_QString((uint64_t)(SocketThreadNameC_f));
  BSThread_Initialize((uint64_t)(argument1 + 0x18), (uint64_t)(0x10000), (uint64_t)(value1));
  BSThread_SetThreadPriority((uint64_t)(argument1 + 0x18), (uint32_t)(0xffffffff));
  value1 = BSFixedString_QString((uint64_t)(MemOpsThreadNameC_f));
  BSThread_Initialize((uint64_t)(argument1 + 0x98), (uint64_t)(0x10000), (uint64_t)(value1));
  BSThread_SetThreadPriority((uint64_t)(argument1 + 0x98), (uint32_t)(0xffffffff));
  return;
}
}   // namespace f4m_142926f70
