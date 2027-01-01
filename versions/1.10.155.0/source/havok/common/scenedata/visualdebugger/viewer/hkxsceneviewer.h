#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/scenedata/visualdebugger/hkxscenedatacontext.h"
#include "havok/common/visualize/hkprocess.h"

class hkDisplayGeometryBuilder;
class hkProcessContext;
class hkxScene;
class hkxSceneDataContext;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkxSceneViewer : public hkReferencedObject, public hkProcess, public hkxSceneDataContextListener {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxSceneViewer);
    static hkProcess *create(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &);
    static void registerViewer();
    virtual int getProcessTag();
    static const char *getName() { return "Scene Data"; }
    hkxSceneViewer(hkxSceneDataContext *);
    virtual ~hkxSceneViewer();
    virtual void sceneAddedCallback(hkxScene *);
    virtual void sceneRemovedCallback(hkxScene *);
    virtual void init();
protected:
    static int m_tag;
    hkxSceneDataContext *m_context;
    hkDisplayGeometryBuilder *m_displayGeometryBuilder;
};
