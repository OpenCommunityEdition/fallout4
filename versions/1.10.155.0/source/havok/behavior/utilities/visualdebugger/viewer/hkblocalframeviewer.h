#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"

class hkProcess;
class hkProcessContext;
class hkbCharacter;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbLocalFrameViewer : public hkbWorldViewerBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbLocalFrameViewer);
    hkbLocalFrameViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkbLocalFrameViewer();
    virtual void postGenerateCallback(hkbCharacter *, float);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer();
    virtual int getProcessTag() { return m_tag; }
    static const char *getName() { return "Behavior Local Frames"; }
protected:
    static int m_tag;
};
