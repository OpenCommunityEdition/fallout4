#include "bsanimation/bsanimationgraphvisitation.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"

namespace BSAnimGraphVisit {

const hkbBehaviorGraph *BShkbVisitor::GetRootBehaviorGraph() const {
    if (pCharacter)
        return pCharacter->getBehavior();
    return 0;
}

}  // namespace BSAnimGraphVisit
