#pragma once
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

class hkMemoryAllocator;
class hkVector4f;
struct hkGeometry;
template <class T> class hkArrayBase;

class hkDisplayConvex : public hkDisplayGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDisplayConvex(hkGeometry *);
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
};
