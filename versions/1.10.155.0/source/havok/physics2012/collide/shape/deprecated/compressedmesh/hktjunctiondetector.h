#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpBvTreeShape;
class hkpSimpleMeshShape;
struct hkContainerHeapAllocator;
struct hkGeometry;
template <class T, class U> class hkArray;

class hkTjunctionDetector {
public:
    enum ProximityInfoEnum {
        NEAR_NONE,
        NEAR_EDGE0,
        NEAR_EDGE1,
        NEAR_EDGE2,
        NEAR_FACE,
    };
    struct ProximityInfo {
        hkVector4f m_vertex;
        int m_index;
        unsigned int m_key;
        ProximityInfoEnum m_type;
        hkVector4f m_v0;
        hkVector4f m_v1;
        hkVector4f m_v2;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTjunctionDetector);
    static void detect(hkpSimpleMeshShape *, const hkpBvTreeShape *, hkArray<ProximityInfo, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &, float, float);
    static void detect(const hkGeometry &, hkArray<ProximityInfo, hkContainerHeapAllocator> &, hkArray<hkVector4f, hkContainerHeapAllocator> &, float, float);
    static ProximityInfoEnum vertexCloseToTriangle(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, float);
    static hkpSimpleMeshShape *createSimpleMeshFromGeometry(const hkGeometry &);
};
