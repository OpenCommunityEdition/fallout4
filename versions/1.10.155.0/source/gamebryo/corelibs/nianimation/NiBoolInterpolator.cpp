#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nibooldata.h"
#include "gamebryo/corelibs/nianimation/niboolinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool NiBoolInterpolator::IsBoolValueSupported() const {
    return true;
}

unsigned short NiBoolInterpolator::GetKeyChannelCount() const {
    return 1;
}

unsigned int NiBoolInterpolator::GetKeyCount(unsigned short usChannel) const {
    NiBoolData * data = m_spBoolData;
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

void NiBoolInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime) {
    NiBoolData * data = m_spBoolData;
    if (data)
        data->GuaranteeKeysAtStartAndEnd(fStartTime, fEndTime);
}

namespace CreateNS_NiBoolInterpolator {

NiObject * Create() {
    return NiBoolInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBoolInterpolator

void NiBoolInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}
