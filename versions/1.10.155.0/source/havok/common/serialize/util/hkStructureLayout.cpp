#include "havok/source/common/serialize/util/hkstructurelayout.h"

hkStructureLayout::hkStructureLayout() : m_rules(HostLayoutRules) {}

hkStructureLayout::hkStructureLayout(const hkStructureLayout::LayoutRules &arLayoutRules) : m_rules(arLayoutRules) {}
