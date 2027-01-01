#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <cstdint>

// @f4 0x1417973d0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1417973e0 {
// src: PC_PDB_2019 0x1417973e0

class hkVector4f_1417973e0 {
public:
    __m128 m_quad;
    hkVector4f_1417973e0() {}
    hkVector4f_1417973e0(const hkVector4f_1417973e0& o) : m_quad(o.m_quad) {}
    hkVector4f_1417973e0& operator=(const hkVector4f_1417973e0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_1417973e0 {
public:
    __m128 m_real;
    hkSimdFloat32_1417973e0() {}
    hkSimdFloat32_1417973e0(const hkSimdFloat32_1417973e0& o) : m_real(o.m_real) {}
    hkSimdFloat32_1417973e0& operator=(const hkSimdFloat32_1417973e0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_1417973e0 {
public:
    hkVector4f_1417973e0 m_col0;
    hkVector4f_1417973e0 m_col1;
    hkVector4f_1417973e0 m_col2;
};

class hkTransformf_1417973e0 {
public:
    hkMatrix3f_1417973e0 m_rotation;
    hkVector4f_1417973e0 m_translation;

    void setInverse(const hkTransformf_1417973e0& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData_1417973e0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_1417973e0 {
    void* m_filter;
    hknpQueryFilterData_1417973e0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_1417973e0;
class hknpBody_1417973e0;
class hknpTriangleShape_1417973e0;

struct hknpClosestPointsQuery_1417973e0 : public hknpCollisionQuery_1417973e0 {
    const hknpShape_1417973e0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_1417973e0* m_body;
};

struct hknpShapeQueryInfo_1417973e0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_1417973e0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_1417973e0* m_queryTriangle;
    hknpTriangleShape_1417973e0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_1417973e0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_1417973e0 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = DAT_143828670;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape(
    hknpCollisionQueryContext_1417973e0* queryContext,
    const hknpClosestPointsQuery_1417973e0& query,
    const hknpShapeQueryInfo_1417973e0& queryShapeInfo,
    const hknpShape_1417973e0* targetShape,
    const hknpQueryFilterData_1417973e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1417973e0& targetShapeInfo,
    const hkTransformf_1417973e0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_1417973e0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped(
    hknpCollisionQueryContext_1417973e0* queryContext,
    const hknpClosestPointsQuery_1417973e0& query,
    const hknpShapeQueryInfo_1417973e0& queryShapeInfo,
    const hknpShape_1417973e0* targetShape,
    const hknpQueryFilterData_1417973e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1417973e0& targetShapeInfo,
    const hkTransformf_1417973e0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_1417973e0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_1417973e0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_1417973e0* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_1417973e0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_1417973e0

// @f4 0x141797930
// hkAlgorithm::insertionSort<hkAabb16>   hksort.h:174
namespace f4m_141797940 {
typedef unsigned short hkUint16;

struct __declspec(align(16)) hkAabb16
{
    bool operator<(const hkAabb16& other) const { return m_min[0] < other.m_min[0]; }

    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts with hkAlgorithm::less (the comparator overload, inlined).
    // src: PC_PDB_2019 0x141797940
    template<typename T>
    void insertionSort(T* pArr, int size)
    {
        less<T> cmpLess;
        for (int i = 0; i < size; i++)
        {
            const T temp = pArr[i];
            int j = i;
            while (j > 0 && cmpLess(temp, pArr[j - 1]))
            {
                pArr[j] = pArr[j - 1];
                j--;
            }
            pArr[j] = temp;
        }
    }

    template void insertionSort<hkAabb16>(hkAabb16* pArr, int size);
}
}   // namespace f4m_141797940

// @f4 0x1417979a0
// hkAlgorithm::insertionSort<hkAabb16,hkAlgorithm::less<hkAabb16> >   hksort.inl:76
namespace f4m_1417979b0 {
typedef unsigned short hkUint16;

struct __declspec(align(16)) hkAabb16
{
    bool operator<(const hkAabb16& other) const { return m_min[0] < other.m_min[0]; }

    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // src: PC_PDB_2019 0x1417979b0
    template<typename T, typename L>
    void insertionSort(T* pArr, int size, L cmpLess)
    {
        for (int i = 0; i < size; i++)
        {
            const T temp = pArr[i];
            int j = i;
            while (j > 0 && cmpLess(temp, pArr[j - 1]))
            {
                pArr[j] = pArr[j - 1];
                j--;
            }
            pArr[j] = temp;
        }
    }

    template void insertionSort<hkAabb16, less<hkAabb16> >(hkAabb16* pArr, int size, less<hkAabb16> cmpLess);
}
}   // namespace f4m_1417979b0

// @f4 0x141797ab0
// hkAlgorithm::quickSortRecursive<hkRadixSort::SortData32,Less>   hksort.inl:92
namespace f4m_141797ac0 {
class hkRadixSort
{
public:
    struct SortData32
    {
        union
        {
            unsigned int  m_key;
            unsigned char m_keys[4];
        };
        unsigned int m_userData;
    };
};

class Less
{
public:
    bool operator()(const hkRadixSort::SortData32& a, const hkRadixSort::SortData32& b) { return a.m_key < b.m_key; }
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141797ac0
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<hkRadixSort::SortData32, Less>(hkRadixSort::SortData32* pArr, int d, int h, Less cmpLess);
}
}   // namespace f4m_141797ac0

// @f4 0x141797b80
// hkAlgorithm::quickSortRecursive<TreeSortData,hkAlgorithm::less<TreeSortData> >   hksort.inl:92
namespace f4m_141797b90 {
struct TreeSortData
{
    bool operator<(const TreeSortData& other) const { return m_key < other.m_key; }

    unsigned int m_key;
    unsigned int m_userData;
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141797b90
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<TreeSortData, less<TreeSortData> >(TreeSortData* pArr, int d, int h, less<TreeSortData> cmpLess);
}
}   // namespace f4m_141797b90

// @f4 0x141797c50
// hkAlgorithm::quickSortRecursive<hkAabb16,hkAlgorithm::less<hkAabb16> >   hksort.inl:92
namespace f4m_141797c60 {
struct __declspec(align(16)) hkAabb16
{
    bool operator<(const hkAabb16& other) const { return m_min[0] < other.m_min[0]; }

    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(y);
        y = x;
        x = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141797c60
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[i], pArr[j]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<hkAabb16, less<hkAabb16> >(hkAabb16* pArr, int d, int h, less<hkAabb16> cmpLess);
}
}   // namespace f4m_141797c60

// @f4 0x141797da0
// TraverseHelper<unsigned int,unsigned int,hkAabb16>::TraverseHelper<unsigned int,unsigned int,hkAabb16>   hknphybridbroadphaseutils.cxx:451
namespace f4m_141797db0 {
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

struct hkAabb16 { uint16_t m[12]; };

template <class A, class B, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node { char data[0x20]; };
};

template <class T, int N>
struct hkInplaceArrayT
{
    hkInplaceArrayT() throw() : m_data(m_storage), m_size(0), m_capacityAndFlags(0x80000000 | N) {}

    void setSize(int newSize)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < newSize)
        {
            int c2 = cap * 2;
            hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newSize < c2 ? c2 : newSize, sizeof(T));
        }
        m_size = newSize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T m_storage[N];
};

template <class A, class B, class Aabb>
class TraverseHelper
{
public:
    typedef hknpHybridAabbTree<A, B, Aabb> Tree;
    struct LevelData { char data[0x14]; };

    TraverseHelper(int numLeaves, typename Tree::Node* root, const Tree* tree);
    int fillAndReturn(typename Tree::Node* node, int& dataLocation, int level);

    hkInplaceArrayT<LevelData, 32> m_treeStructure;
    hkInplaceArrayT<const typename Tree::Node*, 128> m_leaves;
    const Tree* m_tree;
};

// src: PC_PDB_2019 0x141797db0
template <class A, class B, class Aabb>
TraverseHelper<A, B, Aabb>::TraverseHelper(int numLeaves, typename Tree::Node* root, const Tree* tree)
{
    m_treeStructure.setSize(numLeaves * 2 - 1);
    m_leaves.setSize(numLeaves);
    m_tree = tree;
    int dataLocation = 0;
    fillAndReturn(root, dataLocation, 0);
}

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> TreeU;
template TraverseHelper<unsigned int, unsigned int, hkAabb16>::TraverseHelper(int, TreeU::Node*, const TreeU*);
}   // namespace f4m_141797db0
