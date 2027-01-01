#include "gamebryo/corelibs/nianimation/nibsplinecolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinecompcolorinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBSplineCompColorInterpolator::UsesCompressedControlPoints() const {
    return true;
}

namespace CreateNS_NiBSplineCompColorInterpolator {

NiObject * Create() {
    return NiBSplineCompColorInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineCompColorInterpolator

void NiBSplineCompColorInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineColorInterpolator::LinkObject(kStream);
}

bool NiBSplineCompColorInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineColorInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}
