#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinecolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBSplineColorInterpolator::NiBSplineColorInterpolator(NiBSplineData *pkData, unsigned int kColorACPHandle,
    NiBSplineBasisData *pkBasisData) : NiBSplineInterpolator(pkData, pkBasisData) {
    m_kColorACPHandle = kColorACPHandle;
}

bool NiBSplineColorInterpolator::IsColorAValueSupported() const {
    return true;
}

unsigned short NiBSplineColorInterpolator::GetChannelCount() const {
    return 1;
}

unsigned int NiBSplineColorInterpolator::GetControlHandle(unsigned short usChannel) const {
    if (usChannel)
        return 65535;
    return m_kColorACPHandle;
}

void NiBSplineColorInterpolator::SetControlHandle(unsigned int kControlHandle, unsigned short usChannel) {
    if (!usChannel)
        m_kColorACPHandle = kControlHandle;
}

namespace CreateNS_NiBSplineColorInterpolator {

NiObject *Create() {
    return NiBSplineColorInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineColorInterpolator

void NiBSplineColorInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineInterpolator::LinkObject(kStream);
}

bool NiBSplineColorInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}

bool NiBSplineColorInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiBSplineInterpolator::IsEqual(pkObject))
        return false;
    if (m_kColorAValue.r != static_cast<NiBSplineColorInterpolator *>(pkObject)->m_kColorAValue.r
        || m_kColorAValue.g != static_cast<NiBSplineColorInterpolator *>(pkObject)->m_kColorAValue.g
        || m_kColorAValue.b != static_cast<NiBSplineColorInterpolator *>(pkObject)->m_kColorAValue.b
        || m_kColorAValue.a != static_cast<NiBSplineColorInterpolator *>(pkObject)->m_kColorAValue.a)
        return false;
    if (static_cast<NiBSplineColorInterpolator *>(pkObject)->m_kColorACPHandle != m_kColorACPHandle)
        return false;
    return true;
}
