#pragma once

namespace SinglePrecision {

class Eigen {
public:
    void DecrSortEigenStuff();
    void Tridiagonal();
    bool QLAlgorithm();
    void DecreasingSort();
    void GuaranteeRotation();
    float mElement[3][3];
    float m_afDiag[3];
    float m_afSubd[3];
    bool m_bIsRotation;
};

}  // namespace SinglePrecision
