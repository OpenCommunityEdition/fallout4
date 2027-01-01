#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBoolInterpolator::NiBoolInterpolator(NiBoolData *pkBoolData) : m_bBoolValue(NiInterpolator::INVALID_BOOL), m_spBoolData(pkBoolData),
                                       m_uiLastIdx(0) {}

NiBoolInterpolator::NiBoolInterpolator(bool bPoseValue) : m_bBoolValue(bPoseValue) {
    m_spBoolData = 0;
    m_uiLastIdx = 0;
}

bool NiBoolInterpolator::IsBoolValueSupported() const {
    return true;
}

unsigned short NiBoolInterpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int NiBoolInterpolator::GetKeyCount(unsigned short usChannel) const {
    NiBoolData *data = m_spBoolData;
    if (!data)
        return 0;
    return data->GetNumKeys();
}

NiAnimationKey::KeyContent NiBoolInterpolator::GetKeyContent(unsigned short usChannel) const {
    return NiAnimationKey::BOOLKEY;
}

bool NiBoolInterpolator::GetChannelPosed(unsigned short usChannel) const {
    if (m_spBoolData)
        return false;
    if (m_bBoolValue == INVALID_BOOL)
        return false;
    return true;
}

void NiBoolInterpolator::SetPoseValue(bool bPoseValue) {
    m_spBoolData = 0;
    m_bBoolValue = bPoseValue;
}

void NiBoolInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    NiBoolData *data = m_spBoolData;
    if (data)
        data->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

void NiBoolInterpolator::CopyMembers(NiBoolInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_bBoolValue = m_bBoolValue;
    pkDest->m_spBoolData = m_spBoolData;
    pkDest->m_uiLastIdx = m_uiLastIdx;
}

namespace CreateNS_NiBoolInterpolator {

NiObject *Create() {
    return NiBoolInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBoolInterpolator

void NiBoolInterpolator::LoadBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_bBoolValue);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spBoolData = static_cast<NiBoolData *>(pResolveLinkID);
}

void NiBoolInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}

bool NiBoolInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    NiBoolData *obj = m_spBoolData;
    if (obj)
        obj->RegisterStreamables(kStream);
    return true;
}

void NiBoolInterpolator::SaveBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_bBoolValue);
    kStream.SaveLinkID(m_spBoolData);
}
