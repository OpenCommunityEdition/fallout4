#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpMassPropertiesViewer : public hknpViewer {
public:
    static const char *getName();
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer(hkProcessFactory &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpMassPropertiesViewer);
    virtual ~hknpMassPropertiesViewer();
    void setBufferSize(int);
    virtual int getProcessTag();
    virtual void step(float);
protected:
    hknpMassPropertiesViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
    int m_bufferSize;
};
