#pragma once
#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "shared/los/bgslosquadgrid.h"

class BSGeometryConstructor;

// A grid of quads, of the class T for interiors or exteriors.
template <class T>
class BGSLOSQuadGridDefault : public BGSLOSQuadGrid {
public:
    BGSLOSQuadGridDefault();
    virtual ~BGSLOSQuadGridDefault();
    virtual unsigned short GetQuadIndex(const BSTPoint3<int, BSTPointDefaultOps<int> > &arPoint) const;
    virtual unsigned int GetQuadOffset(unsigned short ausQuadIndex) const;
    virtual void CreateDebugGeometry(BSGeometryConstructor &arConstructor, unsigned char *apFullLOSData, unsigned short ausLOSOffset) const;

protected:
    virtual unsigned short GetGridIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > &arGridPoint) const {
        return pGridArray[arGridPoint.x][arGridPoint.y];
    }
    virtual void GetTrueDimensions(BSTPoint2<int, BSTPointDefaultOps<int> > &arTrueDimensions) const { arTrueDimensions = Dimensions; }
    const T *QQuad(unsigned int auiQuadIndex) const { return &pQuadArray[auiQuadIndex]; }
    void SetDimensions(const BSTPoint2<int, BSTPointDefaultOps<int> > &arDimensions) { Dimensions = arDimensions; }
    void SetQuadCount(unsigned int auiQuadCount) { uiQuadCount = auiQuadCount; }
    void SetQuadSize(int aiQuadSize) { iQuadSize = aiQuadSize; }
    void SetGridArray(unsigned short **apGridArray) { pGridArray = apGridArray; }
    void SetOverlappingQuadArray(unsigned short *apOverlappingQuadArray) { pOverlappingQuadArray = apOverlappingQuadArray; }
    void SetOverlappingQuadCount(unsigned int auiOverlappingQuadCount) { uiOverlappingQuadCount = auiOverlappingQuadCount; }
    void SetQuadArray(T *apQuadArray) { pQuadArray = apQuadArray; }

    unsigned short **pGridArray;
    unsigned short *pOverlappingQuadArray;
    T *pQuadArray;
    unsigned int uiQuadCount;
    int iQuadSize;
    unsigned int uiOverlappingQuadCount;
    BSTPoint2<int, BSTPointDefaultOps<int> > Dimensions;
};

#include "shared/los/bgslosquadgriddefault.inl"
