#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinepoint3interpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator(const NiPoint3 &kPoseValue) : NiBSplineInterpolator(0, 0) {
    m_kPoint3Value.x = kPoseValue.x;
    m_kPoint3Value.y = kPoseValue.y;
    m_kPoint3Value.z = kPoseValue.z;
    m_kPoint3CPHandle = 65535;
}

bool NiBSplinePoint3Interpolator::IsPoint3ValueSupported() const {
    return true;
}

unsigned short NiBSplinePoint3Interpolator::GetChannelCount() const {
    return 1;
}

unsigned int NiBSplinePoint3Interpolator::GetControlHandle(unsigned short usChannel) const {
    if (usChannel != 0)
        return 65535;
    return m_kPoint3CPHandle;
}

void NiBSplinePoint3Interpolator::SetControlHandle(unsigned int kControlHandle, unsigned short usChannel) {
    if (usChannel == 0)
        m_kPoint3CPHandle = kControlHandle;
}

namespace CreateNS_NiBSplinePoint3Interpolator {

NiObject * Create() {
    return NiBSplinePoint3Interpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplinePoint3Interpolator

void NiBSplinePoint3Interpolator::LinkObject(NiStream &kStream) {
    NiBSplineInterpolator::LinkObject(kStream);
}

bool NiBSplinePoint3Interpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}
