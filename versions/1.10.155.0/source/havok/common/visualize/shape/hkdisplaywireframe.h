#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
class hkVector4f;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

class hkDisplayWireframe : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayWireframe);
    hkDisplayWireframe();
    virtual void buildGeometry() {}
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    hkArray<hkVector4f, hkContainerHeapAllocator> m_lines;
};
