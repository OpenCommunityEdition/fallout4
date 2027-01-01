#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bsistatemanager/bsistatemanagermodifier.h"

hkbNode *BSIStateManagerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSIStateManagerModifier(*this);
}

hkbStateListener *BSIStateManagerModifier::BSIStateManagerStateListener::clone() {
    return this;
}
