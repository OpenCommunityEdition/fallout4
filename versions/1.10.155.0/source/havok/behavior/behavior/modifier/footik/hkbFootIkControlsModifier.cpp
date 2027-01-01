#include "havok/behavior/behavior/modifier/footik/hkbfootikcontrolsmodifier.h"
#include "havok/behavior/behavior/modifier/footik/hkbfootikcontrolsmodifierutils.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriver.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbNode *hkbFootIkControlsModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbFootIkControlsModifier(*this);
}

void hkbFootIkControlsModifier::activate(const hkbContext &arHkbContext) {
    if (arHkbContext.m_character->getFootIkDriver()) {
        const hkArray<hkbFootIkDriver::InternalLegData, hkContainerHeapAllocator> &kInternalLegData =
            arHkbContext.m_character->getFootIkDriver()->getInternalLegData();
        hkbFootIkControlsModifierUtils::setLegOutputProperties(*this, &kInternalLegData[0], kInternalLegData.getSize());
    }
}
