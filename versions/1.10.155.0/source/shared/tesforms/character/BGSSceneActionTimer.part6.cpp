#include "f4_common.h"
#include <stdint.h>

// @f4 0x14059d5d0
// BGSSceneActionTimer::ComputeSeconds   bgssceneactiontimer.cpp:326
namespace f4m_14059d5e0 {
// An interpolator keeping its current and target values.  src: reasoned name
struct Interpolator {
    uint8_t pad00[0x20];
    float   current;   // +0x20
    float   target;    // +0x24
    uint8_t pad28[8];
    float   output;    // +0x30
};

// src: reasoned name
extern "C" float CombatFormulas_GetRandomBetween(float target, float current);

// Seeds the output from the current value and recomputes it when the target
// differs.  src: reasoned name
void BGSSceneActionTimer_ComputeSeconds(Interpolator* self)
{
    float current = self->current;
    float target = self->target;
    self->output = current;
    if (current != target)
        self->output = CombatFormulas_GetRandomBetween(target, current);
}
}   // namespace f4m_14059d5e0
