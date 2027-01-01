#pragma once
#include "bscore/bstpoint3.h"
#include "shared/los/bgslosgridarray.h"
#include "shared/los/bgslosgriddata.h"
#include "shared/sharedenums.h"

class BGSLOSQuadIndex;
class NiPoint3;
template <class T> class BSTPointDefaultOps;

class BGSLOSGridArrayExterior : public BGSLOSGridArray {
public:
    virtual LOS_RESULT CheckLOS(const BGSLOSQuadIndex & arPoint1, const NiPoint3 & arPoint2) const;
    virtual LOS_RESULT CheckLOS(const NiPoint3 & arPoint1, const NiPoint3 & arPoint2) const;
    virtual bool GetQuadIndex(const NiPoint3 & arPoint, BGSLOSQuadIndex & arQuadIndex) const;
protected:
    BGSLOSGridData CellDataArray[5][5];  // 0x10
    BSTPoint3<int, BSTPointDefaultOps<int> > MinCorner;  // 0x1a0
};
