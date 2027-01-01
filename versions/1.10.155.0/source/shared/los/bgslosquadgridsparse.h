#pragma once
#include "bscore/bstpoint2.h"
#include "shared/los/bgslosquadgriddefault.h"

// A part of the grid, 4 by 4 points large.
class BGSLOSSparseQuad {
public:
    BGSLOSSparseQuad();
    unsigned short GetQuadIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > &arPoint) const;

protected:
    void SetQuadIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > &arPoint, unsigned short ausQuadIndex);

    unsigned short pQuadIndexArray[4][4];
};

template <class T>
class BGSLOSQuadGridSparse : public BGSLOSQuadGridDefault<T> {
public:
    BGSLOSQuadGridSparse();
    virtual ~BGSLOSQuadGridSparse();

protected:
    virtual unsigned short GetGridIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > &arGridPoint) const;
    virtual void GetTrueDimensions(BSTPoint2<int, BSTPointDefaultOps<int> > &arTrueDimensions) const;
    void SetSparseQuadArray(BGSLOSSparseQuad *apSparseQuadArray) { pSparseQuadArray = apSparseQuadArray; }

    BGSLOSSparseQuad *pSparseQuadArray;
};

#include "shared/los/bgslosquadgridsparse.inl"
