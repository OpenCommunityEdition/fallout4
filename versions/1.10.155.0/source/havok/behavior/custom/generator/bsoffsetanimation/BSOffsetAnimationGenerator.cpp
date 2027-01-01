#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/custom/generator/bsoffsetanimation/bsoffsetanimationgenerator.h"

namespace { int GetNumberOfChildren(BSOffsetAnimationGenerator &, int); }

void BSOffsetAnimationGenerator::activate(const hkbContext &arHkbContext) {
    SetupOffset(arHkbContext);
}

int BSOffsetAnimationGenerator::getMaxNumChildren(int aiValue) {
    return GetNumberOfChildren(*this, aiValue);
}

bool BSOffsetAnimationGenerator::canRecycleOutput() const {
    return true;
}
