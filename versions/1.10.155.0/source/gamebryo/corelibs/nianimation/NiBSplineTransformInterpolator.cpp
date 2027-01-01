#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinetransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBSplineTransformInterpolator::IsTransformValueSupported() const {
    return true;
}

unsigned short NiBSplineTransformInterpolator::GetChannelCount() const {
    return 3;
}

unsigned int NiBSplineTransformInterpolator::GetDimension(unsigned short usChannel) const {
    switch (usChannel) {
    case 0:
        return 3;
    case 1:
        return 4;
    case 2:
        return 1;
    default:
        return 0;
    }
}

unsigned int NiBSplineTransformInterpolator::GetDegree(unsigned short usChannel) const {
    switch (usChannel) {
    case 0:
        return 3;
    case 1:
        return 3;
    case 2:
        return 3;
    default:
        return 0;
    }
}

unsigned int NiBSplineTransformInterpolator::GetControlHandle(unsigned short usChannel) const {
    switch (usChannel) {
    case 0:
        return m_kTransCPHandle;
    case 1:
        return m_kRotCPHandle;
    case 2:
        return m_kScaleCPHandle;
    default:
        return 65535;
    }
}

void NiBSplineTransformInterpolator::SetControlHandle(unsigned int kControlHandle, unsigned short usChannel) {
    switch (usChannel) {
    case 0:
        m_kTransCPHandle = kControlHandle;
        break;
    case 1:
        m_kRotCPHandle = kControlHandle;
        break;
    case 2:
        m_kScaleCPHandle = kControlHandle;
        break;
    }
}

namespace CreateNS_NiBSplineTransformInterpolator {

NiObject * Create() {
    return NiBSplineTransformInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineTransformInterpolator

void NiBSplineTransformInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineInterpolator::LinkObject(kStream);
}

bool NiBSplineTransformInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}
