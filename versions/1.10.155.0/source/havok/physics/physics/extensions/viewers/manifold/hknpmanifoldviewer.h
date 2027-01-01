#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpEvent;
struct hknpEventHandlerInput;
template <class T, class U> class hkArray;

class hknpManifoldViewer : public hknpViewer {
public:
    static const char *getName() { return "NP Manifolds"; }
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpManifoldViewer);
    virtual ~hknpManifoldViewer();
    void onManifoldProcessedEvent(const hknpEventHandlerInput &, const hknpEvent &);
    virtual int getProcessTag() { return s_tag; }
    virtual void worldAddedCallback(hknpWorld *);
    virtual void worldRemovedCallback(hknpWorld *);
protected:
    hknpManifoldViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
};
