#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
template <class T> class hkArrayBase;

class hkDisplayPlane : public hkDisplayGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDisplayPlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    hkDisplayPlane();
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    void setParameters(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    hkVector4f & getNormal();
    hkVector4f & getCenter();
    hkVector4f & getPerpToNormal();
    hkVector4f & getExtents();
protected:
    hkVector4f m_normal;  // 0x70
    hkVector4f m_center;  // 0x80
    hkVector4f m_perpToNormal;  // 0x90
    hkVector4f m_extent;  // 0xa0
};
