#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
class hkSimdFloat32;
class hkVector4f;
struct hkGeometry;
template <class T> class hkArrayBase;

class hkDisplaySphere : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplaySphere);
    hkDisplaySphere(const hkSphere &, int);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    static void buildIcosahedron(hkGeometry &, const hkSimdFloat32 &);
    void getSphere(hkSphere &arSphere) const { arSphere = m_sphere; }
    int getSubdivisions() { return m_subdivisions; }
protected:
    hkSphere m_sphere;
    int m_subdivisions;
};
