#include "bscore/bscoretypes.h"
#include "shared/los/bgslosquad.h"

template <class T>
BGSLOSQuadGridDefault<T>::BGSLOSQuadGridDefault()
    : pGridArray(0), pOverlappingQuadArray(0), pQuadArray(0), uiQuadCount(0), iQuadSize(0),
      Dimensions(BSTPoint2<int, BSTPointDefaultOps<int> >::ZERO) {
}

template <class T>
BGSLOSQuadGridDefault<T>::~BGSLOSQuadGridDefault() {
    if (pGridArray) {
        for (int x = 0; x < Dimensions.x; ++x)
            delete[] pGridArray[x];

        delete[] pGridArray;
    }

    delete[] pOverlappingQuadArray;
    delete[] pQuadArray;
}

template <class T>
unsigned short BGSLOSQuadGridDefault<T>::GetQuadIndex(const BSTPoint3<int, BSTPointDefaultOps<int> > &arPoint) const {
    BSTPoint3<int, BSTPointDefaultOps<int> > point = arPoint - MinCorner;
    BSTPoint2<int, BSTPointDefaultOps<int> > gridPoint(point.x / iQuadSize, point.y / iQuadSize);

    unsigned short usquadIndex = GetGridIndex(gridPoint);
    if (usquadIndex != BGSLOSQuad::INVALID_INDEX) {
        if (usquadIndex & OVERLAPPING_QUAD_FLAG) {
            usquadIndex &= ~OVERLAPPING_QUAD_FLAG;
            while (usquadIndex != BGSLOSQuad::INVALID_INDEX) {
                unsigned short usoverlappingIndex = pOverlappingQuadArray[usquadIndex++];
                if (usoverlappingIndex & OVERLAPPING_QUAD_FLAG) {
                    usoverlappingIndex &= ~OVERLAPPING_QUAD_FLAG;
                    usquadIndex = BGSLOSQuad::INVALID_INDEX;
                }

                const T *pquad = QQuad(usoverlappingIndex);
                if (pquad->TestPoint(gridPoint, point.z))
                    return usoverlappingIndex;
            }
        } else {
            const T *pquad = QQuad(usquadIndex);
            if (pquad->TestPoint(gridPoint, point.z))
                return usquadIndex;
        }
    }

    return BGSLOSQuad::INVALID_INDEX;
}

template <class T>
unsigned int BGSLOSQuadGridDefault<T>::GetQuadOffset(unsigned short ausQuadIndex) const {
    return pQuadArray[ausQuadIndex].QOffset();
}
