#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/physics/physics/extensions/viewers/hknpviewercolorscheme.h"

class hkProcess;
class hkTaskQueue;
class hkVisualDebugger;
class hknpProcessContextListener;
class hknpViewerColorScheme;
class hknpWorld;
struct hkContainerHeapAllocator;

class hknpProcessContextListener {
public:
    virtual ~hknpProcessContextListener() {}
    virtual void worldAddedCallback(hknpWorld *) = 0;
    virtual void worldRemovedCallback(hknpWorld *) = 0;
    virtual hkProcess *getProcess() { return 0; }
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpProcessContextListener);
};

class hknpProcessContext : public hkReferencedObject, public hkProcessContext {
public:
    static void registerAllProcesses();
    HK_DECLARE_CLASS_ALLOCATOR(hknpProcessContext);
    hknpProcessContext();
    void setColorScheme(hknpViewerColorScheme *);
    hknpViewerColorScheme *getColorScheme() { return m_colorScheme; }
    void addWorld(hknpWorld *);
    void removeWorld(hknpWorld *);
    int findWorld(hknpWorld *);
    int getNumWorlds() { return m_worlds.getSize(); }
    hknpWorld *getWorld(int);
    void addWorldListener(hknpProcessContextListener *);
    void removeWorldListener(hknpProcessContextListener *);
    const hkArray<hknpProcessContextListener *, hkContainerHeapAllocator> &getWorldListeners() const;
    hkArray<hknpProcessContextListener *, hkContainerHeapAllocator> &accessWorldListeners();
    void onWorldDestroyedSignal(hknpWorld *);
    virtual const char *getType() { return "Physics"; }
    virtual void setOwner(hkVisualDebugger *);
protected:
    virtual ~hknpProcessContext() {}
    void addForInspection(hknpWorld *);
    void removeFromInspection(hknpWorld *);
public:
    hkArray<hknpWorld *, hkContainerHeapAllocator> m_worlds;
    hkArray<hknpProcessContextListener *, hkContainerHeapAllocator> m_addListeners;
    hknpViewerColorScheme *m_colorScheme;
    hknpDefaultViewerColorScheme m_defaultColorScheme;
    hkTaskQueue *m_taskQueue;
};
