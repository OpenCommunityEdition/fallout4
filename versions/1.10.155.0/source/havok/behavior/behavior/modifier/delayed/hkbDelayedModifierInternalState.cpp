#include "havok/behavior/behavior/modifier/delayed/hkbdelayedmodifier.h"
#include "havok/behavior/behavior/modifier/delayed/hkbdelayedmodifierinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"

hkReferencedObject *hkbDelayedModifier::createInternalState() {
    hkbDelayedModifierInternalState *state = new hkbDelayedModifierInternalState;
    return state;
}
