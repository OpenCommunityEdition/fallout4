#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpBodyIdViewer : public hknpViewer {
public:
    static const char *getName() { return "NP Body IDs"; }
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer(hkProcessFactory &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpBodyIdViewer);
    virtual ~hknpBodyIdViewer();
    virtual int getProcessTag() { return s_tag; }
    virtual void step(float);
protected:
    hknpBodyIdViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
};
