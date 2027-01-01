#include "havok/behavior/behavior/sequence/hkbsequence.h"
#include "havok/behavior/behavior/sequence/hkbsequenceinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"

hkReferencedObject *hkbSequence::createInternalState() {
    return new hkbSequenceInternalState;
}
