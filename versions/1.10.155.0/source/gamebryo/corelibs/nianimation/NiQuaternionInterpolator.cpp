#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/niquaternioninterpolator.h"
#include "gamebryo/corelibs/nianimation/nirotdata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiQuaternionInterpolator::IsQuaternionValueSupported() const {
    return true;
}

unsigned short NiQuaternionInterpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int NiQuaternionInterpolator::GetKeyCount(unsigned short usChannel) const {
    NiRotData * pRotData = m_spQuaternionData;
    if (!pRotData)
        return reinterpret_cast<unsigned int>(pRotData);
    unsigned int uiValue = pRotData->GetNumKeys();
    return uiValue;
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

void NiQuaternionInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spQuaternionData)
        m_spQuaternionData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

namespace CreateNS_NiQuaternionInterpolator {

NiObject * Create() {
    return NiQuaternionInterpolator::CreateObject();
}

}  // namespace CreateNS_NiQuaternionInterpolator

void NiQuaternionInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}
