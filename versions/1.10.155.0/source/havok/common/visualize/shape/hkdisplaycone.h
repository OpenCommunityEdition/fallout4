#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkDisplayCone : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayCone);
    hkDisplayCone();
    hkDisplayCone(const float, const float, const int, const hkVector4f &, const hkVector4f &);
    void setParameters(const float, const float, const int, const hkVector4f &, const hkVector4f &);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    hkVector4f getPosition();
    hkVector4f getAxis();
    float getHeight();
    float getAngle();
    int getNumSegments();
protected:
    void generateConeVertices(hkArray<hkVector4f, hkContainerHeapAllocator> &);
    hkVector4f m_startPos;
    hkVector4f m_coneAxis;
    int m_numSegments;
    float m_coneAngle;
    float m_coneHeight;
};
