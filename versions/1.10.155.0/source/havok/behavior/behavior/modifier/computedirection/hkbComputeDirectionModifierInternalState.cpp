#include "havok/behavior/behavior/modifier/computedirection/hkbcomputedirectionmodifier.h"
#include "havok/behavior/behavior/modifier/computedirection/hkbcomputedirectionmodifierinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"

hkReferencedObject *hkbComputeDirectionModifier::createInternalState() {
    return new hkbComputeDirectionModifierInternalState;
}
