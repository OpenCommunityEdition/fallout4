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
struct hkContainerHeapAllocator;
struct hkGeometry;
template <class T> class hkArrayBase;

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
    template <class T, class Allocator>
    class HashTable {
    public:
        class Iterator;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HashTable);
        HashTable(int);
        HashTable();
        ~HashTable();
        void setBucketsCount(int);
        void clear();
        void removeAll();
        void reserve(int);
        int getSize() const;
        Iterator getIterator();
        const hkArray<T, Allocator> &lookupBucket(int) const;
        hkArray<T, Allocator> &lookupBucket(int);
        T *find(const T &);
        const T *find(const T &) const;
        T *find(int, const T &);
        const T *find(int, const T &) const;
        T *insert(const T &);
        T *insert(int, const T &);
        void remove(const T &);
        void remove(int, const T &);
        void append(const HashTable<T, Allocator> &);
        hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
        int m_numItems;
    };
    template <class T, int N, class Allocator>
    struct PoolAllocator {
        struct Item {
            unsigned char m_data[sizeof(T)];
            void *m_pool;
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
        PoolAllocator() : m_firstPool(0) {}
        ~PoolAllocator();
        T *allocate(const T &);
        T *allocate();
        void release(T *);
        bool needRelease() const;
        void clear();
    private:
        Item *allocateItem();
        Pool *allocateNewPool();
        void releasePool(Pool *);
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
        IsoVertex(int, float);
        IsoVertex();
        static int solveTriangle(const float *, IsoVertex *, float);
        int m_edge;
        float m_solution;
    };
    struct Prng {
        Prng(unsigned int);
        unsigned int nextUint32();
        int nextInt32();
        float nextReal();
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
    static void crossOffset(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &);
    static hkVector4f crossEdges(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static bool comparePlanes(const hkVector4f &, const hkVector4f &, float, float);
    static hkSimdFloat32 decomposeVector(const hkVector4f &, const hkVector4f &, hkVector4f &, hkVector4f &);
    static hkVector4f projectOnPlane(const hkVector4f &, const hkVector4f &);
    static hkVector4f projectOnAxis(const hkVector4f &, const hkVector4f &);
    static hkSimdFloat32 triangleArea2Squared(const hkVector4f &, const hkVector4f &);
    static hkSimdFloat32 triangleArea2(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    static hkSimdFloat32 tetrahedronVolume6(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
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
    static void getVertex(const hkAabb &, int, hkVector4f &);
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
