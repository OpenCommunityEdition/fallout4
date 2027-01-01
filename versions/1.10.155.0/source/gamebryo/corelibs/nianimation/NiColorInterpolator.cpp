#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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
    if (INVALID_COLORA.r == m_kColorValue.r && INVALID_COLORA.g == m_kColorValue.g && INVALID_COLORA.b == m_kColorValue.b
        && INVALID_COLORA.a == m_kColorValue.a)
        return false;
    return true;
}

void NiColorInterpolator::LinkObject(NiStream &kStream) {
    NiKeyBasedInterpolator::LinkObject(kStream);
}
