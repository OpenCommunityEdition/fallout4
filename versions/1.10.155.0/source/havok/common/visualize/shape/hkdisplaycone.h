#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkDisplayCone : public hkDisplayGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    hkVector4f m_startPos;  // 0x70
    hkVector4f m_coneAxis;  // 0x80
    int m_numSegments;  // 0x90
    float m_coneAngle;  // 0x94
    float m_coneHeight;  // 0x98
};
