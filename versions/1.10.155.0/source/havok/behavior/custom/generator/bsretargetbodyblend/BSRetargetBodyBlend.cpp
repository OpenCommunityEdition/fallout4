#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblend.h"
#include "havok/behavior/custom/generator/bsretargetbodyblend/bsretargetbodyblendutils.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

BSRetargetBodyBlend::~BSRetargetBodyBlend() {}

void BSRetargetBodyBlend::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                   hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
    BSRetargetBodyBlendUtils::generateInternal(arHkbContext, *this, apHkbGeneratorOutput, arHkbGeneratorOutput);
}
