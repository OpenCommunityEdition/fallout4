#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
template <class T> class hkArrayBase;

class hkDisplayCapsule : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayCapsule);
    hkDisplayCapsule(const hkVector4f &, const hkVector4f &, float, int, int);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    const hkVector4f &getTop();
    const hkVector4f &getBottom();
    float getRadius();
    int getNumHeightSamples();
    int getNumSides();
protected:
    hkVector4f m_top;
    hkVector4f m_bottom;
    float m_radius;
    int m_numSides;
    int m_numHeightSegments;
};
