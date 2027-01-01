#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141b13a70
// BSTimer::Enable   bstimer.cpp:125
namespace f4m_141b13a80 {
extern uint64_t BSTimer_uiFrequency;

uint64_t BSTimer_GetHighPrecisionTime();

struct TimingScope_141b13a80
{
    uint64_t startTime;      
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t elapsed;        
    uint64_t unk20;          
    uint64_t startStamp;     
    uint64_t startOffset;    
    uint32_t depth;          
};

void BSTimer_Enable(TimingScope_141b13a80* scope)
{
    if (scope->depth != 0)
    {
        scope->depth--;
        if (scope->depth == 0)
        {
            uint64_t now = BSTimer_GetHighPrecisionTime();
            uint32_t ticks = (uint32_t)(((now - scope->startTime) * 1000) / BSTimer_uiFrequency);
            scope->elapsed = (uint32_t)ticks - scope->startStamp;
            scope->unk20 = ticks - scope->startOffset;
        }
    }
}
}   // namespace f4m_141b13a80

// @f4 0x141b13ac0
// BSTimer::Disable   bstimer.cpp:147
namespace f4m_141b13ad0 {
extern uint64_t BSTimer_uiFrequency;
uint64_t BSTimer_GetHighPrecisionTime();

// One-shot timer snapshot: the first call samples the clock and records the
// elapsed-millisecond deltas; later calls only advance the call counter.
struct TimerSnapshot {
    uint64_t startTime;     // +0x00  clock reading taken at creation
    uint64_t reserved0;     // +0x08  reserved
    uint64_t reserved1;     // +0x10  reserved
    uint64_t previousA;     // +0x18  earlier sample compared against currentA
    uint64_t previousB;     // +0x20  earlier sample compared against currentB
    uint64_t currentA;      // +0x28  newest elapsed-millisecond sample A
    uint64_t currentB;      // +0x30  newest elapsed-millisecond sample B
    uint32_t callCount;     // +0x38  number of calls made so far
};

void BSTimer_Disable(TimerSnapshot* self)
{
    uint32_t count = self->callCount;
    self->callCount = count + 1;
    if (count == 0) {
        uint64_t now = BSTimer_GetHighPrecisionTime();
        uint64_t elapsed = (now - self->startTime) * 1000 / BSTimer_uiFrequency;
        uint32_t ms = (uint32_t)elapsed;
        self->currentA = (uint64_t)ms - self->previousA;
        self->currentB = (uint64_t)ms - self->previousB;
    }
}
}   // namespace f4m_141b13ad0

// @f4 0x142aecda0
// `dynamic initializer for 'appTimer''   bstimer.cpp:23
namespace f4m_142aecdb0 {
extern unsigned char appTimer_f[];
void BSTimer_Init(void* apData, int aiValue);

void init_appTimer()
{
	BSTimer_Init(appTimer_f, 0);
}
}   // namespace f4m_142aecdb0
