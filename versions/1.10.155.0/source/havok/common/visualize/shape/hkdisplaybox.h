#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
class hkTransformf;
template <class T> class hkArrayBase;

class hkDisplayBox : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayBox);
    hkDisplayBox();
    hkDisplayBox(const hkVector4f &);
    void setParameters(const hkVector4f &, const hkTransformf &);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    const hkVector4f &getHalfExtents() { return m_halfExtents; }
protected:
    hkVector4f m_halfExtents;
};
