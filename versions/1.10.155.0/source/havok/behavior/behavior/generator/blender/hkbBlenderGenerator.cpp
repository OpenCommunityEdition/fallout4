#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.local.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorchild.h"

bool LessThan::operator()(short asValue, short asValue2) {
    return m_children[asValue]->m_weight < m_children[asValue2]->m_weight;
}
