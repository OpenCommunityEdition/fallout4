#include "bsmain/bsbestfitplane.local.h"

void SinglePrecision::Eigen::DecrSortEigenStuff() {
    Tridiagonal();
    QLAlgorithm();
    DecreasingSort();
    if (!m_bIsRotation) {
        mElement[0][0] = -mElement[0][0];
        mElement[1][0] = -mElement[1][0];
        mElement[2][0] = -mElement[2][0];
    }
}

void SinglePrecision::Eigen::DecreasingSort() {
    for (int i2 = 0; i2 <= 1; ++i2) {
        int i = i2;
        float fMax = m_afDiag[i];
        int j;
        for (j = i2 + 1; j < 3; ++j) {
            if (m_afDiag[j] > fMax) {
                i = j;
                fMax = m_afDiag[i];
            }
        }
        if (i != i2) {
            m_afDiag[i] = m_afDiag[i2];
            m_afDiag[i2] = fMax;
            for (j = 0; j < 3; ++j) {
                float fTmp = mElement[j][i2];
                mElement[j][i2] = mElement[j][i];
                mElement[j][i] = fTmp;
                m_bIsRotation = !m_bIsRotation;
            }
        }
    }
}

void SinglePrecision::Eigen::GuaranteeRotation() {
    if (!m_bIsRotation) {
        mElement[0][0] = -mElement[0][0];
        mElement[1][0] = -mElement[1][0];
        mElement[2][0] = -mElement[2][0];
    }
}
