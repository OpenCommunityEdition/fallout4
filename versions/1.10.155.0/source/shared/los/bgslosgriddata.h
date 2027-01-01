#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BGSLOSData;
class BGSLOSQuadGrid;

class BGSLOSGridData {
public:
    const NiPointer<BGSLOSQuadGrid> & QGrid() const;
    const NiPointer<BGSLOSData> & QLOSData() const;
    void SetGrid(BGSLOSQuadGrid * apGrid);
    void SetLOSData(BGSLOSData * apLOSData);
protected:
    NiPointer<BGSLOSQuadGrid> spGrid;  // 0x0
    NiPointer<BGSLOSData> spLOSData;  // 0x8
};
