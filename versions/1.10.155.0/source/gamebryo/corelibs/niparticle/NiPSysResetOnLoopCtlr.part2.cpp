#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>
#include <cmath>

// @f4 0x141c77e30
// NiPSysResetOnLoopCtlr::Update   nipsysresetonloopctlr.cpp:29
namespace f4m_141c77e40 {
// The sentinel value marking an unset timer.  src: reasoned name
extern "C" float DAT_142c4b1f4;

// Checks the controller state for the current time.  src: traced callee
extern "C" bool NiTimeController_DontDoUpdate(void* self, float time);

// The reset target.  src: reasoned name
struct ResetTarget {
    uint8_t pad00[0x19c];  // 0x19c
    uint8_t reset;         // 0x19c
};

// The controller being updated.  src: reasoned name
struct Controller {
    uint8_t pad00[0x10];  // 0x010
    uint16_t flags;       // 0x010
    uint8_t pad12[0x1e];  // 0x012
    float current;        // 0x030
    uint8_t pad34[0x04];  // 0x034
    ResetTarget* target;  // 0x038
    uint8_t pad40[0x08];  // 0x040
    float previous;       // 0x048
};

// Resets the loop controller when the time wraps.  src: reasoned name
void NiPSysResetOnLoopCtlr_Update(Controller* self, float* time)
{
    self->flags &= 0xfff9;

    if (self->target == NULL)
        return;

    if (NiTimeController_DontDoUpdate(self, *time))
        return;

    if (DAT_142c4b1f4 == self->previous)
        self->previous = self->current;

    if (self->previous > self->current)
        self->target->reset = 1;

    self->previous = self->current;
}
}   // namespace f4m_141c77e40
