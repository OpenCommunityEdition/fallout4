#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <atomic>

// @f4 0x141fc0440
// hkaCompression::approximateNURBSCurve   hkanurbs.cpp:2083
namespace f4m_141fc0450 {
void hkaNURBS_ApproximateCurve();

void hkaCompression_approximateNURBSCurve(void)
{
    hkaNURBS_ApproximateCurve();
    return;
}
}   // namespace f4m_141fc0450

// @f4 0x141fc0820
// hkaNURBS::Point::Point   hkanurbs.cpp:1776
namespace f4m_141fc0830 {
struct Type_141fc0830 { float x,y,z,w; Type_141fc0830(float a,float b,float c,float d); }; Type_141fc0830::Type_141fc0830(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
}   // namespace f4m_141fc0830

// @f4 0x141fc0850
// hkaNURBS::Point::operator=   hkanurbs.cpp:1784
namespace f4m_141fc0860 {
struct FourDwordValue {
    FourDwordValue& operator=(const FourDwordValue& other);

    uint32_t part0;
    uint32_t part1;
    uint32_t part2;
    uint32_t part3;
};

// src: reasoned name (field-by-field assignment)
FourDwordValue& FourDwordValue::operator=(const FourDwordValue& other)
{
    part0 = other.part0;
    part1 = other.part1;
    part2 = other.part2;
    part3 = other.part3;
    return *this;
}
}   // namespace f4m_141fc0860

// @f4 0x141fc0870
// hkaNURBS::Point::operator+=   hkanurbs.cpp:1794
namespace f4m_141fc0880 {
struct Components
{
    float w, x, y, z;
    Components& hkaNURBS_Point_op_add(const Components& other);
};

Components& Components::hkaNURBS_Point_op_add(const Components& other)
{
    w = other.w + w;
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}
}   // namespace f4m_141fc0880

// @f4 0x141fc08c0
// hkaNURBS::Point::operator-=   hkanurbs.cpp:1804
namespace f4m_141fc08d0 {
// A 4-component float vector.
struct Vector4141fc08d0 {
    float x, y, z, w;

    Vector4141fc08d0& hkaNURBS_Point_op_subtract(const Vector4141fc08d0& other);
};

// operator-=: component-wise subtraction.
Vector4141fc08d0& Vector4141fc08d0::hkaNURBS_Point_op_subtract(const Vector4141fc08d0& other)
{
    x -= other.x;
    y -= other.y;
    z -= other.z;
    w -= other.w;
    return *this;
}
}   // namespace f4m_141fc08d0

// @f4 0x141fc0910
// hkaNURBS::Point::operator*=   hkanurbs.cpp:1814
namespace f4m_141fc0920 {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4& hkaNURBS_Point_op_multiply(float factor);
};

Vector4& Vector4::hkaNURBS_Point_op_multiply(float factor)
{
    x *= factor;
    y *= factor;
    z *= factor;
    w *= factor;
    return *this;
}
}   // namespace f4m_141fc0920

// @f4 0x141fc0950
// hkaNURBS::Point::operator/=   hkanurbs.cpp:1824
namespace f4m_141fc0960 {
// src: reasoned - four-component vector divided in place by a scalar (via one reciprocal).
struct Vector4
{
	Vector4& hkaNURBS_Point_op_divide(float a_scalar);

	float x;  // 00
	float y;  // 04
	float z;  // 08
	float w;  // 0C
};

Vector4& Vector4::hkaNURBS_Point_op_divide(float a_scalar)
{
	float inv = 1.0f / a_scalar;
	x *= inv;
	y *= inv;
	z *= inv;
	w *= inv;
	return *this;
}
}   // namespace f4m_141fc0960

// @f4 0x141fc09a0
// hkaNURBS::Point::operator+   hkanurbs.cpp:1834
namespace f4m_141fc09b0 {
// src: PC_PDB_2019 0x141fc09b0
class hkaNURBS {
public:
    class Point {
    public:
        Point& operator+=(const Point& a);
        Point& operator*=(float d);
        Point operator+(const Point& a) const;
        Point operator*(float d) const;
        float point[4];
    };
};
hkaNURBS::Point hkaNURBS::Point::operator+(const Point& a) const
{
    Point r = *this;
    return r += a;
}
}   // namespace f4m_141fc09b0

// @f4 0x141fc0a00
// hkaNURBS::Point::operator-   hkanurbs.cpp:1841
namespace f4m_141fc0a10 {
// src: PDB 1.10.155
// hkaNURBS::Point::operator- (Point const&) const.

namespace hkaNURBS
{
    class Point
    {
    public:
        float x;
        float y;
        float z;
        float w;

        Point& operator-=(const Point& rhs);
        Point operator-(const Point& rhs) const;
    };
}

hkaNURBS::Point hkaNURBS::Point::operator-(const hkaNURBS::Point& rhs) const
{
    Point difference = *this;
    return difference -= rhs;
}
}   // namespace f4m_141fc0a10

// @f4 0x141fc0a60
// hkaNURBS::Point::operator*   hkanurbs.cpp:1848
namespace f4m_141fc0a70 {
// src: PC_PDB_2019 0x141fc0a70
class hkaNURBS {
public:
    class Point {
    public:
        Point& operator+=(const Point& a);
        Point& operator*=(float d);
        Point operator+(const Point& a) const;
        Point operator*(float d) const;
        float point[4];
    };
};
hkaNURBS::Point hkaNURBS::Point::operator*(float d) const
{
    Point r = *this;
    return r *= d;
}
}   // namespace f4m_141fc0a70

// @f4 0x141fc0ac0
// hkaNURBS::Point::operator/   hkanurbs.cpp:1855
namespace f4m_141fc0ad0 {
// Four-float value with in-place scalar division and a by-value quotient.
struct Vec4f {
    float x;
    float y;
    float z;
    float w;

    Vec4f &hkaNURBS_Point_op_divide(float f);
    Vec4f hkaNURBS_Point_op_over(float f) const;
};

Vec4f Vec4f::hkaNURBS_Point_op_over(float f) const
{
    Vec4f result = *this;
    return result.hkaNURBS_Point_op_divide(f);
}
}   // namespace f4m_141fc0ad0

// @f4 0x141fc0b20
// hkaNURBS::Point::operator[]   hkanurbs.cpp:1902
namespace f4m_141fc0b30 {
// src: reasoned - reads a float using a signed array index.
float GetIndexedFloat(const float* values, int index)
{
    return values[index];
}
}   // namespace f4m_141fc0b30

// @f4 0x141fc0b30
// hkaNURBS::Point::operator[]   hkanurbs.cpp:1909
namespace f4m_141fc0b40 {
// src: REASONED returns the address of a 32-bit element at a signed index.
const uint32_t* AddressOfSignedIndexDword(const uint32_t* values, int32_t index) {
    return values + index;
}
}   // namespace f4m_141fc0b40

// @f4 0x141fc0b40
// hkaNURBS::Point::mag2   hkanurbs.cpp:1872
namespace f4m_141fc0b50 {
void hkaNURBS_Point_Dot(void*, void*);

void hkaNURBS_Point_mag2(void* apArg1)
{
    hkaNURBS_Point_Dot(apArg1, apArg1);
}
}   // namespace f4m_141fc0b50

// @f4 0x141fc0b50
// hkaNURBS::Point::mag   hkanurbs.cpp:1877
namespace f4m_141fc0b60 {
float hkaNURBS_Point_mag2(const void* vector);

// Returns the square root of hkaNURBS_Point_mag2's result for the vector (its length from the squared length).
float hkaNURBS_Point_mag(const void* vector)
{
    float squared = hkaNURBS_Point_mag2(vector);
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&squared)));
}
}   // namespace f4m_141fc0b60

// @f4 0x141fc0b70
// hkaNURBS::Point::abs   hkanurbs.cpp:1882
namespace f4m_141fc0b80 {
namespace hkMath
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline float fabs(const float r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void hkaNURBS_Point_ctor(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float hkaNURBS_Point_op_at(int i) const;
        float& hkaNURBS_Point_op_at_2(int i);

        Point abs() const;

        float point[4];
    };
};

// src: PC_PDB_2019 0x141fc0b80
hkaNURBS::Point hkaNURBS::Point::abs() const
{
    Point R;
    R.hkaNURBS_Point_ctor(hkMath::fabs(point[0]), hkMath::fabs(point[1]), hkMath::fabs(point[2]), hkMath::fabs(point[3]));
    return R;
}
}   // namespace f4m_141fc0b80

// @f4 0x141fc0c10
// hkaNURBS::Point::floor   hkanurbs.cpp:1887
namespace f4m_141fc0c20 {
typedef uint32_t hkUint32;

// 2^23 in each lane (hkMath's *(const __m128*)two23_f constant)
extern __declspec(align(16)) const hkUint32 two23_f[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline __m128 quadFloor(const __m128& r)
    {
        const __m128 b = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(r), 1), 1));
        const __m128 d = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(r, *(const __m128*)two23_f), *(const __m128*)two23_f), *(const __m128*)two23_f), *(const __m128*)two23_f);
        const __m128 largeMaskE = _mm_cmpgt_ps(b, *(const __m128*)two23_f);
        const __m128 g = _mm_cmplt_ps(r, d);
        const __m128 h = _mm_cvtepi32_ps(_mm_castps_si128(g));
        const __m128 t = _mm_add_ps(d, h);
        return _mm_or_ps(_mm_and_ps(largeMaskE, r), _mm_andnot_ps(largeMaskE, t));
    }

    __forceinline float floor(const float r)
    {
        const __m128 v = _mm_load_ss(&r);
        return _mm_cvtss_f32(quadFloor(v));
    }
}

class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void hkaNURBS_Point_ctor(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float hkaNURBS_Point_op_at(int i) const;
        float& hkaNURBS_Point_op_at_2(int i);

        Point floor() const;

        float point[4];
    };
};

// Component-wise floor.
// src: PC_PDB_2019 0x141fc0c20
hkaNURBS::Point hkaNURBS::Point::floor() const
{
    Point R;
    R.hkaNURBS_Point_ctor(hkMath::floor(point[0]), hkMath::floor(point[1]), hkMath::floor(point[2]), hkMath::floor(point[3]));
    return R;
}
}   // namespace f4m_141fc0c20

// @f4 0x141fc0e00
// hkaNURBS::Point::ceil   hkanurbs.cpp:1892
namespace f4m_141fc0e10 {
typedef uint32_t hkUint32;

// 2^23 in each lane (hkMath's *(const __m128*)two23_f constant)
extern __declspec(align(16)) const hkUint32 two23_f[4];

// 1.0f in each lane
extern __declspec(align(16)) const hkUint32 hkMath_hkSse_floatOne[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline __m128 quadFloor(const __m128& r)
    {
        const __m128 b = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(r), 1), 1));
        const __m128 d = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(r, *(const __m128*)two23_f), *(const __m128*)two23_f), *(const __m128*)two23_f), *(const __m128*)two23_f);
        const __m128 largeMaskE = _mm_cmpgt_ps(b, *(const __m128*)two23_f);
        const __m128 g = _mm_cmplt_ps(r, d);
        const __m128 h = _mm_cvtepi32_ps(_mm_castps_si128(g));
        const __m128 t = _mm_add_ps(d, h);
        return _mm_or_ps(_mm_and_ps(largeMaskE, r), _mm_andnot_ps(largeMaskE, t));
    }

    // floor + 1 (so integral inputs come out one higher, as in the game)
    __forceinline float ceil(const float r)
    {
        const __m128 v = _mm_load_ss(&r);
        return _mm_cvtss_f32(_mm_add_ps(quadFloor(v), *(const __m128*)hkMath_hkSse_floatOne));
    }
}

class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void hkaNURBS_Point_ctor(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float hkaNURBS_Point_op_at(int i) const;
        float& hkaNURBS_Point_op_at_2(int i);

        Point ceil() const;

        float point[4];
    };
};

// Component-wise ceiling.
// src: PC_PDB_2019 0x141fc0e10
hkaNURBS::Point hkaNURBS::Point::ceil() const
{
    Point R;
    R.hkaNURBS_Point_ctor(hkMath::ceil(point[0]), hkMath::ceil(point[1]), hkMath::ceil(point[2]), hkMath::ceil(point[3]));
    return R;
}
}   // namespace f4m_141fc0e10

// @f4 0x141fc1000
// hkaNURBS::Point::normalize   hkanurbs.cpp:1897
namespace f4m_141fc1010 {
float hkaNURBS_Point_mag(const void* vector);
void hkaNURBS_Point_op_over(const void* vector, void* out, float length);

// Stores the vector divided by its length (hkaNURBS_Point_mag, then hkaNURBS_Point_op_over) into the output; returns the output.
void* hkaNURBS_Point_normalize(const void* vector, void* out)
{
    float length = hkaNURBS_Point_mag(vector);
    hkaNURBS_Point_op_over(vector, out, length);
    return out;
}
}   // namespace f4m_141fc1010

// @f4 0x141fc1040
// hkaNURBS::Point::Dist   hkanurbs.cpp:1916
namespace f4m_141fc1050 {
__m128* hkaNURBS_Point_op_minus(void* object, __m128* out, const void* other);
float hkaNURBS_Point_mag(const void* vector);

// Returns the length (hkaNURBS_Point_mag) of the vector hkaNURBS_Point_op_minus builds from the two arguments.
float hkaNURBS_Point_Dist(void* object, const void* other)
{
    __m128 difference;
    return hkaNURBS_Point_mag(hkaNURBS_Point_op_minus(object, &difference, other));
}
}   // namespace f4m_141fc1050

// @f4 0x141fc1070
// hkaNURBS::Point::Dot   hkanurbs.cpp:1921
namespace f4m_141fc1080 {
extern "C" float hkaNURBS_Point_op_at(const float*, int);

float hkaNURBS_Point_Dot(const float* P, const float* Q)
{
    float sum = hkaNURBS_Point_op_at(P, 1) * hkaNURBS_Point_op_at(Q, 1);
    sum += hkaNURBS_Point_op_at(P, 0) * hkaNURBS_Point_op_at(Q, 0);
    sum += hkaNURBS_Point_op_at(P, 2) * hkaNURBS_Point_op_at(Q, 2);
    sum = sum + hkaNURBS_Point_op_at(P, 3) * hkaNURBS_Point_op_at(Q, 3);
    return (&sum)[0];
}
}   // namespace f4m_141fc1080

// @f4 0x141fc1130
// hkaNURBS::Point::Cos   hkanurbs.cpp:1926
namespace f4m_141fc1140 {
namespace hkaNURBS {
struct Point;
}

float hkaNURBS_Point_Dot(hkaNURBS::Point const& P, hkaNURBS::Point const& Q);
float hkaNURBS_Point_mag(hkaNURBS::Point const& P);

namespace hkaNURBS {

struct Point {
    float point[4];

    // src: PC_PDB_2019 0x141fc1140
    static float Cos(Point const& P, Point const& Q);
};

float Point::Cos(Point const& P, Point const& Q) {
    return hkaNURBS_Point_Dot(P, Q) / (hkaNURBS_Point_mag(P) * hkaNURBS_Point_mag(Q));
}

} // namespace hkaNURBS
}   // namespace f4m_141fc1140

// @f4 0x141fc1190
// hkaNURBS::Point::Max   hkanurbs.cpp:1931
namespace f4m_141fc11a0 {
// src: PC_PDB_2019 0x141fc11a0
extern "C" float hkaNURBS_Point_op_at(const float* arr, int idx);
extern "C" float* hkaNURBS_Point_op_at_2(float* arr, int idx);

namespace hkaNURBS {
    struct Point {
        float m_data[4];

        Point(float x, float y, float z, float w);
        static Point Max(const Point& a, const Point& b);
    };
}

hkaNURBS::Point hkaNURBS::Point::Max(const hkaNURBS::Point& a, const hkaNURBS::Point& b) {
    Point res(0.0f, 0.0f, 0.0f, 0.0f);
    *hkaNURBS_Point_op_at_2(res.m_data, 0) =
        (hkaNURBS_Point_op_at(a.m_data, 0) > hkaNURBS_Point_op_at(b.m_data, 0)) ? hkaNURBS_Point_op_at(a.m_data, 0) : hkaNURBS_Point_op_at(b.m_data, 0);
    *hkaNURBS_Point_op_at_2(res.m_data, 1) =
        (hkaNURBS_Point_op_at(a.m_data, 1) > hkaNURBS_Point_op_at(b.m_data, 1)) ? hkaNURBS_Point_op_at(a.m_data, 1) : hkaNURBS_Point_op_at(b.m_data, 1);
    *hkaNURBS_Point_op_at_2(res.m_data, 2) =
        (hkaNURBS_Point_op_at(a.m_data, 2) > hkaNURBS_Point_op_at(b.m_data, 2)) ? hkaNURBS_Point_op_at(a.m_data, 2) : hkaNURBS_Point_op_at(b.m_data, 2);
    *hkaNURBS_Point_op_at_2(res.m_data, 3) =
        (hkaNURBS_Point_op_at(a.m_data, 3) > hkaNURBS_Point_op_at(b.m_data, 3)) ? hkaNURBS_Point_op_at(a.m_data, 3) : hkaNURBS_Point_op_at(b.m_data, 3);
    return res;
}
}   // namespace f4m_141fc11a0

// @f4 0x141fc1d80
// hkaNURBS::CurvePoint   hkanurbs.cpp:323
namespace f4m_141fc1d90 {
struct hkContainerHeapAllocator
{
};

template <class T>
class hkArrayBase
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                 // 0x00
    int m_size;                // 0x08
    int m_capacityAndFlags;    // 0x0C
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkaNURBS
{
public:
    // A control point of the curve.
    class Point
    {
    public:
        Point() {}

        Point& operator+=(const Point& other);
        Point operator*(float s) const;

        float point[4];   // 0x00
    };

private:
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, const hkArray<Point, hkContainerHeapAllocator>& P, float u);
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N);
};

// Scales a control point by a basis weight.
hkaNURBS::Point op_times(float s, const hkaNURBS::Point& pt);

// Evaluates the curve at u: the weighted sum of the p + 1 control points of the knot span holding u.
// src: PC_PDB_2019 0x141fc1d90
hkaNURBS::Point hkaNURBS::CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, const hkArray<Point, hkContainerHeapAllocator>& P, float u)
{
    float N[4];
    int span = FindSpan(n, p, u, U);
    BasisFuns(span, u, p, U, N);
    Point C = op_times(N[0], P[span - p]);
    for (int i = 1; i <= p; ++i)
        C += op_times(N[i], P[span - p + i]);
    return C;
}
}   // namespace f4m_141fc1d90

// @f4 0x141fc1e70
// hkaNURBS::CurvePoint   hkanurbs.cpp:355
namespace f4m_141fc1e80 {
struct SplineValue
{
    float x;
    float y;
    float z;
    float w;
};

struct SplineValueArray
{
    SplineValue* values;
};

struct SplineTimeArray
{
    const float* times;
};

SplineValue* hkaNURBS_CurvePoint(SplineValue* result, int degree, int lastControlPoint, const SplineTimeArray* knots, const SplineValueArray* controlPoints, float time);
SplineValue* hkaNURBS_Point_op_assign(SplineValue* destination, const SplineValue* source);

void hkaNURBS_CurvePoint_2(int degree, int lastControlPoint, const SplineTimeArray* knots,
                  const SplineValueArray* controlPoints, int lastSample,
                  const SplineTimeArray* sampleTimes, SplineValueArray* samples)
{
    if (lastSample >= 0)
    {
        size_t remaining = static_cast<unsigned int>(lastSample) + 1;
        size_t timeOffset = 0;
        size_t sampleIndex = 0;
        do
        {
            SplineValue value;
            hkaNURBS_Point_op_assign(&samples->values[sampleIndex],
                hkaNURBS_CurvePoint(&value, degree, lastControlPoint, knots, controlPoints, *reinterpret_cast<const float*>(reinterpret_cast<const char*>(sampleTimes->times) + timeOffset)));
            ++sampleIndex;
            timeOffset += sizeof(float);
        } while (--remaining);
    }
}
}   // namespace f4m_141fc1e80

// @f4 0x141fc1fa0
// hkaNURBS::ChordLengthParameterization   hkanurbs.cpp:651
namespace f4m_141fc1fb0 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point operator-(const Point& p) const;
        hkReal mag() const;

    private:
        hkReal point[4];
    };

private:
    static void ChordLengthParameterization(int m, const hkArray<Point>& Q, hkArray<hkReal>& U);
};

// src: PC_PDB_2019 0x141fc1fb0
void hkaNURBS::ChordLengthParameterization(int m, const hkArray<Point>& Q, hkArray<hkReal>& U)
{
    U.setSize(m + 1);
    U[0] = 0.0f;
    if (m >= 1)
    {
        const Point* cursor = Q.begin() + 1;
        uint64_t remaining = static_cast<uint32_t>(m); // Q14: Preserve the zero-extended 64-bit loop counter.
        int k = 1;
        do
        {
            U[k] = U[k - 1] + (*cursor - cursor[-1]).mag();
            ++cursor;
            ++k;
        } while (--remaining != 0);
    }
    for (int k = 1; k < m; ++k)
    {
        U[k] /= U[m];
    }
    U[m] = 1.0f;
}
}   // namespace f4m_141fc1fb0

// @f4 0x141fc3080
// hkaNURBS::BasisFuns   hkanurbs.cpp:121
namespace f4m_141fc3090 {
struct KnotArray {
    const float* data;
};

// hkaNURBS::BasisFuns  // src: PC_PDB_2019 0x141fc3090
void hkaNURBS_BasisFuns(int span, float parameter, int degree,
                   const KnotArray& knots, float* basis)
{
    float right[4];
    float left[4];

    basis[0] = 1.0f;
    for (int order = 1; order <= degree; ++order) {
        left[order] = parameter - knots.data[span - order + 1];
        right[order] = knots.data[span + order] - parameter;
        float saved = 0.0f;
        for (int j = 0; j < order; ++j) {
            const float temp = basis[j] / (right[j + 1] + left[order - j]);
            basis[j] = saved + right[j + 1] * temp;
            saved = left[order - j] * temp;
        }
        basis[order] = saved;
    }
}
}   // namespace f4m_141fc3090

// @f4 0x141fc4340
// hkaNURBS::Distance3D   hkanurbs.cpp:1080
namespace f4m_141fc4350 {
__m128* hkaNURBS_Point_op_minus(void* object, __m128* out, const void* other);
float hkaNURBS_Point_mag(const void* vector);

// Returns the length (hkaNURBS_Point_mag) of the vector hkaNURBS_Point_op_minus builds from the second and the first argument.
float hkaNURBS_Distance3D(const void* first, void* second)
{
    __m128 difference;
    return hkaNURBS_Point_mag(hkaNURBS_Point_op_minus(second, &difference, first));
}
}   // namespace f4m_141fc4350

// @f4 0x141fc5400
// hkaNURBS::ComputeBounds   hkanurbs.cpp:1112
namespace f4m_141fc5410 {
// Array of floats (data pointer first).
struct FloatArray
{
    float* data;
    int size;
    int capacityAndFlags;
};

struct CostTable;

// Boolean with a constructor, returned through memory.
struct Flag
{
    char value;

    Flag(bool set) : value(set) {}
};

Flag hkaNURBS_IsUnique(int index, const FloatArray& costs, int limit);
int hkaNURBS_Multiplicity(int index, int limit, const FloatArray& costs);
float hkaNURBS_GetRemovalBoundCurve(int start, int count, const FloatArray& costs, CostTable* table, float cost, int index, int next);

// Resets the results in [first, last] to the largest cost, then recomputes each index the cost array marks.
void hkaNURBS_ComputeBounds(int start, int count, const FloatArray& costs, CostTable* table, FloatArray& results, int first,
                   int last)
{
    int limit = start + count;
    for (int i = first; i <= last; ++i)
        results.data[i] = 3.40282e38f;
    for (int i = first; i <= last; ++i)
    {
        if (hkaNURBS_IsUnique(i, costs, limit + 1).value)
        {
            float* costData = costs.data;
            float* resultData = results.data;
            int next = hkaNURBS_Multiplicity(i, limit + 1, costs);
            resultData[i] = hkaNURBS_GetRemovalBoundCurve(start, count, costs, table, costData[i], i, next);
        }
    }
}
}   // namespace f4m_141fc5410

// @f4 0x141fc58b0
// hkaNURBS::WithinTolerance   hkanurbs.cpp:1660
namespace f4m_141fc58c0 {
extern const float DAT_142c5a81c;

class hkaNURBS
{
public:
    struct Point
    {
        hkReal m_x;
        hkReal m_y;
        hkReal m_z;
        hkReal m_w;
    };

    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                  const hkArray<hkReal, hkContainerHeapAllocator>& U, int m,
                                  const hkArray<Point, hkContainerHeapAllocator>& Q,
                                  const hkArray<hkReal, hkContainerHeapAllocator>& ub, hkReal E);
};

hkReal hkaNURBS_Point_Dist(const hkaNURBS::Point& a, const hkaNURBS::Point& b);
void hkaNURBS_CurvePoint(hkaNURBS::Point& B, int n, int p,
                   const hkArray<hkReal, hkContainerHeapAllocator>& U,
                   const hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& P, hkReal u);

// src: PC_PDB_2019 0x141fc58c0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                 const hkArray<hkReal, hkContainerHeapAllocator>& U, int m,
                                 const hkArray<Point, hkContainerHeapAllocator>& Q,
                                 const hkArray<hkReal, hkContainerHeapAllocator>& ub, hkReal E)
{
    hkBool inTolerance(true);
    hkInt64 lastIndex = m;
    if ( lastIndex >= 0 )
    {
        hkReal tolerance = E * 1.1f;
        const hkReal* u = ub.begin();
        const Point* q = Q.begin();
        hkInt64 samples = lastIndex + 1;
        do
        {
            Point A = *q;
            Point B;
            hkaNURBS_CurvePoint(B, n, p, U, P, *u);
            if ( hkaNURBS_Point_Dist(A, B) > tolerance )
            {
                inTolerance = false;
            }
            ++q;
            ++u;
        } while ( --samples != 0 );
    }
    return inTolerance;
}
}   // namespace f4m_141fc58c0

// @f4 0x141fc59c0
// hkaNURBS::WithinTolerance   hkanurbs.cpp:1695
namespace f4m_141fc59d0 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        static float Dist(const Point& a, const Point& b);
        Point(float x, float y, float z, float w);
        float point[4];
    };

private:
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, const hkArray<Point, hkContainerHeapAllocator>& P, float parameter);
    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P, const hkArray<float, hkContainerHeapAllocator>& U, int m, const hkArray<Point, hkContainerHeapAllocator>& Q, const hkArray<float, hkContainerHeapAllocator>& ub, const hkArray<float, hkContainerHeapAllocator>& E);
};

// src: PC_PDB_2019 0x141fc59d0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P, const hkArray<float, hkContainerHeapAllocator>& U, int m, const hkArray<Point, hkContainerHeapAllocator>& Q, const hkArray<float, hkContainerHeapAllocator>& ub, const hkArray<float, hkContainerHeapAllocator>& E)
{
    int64_t index = 0;
    if (index <= m)
    {
        const float* errors = E.begin();
        const Point* points = Q.begin();
        const float* parameters = ub.begin();
        for (; index <= m; ++index)
        {
            Point A = points[index];
            Point B = CurvePoint(n, p, U, P, parameters[index]);
            if (Point::Dist(A, B) > errors[index] + 0.001f)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_141fc59d0

// @f4 0x141fc5ae0
// hkaNURBS::WithinTolerance   hkanurbs.cpp:1723
namespace f4m_141fc5af0 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        ~Point() {}
        float x;
        float y;
        float z;
        float w;
        static float Dist(const Point& a, const Point& b);
    };

private:
    static float ClosestPoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
        const hkArray<Point, hkContainerHeapAllocator>& P, const Point& point,
        int maximumIterations, int refinementSteps, float parameterTolerance, float distanceTolerance);
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
        const hkArray<Point, hkContainerHeapAllocator>& P, float parameter);
    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
        const hkArray<float, hkContainerHeapAllocator>& U, int m,
        const hkArray<Point, hkContainerHeapAllocator>& Q, float E);
};

// src: PC_PDB_2019 0x141fc5af0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
    const hkArray<float, hkContainerHeapAllocator>& U, int m,
    const hkArray<Point, hkContainerHeapAllocator>& Q, float E)
{
    for (int index = 0; index <= m; ++index)
    {
        Point A = Q[index];
        const float parameter = ClosestPoint(n, p, U, P, Q[index], 100, 10, 0.0001f, 0.0001f);
        Point B = CurvePoint(n, p, U, P, parameter);
        if (Point::Dist(A, B) > E)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141fc5af0

// @f4 0x141fc65f0
// hkaNURBS::Bin   hkanurbs.cpp:469
namespace f4m_141fc6600 {
// src: PC_PDB_2019 0x141fc6600
// Binomial coefficient "i choose j", computed from factorials.
class hkaNURBS {
    static int Factorial(int n);
    static int Bin(int i, int j);
};

int hkaNURBS::Bin(int i, int j)
{
    return Factorial(i) / (Factorial(i - j) * Factorial(j));
}
}   // namespace f4m_141fc6600

// @f4 0x141fc6640
// hkaNURBS::Factorial   hkanurbs.cpp:450
namespace f4m_141fc6650 {
uint32_t hkaNURBS_Factorial(int32_t n)
{
    uint32_t table[12];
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

    uint32_t result = 3628800;
    for (int32_t i = 11; i <= n; ++i)
        result *= i;
    return result;
}
}   // namespace f4m_141fc6650

// @f4 0x141fc66e0
// hkaNURBS::UniqueKnot   hkanurbs.cpp:1152
namespace f4m_141fc66f0 {
class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkContainerHeapAllocator;

template <class T, class A> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaNURBS
{
private:
    static hkBool IsUnique(int i, const hkArray<float, hkContainerHeapAllocator>& U, int m);
    static int UniqueKnot(int i, const hkArray<float, hkContainerHeapAllocator>& U, int m);
};

// src: PC_PDB_2019 0x141fc66f0
int hkaNURBS::UniqueKnot(int i, const hkArray<float, hkContainerHeapAllocator>& U, int m)
{
    while (!IsUnique(i, U, m))
        i++;
    return i;
}
}   // namespace f4m_141fc66f0

// @f4 0x141fc6750
// hkaNURBS::Remove   hkanurbs.cpp:1166
namespace f4m_141fc6760 {
class hkaNURBS
{
private:
    static void Remove(int index, hkArray<float, hkContainerHeapAllocator>& knots, int multiplicity);
};

// src: PC_PDB_2019 0x141fc6760
void hkaNURBS::Remove(int index, hkArray<float, hkContainerHeapAllocator>& knots, int)
{
    knots.removeAtAndCopy(index);
}
}   // namespace f4m_141fc6760

// @f4 0x141fc67a0
// hkaNURBS::RemoveSubtractOne   hkanurbs.cpp:1238
namespace f4m_141fc67b0 {
class hkaNURBS {static void RemoveSubtractOne(int,hkArray<int,hkContainerHeapAllocator>&,int);};
// src: PC_PDB_2019 0x141fc67b0
void hkaNURBS::RemoveSubtractOne(int i,hkArray<int,hkContainerHeapAllocator>& U,int m){U.removeAtAndCopy(i);for(int j=i;j<m;++j)--U[j];}
}   // namespace f4m_141fc67b0

// @f4 0x141fc6810
// hkaNURBS::CurveDerivs   hkanurbs.cpp:290
namespace f4m_141fc6820 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(float x, float y, float z, float w);
        Point& operator=(const Point& other);
        Point& operator+=(const Point& other);
        Point operator*(float s) const;

        float point[4];
    };

private:
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
                              float (* const ders)[4]);
    static void CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                            const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK);
};

// scalar * point (pdb lists it as a free operator; not bound in the symbol map)
hkaNURBS::Point op_times(float s, const hkaNURBS::Point& pt);

// src: PC_PDB_2019 0x141fc6820
void hkaNURBS::CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                           const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK)
{
    int nders = d < p ? d : p;
    for (int k = p + 1; k <= d; k++)
    {
        CK[k] = Point(0.0f, 0.0f, 0.0f, 0.0f);
    }

    int span = FindSpan(n, p, u, U);
    float nd[4][4];
    DersBasisFuns(span, u, p, nders, U, nd);

    for (int k = 0; k <= nders; k++)
    {
        CK[k] = Point(0.0f, 0.0f, 0.0f, 0.0f);
        for (int j = 0; j <= p; j++)
        {
            CK[k] += op_times(nd[k][j], P[span - p + j]);
        }
    }
}
}   // namespace f4m_141fc6820

// @f4 0x141fc69e0
// hkaNURBS::UpdateFit   hkanurbs.cpp:1606
namespace f4m_141fc69f0 {
// src: PC_PDB_2019 0x141fc69f0
class hkaNURBS
{
public:
	class Point
	{
	public:
		float components[4];
		Point();
		// Q14: Point subtraction reads only its operands and returns a new point.
		__declspec(noalias) Point operator-(const Point& other) const;
		float mag() const;
	};

private:
	static void UpdateFit(int m, const hkArray<Point>& Q, int n, int p,
		const hkArray<float>& U, const hkArray<Point>& P,
		hkArray<float>& e, hkArray<float>& ub,
		int density, int maxiter, float e1, float e2, hkBool project);
	static float ClosestPoint(int n, int p, const hkArray<float>& U,
		const hkArray<Point>& P, const Point& q, int density, int maxiter, float e1, float e2);
	static Point CurvePoint(int n, int p, const hkArray<float>& U,
		const hkArray<Point>& P, float u);
};

void hkaNURBS::UpdateFit(int m, const hkArray<Point>& Q, int n, int p,
	const hkArray<float>& U, const hkArray<Point>& P,
	hkArray<float>& e, hkArray<float>& ub,
	int density, int maxiter, float e1, float e2, hkBool project)
{
	for (int i = 0; i <= m; ++i)
	{
		float u;
		if (project)
			u = ClosestPoint(n, p, U, P, Q[i], density, maxiter, e1, e2);
		else
			u = ub[i];
		Point R = CurvePoint(n, p, U, P, u);
		// Q14: Capture the parameter slot before the independent sample array.
		float& param = ub[i];
		const Point* __restrict sample = Q.begin();
		param = u;
		float dist = (sample[i] - R).mag();
		e[i] = dist;
	}
}
}   // namespace f4m_141fc69f0

// @f4 0x141fc6f90
// hkaNURBS::MaxIndex   hkanurbs.cpp:1288
namespace f4m_141fc6fa0 {
struct FloatArrayHolder_141fc6fa0 {
    float* values;
};

int32_t hkaNURBS_MaxIndex(FloatArrayHolder_141fc6fa0* holder, int32_t count)
{
    if (count <= 0)
        return -1;

    float* values = holder->values;
    float best = values[0];
    int32_t bestIndex = 0;

    for (int32_t i = 1; i < count; ++i) {
        if (values[i] > best) {
            best = values[i];
            bestIndex = i;
        }
    }

    return bestIndex;
}
}   // namespace f4m_141fc6fa0

// @f4 0x141fc7080
// operator*   hkanurbs.cpp:1862
namespace f4m_141fc7090 {
void hkaNURBS_Point_op_times(unsigned __int64, unsigned __int64, float);

unsigned __int64 op_times(unsigned __int64 auiArg0, float afArg1, unsigned __int64 auiArg2)
{
	hkaNURBS_Point_op_times(auiArg2, auiArg0, afArg1);
	return auiArg0;
}
}   // namespace f4m_141fc7090

// @f4 0x141fc70b0
// operator/   hkanurbs.cpp:1867
namespace f4m_141fc70c0 {
void hkaNURBS_Point_op_over(unsigned __int64, unsigned __int64, float);

unsigned __int64 op_over(unsigned __int64 auiArg0, float afArg1, unsigned __int64 auiArg2)
{
	hkaNURBS_Point_op_over(auiArg2, auiArg0, afArg1);
	return auiArg0;
}
}   // namespace f4m_141fc70c0

// @f4 0x141fc7100
// hkMemoryAllocator::_bufAlloc<hkaNURBS::Point>   hkmemoryallocator.h:187
namespace f4m_141fc7110 {
typedef __m128 Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* hkMemoryAllocator_bufAlloc(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* Allocator::hkMemoryAllocator_bufAlloc(int& count)
{
    const int stride = sizeof(Element);
    int bytes = count * stride;
    void* buffer = AllocateBufferWithSize(bytes);
    count = bytes / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace f4m_141fc7110

// @f4 0x141fc71b0
// hkArray<int,hkContainerHeapAllocator>::hkArray<int,hkContainerHeapAllocator>   hkarray.inl:540
namespace f4m_141fc71c0 {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141fc71c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141fc71c0 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141fc71c0& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141fc71c0* hkArray_ctor(ItemArray_141fc71c0* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141fc71c0::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141fc71c0::Allocate(*reinterpret_cast<BufferHeap_141fc71c0*>(&hkContainerHeapAllocator_s_alloc), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141fc71c0::kNotOwned);
    return array;
}
}   // namespace f4m_141fc71c0

// @f4 0x141fc7320
// hkArray<hkBool,hkContainerHeapAllocator>::hkArray<hkBool,hkContainerHeapAllocator>   hkarray.inl:552
namespace f4m_141fc7330 {
// Names and layouts of the Havok container types.  // src: PDB 1.10.155

class hkBool
{
public:
	unsigned char m_bool;
};

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* ptr, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* ptr, int numBytes);
	virtual void* bufRealloc(void* ptr, int oldNumBytes, int& reqNumBytesInOut);
	virtual void getMemoryStatistics(void* usage);
	virtual int getAllocatedSize(const void* obj, int numBytes);

	// Allocates room for reqNumInOut objects of the given type; the allocator
	// may round the byte count up, and the number of objects that fit becomes
	// the new value of reqNumInOut.
	template <typename TYPE>
	TYPE* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(TYPE);
		int elemCount = reqNumInOut * SIZE_ELEM;
		void* buffer = bufAlloc(elemCount);
		reqNumInOut = elemCount / SIZE_ELEM;
		return static_cast<TYPE*>(buffer);
	}
};

// hkContainerHeapAllocator::s_alloc, the heap allocator every hkArray of this
// kind allocates from; its first quad word is the allocator vtable.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = (int)0x80000000 };

	hkBool* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// hkArray<hkBool, hkContainerHeapAllocator>::hkArray  // src: PDB 1.10.155
//
// Builds an array of n elements, each initialized from the value the caller
// supplies, out of the heap allocator; the allocator may hand back fewer
// elements than asked for, and that number becomes the capacity.
hkArray* hkArray_ctor_2(hkArray* array, int n, const hkBool* value)
{
	array->m_data = NULL;
	array->m_size = 0;
	array->m_capacityAndFlags = hkArray::DONT_DEALLOCATE_FLAG;

	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	const int size = n;
	hkBool* data = n ? allocator._bufAlloc<hkBool>(n) : NULL;
	array->m_data = data;
	array->m_size = size;
	array->m_capacityAndFlags = n ? n : hkArray::DONT_DEALLOCATE_FLAG;

	for (int i = 0; i < size; ++i)
	{
		data[i] = *value;
	}
	return array;
}
}   // namespace f4m_141fc7330

// @f4 0x141fc73e0
// hkaMatrix<float>::hkaMatrix<float>   hkamatrix.h:87
namespace f4m_141fc73f0 {
// The outcome of a library operation.  src: Havok SDK naming
struct hkResult {
    hkResult() {}

    int m_enum;
};

// The allocator the arrays use.
extern void* hkContainerHeapAllocator_s_alloc;

// Makes room for at least numElem elements of sizeElem bytes in the given array.
hkResult hkArrayUtil_reserve(void* allocator, void* array, int numElem, int sizeElem);

// A growable array of floats.  src: Havok SDK naming (hkArray)
class FloatArray {
public:
    FloatArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

    void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int capacity2 = 2 * capacity;
            int newSize = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(&hkContainerHeapAllocator_s_alloc, this, newSize, sizeof(float));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    float& operator[](int i) { return m_data[i]; }
    const float& operator[](int i) const { return m_data[i]; }

    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// A matrix of floats with any number of rows and columns.
class FloatMatrix {
public:
    FloatMatrix(const FloatMatrix& other);

    int hkaMatrix_Size();

    FloatArray m_elements;
    int m_rows;
    int m_columns;
};

FloatMatrix::FloatMatrix(const FloatMatrix& other) : m_rows(other.m_rows), m_columns(other.m_columns)
{
    m_elements.setSize(hkaMatrix_Size());
    for (int i = 0; i < m_rows * m_columns; ++i) {
        m_elements[i] = other.m_elements[i];
    }
}
}   // namespace f4m_141fc73f0

// @f4 0x141fc74a0
// hkaMatrix<float>::hkaMatrix<float>   hkamatrix.h:70
namespace f4m_141fc74b0 {
// A width x height grid of 4-byte values stored in a Havok array: the constructor sizes the array to
// width * height (reserving through hkArrayUtil::_reserve with the container allocator). Real class name unknown.
// src: Havok (hkArray<T, hkContainerHeapAllocator>).

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<T>)
template <class T>
class hkArray141fc74b0
{
public:
    hkArray141fc74b0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

class Grid141fc74b0
{
public:
    Grid141fc74b0(int width, int height);

    hkArray141fc74b0<float> m_values;   // 00
    int m_width;                        // 10
    int m_height;                       // 14
};

Grid141fc74b0::Grid141fc74b0(int width, int height) : m_width(width), m_height(height)
{
    m_values.setSize(width * height);
}
}   // namespace f4m_141fc74b0

// @f4 0x141fc7520
// hkaMatrix<float>::hkaMatrix<float>   hkamatrix.h:76
namespace f4m_141fc7530 {
// hkaMatrix<float>::hkaMatrix(int m, int n, float val)
// src: PC_PDB_2019 0x141fc7530 (Havok/Animation/Internal/Compression/Spline/hkaNURBS.cpp); hkArray as in the Havok SDK.

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000, CAPACITY_MASK = 0x3fffffff };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n) { this->_setSize(Allocator::get(), n); }
};

// src: PC_PDB_2019 (hkaMatrix<T>)
template <class T>
class hkaMatrix
{
public:
    hkaMatrix(int m, int n, T val);

    hkArray<T, hkContainerHeapAllocator> m_data;   // 00
    int m_m;                                       // 10
    int m_n;                                       // 14
};

// src: PC_PDB_2019 0x141fc7530
template <class T>
hkaMatrix<T>::hkaMatrix(int m, int n, T val) : m_m(m), m_n(n)
{
    int size = m * n;
    m_data.setSize(size);
    for (int i = 0; i < size; ++i)
        m_data[i] = val;
}

template hkaMatrix<float>::hkaMatrix(int m, int n, float val);
}   // namespace f4m_141fc7530

// @f4 0x141fc7600
// hkaSparseLSQMatrix<float>::hkaSparseLSQMatrix<float>   hkasparselsqmatrix.h:50
namespace f4m_141fc7610 {
enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct hkArrayVoid_141fc7610
{
    hkArrayVoid_141fc7610() throw() : data(0), size(0), capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void* data;
    int size;
    int capacityAndFlags;
};

struct Holder_141fc7610
{
    Holder_141fc7610(int a, int b) throw();
    hkArrayVoid_141fc7610 arr0;
    hkArrayVoid_141fc7610 arr1;
    hkArrayVoid_141fc7610 arr2;
    int x;
    int y;
};

Holder_141fc7610::Holder_141fc7610(int a, int b) throw() : x(a), y(b) {}
}   // namespace f4m_141fc7610

// @f4 0x141fc7640
// hkArray<hkaNURBS::Point,hkContainerHeapAllocator>::~hkArray<hkaNURBS::Point,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141fc7650 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141fc7650

// @f4 0x141fc76b0
// hkaMatrix<float>::~hkaMatrix<float>   hkamatrix.h:101
namespace f4m_141fc76c0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkaMatrix_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141fc76c0

// @f4 0x141fc7710
// hkaSparseLSQMatrix<float>::~hkaSparseLSQMatrix<float>   hkasparselsqmatrix.h:58
namespace f4m_141fc7720 {
// Reference: FNV hkpconvexpiecestreamdataclass.cpp and matched local task-0826 array helper. This target has three dword arrays and no base/vtable finalization.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,int);};extern Allocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Object {Array<int> first,second,third;void hkaSparseLSQMatrix_dtor();};
void Object::hkaSparseLSQMatrix_dtor(){third.Clear(hkContainerHeapAllocator_s_alloc);second.Clear(hkContainerHeapAllocator_s_alloc);first.Clear(hkContainerHeapAllocator_s_alloc);}
}   // namespace f4m_141fc7720

// @f4 0x141fc77f0
// hkaSparseLSQMatrix<float>::operator*   hkasparselsqmatrix.h:112
namespace f4m_141fc7800 {
struct FloatMatrix
{
    float* elements;
    int32_t size;
    uint32_t capacityAndFlags;
    int32_t rows;
    int32_t columns;

    int32_t hkaMatrix_Height() const;
    int32_t hkaMatrix_Width() const;
    void hkaMatrix_ctor(int32_t rowCount, int32_t columnCount, float fill);
    void hkaMatrix_dtor();
};

struct MatrixSolver
{
    int32_t hkaSparseLSQMatrix_Height() const;
    void hkaSparseLSQMatrix_MultiplyAdd(FloatMatrix* solution, const FloatMatrix* values, FloatMatrix* scratch);
    FloatMatrix* hkaSparseLSQMatrix_op_times(FloatMatrix* solution, const FloatMatrix* values);
};

FloatMatrix* MatrixSolver::hkaSparseLSQMatrix_op_times(FloatMatrix* solution, const FloatMatrix* values)
{
    solution->hkaMatrix_ctor(values->hkaMatrix_Height(), values->hkaMatrix_Width(), 0.0f);

    FloatMatrix scratch;
    scratch.hkaMatrix_ctor(hkaSparseLSQMatrix_Height(), values->hkaMatrix_Width(), 0.0f);
    hkaSparseLSQMatrix_MultiplyAdd(solution, values, &scratch);
    scratch.hkaMatrix_dtor();
    return solution;
}
}   // namespace f4m_141fc7800

// @f4 0x141fc7890
// hkaMatrix<float>::operator-   hkamatrix.h:220
namespace f4m_141fc78a0 {
void hkaMatrix_ctor_2(void*, void*, void*);
void hkaMatrix_op_subtract(void*, void*);

void* hkaMatrix_op_minus(void* apArg1, void* apArg2, void* apArg3)
{
    hkaMatrix_ctor_2(apArg2, apArg1, apArg3);
    hkaMatrix_op_subtract(apArg2, apArg3);
    return apArg2;
}
}   // namespace f4m_141fc78a0

// @f4 0x141fc78d0
// hkaMatrix<float>::operator()   hkamatrix.h:306
namespace f4m_141fc78e0 {
struct Object_141fc78e0
{
    uint32_t* hkaMatrix_op_call(int32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object_141fc78e0::hkaMatrix_op_call(int32_t index) const
{
    return &items[index];
}
}   // namespace f4m_141fc78e0

// @f4 0x141fc78e0
// hkaMatrix<float>::operator()   hkamatrix.h:289
namespace f4m_141fc78f0 {
struct Matrix_141fc78f0 {
    float* data;
    char unused8[0xC];
    int stride;
};

// Returns the address of element (row, column) of the matrix's float storage.
float* hkaMatrix_op_call_2(const Matrix_141fc78f0* matrix, int row, int column)
{
    return matrix->data + (matrix->stride * row + column);
}
}   // namespace f4m_141fc78f0

// @f4 0x141fc7900
// hkaMatrix<float>::operator()   hkamatrix.h:298
namespace f4m_141fc7910 {
// Returns float `index` of the array the object points to.
float hkaMatrix_op_call_3(float* const* array, int index)
{
    return (*array)[index];
}
}   // namespace f4m_141fc7910

// @f4 0x141fc7910
// hkaMatrix<float>::operator()   hkamatrix.h:280
namespace f4m_141fc7920 {
struct Matrix_141fc7920 {
    float* data;
    char unused8[0xC];
    int stride;
};

// Returns element (row, column) of the matrix's float storage (64-bit index arithmetic).
float hkaMatrix_op_call_4(const Matrix_141fc7920* matrix, int row, int column)
{
    return matrix->data[static_cast<int64_t>(matrix->stride) * row + column];
}
}   // namespace f4m_141fc7920

// @f4 0x141fc7930
// hkaMatrix<float>::operator-=   hkamatrix.h:138
namespace f4m_141fc7940 {
struct FloatMatrix {
    FloatMatrix& hkaMatrix_op_subtract(FloatMatrix other);

    float* data;
    uint64_t unk08;
    int32_t rows;
    int32_t columns;
};

// Subtracts the other matrix element by element.
FloatMatrix& FloatMatrix::hkaMatrix_op_subtract(FloatMatrix other) {
    for (int32_t i = 0; i < rows * columns; ++i) {
        data[i] -= other.data[i];
    }
    return *this;
}
}   // namespace f4m_141fc7940

// @f4 0x141fc7980
// hkaNURBS::Point::`default constructor closure'
namespace f4m_141fc7990 {
void hkaNURBS_Point_ctor(void* object, float first, float second, float third, float fourth);

// Calls hkaNURBS_Point_ctor with all four values 0.
void hkaNURBS_Point_default_constructor_closure(void* object)
{
    hkaNURBS_Point_ctor(object, 0.0f, 0.0f, 0.0f, 0.0f);
}
}   // namespace f4m_141fc7990

// @f4 0x141fc79a0
// hkaCGSolver<float>::CopyNegative   hkacgsolver.h:208
namespace f4m_141fc79b0 {
float* hkaMatrix_op_call(void*, int);
float hkaMatrix_op_call_3(void*, int);
int hkaMatrix_Size(void*);  // MultiplyDwordFieldsAt14And10 (src: f4decomp symbol map)

void hkaCGSolver_CopyNegative(void* object, void* entry)
{
    int value;
    float* node;
    int count;
    float amount;

    value = hkaMatrix_Size(object);
    count = 0;
    if (0 < value)
    {
        do
        {
            node = hkaMatrix_op_call(object, count);
            amount = hkaMatrix_op_call_3(entry, count);
            count = count + 1;
            *node = -amount;
        } while (count < value);
    }
}
}   // namespace f4m_141fc79b0

// @f4 0x141fc7a30
// hkaMatrix<float>::Height   hkamatrix.h:336
namespace f4m_141fc7a40 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int hkaMatrix_Height(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_141fc7a40

// @f4 0x141fc7a40
// hkaSparseLSQMatrix<float>::Height   hkasparselsqmatrix.h:65
namespace f4m_141fc7a50 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int hkaSparseLSQMatrix_Height(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141fc7a50

// @f4 0x141fc7a50
// hkaCGSolver<float>::InnerProduct   hkacgsolver.h:145
namespace f4m_141fc7a60 {
uint32_t MultiplyDwordFieldsAt14And10(const uint32_t* fields);

template <typename T>
class hkaMatrix
{
public:
    T operator()(int index) const;

    hkArray<T, hkContainerHeapAllocator> m_data;
    int m_m;
    int m_n;
};

template <typename T>
class hkaCGSolver
{
    static T InnerProduct(const hkaMatrix<T>& a, const hkaMatrix<T>& b);
};

// src: PC_PDB_2019 0x141fc7a60
// Sums the element-wise products of two matrices of the same shape.
template <>
float hkaCGSolver<float>::InnerProduct(const hkaMatrix<float>& a, const hkaMatrix<float>& b)
{
    int count = (int)MultiplyDwordFieldsAt14And10((const uint32_t*)&a);
    float sum = 0.0f;
    for (int index = 0; index < count; ++index)
    {
        sum += a(index) * b(index);
    }
    return sum;
}
}   // namespace f4m_141fc7a60

// @f4 0x141fc7ad0
// hkaSparseLSQMatrix<float>::Multiply   hkasparselsqmatrix.h:126
namespace f4m_141fc7ae0 {
struct SparseMatrix;
struct FloatMatrix;

void hkaMatrix_SetAll(FloatMatrix* matrix, const float& value);
void hkaSparseLSQMatrix_MultiplyAdd(const SparseMatrix* coefficients, FloatMatrix* result,
                  const FloatMatrix* input, FloatMatrix* intermediate);

void hkaSparseLSQMatrix_Multiply(const SparseMatrix* coefficients, FloatMatrix* result,
                  const FloatMatrix* input, FloatMatrix* intermediate)
{
    {
        const float zero = 0.0f;
        hkaMatrix_SetAll(result, zero);
    }
    return hkaSparseLSQMatrix_MultiplyAdd(coefficients, result, input, intermediate);
}
}   // namespace f4m_141fc7ae0

// @f4 0x141fc7b30
// hkaSparseLSQMatrix<float>::MultiplyAdd   hkasparselsqmatrix.h:138
namespace f4m_141fc7b40 {
struct hkaMatrix
{
};

struct SparseMatrix
{
    float* val;
    int m_valSize;
    uint8_t padc[0x4];
    int* row;
    int m_rowSize;
    uint8_t pad1c[0x4];
    int* col;

    void hkaSparseLSQMatrix_MultiplyAdd(hkaMatrix& b, const hkaMatrix& x, hkaMatrix& scratch) const;
};

float* hkaMatrix_op_call_2(hkaMatrix*, int, int);
float hkaMatrix_op_call_4(const hkaMatrix*, int, int);
void hkaMatrix_SetAll(hkaMatrix*, const float&);
int hkaMatrix_Width(const hkaMatrix*);

void SparseMatrix::hkaSparseLSQMatrix_MultiplyAdd(hkaMatrix& b, const hkaMatrix& x, hkaMatrix& scratch) const
{
    hkaMatrix_SetAll(&scratch, 0.0f);
    int i = 0;
    int w = hkaMatrix_Width(&b);
    if (w > 0) {
        int n = m_valSize;
        do {
            int j = 0;
            if (n > 0) {
                do {
                    float* pb = hkaMatrix_op_call_2(&scratch, row[j], i);
                    float xv = hkaMatrix_op_call_4(&x, col[j], i);
                    *pb += xv * val[j];
                    j++;
                    n = m_valSize;
                } while (j < n);
            }
            i++;
            w = hkaMatrix_Width(&b);
        } while (i < w);
    }
    i = 0;
    w = hkaMatrix_Width(&b);
    if (w > 0) {
        int n = m_valSize;
        do {
            int j = 0;
            if (n > 0) {
                do {
                    float* pb = hkaMatrix_op_call_2(&b, col[j], i);
                    float* px = hkaMatrix_op_call_2(&scratch, row[j], i);
                    *pb += val[j] * *px;
                    j++;
                    n = m_valSize;
                } while (j < n);
            }
            i++;
            w = hkaMatrix_Width(&b);
        } while (i < w);
    }
}
}   // namespace f4m_141fc7b40

// @f4 0x141fc7c80
// hkaCGSolver<float>::Negate   hkacgsolver.h:225
namespace f4m_141fc7c90 {
unsigned int MultiplyDwordFieldsAt14And10(const unsigned int* fields);

float* hkaMatrix_op_call(void* self, uint32_t index);

void hkaCGSolver_Negate(void* self)
{
    int count = (int)MultiplyDwordFieldsAt14And10((const unsigned int*)self);
    for (int i = 0; i < count; ++i)
    {
        float* src = hkaMatrix_op_call(self, i);
        float* dst = hkaMatrix_op_call(self, i);
        *dst = -*src;
    }
}
}   // namespace f4m_141fc7c90

// @f4 0x141fc7d00
// hkaCGSolver<float>::ScaleAdd   hkacgsolver.h:168
namespace f4m_141fc7d10 {
struct FloatMatrix
{
    float* data;
    uint64_t unk08;
    int32_t rows;
    int32_t columns;

    int32_t hkaMatrix_Size() const;
    float& hkaMatrix_op_call(int32_t index);
    float hkaMatrix_op_call_3(int32_t index) const;

    void hkaCGSolver_ScaleAdd(const float& scale, const FloatMatrix& other);
};

// Adds other * scale to every element.
void FloatMatrix::hkaCGSolver_ScaleAdd(const float& scale, const FloatMatrix& other)
{
    int32_t count = hkaMatrix_Size();
    for (int32_t i = 0; i < count; ++i)
    {
        float& element = hkaMatrix_op_call(i);
        element += other.hkaMatrix_op_call_3(i) * scale;
    }
}
}   // namespace f4m_141fc7d10

// @f4 0x141fc7d80
// hkaCGSolver<float>::ScaleAdd   hkacgsolver.h:188
namespace f4m_141fc7d90 {
__int64 hkaMatrix_op_call(__int64, int);
float hkaMatrix_op_call_3(__int64, int);
int hkaMatrix_Size(__int64);
static __forceinline void Help_1(float& v1063, float& v1062, __int64& v1012, float& v1071, __int64& v1061, unsigned int& v1060, unsigned int& v1027, float& v1077)
{
    v1063 = (float)(v1062 * (float)*(float*)((char*)(v1012)));
    v1071 = (float)hkaMatrix_op_call_3((__int64)(v1061), (int)((int)(v1060)));
    v1027 = (unsigned int)(v1027 + (unsigned int)1);
    v1077 = (float)(v1063 + v1071);
}

void hkaCGSolver_ScaleAdd_2(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1018;
    unsigned int v1027;
    unsigned int v1028;
    unsigned int v1029;
    __int64 v1030;
    __int64 v1035;
    unsigned int v1044;
    __int64 v1045;
    __int64 v1046;
    float v1054;
    unsigned int v1060;
    __int64 v1061;
    float v1062;
    float v1063;
    float v1071;
    float v1077;
    v1009 = (__int64)((__int64)(a0));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)((__int64)(a3));
    v1012 = (__int64)((__int64)(a2));
    v1018 = (int)hkaMatrix_Size((__int64)(v1010));
    v1013 = (__int64)((__int64)(a1));
    
    v1027 = (unsigned int)((unsigned int)0);
    v1028 = (unsigned int)(v1018);
    if ((int)(v1018) > (int)0) {
        do {
            v1029 = (unsigned int)(v1027);
            v1030 = (__int64)(v1009);
            v1035 = (__int64)hkaMatrix_op_call((__int64)(v1030), (int)((int)(v1029)));
            v1044 = (unsigned int)(v1027);
            v1045 = (__int64)(v1011);
            v1046 = (__int64)(v1035);
            v1054 = (float)hkaMatrix_op_call_3((__int64)(v1045), (int)((int)(v1044)));
            v1060 = (unsigned int)(v1027);
            v1061 = (__int64)(v1013);
            v1062 = (float)(v1054);
            Help_1(v1063, v1062, v1012, v1071, v1061, v1060, v1027, v1077);
            *(float*)((char*)(v1046)) = (float)(v1077);
        } while ((int)(v1027) < (int)(v1028));
    }
    return;
}
}   // namespace f4m_141fc7d90

// @f4 0x141fc7f00
// hkaMatrix<float>::SetAll   hkamatrix.h:268
namespace f4m_141fc7f10 {
// Fixed-size float matrix in the NURBS solver; every element is set to one value.
// src: PDB 1.10.155
template <typename T>
class hkaMatrix
{
public:
    T* m_data;  // 0x00 elements
    int m_size; // 0x08
    int m_capacity; // 0x0c
    int m_n;    // 0x10
    int m_m;    // 0x14

    void SetAll(const T* v); // src: PDB 1.10.155
};

// hkaMatrix<float>::SetAll  // src: PDB 1.10.155
template <>
void hkaMatrix<float>::SetAll(const float* v)
{
    int count = this->m_m * this->m_n;
    for (__int64 i = 0; i < count; i++)
        this->m_data[i] = *v;
}

template class hkaMatrix<float>;
}   // namespace f4m_141fc7f10

// @f4 0x141fc7f90
// hkaMatrix<float>::Size   hkamatrix.h:330
namespace f4m_141fc7fa0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t MultiplyDwordFieldsAt14And10(const uint32_t* fields) {
    return fields[5] * fields[4];
}
}   // namespace f4m_141fc7fa0

// @f4 0x141fc7fa0
// hkaCGSolver<float>::Solve   hkacgsolver.h:48
namespace f4m_141fc7fb0 {
// src: PC_PDB_2019 0x141fc7fb0
// src: fnv_decomp (src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderprogramcreatorhlsl.cpp, SolveMatrixColumns; names and structure only)
// ref: Ghidra decompile of the Havok 2014 prebuilt hkaNURBS (release)


template <typename T>
class hkaMatrix
{
public:
    hkaMatrix(int m, int n) throw();
    ~hkaMatrix() throw();
    T& operator()(int i, int j) throw();
    T operator()(int i, int j) const throw();
    T& operator()(int i) throw();
    int hkaMatrix_Height() const throw();
    int Width() const throw();

    char m_data[16];
    int m_m;
    int m_n;
};

template <typename T>
class hkaSparseLSQMatrix
{
public:
    char val[16];
    char row[16];
    char col[16];
    int m_m;
    int m_n;
};

template <typename T>
class hkaCGSolver
{
public:
    static hkBool Solve(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& X, const hkaMatrix<T>& B, int maxiter, T tol) throw();

private:
    static hkBool SolveOneColumn(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& x, const hkaMatrix<T>& b, int maxiter, T tol) throw();
};

template <>
hkBool hkaCGSolver<float>::Solve(const hkaSparseLSQMatrix<float>& A, hkaMatrix<float>& X, const hkaMatrix<float>& B, int maxiter, float tol)
{
    hkaMatrix<float> x(X.hkaMatrix_Height(), 1);
    hkaMatrix<float> b(B.hkaMatrix_Height(), 1);
    for (int col = 0; col < X.Width(); col++)
    {
        int row;
        for (row = 0; row < X.hkaMatrix_Height(); row++)
        {
            x(row) = X(row, col);
            float fValue = B(row, col);
            b(row) = fValue;
        }
        if (!SolveOneColumn(A, x, b, maxiter, tol))
            return hkBool(false);
        for (row = 0; row < X.hkaMatrix_Height(); row++)
            X(row, col) = x(row);
    }
    return hkBool(true);
}
}   // namespace f4m_141fc7fb0

// @f4 0x141fc8390
// hkaMatrix<float>::Width   hkamatrix.h:342
namespace f4m_141fc83a0 {
struct Object_141fc83a0
{
    uint8_t unk00[0x14];
    uint32_t value; // 0x14
};

// Returns the 32-bit field at offset 0x14.
uint32_t hkaMatrix_Width(const Object_141fc83a0* object)
{
    return object->value;
}
}   // namespace f4m_141fc83a0

// @f4 0x141fc83a0
// hkArrayBase<hkaNURBS::Point>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141fc83b0 {
struct BlockAllocator
{
    virtual void* Allocate(uint32_t bytes);
    virtual void* AllocateBuffer(uint32_t& bytes);
    virtual void Free(void* block, uint32_t bytes);
    virtual void* Resize(void* block, uint32_t oldBytes, uint32_t newBytes);
    virtual void FreeBuffer(void* block, uint32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    uint32_t length;
    int32_t capacityAndFlags;

    void hkArrayBase_clearAndDeallocate(BlockAllocator* allocator);
};

void ArrayStorage::hkArrayBase_clearAndDeallocate(BlockAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    length = 0;
    if (capacity >= 0)
        allocator->FreeBuffer(entries, (static_cast<uint32_t>(capacity) & 0x3fffffffu) * 16);
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141fc83b0

// @f4 0x141fc8400
// hkArrayBase<hkaNURBS::Point>::_reserve   hkarray.inl:76
namespace f4m_141fc8410 {
class hkMemoryAllocator;

// Havok's result code; its constructor makes functions return it through a hidden pointer.
struct hkResult {
    enum Value { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Value value) : m_enum(value) {}
    Value m_enum;
};

extern hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

// An hkArray of 16-byte elements.
struct hkArray16141fc8410 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult reserve(hkMemoryAllocator& alloc, int n);
};

// src: reasoned name (Havok hkArrayBase::reserve for a 16-byte element: grow to max(n, 2 * capacity))
hkResult hkArray16141fc8410::reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = 2 * capacity;
        return hkArrayUtil_reserve(alloc, this, n < doubled ? doubled : n, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace f4m_141fc8410

// @f4 0x141fc8470
// hkArrayBase<hkaNURBS::Point>::_setSize   hkarray.inl:310
namespace f4m_141fc8480 {
// src: Havok (hkArrayBase<T>::_setSize for a 16-byte element with a constructor): reserves max(n, twice the
// capacity) through hkArrayUtil::_reserve when needed, constructs the new elements (each set to (0, 0, 0, 0) by
// hkaNURBS_Point_ctor) and sets the size to n.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141fc8480
{
    Element141fc8480() { hkaNURBS_Point_ctor(0.0f, 0.0f, 0.0f, 0.0f); }
    void hkaNURBS_Point_ctor(float x, float y, float z, float w) throw();

    float values[4];
};

// src: Havok (hkArrayUtil::construct)
template <class T>
inline void Construct141fc8480(T* p, int n)
{
    for (int i = 0; i < n; ++i)
        ::new ((void*)(p + i)) T();
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141fc8480
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141fc8480<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct141fc8480(m_data + m_size, n - m_size);
    m_size = n;
}

template class hkArrayBase141fc8480<Element141fc8480>;
}   // namespace f4m_141fc8480

// @f4 0x141fc8530
// hkArray<hkaNURBS::Point,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141fc8540 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141fc8540 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141fc8540 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141fc8540 {
    Item141fc8540* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate();
};

// hkArray::clearAndDeallocate.
void HavokArray141fc8540::hkArray_clearAndDeallocate()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141fc8540*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141fc8540)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141fc8540

// @f4 0x141fc86c0
// hkArray<float,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141fc86d0 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141fc86d0

// @f4 0x141fc86f0
// hkArray<hkaNURBS::Point,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141fc8700 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_swap_2(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141fc8700
