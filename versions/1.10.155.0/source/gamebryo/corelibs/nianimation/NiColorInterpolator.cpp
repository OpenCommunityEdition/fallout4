#include <intrin.h>
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiColorInterpolator::NiColorInterpolator(NiColorData *pkColorData) : m_kColorValue(INVALID_COLORA), m_spColorData(pkColorData),
    m_uiLastIdx(0) {
}

NiColorInterpolator::NiColorInterpolator(NiColorA kPoseValue) : m_kColorValue(kPoseValue), m_uiLastIdx(0) {
}

bool NiColorInterpolator::IsColorAValueSupported() const {
    return true;
}

unsigned short NiColorInterpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int NiColorInterpolator::GetKeyCount(unsigned short usChannel) const {
    if (!m_spColorData)
        return 0;
    return m_spColorData->GetNumKeys();
}

NiAnimationKey::KeyContent NiColorInterpolator::GetKeyContent(unsigned short usChannel) const {
    return NiAnimationKey::COLORKEY;
}

bool NiColorInterpolator::GetChannelPosed(unsigned short usChannel) const {
    if (m_spColorData)
        return false;
    if (INVALID_COLORA == m_kColorValue)
        return false;
    return true;
}

void NiColorInterpolator::SetPoseValue(NiColorA kPoseValue) {
    m_spColorData = 0;
    m_kColorValue = kPoseValue;
}

void NiColorInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spColorData)
        m_spColorData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

void NiColorInterpolator::CopyMembers(NiColorInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kColorValue = m_kColorValue;
    pkDest->m_spColorData = m_spColorData;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

namespace CreateNS_NiColorInterpolator {

NiObject *Create() {
    return NiColorInterpolator::CreateObject();
}

}  // namespace CreateNS_NiColorInterpolator

void NiColorInterpolator::LoadBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::LoadBinary(kStream);
    m_kColorValue.LoadBinary(kStream);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spColorData = static_cast<NiColorData *>(pResolveLinkID);
}

void NiColorInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}

bool NiColorInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    if (m_spColorData)
        m_spColorData->RegisterStreamables(kStream);
    return true;
}

void NiColorInterpolator::SaveBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::SaveBinary(kStream);
    m_kColorValue.SaveBinary(kStream);
    kStream.SaveLinkID(m_spColorData);
}
