#include "bsshader/bslight.h"
#include "bsshader/bsshaderproperty.h"

void BSShaderProperty::SetMotionBlurred(bool abIsMotionBlurred) {}

bool BSShaderProperty::QCanBeAffectedByLight(BSLight *apLight) const {
    return apLight->QAffectLand() || ((ulFlags &0x4000) <= 0 && (ulFlags &0x400000000000) <= 0);
}
