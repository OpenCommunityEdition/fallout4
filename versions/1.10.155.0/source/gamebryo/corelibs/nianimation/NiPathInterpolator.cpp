#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatkey.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/nipathinterpolator.h"
#include "gamebryo/corelibs/nianimation/niposdata.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void _NiFree(void *);

NiPathInterpolator::~NiPathInterpolator() {
    m_spPathData = 0;
    m_spPctData = 0;
    _NiFree(m_pfPartialLength);
}

unsigned short NiPathInterpolator::GetKeyChannelCount() const {
    return 2;
}

unsigned int NiPathInterpolator::GetKeyCount(unsigned short usChannel) const {
    if (!usChannel) {
        if (m_spPathData)
            return m_spPathData->GetNumKeys();
    } else if (usChannel == 1 && m_spPctData)
        return m_spPctData->GetNumKeys();
    return 0;
}

NiAnimationKey::KeyContent NiPathInterpolator::GetKeyContent(unsigned short usChannel) const {
    if (!usChannel)
        return NiAnimationKey::POSKEY;
    return static_cast<NiAnimationKey::KeyContent>(usChannel == 1 ? 0 : 6);
}

void NiPathInterpolator::ReplacePctKeys(NiFloatKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (!m_spPctData) {
        NiFloatData *pFloatData = new NiFloatData;
        m_spPctData = pFloatData;
    }
    m_spPctData->ReplaceAnim(pkKeys, uiNumKeys, eType);
    m_uiLastPctIdx = 0;
}

void NiPathInterpolator::SetConstantVelocityData() {
    if ((m_uFlags.QFlags() & 1) != 0) {
        m_fTotalLength = GetTotalPathLength();
        m_uFlags.SetBit(false, 1);
    }
}

bool NiPathInterpolator::IsTransformValueSupported() const {
    return true;
}

bool NiPathInterpolator::GetChannelPosed(unsigned short usChannel) const {
    return false;
}

void NiPathInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spPctData)
        m_spPctData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

NiInterpolator *NiPathInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) {
    NiInterpolator *sequenceInterpolator = NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime);
    if (m_spPctData && sequenceInterpolator) {
        NiPointer<NiFloatData> spnewPctData;
        m_spPctData->GetSequenceData(aStartTime, aEndTime, spnewPctData);
        static_cast<NiPathInterpolator *>(sequenceInterpolator)->SetPctData(spnewPctData);
        static_cast<NiPathInterpolator *>(sequenceInterpolator)->m_uiLastPctIdx = 0;
    }
    return sequenceInterpolator;
}

void NiPathInterpolator::ProcessClone(NiCloningProcess &kCloning) {
    NiObject::ProcessClone(kCloning);
    if (m_spPathData)
        m_spPathData->ProcessClone(kCloning);
    if (m_spPctData)
        m_spPctData->ProcessClone(kCloning);
}

namespace CreateNS_NiPathInterpolator {

NiObject *Create() {
    return NiPathInterpolator::CreateObject();
}

}  // namespace CreateNS_NiPathInterpolator

void NiPathInterpolator::LoadBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uFlags);
    NiStreamLoadEnum(kStream, m_eBankDir);
    NiStreamLoadBinary(kStream, m_fMaxBankAngle);
    NiStreamLoadBinary(kStream, m_fSmoothing);
    NiStreamLoadBinary(kStream, m_sFollowAxis);
    kStream.ReadLinkID();
    kStream.ReadLinkID();
}

bool NiPathInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    if (m_spPathData)
        m_spPathData->RegisterStreamables(kStream);
    if (m_spPctData)
        m_spPctData->RegisterStreamables(kStream);
    return true;
}

void NiPathInterpolator::SaveBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveEnum(kStream, m_eBankDir);
    NiStreamSaveBinary(kStream, m_fMaxBankAngle);
    NiStreamSaveBinary(kStream, m_fSmoothing);
    NiStreamSaveBinary(kStream, m_sFollowAxis);
    kStream.SaveLinkID(m_spPathData);
    kStream.SaveLinkID(m_spPctData);
}

void NiPathInterpolator::GetActiveTimeRangeImpl(float &arBegin, float &arEnd) const {
    const_cast<NiPathInterpolator *>(this)->GetChannelTimeRange(1, arBegin, arEnd);
}
