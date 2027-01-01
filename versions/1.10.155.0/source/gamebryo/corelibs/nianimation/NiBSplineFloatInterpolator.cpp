#include <intrin.h>
#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplinefloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBSplineFloatInterpolator::NiBSplineFloatInterpolator(NiBSplineData *pkData, unsigned int kFloatCPHandle,
    NiBSplineBasisData *pkBasisData) : NiBSplineInterpolator(pkData, pkBasisData) {
    m_fFloatValue = 0.0f;
    m_kFloatCPHandle = kFloatCPHandle;
}

NiBSplineFloatInterpolator::NiBSplineFloatInterpolator(float kPoseValue) : NiBSplineInterpolator(0, 0) {
    m_kFloatCPHandle = 65535;
    m_fFloatValue = kPoseValue;
}

bool NiBSplineFloatInterpolator::IsFloatValueSupported() const {
    return true;
}

unsigned short NiBSplineFloatInterpolator::GetChannelCount() const {
    return 1;
}

bool NiBSplineFloatInterpolator::Update(float fTime, NiObjectNET *, float &fValue) {
    if (m_fLastTime == fTime) {
        fValue = m_fFloatValue;
        return true;
    }
    if (m_kFloatCPHandle != 65535)
        m_spData->GetValueDegree3((fTime - m_fStartTime) / (m_fEndTime - m_fStartTime), &m_fFloatValue, 1, m_spBasisData, m_kFloatCPHandle);
    fValue = m_fFloatValue;
    m_fLastTime = fTime;
    return true;
}

bool NiBSplineFloatInterpolator::GetChannelPosed(unsigned short usChannel) const {
    unsigned short expectedIndex = 0;
    if (expectedIndex == usChannel)
        return const_cast<NiBSplineFloatInterpolator *>(this)->GetControlPointCount(expectedIndex) == expectedIndex;
    return false;
}

unsigned int NiBSplineFloatInterpolator::GetDimension(unsigned short usChannel) const {
    unsigned short a = 0;
    unsigned short b = 0;
    return a == b && b == usChannel;
}

void NiBSplineFloatInterpolator::SetPoseValue(float fPoseValue) {
    m_fFloatValue = fPoseValue;
    NiBSplineData *ptmp = m_spData;
    if (ptmp) {
        m_kFloatCPHandle = 65535;
        m_spData = 0;
    }
}

unsigned int NiBSplineFloatInterpolator::GetControlHandle(unsigned short usChannel) const {
    if (usChannel)
        return 65535;
    return m_kFloatCPHandle;
}

void NiBSplineFloatInterpolator::SetControlHandle(unsigned int kControlHandle, unsigned short usChannel) {
    if (!usChannel)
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

void NiBSplineFloatInterpolator::LoadBinary(NiStream &kStream) {
    NiBSplineInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fFloatValue);
    NiStreamLoadBinary(kStream, m_kFloatCPHandle);
}

void NiBSplineFloatInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineInterpolator::LinkObject(kStream);
}

bool NiBSplineFloatInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}

void NiBSplineFloatInterpolator::SaveBinary(NiStream &kStream) {
    NiBSplineInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fFloatValue);
    NiStreamSaveBinary(kStream, m_kFloatCPHandle);
}
