#pragma once

template <class T, class U> class BSTPoint2;
template <class T> class BSTPointDefaultOps;

class BGSLOSSparseQuad {
public:
    BGSLOSSparseQuad();
    unsigned short GetQuadIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > & arPoint) const;
protected:
    void SetQuadIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > & arPoint, unsigned short ausQuadIndex);
    unsigned short pQuadIndexArray[4][4];  // 0x0
};
