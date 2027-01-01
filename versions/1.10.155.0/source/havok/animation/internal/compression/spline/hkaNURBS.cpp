#include "havok/animation/internal/compression/spline/hkanurbs.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/internal/compression/hkacompression.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkaNURBS::Factorial(int n) {
    unsigned int table[12];
    table[0] = 1;
    table[1] = 1;
    table[2] = 2;
    table[3] = 6;
    table[4] = 24;
    table[5] = 120;
    table[6] = 720;
    table[7] = 5040;
    table[8] = 40320;
    table[9] = 362880;
    table[10] = 3628800;
    if (n <= 0)
        return 1;
    if (n <= 10)
        return table[n];
    int iValue = 3628800;
    for (int i = 11; i <= n; ++i)
        iValue *= i;
    return iValue;
}

int hkaNURBS::Bin(int i, int j) {
    return Factorial(i) / (Factorial(i - j) * Factorial(j));
}

void hkaNURBS::ChordLengthParameterization(int m, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &Q, hkArray<float,
    hkContainerHeapAllocator> &U) {
    U.setSize(m + 1);
    U[0] = 0.0f;
    if (m >= 1) {
        const Point *cursor = &Q.begin()[1];
        unsigned __int64 remaining = static_cast<unsigned int>(m);
        int i = 1;
        do {
            U[i] = U[i - 1] + (*const_cast<Point *>(cursor) - cursor[-1]).mag();
            ++cursor;
            ++i;
        } while (--remaining);
    }
    for (int j = 1; j < m; ++j)
        U[j] /= U[m];
    U[m] = 1.0f;
}

int hkaNURBS::Find(float val, const hkArray<float, hkContainerHeapAllocator> &arr, int m) {
    int low = 0;
    int high = m;
    int mid = (low + high) / 2;
    if (val > arr[m])
        return m + 1;
    if (val <= *arr.begin())
        return 0;
    while (low != mid) {
        if (val <= arr[mid])
            high = mid;
        else
            low = mid;
        mid = (low + high) / 2;
    }
    return high;
}

float hkaNURBS::Distance3D(const hkaNURBS::Point &arPoint, const hkaNURBS::Point &arPoint2) {
    return (arPoint2 - arPoint).mag();
}

int hkaNURBS::Multiplicity(int i, int m, const hkArray<float, hkContainerHeapAllocator> &U) {
    int multRight = 0;
    while (i + multRight <= m && U[i + multRight] == U[i])
        ++multRight;
    int multLeft = 1;
    while (i - multLeft >= 0 && U[i - multLeft] == U[i])
        ++multLeft;
    return multRight + multLeft - 1;
}

void hkaNURBS::ComputeBounds(int start, int count, const hkArray<float, hkContainerHeapAllocator> &costs, const hkArray<hkaNURBS::Point,
    hkContainerHeapAllocator> &table, hkArray<float, hkContainerHeapAllocator> &results, int first, int last) {
    int limit = start + count;
    for (int i = first; i <= last; ++i)
        results[i] = 3.40282e+38f;
    for (int j = first; j <= last; ++j) {
        if (IsUnique(j, costs, limit + 1))
            results[j] = GetRemovalBoundCurve(start, count, costs, table, costs[j], j, Multiplicity(j, limit + 1, costs));
    }
}

int hkaNURBS::UniqueKnotCount(const hkArray<float, hkContainerHeapAllocator> &U, int m) {
    int unique = 0;
    for (int i = 0; i < m; ++i) {
        if (U[i] != U[i + 1])
            ++unique;
    }
    return unique + 1;
}

int hkaNURBS::UniqueKnot(int aiValue, const hkArray<float, hkContainerHeapAllocator> &arArray, int aiValue2) {
    int iValue = aiValue;
    for (; !IsUnique(iValue, arArray, aiValue2); ++iValue)
        ;
    return iValue;
}

void hkaNURBS::Remove(int index, hkArray<float, hkContainerHeapAllocator> &knots, int) {
    knots.removeAtAndCopy(index);
}

int hkaNURBS::DegreeElevateKnotVector(hkArray<float, hkContainerHeapAllocator> &U, int m) {
    int numUnique = UniqueKnotCount(U, m);
    int newM = m + numUnique;
    U.setSize(newM + 1);
    int i = newM;
    for (int j = m; j > 0; --j) {
        if (U[j] != U[j - 1]) {
            U[i] = U[j];
            --i;
        }
        U[i] = U[j];
        --i;
    }
    return numUnique - 2;
}

int hkaNURBS::DegreeLowerKnotVector(hkArray<float, hkContainerHeapAllocator> &knots, int numKnots) {
    int count = 0;
    for (int i = 0; i < numKnots; ++i) {
        if (knots[i] == knots[i + 1])
            knots[count++] = knots[i];
    }
    knots[count] = knots[numKnots];
    knots.setSize(count + 1);
    return numKnots - count - 1;
}

void hkaNURBS::RemoveSubtractOne(int i, hkArray<int, hkContainerHeapAllocator> &U, int m) {
    U.removeAtAndCopy(i);
    for (int j = i; j < m; ++j)
        --U[j];
}

int hkaNURBS::MinIndex(const hkArray<float, hkContainerHeapAllocator> &arr, int n) {
    if (n <= 0)
        return -1;
    float minVal = *arr.begin();
    int minIdx = 0;
    for (int i = 1; i < n; ++i) {
        if (arr[i] < minVal) {
            minVal = arr[i];
            minIdx = i;
        }
    }
    return minIdx;
}

int hkaNURBS::MaxIndex(const hkArray<float, hkContainerHeapAllocator> &holder, int count) {
    if (count <= 0)
        return -1;
    const float *values = holder.begin();
    float best = *values;
    int bestIndex = 0;
    for (int i = 1; i < count; ++i) {
        if (holder[i] > best) {
            best = holder[i];
            bestIndex = i;
        }
    }
    return bestIndex;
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
