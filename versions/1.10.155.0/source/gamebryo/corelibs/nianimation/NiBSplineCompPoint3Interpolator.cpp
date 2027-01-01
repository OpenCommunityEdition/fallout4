#include "gamebryo/corelibs/nianimation/nibsplinecomppoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinepoint3interpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBSplineCompPoint3Interpolator::UsesCompressedControlPoints() const {
    return true;
}

namespace CreateNS_NiBSplineCompPoint3Interpolator {

NiObject * Create() {
    return NiBSplineCompPoint3Interpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineCompPoint3Interpolator

void NiBSplineCompPoint3Interpolator::LinkObject(NiStream &kStream) {
    NiBSplinePoint3Interpolator::LinkObject(kStream);
}

bool NiBSplineCompPoint3Interpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplinePoint3Interpolator::RegisterStreamables(kStream);
    return bResult != false;
}
