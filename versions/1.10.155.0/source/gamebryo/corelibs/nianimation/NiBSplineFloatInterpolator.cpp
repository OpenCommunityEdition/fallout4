#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplinefloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiBSplineFloatInterpolator::NiBSplineFloatInterpolator(NiBSplineData *pkData, unsigned int kFloatCPHandle,
                                                       NiBSplineBasisData *pkBasisData) : NiBSplineInterpolator(pkData, pkBasisData),
                                                       m_fFloatValue(0.0f), m_kFloatCPHandle(kFloatCPHandle) {}

NiBSplineFloatInterpolator::NiBSplineFloatInterpolator(float kPoseValue) : NiBSplineInterpolator(0, 0), m_fFloatValue(kPoseValue),
                                                       m_kFloatCPHandle(0xFFFF) {}

bool NiBSplineFloatInterpolator::IsFloatValueSupported() const {
    return true;
}

unsigned short NiBSplineFloatInterpolator::GetChannelCount() const {
    return 1;
}

bool NiBSplineFloatInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, float &kValue) {
    if (fTime == m_fLastTime) {
        kValue = m_fFloatValue;
    } else {
        if (m_kFloatCPHandle != 0xFFFF)
            m_spData->GetValueDegree3((fTime - m_fStartTime) / (m_fEndTime - m_fStartTime), &m_fFloatValue, 1, m_spBasisData,
                m_kFloatCPHandle);
        kValue = m_fFloatValue;
        m_fLastTime = fTime;
    }
    return true;
}

unsigned int NiBSplineFloatInterpolator::GetDimension(unsigned short usChannel) const {
    unsigned short a = 0;
    unsigned short b = 0;
    return a == b && b == usChannel;
}

unsigned int NiBSplineFloatInterpolator::GetControlHandle(unsigned short usChannel) const {
    if (usChannel)
        return 65535;
    return m_kFloatCPHandle;
}

void NiBSplineFloatInterpolator::SetControlHandle(unsigned int kControlHandle, unsigned short usChannel) {
    if (usChannel == 0)
        m_kFloatCPHandle = kControlHandle;
}

void NiBSplineFloatInterpolator::CopyMembers(NiBSplineFloatInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBSplineInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_fFloatValue = m_fFloatValue;
    pkDest->m_kFloatCPHandle = m_kFloatCPHandle;
}

namespace CreateNS_NiBSplineFloatInterpolator {

NiObject *Create() {
    return NiBSplineFloatInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineFloatInterpolator

void NiBSplineFloatInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineInterpolator::LinkObject(kStream);
}

bool NiBSplineFloatInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}
