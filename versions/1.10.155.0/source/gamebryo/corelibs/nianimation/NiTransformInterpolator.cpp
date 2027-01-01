#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nianimation/nitransformdata.h"
#include "gamebryo/corelibs/nianimation/nitransforminterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiTransformInterpolator::IsTransformValueSupported() const {
    return true;
}

unsigned short NiTransformInterpolator::GetKeyChannelCount() const {
    return 3;
}

unsigned int NiTransformInterpolator::GetKeyCount(unsigned short usChannel) const {
    if (usChannel == 0) {
        if (m_spData)
            return m_spData->GetNumPosKeys();
    } else if (usChannel == 1) {
        if (m_spData)
            return m_spData->GetNumRotKeys();
    } else if (usChannel == 2 &&m_spData)
        return m_spData->GetNumScaleKeys();
    return 0;
}

NiAnimationKey::KeyContent NiTransformInterpolator::GetKeyContent(unsigned short usChannel) const {
    if (usChannel == 0)
        return NiAnimationKey::POSKEY;
    if (usChannel == 1)
        return NiAnimationKey::ROTKEY;
    return static_cast<NiAnimationKey::KeyContent>(usChannel == 2 ? 0 : 6);
}

void NiTransformInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    if (m_spData)
        m_spData->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

namespace CreateNS_NiTransformInterpolator {

NiObject * Create() {
    return NiTransformInterpolator::CreateObject();
}

}  // namespace CreateNS_NiTransformInterpolator

void NiTransformInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}
