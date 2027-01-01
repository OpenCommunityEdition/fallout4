#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/source/common/base/types/hkbasetypes.h"

int cellToLinkCount(int aiValue) {
    return (aiValue + 1) * aiValue >> 1;
}

void hknpSpaceSplitter::setNumCells(int aiValue) {
    m_numGridCells = aiValue;
    m_numLinks = (aiValue + 1) * aiValue >> 1;
}
