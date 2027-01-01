#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hknpConstraint;
class hknpWorld;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpConstraintViewer : public hknpViewer {
public:
    static const char *getName() { return "NP Constraints"; }
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpConstraintViewer);
    virtual ~hknpConstraintViewer();
    void onImmediateConstraintAddedSignal(hknpWorld *, const hknpConstraint *);
    virtual int getProcessTag() { return s_tag; }
    virtual void step(float);
    virtual void worldAddedCallback(hknpWorld *);
    virtual void worldRemovedCallback(hknpWorld *);
protected:
    hknpConstraintViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
public:
    static float m_scale;
protected:
    static int s_tag;
};
