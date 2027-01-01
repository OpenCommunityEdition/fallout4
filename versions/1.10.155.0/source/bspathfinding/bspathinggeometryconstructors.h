#pragma once
#include "bscore/bsscraparray.h"
#include "bsmain/bsshapeconstructor.h"
#include "bspathfinding/bspathingdebugmanager.h"

class BSPathConstructor;
class NiColorA;
class NiPoint3;

class BSPathConstructor : public BSShapeConstructor {
    BSPathConstructor(const BSPathConstructor &);
public:
    BSPathConstructor(const BSPathingDebugManager::PathDebugGeometryInfo &arPathInfo, unsigned int aiSubdivisions) :
        rPathInfo(arPathInfo),
        iSubdivisions(aiSubdivisions) {
    }
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
private:
    const BSPathConstructor &operator=(const BSPathConstructor &);
    const BSPathingDebugManager::PathDebugGeometryInfo &rPathInfo;
    unsigned int iSubdivisions;
};
