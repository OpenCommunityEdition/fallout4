#include "bsanimation/bsanimationgraphvisitation.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"

namespace BSAnimGraphVisit {

BShkbVisitor::~BShkbVisitor() {
    if (pCharacter)
        pCharacter->removeReference();
}

const hkbBehaviorGraph *BShkbVisitor::GetRootBehaviorGraph() const {
    if (pCharacter)
        return pCharacter->getBehavior();
    return 0;
}

void BShkbVisitor::SetCharacter(hkbCharacter *apCharacter) {
    if (pCharacter)
        pCharacter->removeReference();
    pCharacter = apCharacter;
    apCharacter->addReference();
}

}  // namespace BSAnimGraphVisit
