#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"

class hkProcess;
class hkProcessContext;
class hkProcessFactory;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hknpBroadPhaseViewer : public hknpViewer {
public:
    static const char *getName() { return "NP Broad Phase"; }
    static void registerViewer(hkProcessFactory &);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpBroadPhaseViewer);
    virtual ~hknpBroadPhaseViewer();
    void setPreviousAabbsEnabled(bool);
    void setBufferSize(int);
    virtual int getProcessTag() { return s_tag; }
    virtual void step(float);
protected:
    hknpBroadPhaseViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static int s_tag;
    hkBool m_showPreviousAabbs;
    int m_bufferSize;
};
