#include "havok/behavior/behavior/modifier/getworldfrommodel/hkbgetworldfrommodelmodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbGetWorldFromModelModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbGetWorldFromModelModifier(*this);
}
