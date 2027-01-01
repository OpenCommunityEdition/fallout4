#pragma once
#include "bscore/bstarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktaskqueue.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"

class BSTArrayHeapAllocator;
class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyCinfo;
struct hknpBodyId;
template <class T, class U> class hkArray;

class hknpAllShapeViewer : public hknpShapeViewer {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpAllShapeViewer);
    hknpAllShapeViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arContextA);
    virtual ~hknpAllShapeViewer() {}
    static const char *getName() { return "NP Shapes (All)"; }
    static const char *getLowDetailName() { return "NP Shapes (All) (low detail)"; }
    static void registerViewer(hkProcessFactory &arFactory);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arContextA);
    static hkProcess *createWithoutRadius(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arContextA);
    virtual void worldAddedCallback(hknpWorld *apWorld);
    virtual void worldRemovedCallback(hknpWorld *apWorld);
    void onBodyCreatedSignal(hknpWorld *, const hknpBodyCinfo *, hknpBodyId);
    void onBodyDestroyedSignal(hknpWorld *apWorld, hknpBodyId aBodyID);
protected:
    static int iViewerTagS;
    static int iViewerTagNoRadiusS;
    BSTArray<hknpWorld *, BSTArrayHeapAllocator> SubscribedWorldA;
};
