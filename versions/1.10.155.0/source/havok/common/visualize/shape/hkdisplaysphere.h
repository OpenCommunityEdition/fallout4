#pragma once
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
class hkSimdFloat32;
class hkVector4f;
struct hkGeometry;
template <class T> class hkArrayBase;

class hkDisplaySphere : public hkDisplayGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDisplaySphere(const hkSphere &, int);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    static void buildIcosahedron(hkGeometry &, const hkSimdFloat32 &);
    void getSphere(hkSphere &) const;
    int getSubdivisions();
protected:
    hkSphere m_sphere;  // 0x70
    int m_subdivisions;  // 0x80
};
