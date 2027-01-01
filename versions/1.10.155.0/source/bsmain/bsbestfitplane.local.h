#pragma once

namespace SinglePrecision {

class Eigen {
public:
    void DecrSortEigenStuff();
    void Tridiagonal();
    bool QLAlgorithm();
    void DecreasingSort();
    void GuaranteeRotation();
    float mElement[3][3];  // 0x0
    float m_afDiag[3];  // 0x24
    float m_afSubd[3];  // 0x30
    bool m_bIsRotation;  // 0x3c
};

}  // namespace SinglePrecision
