#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/utilities/visualdebugger/viewer/hkbworldviewerbase.h"

class hkProcess;
class hkProcessContext;
class hkQsTransformf;
class hkbCharacter;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbDockingViewer : public hkbWorldViewerBase {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbDockingViewer);
    hkbDockingViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    virtual ~hkbDockingViewer();
    virtual void postGenerateCallback(hkbCharacter *, float);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer();
    virtual int getProcessTag() { return m_tag; }
    static const char *getName() { return "Behavior Docking"; }
protected:
    void displayTarget(const hkQsTransformf &, const char *, float, unsigned int);
    static int m_tag;
    float m_size;
    int m_id;
    hkVector4f m_modelForward;
    hkVector4f m_modelUp;
};
