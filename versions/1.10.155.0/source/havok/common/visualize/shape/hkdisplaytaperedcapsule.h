#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
template <class T> class hkArrayBase;

class hkDisplayTaperedCapsule : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayTaperedCapsule);
    hkDisplayTaperedCapsule(const hkVector4f &, const hkVector4f &, float, float, int, int);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    const hkVector4f &getTop() { return m_top; }
    const hkVector4f &getBottom() { return m_bottom; }
    float getTopRadius() { return m_topRadius; }
    float getBottomRadius() { return m_bottomRadius; }
    int getNumHeightSamples() { return m_numHeightSegments; }
    int getNumSides() { return m_numSides; }
protected:
    hkVector4f m_top;
    hkVector4f m_bottom;
    float m_topRadius;
    float m_bottomRadius;
    int m_numSides;
    int m_numHeightSegments;
};
