#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nipathinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"

unsigned short NiPathInterpolator::GetKeyChannelCount() const {
    return 2;
}

NiAnimationKey::KeyContent NiPathInterpolator::GetKeyContent(unsigned short usChannel) const {
    if (usChannel == 0)
        return NiAnimationKey::POSKEY;
    return static_cast<NiAnimationKey::KeyContent>(usChannel == 1 ? 0 : 6);
}

bool NiPathInterpolator::IsTransformValueSupported() const {
    return true;
}

bool NiPathInterpolator::GetChannelPosed(unsigned short usChannel) const {
    return false;
}

namespace CreateNS_NiPathInterpolator {

NiObject * Create() {
    return NiPathInterpolator::CreateObject();
}

}  // namespace CreateNS_NiPathInterpolator
