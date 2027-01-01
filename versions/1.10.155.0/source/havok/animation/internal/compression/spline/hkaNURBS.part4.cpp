#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141fc1450
// hkaNURBS::GlobalCurveApproxErrBnd   hkanurbs.cpp:907
namespace f4m_141fc1460 {
class hkaNURBS
{
public:
    class Point;
private:
    static void GlobalCurveApproxErrBnd(int m, const hkArray<Point, hkContainerHeapAllocator>& Q, int p, float E, int& n, hkArray<float, hkContainerHeapAllocator>& U, hkArray<Point, hkContainerHeapAllocator>& P);
    static void GlobalCurveApproxErrBnd(int m, const hkArray<Point, hkContainerHeapAllocator>& Q, hkArray<float, hkContainerHeapAllocator>& ub, hkBool computeU, int p, float E, int& n, hkArray<float, hkContainerHeapAllocator>& U, hkArray<Point, hkContainerHeapAllocator>& P);
    static void ChordLengthParameterization(int m, const hkArray<Point, hkContainerHeapAllocator>& Q, hkArray<float, hkContainerHeapAllocator>& ub);
};

// src: PC_PDB_2019 0x141fc1460
void hkaNURBS::GlobalCurveApproxErrBnd(int m, const hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& Q, int p, float E, int& n, hkArray<float, hkContainerHeapAllocator>& U, hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& P)
{
    hkArray<float, hkContainerHeapAllocator> ub(m + 1);
    ChordLengthParameterization(m, Q, ub);
    GlobalCurveApproxErrBnd(m, Q, ub, true, p, E, n, U, P);
}
}   // namespace f4m_141fc1460

// @f4 0x141fc15a0
// hkaNURBS::GlobalCurveApproxErrBnd   hkanurbs.cpp:930
namespace f4m_141fc15b0 {
template <typename T>
class hkaMatrix
{
public:
    hkaMatrix(int height, int width);
    hkaMatrix(int height, int width, T init);
    ~hkaMatrix();

    T& operator()(int row, int col);
    int Width() const;
    int Height() const { return m_height; }

    hkArray<T> m_data;
    int m_height;
    int m_width;
};

template <typename T>
class hkaSparseLSQMatrix
{
public:
    hkaSparseLSQMatrix(int height, int width);
    ~hkaSparseLSQMatrix();

    void Set(int row, int col, T value);

    hkArray<T> m_values;
    hkArray<int> m_rows;
    hkArray<int> m_cols;
    int m_height;
    int m_width;
};

template <typename T>
class hkaCGSolver
{
public:
    static hkBool Solve(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& x, const hkaMatrix<T>& b, int maxIter, T tol);
};

// src: PC_PDB_2019 0x141fc15b0
class hkaNURBS
{
public:
    class Point
    {
    public:
        // src: PC_PDB_2019 0x141fc0830
        Point(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 0.0f);
        // src: PC_PDB_2019 0x141fc0860
        Point& operator=(const Point& other);
        // src: PC_PDB_2019 0x141fc0880
        Point& operator+=(const Point& other);
        // src: PC_PDB_2019 0x141fc0a10
        Point operator-(const Point& other) const;
        // src: PC_PDB_2019 0x141fc0a70
        Point operator*(float s) const;
        // src: PC_PDB_2019 0x141fc0b30
        float operator[](int i) const;
        float& operator[](int i) { return (&m_x)[i]; }
        // src: PC_PDB_2019 0x141fc0b60
        float mag() const;
        // src: PC_PDB_2019 0x141fc1050
        static float Dist(const Point& a, const Point& b);

        float m_x;
        float m_y;
        float m_z;
        float m_w;
    };

private:
    static void GlobalCurveApproxErrBnd(int m, const hkArray<Point>& Q,
        const hkArray<float>& ub, int p, float E, int& n, hkArray<float>& U,
        hkArray<Point>& P);

    // src: PC_PDB_2019 0x141fc1740
    static void GlobalCurveApproxErrBnd(int m, const hkArray<Point>& Q,
        hkArray<float>& ub, hkBool reparameterize, int p, float E, int& n, hkArray<float>& U,
        hkArray<Point>& P);

    // src: PC_PDB_2019 0x141fc4400
    static int RemoveKnotsBoundCurve(int& n, int p, hkArray<float>& U, hkArray<Point>& P,
        int m, const hkArray<float>& ub, hkArray<float>& ek, float E, const hkArray<Point>& Q);

    // src: PC_PDB_2019 0x141fc5560
    static int Find(float u, const hkArray<float>& U, int m);

    // src: PC_PDB_2019 0x141fc55c0
    static int DegreeElevateKnotVector(hkArray<float>& U, int r);

    // src: PC_PDB_2019 0x141fc5760
    static int DegreeLowerKnotVector(hkArray<float>& U, int r);

    // src: PC_PDB_2019 0x141fc2130
    static void DegreeElevateCurve(int& n, int p, hkArray<float>& U, hkArray<Point>& P, int t);

    // src: PC_PDB_2019 0x141fc5c40
    static hkBool LeastSquaresFit(int n, int p, hkArray<Point>& P, const hkArray<float>& U,
        int m, const hkArray<Point>& Q, const hkArray<float>& ub, float tol, float E);

    // src: PC_PDB_2019 0x141fc6440
    static hkBool IsWellPosed(int n, int p, const hkArray<float>& U, int m, const hkArray<float>& ub, float eps);

    // src: PC_PDB_2019 0x141fc58c0
    static hkBool WithinTolerance(int n, int p, const hkArray<Point>& P, const hkArray<float>& U,
        int m, const hkArray<Point>& Q, const hkArray<float>& ub, float E);

    // src: PC_PDB_2019 0x141fc69f0
    static void UpdateFit(int m, const hkArray<Point>& Q, int n, int p,
        const hkArray<float>& U, const hkArray<Point>& P, hkArray<float>& ek, hkArray<float>& ub,
        int maxIter, int maxSubIter, float eps1, float eps2, hkBool reparameterize);

    // src: PC_PDB_2019 0x141fc1d90
    static Point CurvePoint(int n, int p, const hkArray<float>& U, const hkArray<Point>& P, float u);

    // src: PC_PDB_2019 0x141fc1f50
    static int FindSpan(int n, int p, float u, const hkArray<float>& U);

    // src: PC_PDB_2019 0x141fc32e0
    static float OneBasisFun(int p, int m, const hkArray<float>& U, int i, float u);

    // src: PC_PDB_2019 0x141fc4380
    static int Multiplicity(int r, int m, const hkArray<float>& U);

    // src: PC_PDB_2019 0x141fc4ca0
    static int RemoveCurveKnot(int n, int p, hkArray<float>& U, hkArray<Point>& P,
        float u, int r, int s, int num, float tol);

    // src: PC_PDB_2019 0x141fc5410
    static void ComputeBounds(int n, int p, const hkArray<float>& U, const hkArray<Point>& P,
        hkArray<float>& Br, int first, int last);

    // src: PC_PDB_2019 0x141fc66f0
    static int UniqueKnot(int i, const hkArray<float>& U, int m);

    // src: PC_PDB_2019 0x141fc6760
    static void Remove(int index, hkArray<float>& U, int size);

    // src: PC_PDB_2019 0x141fc6b90
    static hkBool IsUnique(int i, const hkArray<float>& U, int m);

    // src: PC_PDB_2019 0x141fc6bc0
    static float ClosestPoint(int n, int p, const hkArray<float>& U, const hkArray<Point>& P,
        const Point& q, int maxIter, int maxSubIter, float eps1, float eps2);

    // src: PC_PDB_2019 0x141fc6eb0
    static int MinIndex(const hkArray<float>& a, int size);
};

// src: PC_PDB_2019 0x141fc15b0
void hkaNURBS::GlobalCurveApproxErrBnd(int m, const hkArray<Point>& Q,
    const hkArray<float>& ub, int p, float E, int& n, hkArray<float>& U,
    hkArray<Point>& P)
{
    hkArray<float> ub_nonconst;
    ub_nonconst = ub;
    GlobalCurveApproxErrBnd(m, Q, ub_nonconst, false, p, E, n, U, P);
}

// Q14: Same-TU bodies from hkaNURBS.cpp let MSVC's intra-TU alias analysis prove that
// GlobalCurveApproxErrBnd (9-arg) and its callees never reallocate ub, so the wrapper keeps
// ub_nonconst's buffer pointer (rdi) and capacity (ebx) in registers across the call.
// @f4-second-body 0x141fc5560
int hkaNURBS::Find(float u, const hkArray<float>& U, int m)
{
    int low = 0;
    int high = m;
    int mid = (low + high) / 2;
    if (u > U[m])
    {
        return m + 1;
    }
    if (u <= U[0])
    {
        return 0;
    }
    while (mid != low)
    {
        if (u <= U[mid])
        {
            high = mid;
        }
        else
        {
            low = mid;
        }
        mid = (low + high) / 2;
    }
    return high;
}

// @f4-second-body 0x141fc6440
hkBool hkaNURBS::IsWellPosed(int n, int p, const hkArray<float>& U, int m, const hkArray<float>& ub, float eps)
{
    int r = n + p + 1;
    hkArray<hkBool> found(n + 1, false);
    for (int i = 0; i <= m; ++i)
    {
        float u = ub[i];
        int span = FindSpan(n, p, u, U);
        int next = (span == r) ? r : span + 1;
        if (u >= U[span] + eps && u <= U[next] - eps)
        {
            found[span - p] = true;
        }
    }
    for (int i = 0; i <= n; ++i)
    {
        if (IsUnique(i + p, U, r) && !found[i])
        {
            return false;
        }
    }
    return true;
}

// @f4-second-body 0x141fc58c0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point>& P, const hkArray<float>& U,
    int m, const hkArray<Point>& Q, const hkArray<float>& ub, float E)
{
    hkBool ok = true;
    for (int i = 0; i <= m; ++i)
    {
        Point q = Q[i];
        Point c = CurvePoint(n, p, U, P, ub[i]);
        if (Point::Dist(q, c) > E * 1.1f)
        {
            ok = false;
        }
    }
    return ok;
}

// @f4-second-body 0x141fc69f0
void hkaNURBS::UpdateFit(int m, const hkArray<Point>& Q, int n, int p,
    const hkArray<float>& U, const hkArray<Point>& P, hkArray<float>& ek, hkArray<float>& ub,
    int maxIter, int maxSubIter, float eps1, float eps2, hkBool reparameterize)
{
    for (int i = 0; i <= m; ++i)
    {
        float u = reparameterize ? ClosestPoint(n, p, U, P, Q[i], maxIter, maxSubIter, eps1, eps2) : ub[i];
        Point pt = CurvePoint(n, p, U, P, u);
        ub[i] = u;
        ek[i] = (Q[i] - pt).mag();
    }
}

// @f4-second-body 0x141fc4400
int hkaNURBS::RemoveKnotsBoundCurve(int& n, int p, hkArray<float>& U, hkArray<Point>& P,
    int m, const hkArray<float>& ub, hkArray<float>& ek, float E, const hkArray<Point>& Q)
{
    const float kMaxBound = 3.40282e+38f;
    int origN = n;
    int m_knots = n + p + 1;
    int numKnots = m_knots + 1;

    hkArray<float> Br(numKnots, kMaxBound);
    hkArray<float> NewError(m + 1, 0.0f);
    hkArray<float> temp(m + 1, 0.0f);
    hkArray<float> scratch1(m + 1);
    hkArray<float> scratch2(m + 1);

    ComputeBounds(n, p, U, P, Br, p + 1, m_knots - p - 1);
    int r = MinIndex(Br, numKnots);
    int s = Multiplicity(r, m_knots, U);

    while (Br[r] != kMaxBound)
    {
        int i;
        float alpha;
        if ((p + s) % 2 == 0)
        {
            alpha = 0.0f;
            i = r - (p + s) / 2;
        }
        else
        {
            int k = (p + 1 + s) / 2;
            i = r - k + 1;
            alpha = (U[r] - U[i]) / (U[i + p + 1] - U[i]);
        }

        int k1 = Find(U[i], ub, m);
        int k2 = Find(U[i + p + 1], ub, m) - 1;
        float maxErr = 0.0f;
        for (int k = k1; k <= k2; ++k)
        {
            float nval = OneBasisFun(p, m_knots, U, i, ub[k]);
            NewError[k] = (1.0f - alpha) * Br[r] * nval;
            temp[k] = NewError[k] + ek[k];
            if (temp[k] > maxErr)
            {
                maxErr = temp[k];
            }
        }

        if (maxErr <= E)
        {
            hkArray<float> ekCopy;
            ekCopy = ek;
            for (int k = k1; k <= k2; ++k)
            {
                ek[k] = temp[k];
            }
            RemoveCurveKnot(n, p, U, P, U[r], r, s, 1, kMaxBound);
            --n;
            --m_knots;
            --numKnots;
            if (numKnots <= 2 * p + 2)
            {
                break;
            }
            Remove(r, Br, numKnots);
            int upper = UniqueKnot(r - s + p < n ? r - s + p : n, U, m_knots);
            int lower = UniqueKnot(r - p > p + 1 ? r - p : p + 1, U, m_knots);
            ComputeBounds(n, p, U, P, Br, lower, upper);
        }
        else
        {
            Br[r] = kMaxBound;
        }

        r = MinIndex(Br, numKnots);
        s = Multiplicity(r, m_knots, U);
    }

    (void)Q;
    return origN - n;
}

// @f4-second-body 0x141fc5c40
hkBool hkaNURBS::LeastSquaresFit(int n, int p, hkArray<Point>& P, const hkArray<float>& U,
    int m, const hkArray<Point>& Q, const hkArray<float>& ub, float tol, float E)
{
    if (n > m)
    {
        return false;
    }

    hkaSparseLSQMatrix<float> N(m - 1, n - 1);
    for (int k = 1; k < m; ++k)
    {
        for (int j = 1; j < n; ++j)
        {
            N.Set(k - 1, j - 1, OneBasisFun(p, n + p + 1, U, j, ub[k]));
        }
    }

    hkaMatrix<float> R(n - 1, 4, 0.0f);
    hkArray<Point> rk(m + 1);
    rk[0] = rk[m] = Point(0.0f, 0.0f, 0.0f, 0.0f);
    for (int k = 1; k < m; ++k)
    {
        rk[k] = Q[k] - Q[0] * OneBasisFun(p, n + p + 1, U, 0, ub[k]) - Q[m] * OneBasisFun(p, n + p + 1, U, n, ub[k]);
    }

    for (int i = 1; i < n; ++i)
    {
        Point sum(0.0f, 0.0f, 0.0f, 0.0f);
        for (int k = 1; k < m; ++k)
        {
            sum += rk[k] * OneBasisFun(p, n + p + 1, U, i, ub[k]);
        }
        for (int d = 0; d < 4; ++d)
        {
            R(i - 1, d) = sum[d];
        }
    }

    if (!IsWellPosed(n, p, U, ub.getSize() - 1, ub, tol))
    {
        return false;
    }

    hkaMatrix<float> X(R.Height(), R.Width());
    for (int i = 0; i < X.Height(); ++i)
    {
        for (int j = 0; j < X.Width(); ++j)
        {
            X(i, j) = Q[i + 1][j];
        }
    }

    if (!hkaCGSolver<float>::Solve(N, X, R, 50, tol))
    {
        return false;
    }

    hkArray<Point> newP;
    newP.setSize(n + 1);
    newP[0] = Q[0];
    newP[n] = Q[m];
    for (int i = 1; i < n; ++i)
    {
        for (int d = 0; d < 4; ++d)
        {
            newP[i][d] = X(i - 1, d);
        }
    }

    if (WithinTolerance(n, p, newP, U, m, Q, ub, E))
    {
        P.swap(newP);
        return true;
    }
    return false;
}

// @f4-second-body 0x141fc1740
void hkaNURBS::GlobalCurveApproxErrBnd(int m, const hkArray<Point>& Q,
    hkArray<float>& ub, hkBool reparameterize, int p, float E, int& n, hkArray<float>& U,
    hkArray<Point>& P)
{
    n = m;
    U.setSize(m + 3);
    P.setSize(n + 1);
    U[0] = ub[0];
    U[m + 2] = ub[m];
    for (int i = 0; i <= m; ++i)
    {
        U[i + 1] = ub[i];
        P[i] = Q[i];
    }

    hkArray<float> ek(m + 1, 0.0f);
    int removed = 0;
    for (int deg = 1; deg <= p; ++deg)
    {
        removed = RemoveKnotsBoundCurve(n, deg, U, P, m, ub, ek, E, Q);
        if (deg == p)
        {
            break;
        }
        n += DegreeElevateKnotVector(U, n + deg + 1) + 1;
        P.setSize(n + 1);
        if (!LeastSquaresFit(n, deg + 1, P, U, m, Q, ub, 1e-5f, E))
        {
            n -= DegreeLowerKnotVector(U, n + deg + 1) + 1;
            P.setSize(n + 1);
            DegreeElevateCurve(n, deg, U, P, 1);
        }
        UpdateFit(m, Q, n, deg + 1, U, P, ek, ub, 100, 10, 1e-6f, 1e-6f, reparameterize);
    }

    if (removed)
    {
        LeastSquaresFit(n, p, P, U, m, Q, ub, 1e-5f, E);
        UpdateFit(m, Q, n, p, U, P, ek, ub, 100, 10, 1e-6f, 1e-6f, reparameterize);
        RemoveKnotsBoundCurve(n, p, U, P, m, ub, ek, E, Q);
    }
}
}   // namespace f4m_141fc15b0

// @f4 0x141fc1730
// hkaNURBS::GlobalCurveApproxErrBnd   hkanurbs.cpp:950
namespace f4m_141fc1740 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(hkFloat32 x = 0.0f, hkFloat32 y = 0.0f, hkFloat32 z = 0.0f, hkFloat32 w = 0.0f);
        Point& operator=(const Point& other);
        Point operator-(const Point& other) const;
        hkFloat32 mag() const;

        hkFloat32 m_data[4];
    };

private:
    static void __cdecl GlobalCurveApproxErrBnd(
        int m,
        const hkArray<Point>& Q,
        hkArray<hkFloat32>& ub,
        hkBool project,
        int p,
        hkFloat32 E,
        int& n,
        hkArray<hkFloat32>& U,
        hkArray<Point>& P);

    static Point __cdecl CurvePoint(
        int n,
        int p,
        const hkArray<hkFloat32>& U,
        const hkArray<Point>& P,
        hkFloat32 u);

    static hkFloat32 __cdecl ClosestPoint(
        int n,
        int p,
        const hkArray<hkFloat32>& U,
        const hkArray<Point>& P,
        const Point& Q,
        int maxIter1,
        int maxIter2,
        hkFloat32 eps1,
        hkFloat32 eps2);

    static hkFloat32 __cdecl OneBasisFun(
        int p,
        int m,
        const hkArray<hkFloat32>& U,
        int i,
        hkFloat32 u);

    static int __cdecl Multiplicity(int r, int m, const hkArray<hkFloat32>& U);

    static int __cdecl RemoveKnotsBoundCurve(
        int& n,
        int p,
        hkArray<hkFloat32>& U,
        hkArray<Point>& P,
        int m,
        const hkArray<hkFloat32>& ub,
        hkArray<hkFloat32>& e,
        hkFloat32 E,
        const hkArray<Point>& Q);

    static int __cdecl RemoveCurveKnot(
        int n,
        int p,
        hkArray<hkFloat32>& U,
        hkArray<Point>& P,
        hkFloat32 u,
        int r,
        int s,
        int num,
        hkFloat32 tol);

    static void __cdecl ComputeBounds(
        int n,
        int p,
        const hkArray<hkFloat32>& U,
        const hkArray<Point>& P,
        hkArray<hkFloat32>& Br,
        int lo,
        int hi);

    static int __cdecl Find(hkFloat32 u, const hkArray<hkFloat32>& U, int m);
    static int __cdecl DegreeElevateKnotVector(hkArray<hkFloat32>& U, int m);
    static int __cdecl DegreeLowerKnotVector(hkArray<hkFloat32>& U, int m);

    static hkBool __cdecl LeastSquaresFit(
        int n,
        int p,
        hkArray<Point>& P,
        const hkArray<hkFloat32>& U,
        int m,
        const hkArray<Point>& Q,
        const hkArray<hkFloat32>& ub,
        hkFloat32 eps,
        hkFloat32 E);

    static void __cdecl DegreeElevateCurve(
        int& n,
        int p,
        hkArray<hkFloat32>& U,
        hkArray<Point>& P,
        int t);

    static int __cdecl UniqueKnot(int idx, const hkArray<hkFloat32>& U, int m);
    static void __cdecl Remove(int idx, hkArray<hkFloat32>& arr, int size);
    static int __cdecl MinIndex(const hkArray<hkFloat32>& arr, int size);

    static void __cdecl UpdateFit(
        int m,
        const hkArray<Point>& Q,
        int n,
        int p,
        const hkArray<hkFloat32>& U,
        const hkArray<Point>& P,
        hkArray<hkFloat32>& e,
        hkArray<hkFloat32>& ub,
        int maxIter1,
        int maxIter2,
        hkFloat32 eps1,
        hkFloat32 eps2,
        hkBool project);
};

void __cdecl hkaNURBS::GlobalCurveApproxErrBnd(
    int m,
    const hkArray<Point>& Q,
    hkArray<hkFloat32>& ub,
    hkBool project,
    int p,
    hkFloat32 E,
    int& n,
    hkArray<hkFloat32>& U,
    hkArray<Point>& P)
{
    n = m;
    U.setSize(m + 3);
    P.setSize(n + 1);

    U[0] = ub[0];
    U[m + 2] = ub[m];
    for (int i = 0; i <= m; i++)
    {
        U[i + 1] = ub[i];
        P[i] = Q[i];
    }

    hkArray<hkFloat32> e(m + 1, 0.0f);

    int knotsRemoved = 0;
    for (int deg = 1; deg <= p; deg++)
    {
        knotsRemoved = RemoveKnotsBoundCurve(n, deg, U, P, m, ub, e, E, Q);
        if (deg == p)
        {
            break;
        }

        int numUnique = DegreeElevateKnotVector(U, n + deg + 1);
        n += numUnique + 1;
        P.setSize(n + 1);

        hkBool fitStatus = LeastSquaresFit(n, deg + 1, P, U, m, Q, ub, 1e-5f, E);
        if (!fitStatus)
        {
            int numLowered = DegreeLowerKnotVector(U, n + deg + 1);
            n -= numLowered + 1;
            P.setSize(n + 1);
            DegreeElevateCurve(n, deg, U, P, 1);
        }

        UpdateFit(m, Q, n, deg + 1, U, P, e, ub, 100, 10, 1e-6f, 1e-6f, project);
    }

    if (knotsRemoved != 0)
    {
        LeastSquaresFit(n, p, P, U, m, Q, ub, 1e-5f, E);
        UpdateFit(m, Q, n, p, U, P, e, ub, 100, 10, 1e-6f, 1e-6f, project);
        RemoveKnotsBoundCurve(n, p, U, P, m, ub, e, E, Q);
    }
}

int __cdecl hkaNURBS::RemoveKnotsBoundCurve(
    int& n,
    int p,
    hkArray<hkFloat32>& U,
    hkArray<Point>& P,
    int m,
    const hkArray<hkFloat32>& ub,
    hkArray<hkFloat32>& e,
    hkFloat32 E,
    const hkArray<Point>& Q)
{
    (void)Q;
    int origN = n;
    int knotIdxMax = n + p + 1;
    int numKnots = knotIdxMax + 1;

    hkArray<hkFloat32> Br(numKnots, 3.40282e38f);
    hkArray<hkFloat32> temp(m + 1, 0.0f);
    hkArray<hkFloat32> newError(m + 1, 0.0f);
    hkArray<hkFloat32> scratchA(m + 1);
    hkArray<hkFloat32> scratchB(m + 1);

    ComputeBounds(n, p, U, P, Br, p + 1, knotIdxMax - p - 1);
    int r = MinIndex(Br, numKnots);
    int s = Multiplicity(r, knotIdxMax, U);

    while (Br[r] != 3.40282e38f)
    {
        int off;
        hkFloat32 alpha;
        if (((p + s) % 2) == 0)
        {
            off = r - (p + s) / 2;
            alpha = 0.0f;
        }
        else
        {
            off = r - (p + 1 + s) / 2 + 1;
            alpha = (U[r] - U[off]) / (U[off + p + 1] - U[off]);
        }

        int k1 = Find(U[off], ub, m);
        int k2 = Find(U[off + p + 1], ub, m) - 1;
        hkFloat32 maxErr = 0.0f;
        for (int k = k1; k <= k2; k++)
        {
            hkFloat32 nVal = OneBasisFun(p, knotIdxMax, U, off, ub[k]);
            hkFloat32 err = nVal * ((1.0f - alpha) * Br[r]);
            temp[k] = err;
            hkFloat32 total = err + e[k];
            maxErr = hkMath::max2(maxErr, total);
            newError[k] = total;
        }

        if (maxErr <= E)
        {
            hkArray<hkFloat32> savedE;
            savedE = e;
            for (int k = k1; k <= k2; k++)
            {
                e[k] = newError[k];
            }
            RemoveCurveKnot(n, p, U, P, U[r], r, s, 1, 3.40282e38f);
            n--;
            knotIdxMax--;
            numKnots = knotIdxMax + 1;
            if (numKnots <= 2 * p + 2)
            {
                break;
            }
            Remove(r, Br, numKnots);
            int hi = UniqueKnot(hkMath::min2(r - s + p, n), U, knotIdxMax);
            int lo = UniqueKnot(hkMath::max2(r - p, p + 1), U, knotIdxMax);
            ComputeBounds(n, p, U, P, Br, lo, hi);
        }
        else
        {
            Br[r] = 3.40282e38f;
        }

        r = MinIndex(Br, numKnots);
        s = Multiplicity(r, knotIdxMax, U);
    }

    return origN - n;
}

void __cdecl hkaNURBS::UpdateFit(
    int m,
    const hkArray<Point>& Q,
    int n,
    int p,
    const hkArray<hkFloat32>& U,
    const hkArray<Point>& P,
    hkArray<hkFloat32>& e,
    hkArray<hkFloat32>& ub,
    int maxIter1,
    int maxIter2,
    hkFloat32 eps1,
    hkFloat32 eps2,
    hkBool project)
{
    for (int i = 0; i <= m; i++)
    {
        hkFloat32 u = project ? ClosestPoint(n, p, U, P, Q[i], maxIter1, maxIter2, eps1, eps2) : ub[i];
        Point pt = CurvePoint(n, p, U, P, u);
        ub[i] = u;
        e[i] = (Q[i] - pt).mag();
    }
}
}   // namespace f4m_141fc1740

// @f4 0x141fc7140
// hkArrayUtil::construct<hkaNURBS::Point>   hkarrayutil.inl:15
namespace f4m_141fc7150 {
struct Type_141fc0830
{
    Type_141fc0830(float x, float y, float z, float w);

    float v[4];
};

void hkArrayUtil_construct(Type_141fc0830* items, int count)
{
    for (int i = 0; i < count; ++i)
        new (&items[i]) Type_141fc0830(0.0f, 0.0f, 0.0f, 0.0f);
}
}   // namespace f4m_141fc7150

// @f4 0x141fc8160
// hkaCGSolver<float>::SolveOneColumn   hkacgsolver.h:90
namespace f4m_141fc8170 {
class hkBool
{
public:
	hkBool(bool b) { m_bool = static_cast<char>(b); }

	char m_bool;
};

template <typename FT>
class hkaMatrix
{
public:
	hkaMatrix(int numRows, int numColumns);
	hkaMatrix(const hkaMatrix& other);
	~hkaMatrix();
	hkaMatrix operator-(const hkaMatrix& other) const;

	FT* m_data;
	int m_size;
	int m_capacityAndFlags;
	int m_numRows;
	int m_numColumns;
};

template <typename FT>
class hkaSparseLSQMatrix
{
public:
	hkaMatrix<FT> operator*(const hkaMatrix<FT>& x) const;
	void Multiply(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, hkaMatrix<FT>& temp) const;
	void MultiplyAdd(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, hkaMatrix<FT>& temp) const;
};

int hkaMatrix_Height(const hkaMatrix<float>& matrix);
int hkaSparseLSQMatrix_Height(const hkaSparseLSQMatrix<float>& matrix);

template <typename FT>
class hkaCGSolver
{
public:
	static hkBool SolveOneColumn(const hkaSparseLSQMatrix<FT>& A, hkaMatrix<FT>& x, const hkaMatrix<FT>& b, int maxIterations, FT tolerance);

private:
	static FT InnerProduct(const hkaMatrix<FT>& a, const hkaMatrix<FT>& b);
	static void ScaleAdd(hkaMatrix<FT>& x, const FT& a, const hkaMatrix<FT>& y);
	static void ScaleAdd(hkaMatrix<FT>& result, const hkaMatrix<FT>& x, const FT& a, const hkaMatrix<FT>& y);
	static void CopyNegative(hkaMatrix<FT>& result, const hkaMatrix<FT>& x);
	static void Negate(hkaMatrix<FT>& x);
};

// src: PC_PDB_2019 0x141fc8170
template <>
hkBool hkaCGSolver<float>::SolveOneColumn(const hkaSparseLSQMatrix<float>& A, hkaMatrix<float>& x, const hkaMatrix<float>& b, int maxIterations, float tolerance)
{
	const int n = hkaMatrix_Height(x);
	hkaMatrix<float> r = b - A * x;
	hkaMatrix<float> d(r);
	hkaMatrix<float> q(n, 1);
	hkaMatrix<float> temp(hkaSparseLSQMatrix_Height(A), 1);

	float deltaNew = InnerProduct(r, r);
	const float epsilon = tolerance * tolerance;

	for (int i = 0; i < maxIterations;)
	{
		if (!(deltaNew >= epsilon))
		{
			return true;
		}
		A.Multiply(q, d, temp);
		const float dq = InnerProduct(d, q);
		ScaleAdd(x, deltaNew / dq, d);
		i++;
		if ((i % 50) == 0)
		{
			CopyNegative(r, b);
			A.MultiplyAdd(r, x, temp);
			Negate(r);
		}
		else
		{
			ScaleAdd(r, -(deltaNew / dq), q);
		}
		float deltaOld = deltaNew;
		deltaNew = InnerProduct(r, r);
		ScaleAdd(d, r, deltaNew / deltaOld, d);
	}
	return false;
}
}   // namespace f4m_141fc8170
