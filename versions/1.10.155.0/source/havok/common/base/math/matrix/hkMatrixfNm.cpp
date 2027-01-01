#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x1418c8ee0
// hkMatrixfNm::setIdentity   hkmatrixfnm.cpp:171
namespace f4m_1418c8ef0 {
// (1, 1, 1, 1).
extern const __m128 DAT_143828480;

typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    // Clears component i (0..3).
    void zeroComponent(const int i)
    {
        switch (i)
        {
        case 1:
            m_quad = _mm_shuffle_ps(_mm_unpacklo_ps(m_quad, _mm_setzero_ps()), m_quad, _MM_SHUFFLE(3, 2, 1, 0));
            break;
        case 2:
            m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, _mm_setzero_ps()), _MM_SHUFFLE(2, 3, 1, 0));
            break;
        case 3:
            m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_quad), 4), 4));
            break;
        default:
            m_quad = _mm_move_ss(m_quad, _mm_setzero_ps());
            break;
        }
    }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void setIdentity();

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Sets the matrix to identity (ones on the diagonal, zero elsewhere, padding included).
// src: PC_PDB_2019 0x1418c8ef0
void hkMatrixfNm::setIdentity()
{
    hkVector4f one;
    one.m_quad = DAT_143828480;
    const int numVecRows = (m_numRows + 3) >> 2;
    const int numCols = m_numCols;
    hkVector4f* dst = m_elements.begin();
    for (int i = 0; i < numCols; i++)
    {
        const int diagonalVec = i >> 2;
        for (int j = 0; j < numVecRows; j++)
        {
            if (j == diagonalVec)
            {
                hkVector4f v = one;
                v.zeroComponent(i & 3);
                dst->setSub(one, v);
            }
            else
            {
                dst->setZero();
            }
            dst++;
        }
    }
}
}   // namespace f4m_1418c8ef0

// @f4 0x1418c8fc0
// hkMatrixfNm::isIdentity   hkmatrixfnm.cpp:201
namespace f4m_1418c8fd0 {
// (1, 1, 1, 1).
extern const __m128 DAT_143828480;

typedef float hkReal;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    // Clears component i (0..3).
    void zeroComponent(const int i)
    {
        switch (i)
        {
        case 1:
            m_quad = _mm_shuffle_ps(_mm_unpacklo_ps(m_quad, _mm_setzero_ps()), m_quad, _MM_SHUFFLE(3, 2, 1, 0));
            break;
        case 2:
            m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, _mm_setzero_ps()), _MM_SHUFFLE(2, 3, 1, 0));
            break;
        case 3:
            m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_quad), 4), 4));
            break;
        default:
            m_quad = _mm_move_ss(m_quad, _mm_setzero_ps());
            break;
        }
    }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    hkBool isIdentity(hkReal threshold) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// True when the matrix is square and every element is within threshold of the identity's.
// src: PC_PDB_2019 0x1418c8fd0
hkBool hkMatrixfNm::isIdentity(hkReal threshold) const
{
    const int numCols = m_numCols;
    if (numCols <= 0 || numCols != m_numRows)
    {
        return false;
    }
    __m128 eps = _mm_load_ss(&threshold);
    eps = _mm_shuffle_ps(eps, eps, 0);
    hkVector4f one;
    one.m_quad = DAT_143828480;
    hkVector4f zero;
    zero.setZero();
    const hkVector4f* elem = m_elements.begin();
    const int numVecRows = (m_numRows + 3) >> 2;
    for (int i = 0; i < numCols; i++)
    {
        const int diagonalVec = i >> 2;
        for (int j = 0; j < numVecRows; j++)
        {
            hkVector4f expected;
            if (j == diagonalVec)
            {
                hkVector4f v = one;
                v.zeroComponent(i & 3);
                expected.setSub(one, v);
            }
            else
            {
                expected = zero;
            }
            __m128 diff = _mm_sub_ps(expected.m_quad, elem->m_quad);
            diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
            if (_mm_movemask_ps(_mm_cmple_ps(diff, eps)) != 0xf)
            {
                return false;
            }
            elem++;
        }
    }
    return true;
}
}   // namespace f4m_1418c8fd0

// @f4 0x1418c9100
// hkMatrixfNm::setSize   hkmatrixfnm.cpp:52
namespace f4m_1418c9110 {
extern void hkMatrixfNm_setSize(void);

void hkMatrixfNm_setSize_2(int64_t argument1,int argument2,int argument3)
{
  if ((argument3 == *(int *)(argument1 + 0x14)) && (argument2 == *(int *)(argument1 + 0x10))) {
    return;
  }
  hkMatrixfNm_setSize();
  return;
}
}   // namespace f4m_1418c9110

// @f4 0x1418c9220
// hkMatrixfNm::isSymmetric   hkmatrixfnm.cpp:817
namespace f4m_1418c9230 {
typedef float hkReal;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkMath
{
    // Clears the sign bit.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkReal fabs(const hkReal r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void add(const hkVector4f& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    hkBool isSymmetric(hkReal threshold) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// True when the matrix is square and each element differs from its transposed partner by at most threshold.
// src: PC_PDB_2019 0x1418c9230
hkBool hkMatrixfNm::isSymmetric(hkReal threshold) const
{
    if (m_numCols != m_numRows)
    {
        return false;
    }
    const int stride = (m_numRows + 3) & ~3;
    const hkReal* base = reinterpret_cast<const hkReal*>(m_elements.begin());
    const hkReal* column = base + 1;
    const hkReal* row = base + stride;
    for (int i = 1; i < m_numCols; i++)
    {
        const hkReal* a = column;
        const hkReal* b = row;
        for (int j = i; j < m_numCols; j++)
        {
            if (hkMath::fabs(*a - *b) > threshold)
            {
                return false;
            }
            a++;
            b += stride;
        }
        column += stride + 1;
        row += stride + 1;
    }
    return true;
}
}   // namespace f4m_1418c9230

// @f4 0x1418c9300
// hkMatrixfNm::set   hkmatrixfnm.cpp:132
namespace f4m_1418c9310 {
// src: PC_PDB_2019 0x1418c9310
extern "C" void hkArrayUtil_reserve(void* result, void* alloc, void* array, int want, int itemSize);
extern "C" void hkMatrixfNm_setValues(int rows, int cols, const float* v, void* vectors);
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
class hkMatrixfNm {
public:
    void* vectors;
    int vecCount;
    int capFlags;
    int numRows;
    int numCols;
    void set(int numRows, int numCols, const float* v);
};
void hkMatrixfNm::set(int rows, int cols, const float* v) {
    if (cols != numCols || rows != numRows) {
        int cap = capFlags & 0x3fffffff;
        int need = ((rows + 3) >> 2) * cols;
        if (cap < need) {
            int doubled = cap + cap;
            int want = need < doubled ? doubled : need;
            int result;
            hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, want, 0x10);
        }
        vecCount = need;
        numRows = rows;
        numCols = cols;
    }
    hkMatrixfNm_setValues(rows, cols, v, vectors);
}
}   // namespace f4m_1418c9310

// @f4 0x1418c93a0
// hkMatrixfNm::setTranspose   hkmatrixfnm.cpp:248
namespace f4m_1418c93b0 {
class hkVector4f { public: float m_f[4]; };

struct hkArrayVec4
{
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm
{
public:
    void setSize(int numRows, int numCols);
    void setTranspose(const hkMatrixfNm& rhs);

    hkArrayVec4 m_elements;
    int m_numRows;
    int m_numCols;
};

// src: PC_PDB_2019 0x1418c93b0
void hkMatrixfNm::setTranspose(const hkMatrixfNm& rhs)
{
    setSize(rhs.m_numCols, rhs.m_numRows);
    float* dst = (float*)m_elements.m_data;
    int dstStride = (m_numRows + 3) & ~3;
    int srcStride = (rhs.m_numRows + 3) & ~3;
    for (int c = 0; c < m_numCols; c++)
    {
        const float* src = (const float*)rhs.m_elements.m_data + c;
        for (int r = 0; r < m_numRows; r++)
        {
            dst[r] = *src;
            src += srcStride;
        }
        dst += dstStride;
    }
}
}   // namespace f4m_1418c93b0

// @f4 0x1418c9470
// hkMatrixfNm::add   hkmatrixfnm.cpp:274
namespace f4m_1418c9480 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void add(const hkVector4f& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void add(const hkMatrixfNm& a);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Adds a (of the same size) to this matrix.
// src: PC_PDB_2019 0x1418c9480
void hkMatrixfNm::add(const hkMatrixfNm& a)
{
    hkVector4f* dst = m_elements.begin();
    hkVector4f* end = m_elements.begin() + m_elements.getSize();
    const hkVector4f* src = a.m_elements.begin();
    for (; dst != end; dst++, src++)
    {
        dst->add(*src);
    }
}
}   // namespace f4m_1418c9480

// @f4 0x1418c94b0
// hkMatrixfNm::setAdd   hkmatrixfnm.cpp:31
namespace f4m_1418c94c0 {
void hkMatrixfNm_add(void*, void*);
void hkMatrixfNm_op_assign(void*, void*, void*);

void hkMatrixfNm_setAdd(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 != apArg2)
    {
        hkMatrixfNm_op_assign(apArg1, apArg2, apArg3);
    }
    hkMatrixfNm_add(apArg1, apArg3);
}
}   // namespace f4m_1418c94c0

// @f4 0x1418c94f0
// hkMatrixfNm::sub   hkmatrixfnm.cpp:288
namespace f4m_1418c9500 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void sub(const hkVector4f& a) { m_quad = _mm_sub_ps(m_quad, a.m_quad); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void sub(const hkMatrixfNm& a);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Subtracts a (of the same size) from this matrix.
// src: PC_PDB_2019 0x1418c9500
void hkMatrixfNm::sub(const hkMatrixfNm& a)
{
    hkVector4f* dst = m_elements.begin();
    hkVector4f* end = m_elements.begin() + m_elements.getSize();
    const hkVector4f* src = a.m_elements.begin();
    for (; dst != end; dst++, src++)
    {
        dst->sub(*src);
    }
}
}   // namespace f4m_1418c9500

// @f4 0x1418c9530
// hkMatrixfNm::setSub   hkmatrixfnm.cpp:42
namespace f4m_1418c9540 {
void hkMatrixfNm_sub(void*, void*);
void hkMatrixfNm_op_assign(void*, void*, void*);

void hkMatrixfNm_setSub(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 != apArg2)
    {
        hkMatrixfNm_op_assign(apArg1, apArg2, apArg3);
    }
    hkMatrixfNm_sub(apArg1, apArg3);
}
}   // namespace f4m_1418c9540

// @f4 0x1418c9630
// hkMatrixfNm::getColumn   hkmatrixfnm.cpp:392
namespace f4m_1418c9640 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void getColumn(int col, hkVectorNf& colOut) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Copies column col into colOut, resizing it to the number of rows.
// src: PC_PDB_2019 0x1418c9640
void hkMatrixfNm::getColumn(int col, hkVectorNf& colOut) const
{
    if (colOut.m_size != m_numRows)
    {
        colOut._setSize(m_numRows);
    }
    const int numVecs = (m_numRows + 3) >> 2;
    const hkVector4f* src = m_elements.begin() + numVecs * col;
    hkVector4f* dst = colOut.m_elements;
    for (int i = 0; i < numVecs; i++)
    {
        dst[i] = src[i];
    }
}
}   // namespace f4m_1418c9640

// @f4 0x1418c96c0
// hkMatrixfNm::getRow   hkmatrixfnm.cpp:375
namespace f4m_1418c96d0 {
typedef float hkReal;

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void getRow(int row, hkVectorNf& rowOut) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Copies row (one value per column) into rowOut, resizing it to the number of columns.
// src: PC_PDB_2019 0x1418c96d0
void hkMatrixfNm::getRow(int row, hkVectorNf& rowOut) const
{
    if (m_numCols != rowOut.m_size)
    {
        rowOut._setSizeAndZeroLast(m_numCols);
    }
    const hkReal* src = reinterpret_cast<const hkReal*>(m_elements.begin()) + row;
    hkReal* dst = reinterpret_cast<hkReal*>(rowOut.m_elements);
    const int stride = (m_numRows + 3) & ~3;
    for (int i = 0; i < m_numCols; i++)
    {
        *dst++ = *src;
        src += stride;
    }
}
}   // namespace f4m_1418c96d0

// @f4 0x1418c9770
// hkMatrixfNm::setOuterProduct   hkmatrixfnm.cpp:111
namespace f4m_1418c9780 {
// Lane masks (four 32-bit words each), indexed by their lane bit pattern.
extern const unsigned int hkVector4fComparison_maskToComparison_f[64];

typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setMul(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_mul_ps(a.m_quad, b.m_quad); }

    // Sets all lanes to lane i of v (i known only at run time).
    void setBroadcast(const hkVector4f& v, int i)
    {
        const __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(&hkVector4fComparison_maskToComparison_f[(1 << i) * 4]));
        __m128 t = _mm_and_ps(mask, v.m_quad);
        t = _mm_or_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)), t);
        m_quad = _mm_or_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)), t);
    }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void setSize(int numRows, int numCols);

    void setOuterProduct(const hkVectorNf& a, const hkVectorNf& b);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Sets this to the outer product a * b^T (a.size rows, b.size columns).
// src: PC_PDB_2019 0x1418c9780
void hkMatrixfNm::setOuterProduct(const hkVectorNf& a, const hkVectorNf& b)
{
    setSize(a.m_size, b.m_size);
    const int numVecs = (a.m_size + 3) >> 2;
    hkVector4f* dst = m_elements.begin();
    for (int j = 0; j < b.m_size; j++)
    {
        hkVector4f bj;
        bj.setBroadcast(b.m_elements[j >> 2], j & 3);
        const hkVector4f* src = a.m_elements;
        const hkVector4f* end = dst + numVecs;
        for (; dst < end; dst++, src++)
        {
            dst->setMul(bj, *src);
        }
    }
}
}   // namespace f4m_1418c9780

// @f4 0x1418c9850
// hkMatrixfNm::multiply   hkmatrixfnm.cpp:422
namespace f4m_1418c9860 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    // this += a * b
    void addMul(const __m128 a, const hkVector4f& b) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a, b.m_quad)); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void multiply(const hkVectorNf& v, hkVectorNf& out) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Broadcasts lane I of v.
template<int I>
static inline __m128 broadcast(const hkVector4f& v)
{
    return _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
}

// out = this * v (out is resized to the number of rows).
// src: PC_PDB_2019 0x1418c9860
void hkMatrixfNm::multiply(const hkVectorNf& v, hkVectorNf& out) const
{
    if (m_numRows != out.m_size)
    {
        out._setSizeAndZeroLast(m_numRows);
    }
    const int numCols = m_numCols;
    const int numRowVecs = (m_numRows + 3) >> 2;
    const int numColBlocks = numCols >> 2;
    const int remainder = numCols & 3;
    hkVector4f* dst = out.m_elements;
    for (int i = 0; i < numRowVecs; i++)
    {
        const hkVector4f* col = m_elements.begin() + i;
        const hkVector4f* src = v.m_elements;
        hkVector4f total;
        total.setZero();
        for (int j = 0; j < numColBlocks; j++)
        {
            const hkVector4f b = *src++;
            total.addMul(broadcast<0>(b), *col);
            col += numRowVecs;
            total.addMul(broadcast<1>(b), *col);
            col += numRowVecs;
            total.addMul(broadcast<2>(b), *col);
            col += numRowVecs;
            total.addMul(broadcast<3>(b), *col);
            col += numRowVecs;
        }
        switch (remainder)
        {
        case 3:
            total.addMul(broadcast<2>(*src), col[numRowVecs * 2]);
        case 2:
            total.addMul(broadcast<1>(*src), col[numRowVecs]);
        case 1:
            total.addMul(broadcast<0>(*src), col[0]);
        default:
            break;
        }
        *dst++ = total;
    }
}
}   // namespace f4m_1418c9860

// @f4 0x1418ca310
// hkMatrixfNm::setMul   hkmatrixfnm.cpp:508
namespace f4m_1418ca320 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    // this += a * b
    void addMul(const __m128 a, const hkVector4f& b) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a, b.m_quad)); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void setSize(int numRows, int numCols);

    void setMul(const hkMatrixfNm& a, const hkMatrixfNm& b);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Broadcasts lane I of v.
template<int I>
static inline __m128 broadcast(const hkVector4f& v)
{
    return _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
}

// Sets this to a * b (a.numRows x b.numCols).
// src: PC_PDB_2019 0x1418ca320
void hkMatrixfNm::setMul(const hkMatrixfNm& a, const hkMatrixfNm& b)
{
    setSize(a.m_numRows, b.m_numCols);
    const int innerSize = b.m_numRows;
    const int numRowVecs = (a.m_numRows + 3) >> 2;
    hkVector4f* dst = m_elements.begin();
    const hkVector4f* bColumn = b.m_elements.begin();
    const int numBlocks = innerSize >> 2;
    const int remainder = innerSize & 3;
    const int bColumnStride = (innerSize + 3) >> 2;
    for (int c = 0; c < b.m_numCols; c++)
    {
        for (int i = 0; i < numRowVecs; i++)
        {
            const hkVector4f* col = a.m_elements.begin() + i;
            const hkVector4f* src = bColumn;
            hkVector4f total;
            total.setZero();
            for (int j = 0; j < numBlocks; j++)
            {
                const hkVector4f bv = *src++;
                total.addMul(broadcast<0>(bv), *col);
                col += numRowVecs;
                total.addMul(broadcast<1>(bv), *col);
                col += numRowVecs;
                total.addMul(broadcast<2>(bv), *col);
                col += numRowVecs;
                total.addMul(broadcast<3>(bv), *col);
                col += numRowVecs;
            }
            if (remainder)
            {
                const hkVector4f bv = *src;
                switch (remainder)
                {
                case 3:
                    total.addMul(broadcast<2>(bv), col[numRowVecs * 2]);
                case 2:
                    total.addMul(broadcast<1>(bv), col[numRowVecs]);
                case 1:
                    total.addMul(broadcast<0>(bv), col[0]);
                default:
                    break;
                }
            }
            *dst++ = total;
        }
        bColumn += bColumnStride;
    }
}
}   // namespace f4m_1418ca320

// @f4 0x1418ca6e0
// hkMatrixfNm::hkMatrixfNm   hkmatrixfnm.cpp:23
namespace f4m_1418ca6f0 {
// The heap allocator singleton used by hkArray; its virtual table holds the
// allocate and deallocate entry points at the offsets the game calls through.
struct AllocatorVTable
{
    void* reserved[3];
    void* (*allocate)(void* allocator, int* bytesInOut);
    void (*deallocate)(void* allocator, void* block, int bytes);
};
struct Allocator
{
    AllocatorVTable* vtable;
};
extern Allocator hkContainerHeapAllocator_s_alloc;

// hkArray's 16-byte element, copied with one aligned vector move.
typedef __m128 hkVector4f;

// hkArray with the capacity/flag word used by the Havok container.
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray()
    {
        m_data = nullptr;
        m_size = 0;
        m_capacityAndFlags = 0x80000000;
    }

    __forceinline hkArray& operator=(const hkArray& rhs)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < rhs.m_size)
        {
            if (m_capacityAndFlags >= 0)
            {
                int oldBytes = (m_capacityAndFlags & 0x3fffffff) * 16;
                hkContainerHeapAllocator_s_alloc.vtable->deallocate(&hkContainerHeapAllocator_s_alloc, m_data, oldBytes);
            }
            int bytes = rhs.m_size * 16;
            void* block = hkContainerHeapAllocator_s_alloc.vtable->allocate(&hkContainerHeapAllocator_s_alloc, &bytes);
            m_data = static_cast<T*>(block);
            m_capacityAndFlags = bytes / 16;
        }
        int n = rhs.m_size;
        m_size = n;
        T* dst = m_data;
        T* src = rhs.m_data;
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
        return *this;
    }
};

class hkMatrixfNm
{
public:
    hkArray<hkVector4f> m_elements;
    int m_numRows;
    int m_numCols;

    hkMatrixfNm(const hkMatrixfNm& rhs);
};

// src: PC_PDB_2019 0x1418ca6f0
hkMatrixfNm::hkMatrixfNm(const hkMatrixfNm& rhs)
{
    m_numCols = rhs.m_numCols;
    m_numRows = rhs.m_numRows;
    m_elements = rhs.m_elements;
}
}   // namespace f4m_1418ca6f0

// @f4 0x1418ca7c0
// hkMatrixfNm::hkMatrixfNm   hkmatrixfnm.cpp:60
namespace f4m_1418ca7d0 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};
class hkVector4f { public: float m_f[4]; };
template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    __forceinline void reserve(int n) {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    __forceinline void setSize(int n) {
        reserve(n);
        m_size = n;
    }
    T* begin() { return m_data; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkMatrixfNm {
public:
    hkMatrixfNm(int numRows, int numCols, const float* values);
protected:
    static void _setValues(int numRows, int numCols, const float* values, hkVector4f* vecsOut);
public:
    hkArray<hkVector4f> m_elements;   // 00
    int m_numRows;                    // 10
    int m_numCols;                    // 14
};

// src: PC_PDB_2019 0x1418ca7d0
hkMatrixfNm::hkMatrixfNm(int numRows, int numCols, const float* values) {
    m_numCols = numCols;
    m_numRows = numRows;
    if (numRows > 0 && numCols > 0) {
        const int numEle = ((numRows + 3) >> 2) * numCols;
        m_elements.setSize(numEle);
        _setValues(numRows, numCols, values, m_elements.begin());
    }
}
}   // namespace f4m_1418ca7d0

// @f4 0x1418ca880
// hkMatrixfNm::_setSize   hkmatrixfnm.cpp:146
namespace f4m_1418ca890 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* begin() { return m_data; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n) { this->_setSize(Allocator::get(this), n); }
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
protected:
    void _setSize(int numRows, int numCols);

public:
    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Resizes the storage for numRows x numCols and zeroes the last (padded) vector of each column.
// src: PC_PDB_2019 0x1418ca890
void hkMatrixfNm::_setSize(int numRows, int numCols)
{
    const int numVecRows = (numRows + 3) >> 2;
    const int size = numVecRows * numCols;
    if (size > 0)
    {
        m_elements.setSize(size);
        // (the original tests the column count here, not the row count)
        if (numCols & 3)
        {
            hkVector4f* end = m_elements.begin() + size;
            for (hkVector4f* v = m_elements.begin() + numVecRows - 1; v < end; v += numVecRows)
            {
                v->setZero();
            }
        }
    }
    m_numCols = numCols;
    m_numRows = numRows;
}
}   // namespace f4m_1418ca890

// @f4 0x1418ca950
// hkMatrixfNm::_setValues   hkmatrixfnm.cpp:74
namespace f4m_1418ca960 {
typedef float hkReal;
typedef unsigned __int64 hkUlong;

// Lane-mask bits that keep the first n lanes, indexed by n (0..3).
extern const int hkMatrixfNm_s_zeroMask[4];
// The 16 lane masks (four 32-bit words each), indexed by their bit pattern.
extern const unsigned int hkVector4fComparison_maskToComparison_f[64];

// Byte copy (the symbol map names this address hkString::memSet).
void hkString_memCpy(void* dst, const void* src, int numBytes);

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrixfNm
{
protected:
    static void _setValues(int numRows, int numCols, const hkReal* v, hkVector4f* dst);
};

// Copies a column-major numRows x numCols block of reals into padded column vectors, zeroing the padding.
// src: PC_PDB_2019 0x1418ca960
void hkMatrixfNm::_setValues(int numRows, int numCols, const hkReal* v, hkVector4f* dst)
{
    const int numVecRows = (numRows + 3) >> 2;
    if ((numRows & 3) == 0)
    {
        hkString_memCpy(dst, v, numVecRows * numCols * static_cast<int>(sizeof(hkVector4f)));
        return;
    }

    const __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(&hkVector4fComparison_maskToComparison_f[hkMatrixfNm_s_zeroMask[numRows & 3] * 4]));
    for (int c = 0; c < numCols; c++)
    {
        hkVector4f* end = dst + numVecRows;
        if ((hkUlong(v) & 0xf) == 0)
        {
            const hkVector4f* src = reinterpret_cast<const hkVector4f*>(v);
            while (dst != end)
            {
                *dst++ = *src++;
            }
        }
        else
        {
            const hkReal* src = v;
            while (dst != end)
            {
                dst->m_quad = _mm_loadu_ps(src);
                dst++;
                src += 4;
            }
        }
        dst[-1].m_quad = _mm_and_ps(dst[-1].m_quad, mask);
        v += numRows;
    }
}
}   // namespace f4m_1418ca960

// @f4 0x1418cab30
// hkArray<float *,hkContainerHeapAllocator>::~hkArray<float *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418cab40 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cab40)

struct hkMemoryAllocator_1418cab40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418cab40 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418cab40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418cab40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418cab40<Elem_1418cab40>;
}   // namespace f4m_1418cab40

// @f4 0x1418caba0
// hkInplaceArray<unsigned char,4,hkContainerHeapAllocator>::~hkInplaceArray<unsigned char,4,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1418cabb0 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkInplaceArray_dtor(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418cabb0

// @f4 0x1418cac00
// hkInplaceArray<float *,32,hkContainerHeapAllocator>::~hkInplaceArray<float *,32,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1418cac10 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() { releaseMemory(); }
    void releaseMemory() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray();
    T m_storage[N];
};

// src: PC_PDB_2019 0x1418cac10
template <>
hkInplaceArray<float*, 32, hkContainerHeapAllocator>::~hkInplaceArray() {
}
}   // namespace f4m_1418cac10

// @f4 0x1418cac60
// hkMatrixfNm::operator=   hkmatrixfnm.h:42
namespace f4m_1418cac70 {
// src: PC_PDB_2019 0x1418cac70
void (hkMatrixfNm::*g_target)(hkMatrixfNm const&)=&hkMatrixfNm::operator=;
}   // namespace f4m_1418cac70

// @f4 0x1418cad50
// hkArrayBase<float *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418cad60 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418cad60

// @f4 0x1418cadb0
// hkArrayBase<float *>::_reserve   hkarray.inl:76
namespace f4m_1418cadc0 {
struct HashSlot_1418cadc0
{
    uint32_t value;
};

struct HashTable_1418cadc0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1418cadc0* slot, void* key, HashTable_1418cadc0* table, int capacity, int mode);

HashSlot_1418cadc0* hkArrayBase_reserve(HashTable_1418cadc0* table, HashSlot_1418cadc0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418cadc0

// @f4 0x1418cae00
// hkArrayBase<float *>::_setSize   hkarray.inl:310
namespace f4m_1418cae10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418cae10 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418cae10
template <>
void hkArrayBase<Elem_1418cae10>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418cae10)));
    }
    m_size = n;
}
}   // namespace f4m_1418cae10

// @f4 0x1418cae70
// hkArray<float *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418cae80 {
// src: PC_PDB_2019 0x1418cae80
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(T* p, int numElem) { bufFree(p, numElem * int(sizeof(T))); }
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


namespace hkArrayUtil {
template <typename T>
inline void destruct(T* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}
}

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate() { this->_clearAndDeallocate(Allocator::get()); }
};

template void hkArray<float*, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1418cae80

// @f4 0x1418caf90
// hkArray<float *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1418cafa0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1418cafa0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1418cafa0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418cafa0
template <>
void hkArray<Elem_1418cafa0, Alloc_1418cafa0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1418cafa0::get(), this, newCap, static_cast<int>(sizeof(Elem_1418cafa0)));
    }
    m_size = n;
}
}   // namespace f4m_1418cafa0
