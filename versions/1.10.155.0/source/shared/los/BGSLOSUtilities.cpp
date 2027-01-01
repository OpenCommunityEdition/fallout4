#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "shared/los/bgslosutilities.h"

bool BGSLOSUtilities::TestBit(unsigned char *apBuffer, unsigned int auiBit) {
    return (apBuffer[auiBit >> 3] & (1 << (auiBit & 7))) != 0;
}

unsigned short BGSLOSUtilities::CalculateCellIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > &arCellOffset) {
    if (static_cast<unsigned int>(arCellOffset.x + 2) <= 4 && static_cast<unsigned int>(arCellOffset.y + 2) <= 4)
        return arCellOffset.x + arCellOffset.y * 4 + 12 + arCellOffset.y;
    return 0xFFFF;
}
