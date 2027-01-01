#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hkContainerHeapAllocator;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;

class hknpCompositeQueryAabbViewer : public hknpViewer, public hknpModifier {
public:
    static const char *getName();
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpCompositeQueryAabbViewer);
    virtual int getProcessTag();
    virtual void step(float);
    virtual int getEnabledFunctions();
    virtual int postCompositeQueryAabb(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpShapeQueryInfo &, unsigned int *, int, int);
protected:
    hknpCompositeQueryAabbViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
};
