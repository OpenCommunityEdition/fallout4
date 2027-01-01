inline BGSLOSSparseQuad::BGSLOSSparseQuad() {
    memset(pQuadIndexArray, 0xFF, sizeof(pQuadIndexArray));
}

inline unsigned short BGSLOSSparseQuad::GetQuadIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > &arPoint) const {
    return pQuadIndexArray[arPoint.x & 3][arPoint.y & 3];
}

inline void BGSLOSSparseQuad::SetQuadIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > &arPoint, unsigned short ausQuadIndex) {
    pQuadIndexArray[arPoint.x & 3][arPoint.y & 3] = ausQuadIndex;
}

template <class T>
BGSLOSQuadGridSparse<T>::BGSLOSQuadGridSparse() : pSparseQuadArray(0) {
}

template <class T>
BGSLOSQuadGridSparse<T>::~BGSLOSQuadGridSparse() {
    delete[] pSparseQuadArray;
}

template <class T>
unsigned short BGSLOSQuadGridSparse<T>::GetGridIndex(const BSTPoint2<int, BSTPointDefaultOps<int> > &arGridPoint) const {
    unsigned short ussparseQuadIndex = this->pGridArray[arGridPoint.x >> 2][arGridPoint.y >> 2];
    return ussparseQuadIndex != BGSLOSQuad::INVALID_INDEX ? pSparseQuadArray[ussparseQuadIndex].GetQuadIndex(arGridPoint) : BGSLOSQuad::INVALID_INDEX;
}
