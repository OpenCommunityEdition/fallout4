#pragma once

class hkBool;
class hkVector4f;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkaNURBS {
public:
    class Point {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Point(float, float, float, float);
        hkaNURBS::Point & operator=(const hkaNURBS::Point &);
        hkaNURBS::Point & operator+=(const hkaNURBS::Point &);
        hkaNURBS::Point & operator-=(const hkaNURBS::Point &);
        hkaNURBS::Point & operator*=(float);
        hkaNURBS::Point & operator/=(float);
        hkaNURBS::Point operator+(const hkaNURBS::Point &) const;
        hkaNURBS::Point operator-(const hkaNURBS::Point &) const;
        hkaNURBS::Point operator*(float) const;
        hkaNURBS::Point operator/(float) const;
        float & operator[](int);
        float operator[](int) const;
        float mag2() const;
        float mag() const;
        float infNorm() const;
        hkaNURBS::Point abs() const;
        hkaNURBS::Point floor() const;
        hkaNURBS::Point ceil() const;
        hkaNURBS::Point normalize() const;
        static float Dist(const hkaNURBS::Point &, const hkaNURBS::Point &);
        static float Dot(const hkaNURBS::Point &, const hkaNURBS::Point &);
        static float Cos(const hkaNURBS::Point &, const hkaNURBS::Point &);
        static hkaNURBS::Point Max(const hkaNURBS::Point &, const hkaNURBS::Point &);
        static hkaNURBS::Point Min(const hkaNURBS::Point &, const hkaNURBS::Point &);
    private:
        float point[4];  // 0x0
    };
private:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
public:
    static void ApproximateCurve(int, const float *, const hkVector4f *, int, float, int *, float *, int *, hkVector4f *);
private:
    static void GlobalCurveApproxErrBnd(int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, hkArray<float, hkContainerHeapAllocator> &, hkBool, int, float, int &, hkArray<float, hkContainerHeapAllocator> &, hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &);
    static void GlobalCurveApproxErrBnd(int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, int, float, int &, hkArray<float, hkContainerHeapAllocator> &, hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &);
    static void GlobalCurveApproxErrBnd(int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, int, float, int &, hkArray<float, hkContainerHeapAllocator> &, hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &);
    static void CurvePoint(int, int, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, int, const hkArray<float, hkContainerHeapAllocator> &, hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &);
    static hkaNURBS::Point CurvePoint(int, int, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, float);
    static int FindSpan(int, int, float, const hkArray<float, hkContainerHeapAllocator> &);
    static void ComputeSmallestInteriorBound(int, int, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, float &, int &, int &);
    static void ChordLengthParameterization(int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, hkArray<float, hkContainerHeapAllocator> &);
    static void DegreeElevateCurve(int &, int, hkArray<float, hkContainerHeapAllocator> &, hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, int);
    static void BasisFuns(int, float, int, const hkArray<float, hkContainerHeapAllocator> &, float *);
    static float OneBasisFun(int, int, const hkArray<float, hkContainerHeapAllocator> &, int, float);
    static void DersBasisFuns(int, float, int, int, const hkArray<float, hkContainerHeapAllocator> &, float (*)[4]);
    static float GetRemovalBoundCurve(int, int, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, float, int, int);
    static float Distance3D(const hkaNURBS::Point &, const hkaNURBS::Point &);
    static int Multiplicity(int, int, const hkArray<float, hkContainerHeapAllocator> &);
    static int RemoveKnotsBoundCurve(int &, int, hkArray<float, hkContainerHeapAllocator> &, hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, int, const hkArray<float, hkContainerHeapAllocator> &, hkArray<float, hkContainerHeapAllocator> &, float, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &);
    static int RemoveCurveKnot(int, int, hkArray<float, hkContainerHeapAllocator> &, hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, float, int, int, int, float);
    static void ComputeBounds(int, int, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, hkArray<float, hkContainerHeapAllocator> &, int, int);
    static int UniqueKnotCount(const hkArray<float, hkContainerHeapAllocator> &, int);
    static int Find(float, const hkArray<float, hkContainerHeapAllocator> &, int);
    static int DegreeElevateKnotVector(hkArray<float, hkContainerHeapAllocator> &, int);
    static int DegreeLowerKnotVector(hkArray<float, hkContainerHeapAllocator> &, int);
    static hkBool WithinTolerance(int, int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, float);
    static hkBool WithinTolerance(int, int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &);
    static hkBool WithinTolerance(int, int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, float);
    static hkBool LeastSquaresFit(int, int, hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, float, float);
    static hkBool IsWellPosed(int, int, const hkArray<float, hkContainerHeapAllocator> &, int, const hkArray<float, hkContainerHeapAllocator> &, float);
    static int Bin(int, int);
    static int Factorial(int);
    static int UniqueKnot(int, const hkArray<float, hkContainerHeapAllocator> &, int);
    static void Remove(int, hkArray<float, hkContainerHeapAllocator> &, int);
    static void RemoveSubtractOne(int, hkArray<int, hkContainerHeapAllocator> &, int);
    static void CurveDerivs(int, int, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, float, int, hkaNURBS::Point *);
    static void UpdateFit(int, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, int, int, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, hkArray<float, hkContainerHeapAllocator> &, hkArray<float, hkContainerHeapAllocator> &, int, int, float, float, hkBool);
    static hkBool IsUnique(int, const hkArray<float, hkContainerHeapAllocator> &, int);
    static float ClosestPoint(int, int, const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator> &, const hkaNURBS::Point &, int, int, float, float);
    static int MinIndex(const hkArray<float, hkContainerHeapAllocator> &, int);
    static int MaxIndex(const hkArray<float, hkContainerHeapAllocator> &, int);
public:
    static const int MAX_DEGREE;
    static const int MAX_ORDER;
};
