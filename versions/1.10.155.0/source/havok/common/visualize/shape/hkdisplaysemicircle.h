#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkDisplaySemiCircle : public hkDisplayGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDisplaySemiCircle();
    hkDisplaySemiCircle(const hkVector4f &, const hkVector4f &, const hkVector4f &, const float, const float, const float, const int);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    void setParameters(const float, const float, const float, const int, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    hkVector4f getNormal();
    hkVector4f getCenter();
    hkVector4f getPerp();
    float getThetaMin();
    float getThetaMax();
    float getRadius();
    int getNumSegments();
protected:
    void generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator> &);
    hkVector4f m_normal;  // 0x70
    hkVector4f m_perp;  // 0x80
    hkVector4f m_center;  // 0x90
    float m_thetaMin;  // 0xa0
    float m_thetaMax;  // 0xa4
    float m_radius;  // 0xa8
    int m_numSegments;  // 0xac
};
