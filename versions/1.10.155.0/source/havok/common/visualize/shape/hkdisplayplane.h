#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
template <class T> class hkArrayBase;

class hkDisplayPlane : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayPlane);
    hkDisplayPlane(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    hkDisplayPlane();
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    void setParameters(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    hkVector4f &getNormal();
    hkVector4f &getCenter();
    hkVector4f &getPerpToNormal();
    hkVector4f &getExtents();
protected:
    hkVector4f m_normal;
    hkVector4f m_center;
    hkVector4f m_perpToNormal;
    hkVector4f m_extent;
};
