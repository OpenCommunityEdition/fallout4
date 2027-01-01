#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpDeactivationViewer : public hknpViewer {
public:
    static const char *getName() { return "NP Deactivation"; }
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpDeactivationViewer);
    virtual ~hknpDeactivationViewer();
    virtual int getProcessTag() { return s_tag; }
    virtual void step(float);
protected:
    hknpDeactivationViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
};
