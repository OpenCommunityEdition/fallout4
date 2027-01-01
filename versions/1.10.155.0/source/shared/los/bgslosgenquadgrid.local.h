#pragma once
#include "bscore/bsscraparray.h"
#include "bsmain/bsshapeconstructor.h"

class BGSLOSGenQuad;
class NiColorA;
class NiPoint3;

class BGSLOSGenQuadBoxConstructor : public BSBoxConstructor {
public:
    BGSLOSGenQuadBoxConstructor(const BGSLOSGenQuad *apQuad, const NiPoint3 &arExtents);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray);
protected:
    const BGSLOSGenQuad *pQuad;
};
