#include "havok/animation/internal/compression/spline/hkanurbs.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/internal/compression/hkacompression.h"
#include "havok/source/common/base/container/array/hkarray.h"

float hkaNURBS::Distance3D(const hkaNURBS::Point &arPoint, const hkaNURBS::Point &arPoint2) {
    return (arPoint2 - arPoint).mag();
}

int hkaNURBS::UniqueKnot(int aiValue, const hkArray<float, hkContainerHeapAllocator> &arArray, int aiValue2) {
    int iValue = aiValue;
    for (; !IsUnique(iValue, arArray, aiValue2); ++iValue)
        ;
    return iValue;
}

hkaNURBS::Point::Point(float afValue, float afValue2, float afValue3, float afValue4) {
    point[0] = afValue;
    point[1] = afValue2;
    point[3] = afValue4;
    point[2] = afValue3;
}

hkaNURBS::Point &hkaNURBS::Point::operator=(const hkaNURBS::Point &arPoint) {
    point[0] = arPoint.point[0];
    point[1] = arPoint.point[1];
    point[2] = arPoint.point[2];
    point[3] = arPoint.point[3];
    return *this;
}

hkaNURBS::Point &hkaNURBS::Point::operator+=(const hkaNURBS::Point &arPoint) {
    point[0] = arPoint.point[0] + point[0];
    point[1] = arPoint.point[1] + point[1];
    point[2] = arPoint.point[2] + point[2];
    point[3] = arPoint.point[3] + point[3];
    return *this;
}

hkaNURBS::Point &hkaNURBS::Point::operator-=(const hkaNURBS::Point &arPoint) {
    float fValue = point[1];
    point[0] -= arPoint.point[0];
    float fValue2 = point[2];
    point[1] = fValue - arPoint.point[1];
    float fValue3 = point[3];
    point[2] = fValue2 - arPoint.point[2];
    point[3] = fValue3 - arPoint.point[3];
    return *this;
}

hkaNURBS::Point &hkaNURBS::Point::operator*=(float afValue) {
    float fValue = point[1];
    point[0] = afValue * point[0];
    point[1] = afValue * fValue;
    float fValue2 = point[3];
    point[2] = afValue * point[2];
    point[3] = afValue * fValue2;
    return *this;
}

hkaNURBS::Point &hkaNURBS::Point::operator/=(float afValue) {
    float fValue = point[1];
    point[0] = 1.0f / afValue * point[0];
    point[1] = 1.0f / afValue * fValue;
    float fValue2 = point[3];
    point[2] = 1.0f / afValue * point[2];
    point[3] = 1.0f / afValue * fValue2;
    return *this;
}

hkaNURBS::Point operator*(float fScalar, const hkaNURBS::Point &pt) {
    return pt * fScalar;
}

hkaNURBS::Point operator/(float afValue, const hkaNURBS::Point &arPoint) {
    return arPoint / afValue;
}

float hkaNURBS::Point::mag2() const {
    return Dot(*this, *this);
}

hkaNURBS::Point hkaNURBS::Point::normalize() const {
    return *this / mag();
}

float hkaNURBS::Point::operator[](int aiValue) const {
    return point[aiValue];
}

float &hkaNURBS::Point::operator[](int aiValue) {
    return point[aiValue];
}

float hkaNURBS::Point::Dist(const hkaNURBS::Point &arPoint, const hkaNURBS::Point &arPoint2) {
    return (arPoint - arPoint2).mag();
}

float hkaNURBS::Point::Dot(const hkaNURBS::Point &arPoint, const hkaNURBS::Point &arPoint2) {
    return arPoint[1] * arPoint2[1] + arPoint[0] * arPoint2[0] + arPoint[2] * arPoint2[2] + arPoint[3] * arPoint2[3];
}

float hkaNURBS::Point::Cos(const hkaNURBS::Point &arPoint, const hkaNURBS::Point &arPoint2) {
    return Dot(arPoint, arPoint2) / (arPoint.mag() * arPoint2.mag());
}

void hkaCompression::approximateNURBSCurve(int aiValue, const float *apValue, const hkVector4f *apVector4f, int aiValue2, float afValue,
                                           int *apValue2, float *apValue3, int *apValue4, hkVector4f *apVector4f2) {
    hkaNURBS::ApproximateCurve(aiValue, apValue, apVector4f, aiValue2, afValue, apValue2, apValue3, apValue4, apVector4f2);
}
