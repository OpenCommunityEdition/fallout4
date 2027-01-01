#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
class hkTransformf;
template <class T> class hkArrayBase;

class hkDisplayBox : public hkDisplayGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDisplayBox();
    hkDisplayBox(const hkVector4f &);
    void setParameters(const hkVector4f &, const hkTransformf &);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    const hkVector4f & getHalfExtents();
protected:
    hkVector4f m_halfExtents;  // 0x70
};
