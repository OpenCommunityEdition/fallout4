#include "havok/behavior/behavior/modifier/combinetransforms/hkbcombinetransformsmodifier.h"
#include "havok/behavior/behavior/modifier/combinetransforms/hkbcombinetransformsmodifierutils.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbCombineTransformsModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbCombineTransformsModifierUtils::modifyInternal(*this);
}
