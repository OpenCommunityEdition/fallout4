#include "havok/behavior/behavior/generator/blender/layer/hkblayergeneratorinternalstate.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"

hkReferencedObject *hkbLayerGenerator::createInternalState() {
    hkbLayerGeneratorInternalState *state = new hkbLayerGeneratorInternalState;
    return state;
}
