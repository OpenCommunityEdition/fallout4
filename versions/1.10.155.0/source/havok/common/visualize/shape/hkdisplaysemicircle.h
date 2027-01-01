#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkDisplaySemiCircle : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplaySemiCircle);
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
    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    float m_thetaMin;
    float m_thetaMax;
    float m_radius;
    int m_numSegments;
};
