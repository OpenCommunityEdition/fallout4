#include "havok/behavior/behavior/generator/manualselector/hkbmanualselectorgeneratorinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/generator/manualselector/hkbmanualselectorgenerator.h"

hkReferencedObject *hkbManualSelectorGenerator::createInternalState() {
    hkbManualSelectorGeneratorInternalState *state = new hkbManualSelectorGeneratorInternalState;
    return state;
}
