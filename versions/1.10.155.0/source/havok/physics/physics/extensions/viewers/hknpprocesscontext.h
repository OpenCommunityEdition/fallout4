#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/physics/physics/extensions/viewers/hknpviewercolorscheme.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkProcess;
class hkTaskQueue;
class hkVisualDebugger;
class hknpProcessContextListener;
class hknpViewerColorScheme;
class hknpWorld;
struct hkContainerHeapAllocator;

class hknpProcessContextListener {
public:
    virtual ~hknpProcessContextListener();
    virtual void worldAddedCallback(hknpWorld *) = 0;
    virtual void worldRemovedCallback(hknpWorld *) = 0;
    virtual hkProcess * getProcess();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hknpProcessContext : public hkReferencedObject, public hkProcessContext {
public:
    static void registerAllProcesses();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpProcessContext();
    void setColorScheme(hknpViewerColorScheme *);
    hknpViewerColorScheme * getColorScheme();
    void addWorld(hknpWorld *);
    void removeWorld(hknpWorld *);
    int findWorld(hknpWorld *);
    int getNumWorlds();
    hknpWorld * getWorld(int);
    void addWorldListener(hknpProcessContextListener *);
    void removeWorldListener(hknpProcessContextListener *);
    const hkArray<hknpProcessContextListener *, hkContainerHeapAllocator> & getWorldListeners() const;
    hkArray<hknpProcessContextListener *, hkContainerHeapAllocator> & accessWorldListeners();
    void onWorldDestroyedSignal(hknpWorld *);
    virtual const char * getType();
    virtual void setOwner(hkVisualDebugger *);
protected:
    virtual ~hknpProcessContext();
    void addForInspection(hknpWorld *);
    void removeFromInspection(hknpWorld *);
public:
    hkArray<hknpWorld *, hkContainerHeapAllocator> m_worlds;  // 0xa0
    hkArray<hknpProcessContextListener *, hkContainerHeapAllocator> m_addListeners;  // 0xb0
    hknpViewerColorScheme * m_colorScheme;  // 0xc0
    hknpDefaultViewerColorScheme m_defaultColorScheme;  // 0xc8
    hkTaskQueue * m_taskQueue;  // 0xe8
};
