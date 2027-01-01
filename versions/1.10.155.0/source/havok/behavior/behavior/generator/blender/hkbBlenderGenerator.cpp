#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.local.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbBlenderGenerator::~hkbBlenderGenerator() {
    if (getAllocatedSize()) {
        for (int i = 0; i < m_children.getSize(); ++i) {
            hkbBlenderGeneratorChild *c = m_children[i];
            if (c) {
                if (c->m_generator)
                    c->m_generator->removeReference();
                m_children[i]->removeReference();
            }
        }
    }
}

void hkbBlenderGenerator::collectBindables(hkbBindableCollector &collector) {
    collector.collectBindable(this);
    int numChildren = m_children.getSize();
    for (int i = 0; i < numChildren; ++i)
        m_children[i]->collectBindables(collector);
}

void hkbBlenderGenerator::deactivate(const hkbContext &context) {
    m_sortedChildren.clearAndDeallocate();
    int numChildren = m_childrenInternalStates.getSize();
    for (int i = 0; i < numChildren; ++i)
        m_childrenInternalStates[i].m_isActive = false;
    m_numActiveChildren = 0;
}

void hkbBlenderGenerator::setLocalTime(const hkbContext &arHkbContext, float afValue) {
    updateSync(arHkbContext);
}

int hkbBlenderGenerator::getMaxNumChildren(int aiValue) {
    if ((static_cast<unsigned char>(aiValue) & 1) != 0)
        return m_numActiveChildren;
    return m_children.getSize();
}

bool hkbBlenderGenerator::isValid(const hkbCharacter *character, hkStringPtr &errorString) const {
    if (!m_children.getSize()) {
        errorString = "A blender must have at least one child.";
        return false;
    }
    for (int i = 0; i < m_children.getSize(); ++i) {
        hkbBlenderGeneratorChild *child = m_children[i];
        if (!child || !child->m_generator) {
            errorString = "One of the children is unspecified";
            return false;
        }
        if (child->m_worldFromModelWeight < 0.0f || child->m_worldFromModelWeight > 1.0f) {
            errorString = "Motion weight needs to be between 0 and 1.0";
            return false;
        }
        if (!(m_flags & 0x10)) {
            if (child->m_weight < 0.0f || child->m_weight > 1.0f) {
                errorString = "Non parametric blend children should have weight between 0.0 and 1.0";
                return false;
            }
        }
    }
    return true;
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

void hkbBlenderGenerator::computeEndInterval() {
    int numChildren = m_children.getSize();
    if (m_sortedChildren.getSize() != numChildren) {
        m_sortedChildren.reserveExactly(numChildren);
        m_sortedChildren.setSize(numChildren);
        for (short i = 0; i < numChildren; ++i)
            m_sortedChildren[i] = i;
    }
    LessThan less;
    less.m_children = const_cast<hkbBlenderGeneratorChild **>(m_children.begin());
    hkAlgorithm::bubbleSort(const_cast<short *>(m_sortedChildren.begin()), numChildren, less);
    short cyclic = m_flags & 0x20;
    float low;
    float high;
    if (cyclic) {
        low = m_minCyclicBlendParameter;
        high = m_maxCyclicBlendParameter;
    } else {
        low = m_children[m_sortedChildren[0]]->m_weight;
        high = m_children[m_sortedChildren[numChildren - 1]]->m_weight;
    }
    float fValue;
    if (m_blendParameter <= low) {
        fValue = low;
    } else if (m_blendParameter >= high)
        fValue = cyclic ? low : high;
    else
        fValue = m_blendParameter;
    int end = 0;
    for (; end < numChildren; ++end) {
        if (fValue < m_children[m_sortedChildren[end]]->m_weight)
            break;
    }
    if (!end && cyclic) {
        float first = m_children[m_sortedChildren[0]]->m_weight;
        float last = m_children[m_sortedChildren[numChildren - 1]]->m_weight;
        m_endIntervalWeight = 1.0f - (first - fValue) / (m_maxCyclicBlendParameter - last + (first - m_minCyclicBlendParameter));
    } else if (end >= numChildren) {
        if (cyclic) {
            float otherLast = m_children[m_sortedChildren[numChildren - 1]]->m_weight;
            float otherFirst = m_children[m_sortedChildren[0]]->m_weight;
            m_endIntervalWeight = (fValue - otherLast) / (otherFirst - m_minCyclicBlendParameter + (m_maxCyclicBlendParameter - otherLast));
            end = 0;
        } else {
            end = static_cast<short>(numChildren - 1);
            m_endIntervalWeight = 1.0f;
        }
    } else {
        float beginWeight = m_children[m_sortedChildren[end - 1]]->m_weight;
        m_endIntervalWeight = (fValue - beginWeight) / (m_children[m_sortedChildren[end]]->m_weight - beginWeight);
    }
    m_endIntervalIndex = m_sortedChildren[end];
    m_beginIntervalIndex = m_sortedChildren[!end ? numChildren - 1 : end - 1];
}
