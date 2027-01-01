#include <intrin.h>
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquaternioninterpolator.h"
#include "gamebryo/corelibs/nianimation/nirotdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiQuaternionInterpolator::NiQuaternionInterpolator(NiRotData *pkQuaternionData) : m_kQuaternionValue(INVALID_QUATERNION),
    m_spQuaternionData(pkQuaternionData), m_uiLastIdx(0) {
}

NiQuaternionInterpolator::NiQuaternionInterpolator(NiQuaternion kPoseValue) : m_kQuaternionValue(kPoseValue), m_uiLastIdx(0) {
}

bool NiQuaternionInterpolator::IsQuaternionValueSupported() const {
    return true;
}

unsigned short NiQuaternionInterpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int NiQuaternionInterpolator::GetKeyCount(unsigned short usChannel) const {
    NiRotData *pRotData = m_spQuaternionData;
    if (!pRotData)
        return reinterpret_cast<unsigned int>(pRotData);
    return pRotData->GetNumKeys();
}

NiAnimationKey::KeyContent NiQuaternionInterpolator::GetKeyContent(unsigned short usChannel) const {
    return NiAnimationKey::ROTKEY;
}

bool NiQuaternionInterpolator::GetChannelPosed(unsigned short usChannel) const {
    if (m_spQuaternionData)
        return false;
    if (INVALID_QUATERNION.m_fW != m_kQuaternionValue.m_fW || INVALID_QUATERNION.m_fX != m_kQuaternionValue.m_fX
        || INVALID_QUATERNION.m_fY != m_kQuaternionValue.m_fY || INVALID_QUATERNION.m_fZ != m_kQuaternionValue.m_fZ)
        return true;
    return false;
}

void NiQuaternionInterpolator::SetPoseValue(NiQuaternion kPoseValue) {
    m_spQuaternionData = 0;
    m_kQuaternionValue = kPoseValue;
}

void NiQuaternionInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spQuaternionData)
        m_spQuaternionData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

void NiQuaternionInterpolator::CopyMembers(NiQuaternionInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kQuaternionValue = m_kQuaternionValue;
    pkDest->m_spQuaternionData = m_spQuaternionData;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

namespace CreateNS_NiQuaternionInterpolator {

NiObject *Create() {
    return NiQuaternionInterpolator::CreateObject();
}

}  // namespace CreateNS_NiQuaternionInterpolator

void NiQuaternionInterpolator::LoadBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::LoadBinary(kStream);
    m_kQuaternionValue.LoadBinary(kStream);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spQuaternionData = static_cast<NiRotData *>(pResolveLinkID);
}

void NiQuaternionInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}

bool NiQuaternionInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    if (m_spQuaternionData)
        m_spQuaternionData->RegisterStreamables(kStream);
    return true;
}

void NiQuaternionInterpolator::SaveBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::SaveBinary(kStream);
    m_kQuaternionValue.SaveBinary(kStream);
    kStream.SaveLinkID(m_spQuaternionData);
}
