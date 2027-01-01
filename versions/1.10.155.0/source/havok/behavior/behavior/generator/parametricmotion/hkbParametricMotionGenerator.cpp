#include "havok/behavior/behavior/generator/parametricmotion/hkbparametricmotiongenerator.h"
#include "havok/behavior/behavior/generator/parametricmotion/hkbproceduralblendergenerator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbParametricMotionGenerator::hkbParametricMotionGenerator(const hkbParametricMotionGenerator &arHkbParametricMotionGenerator) :
                                                           hkbProceduralBlenderGenerator(arHkbParametricMotionGenerator) {
    copyNode(arHkbParametricMotionGenerator, false);
}

hkbNode *hkbParametricMotionGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbParametricMotionGenerator(*this);
}

bool hkbParametricMotionGenerator::isValid(int aiValue) const {
    return aiValue >= 0 && aiValue < m_generators.getSize() && m_generators[aiValue];
}

int hkbParametricMotionGenerator::getNumGenerators() const {
    return m_generators.getSize();
}

hkbGenerator *hkbParametricMotionGenerator::getGenerator(int aiValue) const {
    return m_generators[aiValue];
}

void hkbParametricMotionGenerator::cleanup() {
    hkbProceduralBlenderGenerator::cleanup();
    delete m_animationSpace;
    m_animationSpace = 0;
}
