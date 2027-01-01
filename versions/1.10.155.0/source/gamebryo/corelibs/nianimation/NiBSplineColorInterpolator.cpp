#include <intrin.h>
#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinecolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBSplineColorInterpolator::NiBSplineColorInterpolator(NiBSplineData *pkData, unsigned int kColorACPHandle,
    NiBSplineBasisData *pkBasisData) : NiBSplineInterpolator(pkData, pkBasisData) {
    m_kColorACPHandle = kColorACPHandle;
}

NiBSplineColorInterpolator::NiBSplineColorInterpolator(const NiColorA &kPoseValue) : NiBSplineInterpolator(0, 0),
                                                       m_kColorAValue(kPoseValue), m_kColorACPHandle(0xFFFF) {}

bool NiBSplineColorInterpolator::IsColorAValueSupported() const {
    return true;
}

unsigned short NiBSplineColorInterpolator::GetChannelCount() const {
    return 1;
}

bool NiBSplineColorInterpolator::GetChannelPosed(unsigned short usChannel) const {
    for (unsigned short zero = 0; zero == usChannel; ++zero)
        return !const_cast<NiBSplineColorInterpolator *>(this)->GetControlPointCount(0);
    return false;
}

void NiBSplineColorInterpolator::SetPoseValue(NiColorA &rkPoseValue) {
    m_kColorAValue = rkPoseValue;
    NiBSplineData *ptmp = m_spData;
    if (ptmp) {
        m_kColorACPHandle = 65535;
        m_spData = 0;
    }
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

void NiBSplineColorInterpolator::CopyMembers(NiBSplineColorInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBSplineInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kColorAValue.r = m_kColorAValue.r;
    pkDest->m_kColorAValue.g = m_kColorAValue.g;
    pkDest->m_kColorAValue.b = m_kColorAValue.b;
    pkDest->m_kColorAValue.a = m_kColorAValue.a;
    pkDest->m_kColorACPHandle = m_kColorACPHandle;
}

namespace CreateNS_NiBSplineColorInterpolator {

NiObject *Create() {
    return NiBSplineColorInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineColorInterpolator

void NiBSplineColorInterpolator::LoadBinary(NiStream &kStream) {
    NiBSplineInterpolator::LoadBinary(kStream);
    m_kColorAValue.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_kColorACPHandle);
}

void NiBSplineColorInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineInterpolator::LinkObject(kStream);
}

bool NiBSplineColorInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}

void NiBSplineColorInterpolator::SaveBinary(NiStream &kStream) {
    NiBSplineInterpolator::SaveBinary(kStream);
    m_kColorAValue.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_kColorACPHandle);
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
