#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141fc12f0
// hkaNURBS::Point::Min   hkanurbs.cpp:1943
namespace f4m_141fc1300 {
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

        static Point Min(const Point& P, const Point& Q);

        float point[4];
    };
};

// Component-wise minimum of two points.
// src: PC_PDB_2019 0x141fc1300
hkaNURBS::Point hkaNURBS::Point::Min(const Point& P, const Point& Q)
{
    Point R;
    R.hkaNURBS_Point_ctor(0, 0, 0, 0);
    R.hkaNURBS_Point_op_at_2(0) = (P.hkaNURBS_Point_op_at(0) < Q.hkaNURBS_Point_op_at(0)) ? P.hkaNURBS_Point_op_at(0) : Q.hkaNURBS_Point_op_at(0);
    R.hkaNURBS_Point_op_at_2(1) = (P.hkaNURBS_Point_op_at(1) < Q.hkaNURBS_Point_op_at(1)) ? P.hkaNURBS_Point_op_at(1) : Q.hkaNURBS_Point_op_at(1);
    R.hkaNURBS_Point_op_at_2(2) = (P.hkaNURBS_Point_op_at(2) < Q.hkaNURBS_Point_op_at(2)) ? P.hkaNURBS_Point_op_at(2) : Q.hkaNURBS_Point_op_at(2);
    R.hkaNURBS_Point_op_at_2(3) = (P.hkaNURBS_Point_op_at(3) < Q.hkaNURBS_Point_op_at(3)) ? P.hkaNURBS_Point_op_at(3) : Q.hkaNURBS_Point_op_at(3);
    return R;
}
}   // namespace f4m_141fc1300

// @f4 0x141fc1f40
// hkaNURBS::FindSpan   hkanurbs.cpp:96
namespace f4m_141fc1f50 {
typedef float hkReal;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaNURBS
{
public:
    static int FindSpan(int n, int p, hkReal u, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Multiplicity(int i, int m, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Find(hkReal val, const hkArray<hkReal, hkContainerHeapAllocator>& arr, int m);
};

// Knot span index of u (binary search over U[p..n+1]).
// src: PC_PDB_2019 0x141fc1f50
int hkaNURBS::FindSpan(int n, int p, hkReal u, const hkArray<hkReal, hkContainerHeapAllocator>& U)
{
    if (u == U[n + 1])
        return n;

    int low = p;
    int high = n + 1;
    int mid = (low + high) / 2;
    while (u < U[mid] || u >= U[mid + 1])
    {
        if (u < U[mid])
            high = mid;
        else
            low = mid;
        mid = (low + high) / 2;
    }
    return mid;
}
}   // namespace f4m_141fc1f50

// @f4 0x141fc32d0
// hkaNURBS::OneBasisFun   hkanurbs.cpp:233
namespace f4m_141fc32e0 {
class hkaNURBS {
  static float OneBasisFun(int p, int m, const hkArray<float> &U, int i, float u);
};

// src: PC_PDB_2019 0x141fc32e0
float hkaNURBS::OneBasisFun(int p, int m, const hkArray<float> &U, int i, float u) {
  if ((i == 0 && u == U[0]) || (i == m - p - 1 && u == U[m]))
    return 1.0f;
  const hkArray<float> &knots = U;
  if (u < knots[i] || u >= knots[i + p + 1])
    return 0.0f;
  float N[4];
  for (int j = 0; j <= p; ++j) {
    if (u >= knots[i + j] && u < knots[i + j + 1])
      N[j] = 1.0f;
    else
      N[j] = 0.0f;
  }
  for (int k = 1; k <= p; ++k) {
    float saved = N[0] == 0.0f ? 0.0f : (u - knots[i]) * N[0] / (knots[i + k] - knots[i]);
    for (int j = 0; j < p - k + 1; ++j) {
      float left = knots[i + j + 1], right = knots[i + j + k + 1];
      if (N[j + 1] == 0.0f) {
        N[j] = saved;
        saved = 0.0f;
      } else {
        float temp = N[j + 1] / (right - left);
        N[j] = saved + (right - u) * temp;
        saved = (u - left) * temp;
      }
    }
  }
  return N[0];
}
}   // namespace f4m_141fc32e0

// @f4 0x141fc36d0
// hkaNURBS::DersBasisFuns   hkanurbs.cpp:152
namespace f4m_141fc36e0 {
// src: PC_PDB_2019 (class hkaNURBS, 1 byte, static members)
class hkaNURBS
{
    static void DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
        float (* const ders)[4]);
};

// Basis functions and their derivatives (The NURBS Book, algorithm A2.3).
// src: PC_PDB_2019 0x141fc36e0
void hkaNURBS::DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
    float (* const ders)[4])
{
    float right[4];
    float left[4];
    float ndu[4][4];
    float a[2][4];
    ndu[0][0] = 1.0f;
    for (int j = 1; j <= p; j++)
    {
        left[j] = u - U[i + 1 - j];
        right[j] = U[i + j] - u;
        float saved = 0.0f;
        for (int r = 0; r < j; r++)
        {
            // lower triangle
            ndu[j][r] = right[r + 1] + left[j - r];
            float temp = ndu[r][j - 1] / ndu[j][r];
            // upper triangle
            ndu[r][j] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        ndu[j][j] = saved;
    }
    for (int j = 0; j <= p; j++)
        ders[0][j] = ndu[j][p];

    // derivatives
    for (int r = 0; r <= p; r++)
    {
        int s1 = 0;
        int s2 = 1;
        a[0][0] = 1.0f;
        for (int k = 1; k <= n; k++)
        {
            float d = 0.0f;
            int rk = r - k;
            int pk = p - k;
            if (r >= k)
            {
                a[s2][0] = a[s1][0] / ndu[pk + 1][rk];
                d = a[s2][0] * ndu[rk][pk];
            }
            int j1;
            if (rk >= -1)
                j1 = 1;
            else
                j1 = -rk;
            int j2;
            if (r - 1 <= pk)
                j2 = k - 1;
            else
                j2 = p - r;
            for (int j = j1; j <= j2; j++)
            {
                a[s2][j] = (a[s1][j] - a[s1][j - 1]) / ndu[pk + 1][rk + j];
                d += a[s2][j] * ndu[rk + j][pk];
            }
            if (r <= pk)
            {
                a[s2][k] = -a[s1][k - 1] / ndu[pk + 1][r];
                d += a[s2][k] * ndu[r][pk];
            }
            ders[k][r] = d;
            int j = s1;
            s1 = s2;
            s2 = j;
        }
    }

    // multiply through by the correct factors
    int r = p;
    for (int k = 1; k <= n; k++)
    {
        for (int j = 0; j <= p; j++)
            ders[k][j] *= r;
        r *= p - k;
    }
}
}   // namespace f4m_141fc36e0

// @f4 0x141fc6b80
// hkaNURBS::IsUnique   hkanurbs.cpp:1252
namespace f4m_141fc6b90 {
struct Knots_141fc6b90 {
    float* data;
};

bool* hkaNURBS_IsUnique(bool* out, int index, const Knots_141fc6b90* knots, int count)
{
    if (index != count && knots->data[index] == knots->data[index + 1]) {
        *out = false;
        return out;
    }
    *out = true;
    return out;
}
}   // namespace f4m_141fc6b90

// @f4 0x141fc7e20
// hkaSparseLSQMatrix<float>::Set   hkasparselsqmatrix.h:97
namespace f4m_141fc7e30 {
void hkArrayUtil_reserveMore(void* allocator, void* array, int32_t elementSize);
extern uint8_t hkContainerHeapAllocator_s_alloc[];

// A Havok-style array: data, size, and capacity with two flag bits on top.  src: modding community (hkArray)
template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    int32_t GetCapacity() const { return capacityAndFlags & 0x3fffffff; }
    void PushBack(const T& value) {
        if (size == GetCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        data[size++] = value;
    }
};

struct WeightedPairs {
    HkArray<float> weights;
    HkArray<int32_t> first;
    HkArray<int32_t> second;
};

// Appends the pair with its weight; zero weights are skipped.
void hkaSparseLSQMatrix_Set(WeightedPairs* pairs, int32_t first, int32_t second, float weight) {
    if (weight != 0.0f) {
        pairs->first.PushBack(first);
        pairs->second.PushBack(second);
        pairs->weights.PushBack(weight);
    }
}
}   // namespace f4m_141fc7e30
