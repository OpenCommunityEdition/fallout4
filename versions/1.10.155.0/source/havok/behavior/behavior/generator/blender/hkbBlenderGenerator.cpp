#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.local.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkbBlenderGenerator::setLocalTime(const hkbContext &arHkbContext, float afValue) {
    updateSync(arHkbContext);
}

int hkbBlenderGenerator::getMaxNumChildren(int aiValue) {
    if ((static_cast<unsigned char>(aiValue) & 1) != 0)
        return m_numActiveChildren;
    return m_children.getSize();
}

hkbNode *hkbBlenderGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbBlenderGenerator(*this);
}

bool hkbBlenderGenerator::canRecycleOutput() const {
    return m_numActiveChildren == 1 && 0.0f == m_referencePoseWeightThreshold;
}

void hkbBlenderGenerator::startEcho(float afValue) {
    m_initSync = true;
}

bool LessThan::operator()(short asValue, short asValue2) {
    return m_children[asValue]->m_weight < m_children[asValue2]->m_weight;
}
