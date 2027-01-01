#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hkVector4f;
struct hkContainerHeapAllocator;

class hknpMotionTrailViewer : public hknpViewer {
public:
    struct History {
        hkArray<hkVector4f, hkContainerHeapAllocator> m_positions;
        int m_index;
    };
    static const char *getName();
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpMotionTrailViewer);
    virtual ~hknpMotionTrailViewer();
    virtual int getProcessTag();
    virtual void step(float);
protected:
    hknpMotionTrailViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
    hkArray<History, hkContainerHeapAllocator> m_histories;
    int m_skip;
};
