#include "havok/behavior/behavior/modifier/setworldfrommodel/hkbsetworldfrommodelmodifier.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbSetWorldFromModelModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput,
                                                    float afValue) {
    modify(arHkbContext, arHkbGeneratorOutput);
}
