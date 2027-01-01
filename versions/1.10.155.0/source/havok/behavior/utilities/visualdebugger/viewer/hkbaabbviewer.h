#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"

class hkProcess;
class hkProcessContext;
class hkbCharacter;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbAabbViewer : public hkbWorldViewerBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbAabbViewer);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer();
    virtual int getProcessTag() { return m_tag; }
    static const char *getName() { return "Behavior Aabb Viewer"; }
    hkbAabbViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkbAabbViewer();
    virtual void postGenerateCallback(hkbCharacter *, float);
protected:
    static int m_tag;
};
