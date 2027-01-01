#include "havok/behavior/behavior/modifier/getup/hkbgetupmodifier.h"
#include "havok/behavior/behavior/modifier/getup/hkbgetupmodifierinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"

hkReferencedObject *hkbGetUpModifier::createInternalState() {
    hkbGetUpModifierInternalState *state = new hkbGetUpModifierInternalState;
    return state;
}
