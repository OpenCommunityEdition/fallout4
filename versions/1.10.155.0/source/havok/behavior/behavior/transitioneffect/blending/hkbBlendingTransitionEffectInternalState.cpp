#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"
#include "havok/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffectinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"

hkReferencedObject *hkbBlendingTransitionEffect::createInternalState() {
    return new hkbBlendingTransitionEffectInternalState;
}
