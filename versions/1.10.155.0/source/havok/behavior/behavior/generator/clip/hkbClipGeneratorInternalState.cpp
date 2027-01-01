#include "havok/behavior/behavior/generator/clip/hkbclipgeneratorinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"

hkReferencedObject *hkbClipGenerator::createInternalState() {
    return new hkbClipGeneratorInternalState;
}
