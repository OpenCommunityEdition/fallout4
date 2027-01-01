#pragma once

class hkAabb;
class hkSimdFloat32;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
template <class T, class U> class hkArray;
namespace hkTrait { template <int T> struct TraitBool; }

class hkbParametricMotionTriangulator {
public:
    struct Edge {
        char operator==(const hkTrait::TraitBool<1> &) const;
        void initialize(int, int);
        int m_startVtxIdx;  // 0x0
        int m_endVtxIdx;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void triangulate(const hkVector4f *, int, hkGeometry &, hkAabb &, hkArray<int, hkContainerHeapAllocator> &);
    static int findTriangleIndex(const hkVector4f &, const hkSimdFloat32 *, const hkGeometry &, hkVector4f &);
    static int findNearestTriangleIndex(const hkVector4f &, const hkGeometry &, hkVector4f *);
    static void collectOutgoingEdges(const hkGeometry &, const hkArray<int, hkContainerHeapAllocator> &, hkArray<hkbParametricMotionTriangulator::Edge, hkContainerHeapAllocator> &);
private:
    static void calcBlendWeights(const hkVector4f **, const hkSimdFloat32 *, const hkVector4f &, hkVector4f &);
    static float projectVertexToLine(const hkVector4f &, const hkVector4f &, const hkVector4f &);
};
