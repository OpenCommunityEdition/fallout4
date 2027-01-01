#include "havok/common/base/algorithm/unionfind/hkunionfind.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

void hkUnionFind::clear() {
    for (int i = 0; i < m_numNodes; ++i)
        m_parents[i] = -1;
    m_isCollapsed = 1;
    m_numRoots = -1;
}

void hkUnionFind::merge(const hkUnionFind &arUnionFind) {
    m_isCollapsed = 0;
    for (int i = 0; i < m_numNodes; ++i) {
        if (arUnionFind.m_parents[i] >= 0)
            addEdge(i, arUnionFind.m_parents[i]);
    }
}

int hkUnionFind::moveBiggestGroupToIndexZero(hkArray<int, hkContainerHeapAllocator> &counts) {
    int numBuckets = counts.getSize();
    int maxVal = *counts.begin();
    int maxIdx = 0;
    for (int i = 1; i < numBuckets; ++i) {
        if (counts[i] > maxVal) {
            maxVal = counts[i];
            maxIdx = i;
        }
    }
    if (!maxIdx)
        return 0;
    hkArray<int, hkContainerTempAllocator> remap(numBuckets);
    for (int j = 0; j < numBuckets; ++j)
        remap[j] = j;
    *remap.begin() = maxIdx;
    remap[maxIdx] = 0;
    int iValue = counts[maxIdx];
    counts[maxIdx] = *counts.begin();
    *counts.begin() = iValue;
    for (int k = 0; k < m_numNodes; ++k)
        m_parents[k] = remap[m_parents[k]];
    return maxIdx;
}
