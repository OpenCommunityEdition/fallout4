#include <float.h>
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiFloatInterpolator::NiFloatInterpolator(NiFloatData *pkFloatData) : m_fFloatValue(NiInterpolator::INVALID_FLOAT),
                                         m_spFloatData(pkFloatData), m_uiLastIdx(0) {}

NiFloatInterpolator::NiFloatInterpolator(float fPoseValue) : m_fFloatValue(fPoseValue) {
    m_spFloatData = 0;
    m_uiLastIdx = 0;
}

bool NiFloatInterpolator::IsFloatValueSupported() const {
    return true;
}

unsigned short NiFloatInterpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int NiFloatInterpolator::GetKeyCount(unsigned short usChannel) const {
    if (!m_spFloatData)
        return 0;
    return m_spFloatData->GetNumKeys();
}

NiAnimationKey::KeyContent NiFloatInterpolator::GetKeyContent(unsigned short usChannel) const {
    return NiAnimationKey::FLOATKEY;
}

bool NiFloatInterpolator::GetChannelPosed(unsigned short usChannel) const {
    if (m_spFloatData)
        return false;
    if (-FLT_MAX == m_fFloatValue)
        return false;
    return true;
}

void NiFloatInterpolator::SetPoseValue(float fPoseValue) {
    m_spFloatData = 0;
    m_fFloatValue = fPoseValue;
}

void NiFloatInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spFloatData)
        m_spFloatData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

void NiFloatInterpolator::CopyMembers(NiFloatInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_fFloatValue = m_fFloatValue;
    pkDest->m_spFloatData = m_spFloatData;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

namespace CreateNS_NiFloatInterpolator {

NiObject *Create() {
    return NiFloatInterpolator::CreateObject();
}

}  // namespace CreateNS_NiFloatInterpolator

void NiFloatInterpolator::LoadBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fFloatValue);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spFloatData = static_cast<NiFloatData *>(pResolveLinkID);
}

void NiFloatInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}

bool NiFloatInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    if (m_spFloatData)
        m_spFloatData->RegisterStreamables(kStream);
    return true;
}

void NiFloatInterpolator::SaveBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::SaveBinary(kStream);
    NiBinaryStream *output = &kStream.Ostr();
    output->Write(&m_fFloatValue, 4);
    kStream.SaveLinkID(m_spFloatData);
}
