#include "gamebryo/corelibs/nianimation/niblendaccumtransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/niblendinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBlendAccumTransformInterpolator::IsTransformValueSupported() const {
    return true;
}

namespace CreateNS_NiBlendAccumTransformInterpolator {

NiObject * Create() {
    return NiBlendAccumTransformInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBlendAccumTransformInterpolator

void NiBlendAccumTransformInterpolator::LinkObject(NiStream &kStream) {
    NiBlendInterpolator::LinkObject(kStream);
}
