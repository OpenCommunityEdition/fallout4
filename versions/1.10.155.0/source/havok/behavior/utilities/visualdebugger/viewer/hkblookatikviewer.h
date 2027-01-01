#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaycone.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"

class hkProcess;
class hkProcessContext;
class hkbCharacter;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbLookAtIkViewer : public hkbWorldViewerBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbLookAtIkViewer);
    hkbLookAtIkViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkbLookAtIkViewer();
    virtual void postGenerateCallback(hkbCharacter *, float);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer();
    virtual int getProcessTag();
    static const char *getName();
protected:
    static int m_tag;
    hkDisplayCone m_displayCone;
};
