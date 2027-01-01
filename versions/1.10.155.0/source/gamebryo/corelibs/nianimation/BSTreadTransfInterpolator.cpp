#include "gamebryo/corelibs/nianimation/bstreadtransfinterpolator.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nikeybasedinterpolator.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace CreateNS_BSTreadTransfInterpolator {

NiObject * Create() {
    return BSTreadTransfInterpolator::CreateObject();
}

}  // namespace CreateNS_BSTreadTransfInterpolator

void BSTreadTransfInterpolator::LinkObject(NiStream &arStream) {
    NiKeyBasedInterpolator::LinkObject(arStream);
}

bool BSTreadTransfInterpolator::IsEqual(NiObject *apObject) {
    return NiKeyBasedInterpolator::IsEqual(apObject);
}

unsigned short BSTreadTransfInterpolator::GetKeyChannelCount() const {
    return 1;
}

NiAnimationKey::KeyContent BSTreadTransfInterpolator::GetKeyContent(unsigned short usChannel) const {
    return static_cast<NiAnimationKey::KeyContent>(usChannel == 0 ? 0 : 6);
}

bool BSTreadTransfInterpolator::IsTransformValueSupported() const {
    return true;
}
