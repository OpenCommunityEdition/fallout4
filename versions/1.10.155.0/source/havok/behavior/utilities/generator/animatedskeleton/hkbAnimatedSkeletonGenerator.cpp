#include "havok/animation/animation/playback/hkaanimatedskeleton.h"
#include "havok/behavior/utilities/generator/animatedskeleton/hkbanimatedskeletongenerator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator() : hkbGenerator(HKB_NODE_TYPE_OTHER_GENERATOR) {}

hkbNode *hkbAnimatedSkeletonGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbAnimatedSkeletonGenerator(*this);
}

void hkbAnimatedSkeletonGenerator::setAnimatedSkeleton(hkaAnimatedSkeleton *apHkaAnimatedSkeleton) {
    m_animatedSkeleton = apHkaAnimatedSkeleton;
}
