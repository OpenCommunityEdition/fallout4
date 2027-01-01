#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiBSplineInterpolator::Collapse() {
}

void NiBSplineInterpolator::GuaranteeTimeRange(float __formal, float __formal_) {
}

NiInterpolator * NiBSplineInterpolator::GetSequenceInterpolator(float __formal, float __formal_) {
    return 0;
}

void NiBSplineInterpolator::SetTimeRange(float fStart, float fEnd) {
    m_fStartTime = fStart;
    m_fEndTime = fEnd;
}

NiBSplineBasisData *NiBSplineInterpolator::GetBasisData() const {
    return m_spBasisData;
}

bool NiBSplineInterpolator::UsesCompressedControlPoints() const {
    return false;
}

void NiBSplineInterpolator::LinkObject(NiStream &kStream) {
    NiInterpolator::LinkObject(kStream);
}
