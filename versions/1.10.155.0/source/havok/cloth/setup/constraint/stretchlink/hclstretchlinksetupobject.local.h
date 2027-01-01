#pragma once
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"

struct GraphNode {
    hkGeometryUtils::Node *m_node;
    float m_closestFixedDistance;
    int m_closestFixedIndex;
    int m_islandId;
    bool m_processed;
    bool m_fixed;
};
