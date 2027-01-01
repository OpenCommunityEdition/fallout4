#include "gamebryo/corelibs/nianimation/nibsplinecomptransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinetransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBSplineCompTransformInterpolator::UsesCompressedControlPoints() const {
    return true;
}

namespace CreateNS_NiBSplineCompTransformInterpolator {

NiObject * Create() {
    return NiBSplineCompTransformInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineCompTransformInterpolator

void NiBSplineCompTransformInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineTransformInterpolator::LinkObject(kStream);
}

bool NiBSplineCompTransformInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBSplineTransformInterpolator::RegisterStreamables(kStream) != false;
}
