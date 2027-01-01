#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
template <class T> class hkArrayBase;

class hkDisplayAABB : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayAABB);
    hkDisplayAABB(const hkVector4f &, const hkVector4f &);
    hkDisplayAABB();
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    void setExtents(const hkVector4f &, const hkVector4f &);
    const hkVector4f &getMinExtent();
    const hkVector4f &getMaxExtent();
protected:
    hkVector4f m_minExtent;
    hkVector4f m_maxExtent;
};
