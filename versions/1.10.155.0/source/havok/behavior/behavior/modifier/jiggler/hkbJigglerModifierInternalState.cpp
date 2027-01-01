#include "havok/behavior/behavior/modifier/jiggler/hkbjigglermodifierinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/modifier/jiggler/hkbjigglermodifier.h"

hkReferencedObject *hkbJigglerModifier::createInternalState() {
    hkbJigglerModifierInternalState *state = new hkbJigglerModifierInternalState;
    return state;
}
