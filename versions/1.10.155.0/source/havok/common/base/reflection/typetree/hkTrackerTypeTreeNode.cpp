#include "havok/common/base/container/substring/hksubstring.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/system/io/ostream/hkostream.h"

hkTrackerTypeTreeNode::hkTrackerTypeTreeNode(hkTrackerTypeTreeNode::Type aeType) : m_type(aeType) {
    m_name.m_start = 0;
    m_name.m_end = 0;
    m_dimension = 0;
    m_contains = 0;
    m_next = 0;
}

void hkTrackerTypeTreeNode::dumpType(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode, hkOstream &arOstream) {
    if (!apTrackerTypeTreeNode)
        arOstream << "(Unknown)";
    else
        apTrackerTypeTreeNode->dumpType(arOstream);
}
