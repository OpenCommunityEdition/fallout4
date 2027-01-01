#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/stopwatch/hkstopwatch.h"

class hkAabb;
class hkBool;
class hkFourTransposedPointsf;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
struct hkGeometry;

struct hkGeometryProcessing {
    enum Primes {
        NEXT_PRIME_AFTER_8 = 11,
        NEXT_PRIME_AFTER_16 = 17,
        NEXT_PRIME_AFTER_32 = 37,
        NEXT_PRIME_AFTER_64 = 67,
        NEXT_PRIME_AFTER_128 = 131,
        NEXT_PRIME_AFTER_256 = 257,
        NEXT_PRIME_AFTER_512 = 521,
        NEXT_PRIME_AFTER_1024 = 0x407,
        NEXT_PRIME_AFTER_2048 = 0x805,
        NEXT_PRIME_AFTER_4096 = 0x1003,
        NEXT_PRIME_AFTER_8192 = 0x2011,
    };
    // Buckets of elements that have getHash() and operator==.
    template <class T, class Allocator>
    class HashTable {
    public:
        class Iterator;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HashTable);
        __forceinline HashTable() : m_numItems(0) {}
        __forceinline HashTable(int numBuckets) : m_numItems(0) { setBucketsCount(numBuckets); }
        __forceinline ~HashTable() {}
        void setBucketsCount(int numBuckets);

        __forceinline void clear() {
            m_buckets.clearAndDeallocate();
            m_numItems = 0;
        }

        __forceinline void removeAll() {
            for (int i = 0; i < m_buckets.getSize(); ++i) {
                m_buckets[i].clear();
            }
            m_numItems = 0;
        }

        void reserve(int numItems);
        __forceinline int getSize() const { return m_numItems; }
        Iterator getIterator();
        __forceinline hkArray<T, Allocator> &lookupBucket(int hash) { return m_buckets[static_cast<int>(static_cast<unsigned int>(hash) % m_buckets.getSize())]; }
        __forceinline const hkArray<T, Allocator> &lookupBucket(int hash) const { return m_buckets[static_cast<int>(static_cast<unsigned int>(hash) % m_buckets.getSize())]; }
        __forceinline T *find(const T &item) { return find(item.getHash(), item); }
        __forceinline const T *find(const T &item) const { return find(item.getHash(), item); }
        T *find(int hash, const T &item);
        __forceinline const T *find(int hash, const T &item) const { return const_cast<HashTable<T, Allocator> *>(this)->find(hash, item); }
        __forceinline T *insert(const T &item) { return insert(item.getHash(), item); }
        T *insert(int hash, const T &item);
        __forceinline void remove(const T &item) { remove(item.getHash(), item); }
        void remove(int hash, const T &item);
        void append(const HashTable<T, Allocator> &other);
        hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
        int m_numItems;
    };
    // Takes objects from pools of N. A pool is given back with the last of its objects: those that were released before are not used again.
    template <class T, int N, class Allocator>
    struct PoolAllocator {
        struct Item {
            __declspec(align(16)) unsigned char m_data[sizeof(T)];
            __declspec(align(16)) void *m_pool;
        };
        struct Pool {
            HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Pool);
            Item m_items[N];
            Item *m_free;
            Pool *m_links[2];
            int m_used;
        };
    private:
        PoolAllocator(const PoolAllocator<T, N, Allocator> &);
    public:
        __forceinline PoolAllocator() : m_firstPool(0) {}
        ~PoolAllocator();
        __forceinline T *allocate() {
            Item *item = allocateItem();
            return item ? ::new (reinterpret_cast<hkPlacementNewArg *>(item)) T : 0;
        }

        __forceinline T *allocate(const T &t) {
            Item *item = allocateItem();
            return item ? ::new (reinterpret_cast<hkPlacementNewArg *>(item)) T(t) : 0;
        }

        void release(T *p);
        __forceinline bool needRelease() const { return false; }
        void clear();
    private:
        Item *allocateItem();
        Pool *allocateNewPool();
        void releasePool(Pool *pool);
        void operator=(const PoolAllocator<T, N, Allocator> &);
        Pool *m_firstPool;
    };
    template <class ARGUMENT, class RESULT>
    struct IFunction {
        typedef ARGUMENT typeIn;
        typedef RESULT typeOut;
        virtual ~IFunction() {}
        virtual RESULT evaluate(const ARGUMENT &) const = 0;
    };
    template <class FUNCTION>
    struct ConstFunction : public FUNCTION {
        ConstFunction(const typename FUNCTION::typeOut &value) : m_value(value) {}
        virtual typename FUNCTION::typeOut evaluate(const typename FUNCTION::typeIn &) const { return m_value; }
        typename FUNCTION::typeOut m_value;
    };
    template <class T> class Span;
    struct IsoVertex {
        IsoVertex() {}
        IsoVertex(int edge, float solution) : m_edge(edge), m_solution(solution) {}
        static int solveTriangle(const float *, IsoVertex *, float);
        int m_edge;
        float m_solution;
    };
    struct Prng {
        Prng(unsigned int);

        // JKISS32 of George Marsaglia and David Jones
        unsigned int nextUint32() {
            m_y ^= m_y << 5;
            m_y ^= m_y >> 7;
            m_y ^= m_y << 22;
            const int t = static_cast<int>(m_z + m_w + m_c);
            m_z = m_w;
            m_c = t < 0;
            m_w = t & 0x7fffffff;
            m_x += 1411392427;
            return m_x + m_y + m_w;
        }

        int nextInt32() { return static_cast<int>(nextUint32() >> 1); }
        float nextReal() { return static_cast<float>(nextUint32()) * (1.0f / 4294967296.0f); }
        void nextUnitVector3(hkVector4f &, const hkVector4f &);
        void nextBaryCenter3D(hkVector4f &);
        Prng nextPrng();
        unsigned int m_x;
        unsigned int m_y;
        unsigned int m_z;
        unsigned int m_w;
        unsigned int m_c;
    };
    struct SurfaceSampler {
        struct Element {
            HK_DECLARE_POD_TYPE();
            float m_value;
            int m_index;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SurfaceSampler);
        SurfaceSampler();
        void clear();
        void addGeometry(const hkGeometry &, int);
        void addElement(const hkVector4f &, const hkVector4f &, const hkVector4f &, int);
        int findElement(int) const;
        int searchElement(float) const;
        int getSample(Prng &, hkVector4f &) const;
        hkArray<SurfaceSampler::Element, hkContainerHeapAllocator> m_elements;
        float m_domain;
    };
    struct PerformanceScope {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PerformanceScope);
        PerformanceScope(const char *, bool);
        ~PerformanceScope();
        hkStopwatch m_stopWatch;
        const char *m_name;
        bool m_silent;
    };
    struct AccumulatorScope {
        struct Item {
            Item();
            void reset();
            float m_time;
            int m_count;
        };
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AccumulatorScope);
        AccumulatorScope(AccumulatorScope::Item &);
        ~AccumulatorScope();
        hkStopwatch m_stopWatch;
        AccumulatorScope::Item *m_storage;
    };
    typedef IFunction<hkVector4f, float> IFunction_4_1;
    typedef Span<float> RealSpan;
    typedef Span<hkSimdFloat32> SimdRealSpan;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkGeometryProcessing);
    static void crossOffset(const hkVector4f &o, const hkVector4f &a, const hkVector4f &b, hkVector4f &c);
    static hkVector4f crossEdges(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static bool comparePlanes(const hkVector4f &, const hkVector4f &, float, float);
    static hkSimdFloat32 decomposeVector(const hkVector4f &, const hkVector4f &, hkVector4f &, hkVector4f &);
    static hkVector4f projectOnPlane(const hkVector4f &, const hkVector4f &);
    static hkVector4f projectOnAxis(const hkVector4f &, const hkVector4f &);
    static hkSimdFloat32 triangleArea2Squared(const hkVector4f &, const hkVector4f &);
    static hkSimdFloat32 triangleArea2(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c);
    static hkSimdFloat32 tetrahedronVolume6(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, const hkVector4f &d);
    static hkVector4f transformPlaneToWorld(const hkTransformf &, const hkVector4f &);
    static hkVector4f transformPlaneToLocal(const hkTransformf &, const hkVector4f &);
    static unsigned int circumCenter(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static unsigned int circumCenter(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static bool intersectPlanes(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static bool intersectLineWithPlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkSimdFloat32 &);
    static unsigned int checkTrianglesIntersection(const hkVector4f *, const hkVector4f *);
    static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &, float *);
    static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkSimdFloat32 &);
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &, hkVector4f *);
    static hkSimdFloat32 nearestDistanceBetweenLines(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkSimdFloat32 &, hkSimdFloat32 &);
    static bool checkPointInsideTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator> &, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> &);
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf> &, const hkVector4f &, hkVector4f &);
    static bool generateRandomDistribution(const hkGeometry &, int, hkArray<hkVector4f, hkContainerHeapAllocator> &, int);
    static bool generateUniformDistribution(const hkGeometry &, int, hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, const IFunction<hkVector4f, float> *);
    static void normalizeAspectRatio(hkAabb &);
    static hkVector4f sampleAabb(const hkAabb &, const hkVector4f &);
    static void getVertex(const hkAabb &aabb, int index, hkVector4f &v);
    template <class A, class B> static unsigned __int64 makeHash(A a, B b);
    template <class A, class B> static unsigned __int64 makeSymmetricHash(A a, B b);
    static hkVector4f evaluateBarycentricCoordinates(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static int chooseMN_count(int, int);
    static void chooseMN_pick(int, int, int, int *);
    static void octahedronToNormal(const hkVector4f &, hkVector4f &);
    static void normalToOctahedron(const hkVector4f &, hkVector4f &);
    static void wrapOctahedronCoordinates(hkVector4f &);
    static hkSimdFloat32 computeTriangleQuality(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static hkVector4f computeMedian(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static hkVector4f computeMedian(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static hkVector4f computeMedian(const hkVector4f &, const hkVector4f &);
    static void weldVertices(hkGeometry &);
    static hkBool isGeometryClosed(const hkGeometry &);
    static float computeSurfaceArea(const hkGeometry &);
    static void generateClusters(const hkAabb *, int, int, hkArray<int, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    static void generateClusters(const hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkSimdFloat32, hkContainerHeapAllocator> *, int, hkArray<int, hkContainerHeapAllocator> &, int);
    static void generateClusters(const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkArray<hkSimdFloat32, hkContainerHeapAllocator> *, int, hkArray<int, hkContainerHeapAllocator> &, int);
    static void computeCurvature(hkGeometry &, hkSimdFloat32 &);
    static void fixTJunctions(hkGeometry &, float);
    static void subdivideGeometry(hkGeometry &);
    static void detachTriangles(hkGeometry &);
    static void laplacianSmoothing(hkGeometry &, int, float);
};

#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.inl"
