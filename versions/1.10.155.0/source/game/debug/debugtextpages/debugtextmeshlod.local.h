#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/gamebryoenums.h"

class BSGeometry;
class IDebugText;

class DoPrintMeshLODGeom {
public:
    DoPrintMeshLODGeom(IDebugText *apDebugText, unsigned int auiLevel, unsigned int auiFadingLevel, float afFadeAmount);
    BSVisit::BSVisitControl operator()(BSGeometry *);
    unsigned int QCount() const;
private:
    IDebugText *pDebugText;
    unsigned int uiCount;
    NiColorA LevelColor[3];
};
