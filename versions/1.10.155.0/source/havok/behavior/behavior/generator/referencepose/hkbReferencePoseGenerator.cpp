#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/referencepose/hkbreferenceposegenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbReferencePoseGenerator::hkbReferencePoseGenerator() : hkbGenerator(HKB_NODE_TYPE_REFERENCE_POSE_GENERATOR), m_skeleton(0) {}

hkbReferencePoseGenerator::hkbReferencePoseGenerator(const hkaSkeleton *apHkaSkeleton) :
                                                     hkbGenerator(HKB_NODE_TYPE_REFERENCE_POSE_GENERATOR), m_skeleton(apHkaSkeleton) {}

hkbReferencePoseGenerator::hkbReferencePoseGenerator(const hkbReferencePoseGenerator &arHkbReferencePoseGenerator) :
                                                     hkbGenerator(arHkbReferencePoseGenerator),
                                                     m_skeleton(arHkbReferencePoseGenerator.m_skeleton) {}

hkbNode *hkbReferencePoseGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbReferencePoseGenerator(*this);
}
