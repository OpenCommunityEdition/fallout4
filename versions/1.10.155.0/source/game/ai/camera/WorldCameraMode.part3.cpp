#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140841d30
// BSTimer::BSTimer   bstimer.h:48
namespace f4m_140841d40 {
void BSTimer_Init(void*, int);

void* BSTimer_ctor(void* apArg1)
{
    BSTimer_Init(apArg1, 0);
    return apArg1;
}
}   // namespace f4m_140841d40

// @f4 0x140841e90
// BSTimer::GetHighPrecisionTickCount   bstimer.h:96
namespace f4m_140841ea0 {
extern uint64_t BSTimer_uiFrequency;  // the tick frequency

// src: reasoned name. A timer holding its 64-bit start tick at +0.
class TickTimer {
public:
    uint64_t BSTimer_GetHighPrecisionTime();  // the current tick
    uint64_t BSTimer_GetHighPrecisionTickCount();

    uint64_t start;  // 00
};

// Returns the milliseconds elapsed since the start tick.
uint64_t TickTimer::BSTimer_GetHighPrecisionTickCount()
{
    return (BSTimer_GetHighPrecisionTime() - start) * 1000 / BSTimer_uiFrequency;
}
}   // namespace f4m_140841ea0

// @f4 0x140841f40
// BSTimer::Update   bstimer.h:58
namespace f4m_140841f50 {
extern uint64_t BSTimer_uiFrequency; // the timer frequency (ticks per second)

uint64_t BSTimer_GetHighPrecisionTime(); // the current tick count

// src: reasoned
struct Timer_140841f50
{
    void BSTimer_Update_2();
    void BSTimer_Update(uint64_t milliseconds);

    uint64_t start; // 0x00
};

// Reports the milliseconds elapsed since the start.
void Timer_140841f50::BSTimer_Update_2()
{
    BSTimer_Update((BSTimer_GetHighPrecisionTime() - start) * 1000 / BSTimer_uiFrequency);
}
}   // namespace f4m_140841f50
