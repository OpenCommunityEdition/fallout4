#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
class hknpWorld;
struct hkContainerHeapAllocator;

class hknpCellViewer : public hknpViewer {
public:
    static const char *getName() { return "NP Cells"; }
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpCellViewer);
    virtual ~hknpCellViewer();
    virtual int getProcessTag() { return s_tag; }
    virtual void step(float);
protected:
    hknpCellViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
    hkArray<hknpWorld *, hkContainerHeapAllocator> m_worlds;
};
