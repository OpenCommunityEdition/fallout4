#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x141a772e0
// hkStopwatch::getTickCounter   hkstopwatch.cpp:18
namespace f4m_141a772f0 {
void hkSystemClock_getTickCounter();

void hkStopwatch_getTickCounter(void)
{
    hkSystemClock_getTickCounter();
    return;
}
}   // namespace f4m_141a772f0

// @f4 0x141a772f0
// hkStopwatch::getTicksPerSecond   hkstopwatch.cpp:23
namespace f4m_141a77300 {
void hkSystemClock_getTicksPerSecond();

void hkStopwatch_getTicksPerSecond(void)
{
    hkSystemClock_getTicksPerSecond();
    return;
}
}   // namespace f4m_141a77300

// @f4 0x141a77300
// hkStopwatch::secondsFromTicks   hkstopwatch.cpp:28
namespace f4m_141a77310 {
extern void hkStopwatch_divide64(uint64_t, uint64_t);
extern uint64_t hkSystemClock_getTicksPerSecond(void);

void hkStopwatch_secondsFromTicks(uint64_t argument1)
{
  uint64_t value1;

  value1 = hkSystemClock_getTicksPerSecond();
  hkStopwatch_divide64((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a77310

// @f4 0x141a77330
// hkStopwatch::divide64   hkstopwatch.cpp:13
namespace f4m_141a77340 {
float hkStopwatch_divide64(int64_t argument1,int64_t argument2)
{
  return (float)((double)argument1 / (double)argument2);
}
}   // namespace f4m_141a77340
