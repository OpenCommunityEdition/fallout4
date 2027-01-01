#include "f4_common.h"
#include <intrin.h>

// @f4 0x141cd3910
// getBestFitPlane   bsbestfitplane.cpp:258
namespace f4m_141cd3920 {
// src: PC_PDB_2019 0x141cd3920 (function name)
// src: PDB 1.10.155 (parameter names, the local kES, the Eigen class with its members and methods)

namespace SinglePrecision
{

// A symmetric 3x3 eigen solver: the matrix goes in mElement, the eigenvectors come back in its columns.
class Eigen
{
public:
    // eigenvalues in decreasing order, so the last column holds the vector of the smallest one
    void DecrSortEigenStuff()
    {
        Tridiagonal();
        QLAlgorithm();
        DecreasingSort();
    }

    void Tridiagonal();
    bool QLAlgorithm();
    void DecreasingSort();
    void GuaranteeRotation();

    float mElement[3][3];
    float m_afDiag[3];
    float m_afSubd[3];
    bool m_bIsRotation;
};

} // namespace SinglePrecision

// Fits a plane to vcount points (vstride bytes apart), each weighted by an optional float (wstride bytes apart,
// 1 when weights is null): the plane passes through the weighted mean and its normal is the direction of least
// spread, the eigenvector of the smallest eigenvalue of the weighted covariance. plane receives the normal and the
// constant (n . p + d = 0). It reports false even though the plane is written, as the game's code does.
bool getBestFitPlane(unsigned int vcount, const float* points, unsigned int vstride, const float* weights,
                     unsigned int wstride, float* plane)
{
    float originX = 0;
    float originY = 0;
    float originZ = 0;
    float weightTotal = 0;

    const char* source = (const char*)points;
    const char* weightSource = (const char*)weights;
    for (unsigned int i = 0; i < vcount; i++)
    {
        const float* point = (const float*)source;
        float weight = 1;
        if (weightSource)
        {
            weight = *(const float*)weightSource;
            weightSource += wstride;
        }
        originX += point[0] * weight;
        originY += point[1] * weight;
        originZ += point[2] * weight;
        weightTotal += weight;
        source += vstride;
    }

    float reciprocal = 1.0f / weightTotal;
    originX *= reciprocal;
    originY *= reciprocal;
    originZ *= reciprocal;

    float sumXX = 0;
    float sumXY = 0;
    float sumXZ = 0;
    float sumYY = 0;
    float sumYZ = 0;
    float sumZZ = 0;

    source = (const char*)points;
    weightSource = (const char*)weights;
    for (unsigned int i = 0; i < vcount; i++)
    {
        const float* point = (const float*)source;
        float weight = 1;
        if (weightSource)
        {
            weight = *(const float*)weightSource;
            weightSource += wstride;
        }
        float diffX = weight * (point[0] - originX);
        float diffY = weight * (point[1] - originY);
        float diffZ = weight * (point[2] - originZ);
        sumXX += diffX * diffX;
        sumXY += diffX * diffY;
        sumXZ += diffX * diffZ;
        sumYY += diffY * diffY;
        sumYZ += diffY * diffZ;
        sumZZ += diffZ * diffZ;
        source += vstride;
    }

    sumXX *= reciprocal;
    sumXY *= reciprocal;
    sumXZ *= reciprocal;
    sumYY *= reciprocal;
    sumYZ *= reciprocal;
    sumZZ *= reciprocal;

    SinglePrecision::Eigen kES;
    kES.mElement[0][0] = sumXX;
    kES.mElement[0][1] = sumXY;
    kES.mElement[0][2] = sumXZ;
    kES.mElement[1][0] = sumXY;
    kES.mElement[1][1] = sumYY;
    kES.mElement[1][2] = sumYZ;
    kES.mElement[2][0] = sumXZ;
    kES.mElement[2][1] = sumYZ;
    kES.mElement[2][2] = sumZZ;
    kES.DecrSortEigenStuff();

    float normalX = kES.mElement[0][2];
    float normalY = kES.mElement[1][2];
    float normalZ = kES.mElement[2][2];
    plane[0] = normalX;
    plane[1] = normalY;
    plane[2] = normalZ;
    plane[3] = -(normalX * originX + normalY * originY + normalZ * originZ);
    return false;
}
}   // namespace f4m_141cd3920
