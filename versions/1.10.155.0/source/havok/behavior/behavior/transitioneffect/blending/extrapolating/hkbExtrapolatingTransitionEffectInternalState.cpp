#include "havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbextrapolatingtransitioneffect.h"
#include "havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbextrapolatingtransitioneffectinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"

hkReferencedObject *hkbExtrapolatingTransitionEffect::createInternalState() {
    return new hkbExtrapolatingTransitionEffectInternalState;
}
