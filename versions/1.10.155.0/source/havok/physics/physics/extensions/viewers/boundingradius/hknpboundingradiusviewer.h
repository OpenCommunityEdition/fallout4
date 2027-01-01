#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpBoundingRadiusViewer : public hknpViewer {
public:
    static const char *getName() { return "NP Bounding Radii"; }
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer(hkProcessFactory &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpBoundingRadiusViewer);
    virtual ~hknpBoundingRadiusViewer();
    virtual int getProcessTag() { return s_tag; }
    virtual void step(float);
protected:
    hknpBoundingRadiusViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
};
