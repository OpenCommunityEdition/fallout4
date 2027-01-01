#include <float.h>
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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
