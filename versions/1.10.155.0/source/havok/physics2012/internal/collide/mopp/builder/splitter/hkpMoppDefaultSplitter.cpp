#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppdefaultsplitter.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplittypes.h"

hkpMoppDefaultSplitter::~hkpMoppDefaultSplitter() {
}

float hkpMoppDefaultSplitter::calcAxisLengthCost(float afValue, float afValue2) {
    return (afValue - afValue2) / afValue * ((afValue - afValue2) / afValue) * ((afValue - afValue2) / afValue) * 16.0f;
}

void hkpMoppDefaultSplitter::releaseNode(hkpMoppTreeNode *apMoppTreeNode) {
    if (apMoppTreeNode) {
        if (apMoppTreeNode->m_isTerminal) {
            apMoppTreeNode->m_parent = reinterpret_cast<hkpMoppTreeInternalNode *>(m_freeTerminals.m_elems);
            ++m_freeTerminals.m_freeElems;
            m_freeTerminals.m_elems = reinterpret_cast<hkpFreeListElem *>(apMoppTreeNode);
        } else {
            apMoppTreeNode->m_parent = reinterpret_cast<hkpMoppTreeInternalNode *>(m_freeNodes.m_elems);
            ++m_freeNodes.m_freeElems;
            m_freeNodes.m_elems = reinterpret_cast<hkpFreeListElem *>(apMoppTreeNode);
        }
    }
}

int hkpMoppDefaultSplitter::getFreeNodes() {
    return m_freeTerminals.m_freeElems + m_freeNodes.m_freeElems;
}
