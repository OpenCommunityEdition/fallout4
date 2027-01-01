#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x140390a50
// BSParticleShaderCubeEmitter::SetDensity   bsparticleshaderemitter.h:270
namespace f4m_140390a60 {
extern "C" {
    extern float DAT_142c846dc;
}

struct TargetStruct {
    uint8_t unk00[0xf60];
    float value;
};

extern "C" void BSParticleShaderCubeEmitter_SetDensity(TargetStruct* self, float val)
{
    float threshold = DAT_142c846dc;
    if (val < threshold)
    {
        self->value = val;
        return;
    }

    self->value = threshold;
}
}   // namespace f4m_140390a60
