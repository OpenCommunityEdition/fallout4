#pragma once

class BGSLOSData;
class BGSLOSQuadGrid;
template <class T, class U> class BSTPoint2;
template <class T> class BSTPointDefaultOps;

class BGSLOSUtilities {
public:
    static void SetBit(unsigned char * apBuffer, unsigned int auiBit, bool abValue);
    static bool TestBit(unsigned char * apBuffer, unsigned int auiBit);
    static unsigned short CalculateCellIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > & arCellOffset);
    static unsigned char * GetFullLOSData(unsigned short ausQuadIndex, BGSLOSQuadGrid * apGrid, BGSLOSData * apLOSData);
};
