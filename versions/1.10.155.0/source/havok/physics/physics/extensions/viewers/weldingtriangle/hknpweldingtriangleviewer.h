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

class hknpWeldingTriangleViewer : public hknpViewer {
public:
    static const char *getName() { return "NP Welded Triangles"; }
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpWeldingTriangleViewer);
    virtual ~hknpWeldingTriangleViewer();
    void onManifoldProcessedEvent(const hknpEventHandlerInput &, const hknpEvent &);
    virtual int getProcessTag() { return s_tag; }
    virtual void worldAddedCallback(hknpWorld *);
    virtual void worldRemovedCallback(hknpWorld *);
protected:
    hknpWeldingTriangleViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
public:
    static int s_tag;
};
