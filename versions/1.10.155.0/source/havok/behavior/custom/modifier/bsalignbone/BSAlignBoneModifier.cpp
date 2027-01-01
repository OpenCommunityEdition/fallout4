#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bsalignbone/bsalignbonemodifier.h"

hkbNode *BSAlignBoneModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSAlignBoneModifier(*this);
}
