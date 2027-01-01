#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
template <class T> class hkArrayBase;

class hkDisplayAABB : public hkDisplayGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDisplayAABB(const hkVector4f &, const hkVector4f &);
    hkDisplayAABB();
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    void setExtents(const hkVector4f &, const hkVector4f &);
    const hkVector4f & getMinExtent();
    const hkVector4f & getMaxExtent();
protected:
    hkVector4f m_minExtent;  // 0x70
    hkVector4f m_maxExtent;  // 0x80
};
