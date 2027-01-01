#include "havok/common/base/algorithm/unionfind/hkunionfind.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"

void hkUnionFind::merge(const hkUnionFind &arUnionFind) {
    m_isCollapsed = 0;
    for (int i = 0; i < m_numNodes; ++i) {
        if (arUnionFind.m_parents[i] >= 0)
            addEdge(i, arUnionFind.m_parents[i]);
    }
}
