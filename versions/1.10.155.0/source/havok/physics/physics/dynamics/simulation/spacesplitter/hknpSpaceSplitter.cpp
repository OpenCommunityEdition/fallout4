#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

int cellToLinkCount(int aiValue) {
    return (aiValue + 1) * aiValue >> 1;
}

void hknpSpaceSplitter::setNumCells(int aiValue) {
    m_numGridCells = aiValue;
    m_numLinks = (aiValue + 1) * aiValue >> 1;
}

void hknpSpaceSplitter::initSortedLinks(int n) {
    int numLinks = n * (n + 1) >> 1;
    hkArray<Link, hkContainerHeapAllocator> links;
    for (int s = 0; s < n; ++s) {
        for (int i = 0; i + s < n; ++i) {
            Link j(static_cast<unsigned char>(i), static_cast<unsigned char>(i + s));
            links.pushBack(j);
        }
    }
    m_linksSortedForMultithreadedSolving.setSize(links.getSize());
    scheduleLinks(n, numLinks, const_cast<Link *>(links.begin()), const_cast<Link *>(m_linksSortedForMultithreadedSolving.begin()));
}

hknpSingleCellSpaceSplitter::hknpSingleCellSpaceSplitter() : hknpSpaceSplitter(TYPE_SINGLE) {
    setNumCells(1);
    m_linksSortedForMultithreadedSolving.setSize(1);
    m_linksSortedForMultithreadedSolving[0] = hknpSpaceSplitter::Link(0, 0);
}
