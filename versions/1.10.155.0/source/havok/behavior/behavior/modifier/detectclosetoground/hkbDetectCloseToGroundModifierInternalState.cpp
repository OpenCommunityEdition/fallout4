#include "havok/behavior/behavior/modifier/detectclosetoground/hkbdetectclosetogroundmodifier.h"
#include "havok/behavior/behavior/modifier/detectclosetoground/hkbdetectclosetogroundmodifierinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"

hkReferencedObject *hkbDetectCloseToGroundModifier::createInternalState() {
    return new hkbDetectCloseToGroundModifierInternalState;
}
