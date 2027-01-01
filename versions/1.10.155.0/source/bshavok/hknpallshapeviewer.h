#pragma once
#include "bscore/bstarray.h"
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpAllShapeViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> & arContextA);
    virtual ~hknpAllShapeViewer();
    static const char * getName();
    static const char * getLowDetailName();
    static void registerViewer(hkProcessFactory & arFactory);
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> & arContextA);
    static hkProcess * createWithoutRadius(const hkArray<hkProcessContext *, hkContainerHeapAllocator> & arContextA);
    virtual void worldAddedCallback(hknpWorld * apWorld);
    virtual void worldRemovedCallback(hknpWorld * apWorld);
    void onBodyCreatedSignal(hknpWorld *, const hknpBodyCinfo *, hknpBodyId);
    void onBodyDestroyedSignal(hknpWorld * apWorld, hknpBodyId aBodyID);
protected:
    static int iViewerTagS;
    static int iViewerTagNoRadiusS;
    BSTArray<hknpWorld *, BSTArrayHeapAllocator> SubscribedWorldA;  // 0xe0
};
