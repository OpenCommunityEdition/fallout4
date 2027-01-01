#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/los/bgslosdata.h"
#include "shared/los/bgslosquadgrid.h"

class BGSLOSData;
class BGSLOSQuadGrid;

class BGSLOSGridData {
public:
    const NiPointer<BGSLOSQuadGrid> & QGrid() const;
    const NiPointer<BGSLOSData> & QLOSData() const { return spLOSData; }
    void SetGrid(BGSLOSQuadGrid *apGrid) { spGrid = apGrid; }
    void SetLOSData(BGSLOSData *apLOSData) { spLOSData = apLOSData; }
protected:
    NiPointer<BGSLOSQuadGrid> spGrid;  // 0x0
    NiPointer<BGSLOSData> spLOSData;  // 0x8
};
