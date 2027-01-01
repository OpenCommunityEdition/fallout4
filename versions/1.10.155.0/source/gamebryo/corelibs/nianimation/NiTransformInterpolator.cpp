#include <float.h>
#include <intrin.h>
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

NiTransformInterpolator::NiTransformInterpolator(NiTransformData *pkData) : m_spData(pkData) {
    m_kTransformValue.m_kTranslate.x = -FLT_MAX;
    m_kTransformValue.m_kRotate.SetX(-FLT_MAX);
    m_usLastTransIdx = 0;
    m_usLastRotIdx = 0;
    m_usLastScaleIdx = 0;
    bPose = false;
    m_kTransformValue.m_fScale = -FLT_MAX;
}

NiTransformInterpolator::NiTransformInterpolator(NiQuatTransform pkData) : m_kTransformValue(pkData), m_usLastTransIdx(0),
                                                 m_usLastRotIdx(0), m_usLastScaleIdx(0), bPose(false) {}

bool NiTransformInterpolator::IsTransformValueSupported() const {
    return true;
}

unsigned short NiTransformInterpolator::GetKeyChannelCount() const {
    return 3;
}

unsigned int NiTransformInterpolator::GetKeyCount(unsigned short usChannel) const {
    if (!usChannel) {
        if (m_spData)
            return m_spData->GetNumPosKeys();
    } else if (usChannel == 1) {
        if (m_spData)
            return m_spData->GetNumRotKeys();
    } else if (usChannel == 2 && m_spData)
        return m_spData->GetNumScaleKeys();
    return 0;
}

NiAnimationKey::KeyContent NiTransformInterpolator::GetKeyContent(unsigned short usChannel) const {
    if (!usChannel)
        return NiAnimationKey::POSKEY;
    if (usChannel == 1)
        return NiAnimationKey::ROTKEY;
    return static_cast<NiAnimationKey::KeyContent>(usChannel == 2 ? 0 : 6);
}

void NiTransformInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spData)
        m_spData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

NiInterpolator *NiTransformInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) {
    NiInterpolator *sequenceInterpolator = NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime);
    if (sequenceInterpolator && m_spData) {
        NiPointer<NiTransformData> spnewData;
        m_spData->GetSequenceData(aStartTime, aEndTime, spnewData);
        static_cast<NiTransformInterpolator *>(sequenceInterpolator)->SetTransformData(spnewData);
        static_cast<NiTransformInterpolator *>(sequenceInterpolator)->m_usLastTransIdx = 0;
        static_cast<NiTransformInterpolator *>(sequenceInterpolator)->m_usLastRotIdx = 0;
        static_cast<NiTransformInterpolator *>(sequenceInterpolator)->m_usLastScaleIdx = 0;
    }
    return sequenceInterpolator;
}

bool NiTransformInterpolator::GetChannelPosed(unsigned short usChannel) const {
    switch (usChannel) {
    case 0:
        if (m_spData && GetKeyCount(usChannel))
            return false;
        return -FLT_MAX != m_kTransformValue.m_kTranslate.x;
    case 1:
        if (m_spData && GetKeyCount(usChannel))
            return false;
        return -FLT_MAX != m_kTransformValue.m_kRotate.m_fX;
    case 2:
        if (m_spData && GetKeyCount(usChannel))
            return false;
        return -FLT_MAX != m_kTransformValue.m_fScale;
    default:
        return false;
    }
}

void NiTransformInterpolator::CopyMembers(NiTransformInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kTransformValue = m_kTransformValue;
    pkDest->m_spData = m_spData;
    pkDest->m_usLastTransIdx = m_usLastTransIdx;
    pkDest->m_usLastRotIdx = m_usLastRotIdx;
    pkDest->m_usLastScaleIdx = m_usLastScaleIdx;
}

namespace CreateNS_NiTransformInterpolator {

NiObject *Create() {
    return NiTransformInterpolator::CreateObject();
}

}  // namespace CreateNS_NiTransformInterpolator

void NiTransformInterpolator::LoadBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::LoadBinary(kStream);
    m_kTransformValue.LoadBinary(kStream);
    NiObject *pResolveLinkID = kStream.ResolveLinkID();
    m_spData = static_cast<NiTransformData *>(pResolveLinkID);
    if (!m_spData && (-FLT_MAX != m_kTransformValue.m_fScale || -FLT_MAX != m_kTransformValue.m_kRotate.m_fX ||
        -FLT_MAX != m_kTransformValue.m_kTranslate.x))
        bPose = true;
    else
        bPose = false;
}

void NiTransformInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}

bool NiTransformInterpolator::RegisterStreamables(NiStream &kStream) {
    if (!NiKeyBasedInterpolator::RegisterStreamables(kStream))
        return false;
    if (m_spData)
        m_spData->RegisterStreamables(kStream);
    return true;
}

void NiTransformInterpolator::SaveBinary(NiStream &kStream) {
    NiKeyBasedInterpolator::SaveBinary(kStream);
    m_kTransformValue.SaveBinary(kStream);
    kStream.SaveLinkID(m_spData);
}

bool NiTransformInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiKeyBasedInterpolator::IsEqual(pkObject))
        return false;
    if (m_kTransformValue != static_cast<NiTransformInterpolator *>(pkObject)->m_kTransformValue)
        return false;
    if ((m_spData && !static_cast<NiTransformInterpolator *>(pkObject)->m_spData) || (!m_spData
        && static_cast<NiTransformInterpolator *>(pkObject)->m_spData))
        return false;
    if (m_spData && !m_spData->IsEqual(static_cast<NiTransformInterpolator *>(pkObject)->m_spData))
        return false;
    return true;
}
