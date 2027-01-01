#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifier.h"
#include "havok/behavior/behavior/modifier/eventsfromrange/hkbeventsfromrangemodifierinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"

hkReferencedObject *hkbEventsFromRangeModifier::createInternalState() {
    return new hkbEventsFromRangeModifierInternalState;
}
