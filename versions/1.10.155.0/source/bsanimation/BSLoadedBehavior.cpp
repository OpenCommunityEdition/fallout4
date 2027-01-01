#include "bsanimation/bsloadedbehavior.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

LoadedBehavior::LoadedBehavior() {
    spLoadedBehavior = 0;
}

LoadedBehavior::LoadedBehavior(hkbBehaviorGraph *apLoadedBehavior) : spLoadedBehavior(apLoadedBehavior) {}

LoadedBehavior::LoadedBehavior(const LoadedBehavior &apLoadedBehavior) : spLoadedBehavior(apLoadedBehavior.spLoadedBehavior) {}
