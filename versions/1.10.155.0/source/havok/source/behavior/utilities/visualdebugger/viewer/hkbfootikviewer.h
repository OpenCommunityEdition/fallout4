#pragma once
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"

class hkProcess;
class hkProcessContext;
class hkbCharacter;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbFootIkViewer : public hkbWorldViewerBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbFootIkViewer);
    hkbFootIkViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkbFootIkViewer();
    virtual void postGenerateCallback(hkbCharacter *, float);
    static hkProcess * create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer();
    virtual int getProcessTag();
    static const char * getName();
    static float m_fBehaviorToVDBScaleS;
protected:
    static int m_tag;
};
