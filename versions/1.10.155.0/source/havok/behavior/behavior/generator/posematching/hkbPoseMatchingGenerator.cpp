#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/posematching/hkbposematchinggenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

const hkClass *hkbPoseMatchingGenerator::getClassType() const {
    return &staticClass();
}

void hkbPoseMatchingGenerator::update(const hkbContext &arHkbContext, float afValue) {
    updateInternal(arHkbContext, afValue);
    hkbBlenderGenerator::update(arHkbContext, afValue);
}

hkbNode *hkbPoseMatchingGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbPoseMatchingGenerator(*this);
}
