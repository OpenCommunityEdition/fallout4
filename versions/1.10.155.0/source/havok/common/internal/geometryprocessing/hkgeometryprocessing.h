#pragma once
#include "havok/common/base/system/stopwatch/hkstopwatch.h"
#include "havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkAabb;
class hkBool;
class hkFourTransposedPointsf;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
template <class T> class hkArrayBase;
namespace hkTrait { template <int T> struct TraitBool; }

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
    template <class T, class U>
    class HashTable {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        HashTable(int);
        HashTable();
        ~HashTable();
        void setBucketsCount(int);
        void clear();
        void removeAll();
        void reserve(int);
        int getSize() const;
        typename hkGeometryProcessing::HashTable<T, hkContainerHeapAllocator>::Iterator getIterator();
        const hkArray<T, hkContainerHeapAllocator> & lookupBucket(int) const;
        hkArray<T, hkContainerHeapAllocator> & lookupBucket(int);
        T * find(const T &);
        const T * find(const T &) const;
        T * find(int, const T &);
        const T * find(int, const T &) const;
        T * insert(const T &);
        T * insert(int, const T &);
        void remove(const T &);
        void remove(int, const T &);
        void append(const hkGeometryProcessing::HashTable<T, hkContainerHeapAllocator> &);
        hkArray<hkArray<T, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_buckets;
        int m_numItems;
    };
    template <class T, int U, class V>
    struct PoolAllocator {
        struct Item {
            // TODO m_data: its type differs between instantiations, such as unsigned char[64]
            void * m_pool;
        };
        struct Pool {
            static void * operator new(unsigned __int64, void *);
            static void * operator new(unsigned __int64);
            static void operator delete(void *, void *);
            static void operator delete(void *, unsigned __int64);
            static void * operator new[](unsigned __int64, void *);
            static void operator delete[](void *, void *);
            typename hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>::Item m_items[32];
            typename hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>::Item * m_free;
            typename hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>::Pool * m_links[2];
            int m_used;
        };
    private:
        PoolAllocator(const hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> &);
    public:
        PoolAllocator();
        ~PoolAllocator();
        T * allocate(const T &);
        T * allocate();
        void release(T *);
        bool needRelease() const;
        void clear();
    private:
        typename hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>::Item * allocateItem();
        typename hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>::Pool * allocateNewPool();
        void releasePool(typename hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>::Pool *);
        void operator=(const hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> &);
        typename hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator>::Pool * m_firstPool;
    };
    template <class T, class U>
    struct IFunction {
        typedef T typeIn;
        typedef U typeOut;
        // TODO ~IFunction: DEPENDENT ~IFunction()
        virtual U evaluate(const T &) const = 0;
    };
    template <class T>
    struct ConstFunction : public T {
        // TODO ConstFunction: DEPENDENT ConstFunction(const DEPENDENT &)
        // TODO evaluate: DEPENDENT evaluate(const hkVector4f &)
        // TODO m_value: its type differs between instantiations, such as float
    };
    struct IsoVertex {
        IsoVertex(int, float);
        IsoVertex();
        static int solveTriangle(const float *, hkGeometryProcessing::IsoVertex *, float);
        int m_edge;  // 0x0
        float m_solution;  // 0x4
    };
    struct Prng {
        Prng(unsigned int);
        unsigned int nextUint32();
        int nextInt32();
        float nextReal();
        void nextUnitVector3(hkVector4f &, const hkVector4f &);
        void nextBaryCenter3D(hkVector4f &);
        hkGeometryProcessing::Prng nextPrng();
        unsigned int m_x;  // 0x0
        unsigned int m_y;  // 0x4
        unsigned int m_z;  // 0x8
        unsigned int m_w;  // 0xc
        unsigned int m_c;  // 0x10
    };
    struct SurfaceSampler {
        struct Element {
            char operator==(const hkTrait::TraitBool<1> &) const;
            float m_value;  // 0x0
            int m_index;  // 0x4
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        SurfaceSampler();
        void clear();
        void addGeometry(const hkGeometry &, int);
        void addElement(const hkVector4f &, const hkVector4f &, const hkVector4f &, int);
        int findElement(int) const;
        int searchElement(float) const;
        int getSample(hkGeometryProcessing::Prng &, hkVector4f &) const;
        hkArray<hkGeometryProcessing::SurfaceSampler::Element, hkContainerHeapAllocator> m_elements;  // 0x0
        float m_domain;  // 0x10
    };
    struct PerformanceScope {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        PerformanceScope(const char *, bool);
        ~PerformanceScope();
        hkStopwatch m_stopWatch;  // 0x0
        const char * m_name;  // 0x30
        bool m_silent;  // 0x38
    };
    struct AccumulatorScope {
        struct Item {
            Item();
            void reset();
            float m_time;  // 0x0
            int m_count;  // 0x4
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        AccumulatorScope(hkGeometryProcessing::AccumulatorScope::Item &);
        ~AccumulatorScope();
        hkStopwatch m_stopWatch;  // 0x0
        hkGeometryProcessing::AccumulatorScope::Item * m_storage;  // 0x30
    };
    typedef hkGeometryProcessing::IFunction<hkVector4f, float> ?$IFunction@VhkVector4f@@M;
    typedef hkGeometryProcessing::IFunction<hkVector4f, float> IFunction_4_1;
    typedef hkGeometryProcessing::Span<float> ?$Span@M;
    typedef hkGeometryProcessing::Span<float> RealSpan;
    typedef hkGeometryProcessing::Span<hkSimdFloat32> ?$Span@VhkSimdFloat32@@;
    typedef hkGeometryProcessing::Span<hkSimdFloat32> SimdRealSpan;
    typedef hkGeometryProcessing::HashTable<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox, hkContainerHeapAllocator> ?$HashTable@UEdgeDataBox@?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@;
    typedef hkGeometryProcessing::PoolAllocator<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, 32, hkContainerHeapAllocator> ?$PoolAllocator@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@$0CA@UhkContainerHeapAllocator@@;
    typedef hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Vertex, 32, hkContainerHeapAllocator> ?$PoolAllocator@UVertex@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@$0CA@UhkContainerHeapAllocator@@;
    typedef hkGeometryProcessing::PoolAllocator<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Triangle, 32, hkContainerHeapAllocator> ?$PoolAllocator@UTriangle@?$hkgpTriangulatorType@UhkContainerHeapAllocator@@UVertexBase@hkgpTriangulatorBase@@UTriangleBase@3@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@3@U?$SparseEdgeDataPolicy@U?$DefaultEdgeData@UhkContainerHeapAllocator@@@hkgpTriangulatorBase@@UhkContainerHeapAllocator@@@3@$0?0$03$0P@$0A@@@$0CA@UhkContainerHeapAllocator@@;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    static bool generateUniformDistribution(const hkGeometry &, int, hkArray<hkVector4f, hkContainerHeapAllocator> &, int, int, const hkGeometryProcessing::IFunction<hkVector4f, float> *);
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
