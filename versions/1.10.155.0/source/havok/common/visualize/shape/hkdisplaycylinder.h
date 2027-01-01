#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
template <class T> class hkArrayBase;

class hkDisplayCylinder : public hkDisplayGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDisplayCylinder(const hkVector4f &, const hkVector4f &, float, int, int);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    const hkVector4f & getTop();
    const hkVector4f & getBottom();
    float getRadius();
    int getNumHeightSamples();
    int getNumSides();
protected:
    hkVector4f m_top;  // 0x70
    hkVector4f m_bottom;  // 0x80
    float m_radius;  // 0x90
    int m_numSides;  // 0x94
    int m_numHeightSegments;  // 0x98
};
