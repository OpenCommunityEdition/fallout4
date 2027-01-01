#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothContextWorldListener;
class hclWorld;
struct hkContainerHeapAllocator;

class hclClothContextWorldListener {
public:
    virtual ~hclClothContextWorldListener() {}
    virtual void worldAddedCallback(hclWorld *) = 0;
    virtual void worldRemovedCallback(hclWorld *) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclClothContextWorldListener);
};

class hclClothContext : public hkReferencedObject, public hkProcessContext {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclClothContext);
    hclClothContext();
    virtual ~hclClothContext() {
        for (int i = m_worlds.getSize() - 1; i >= 0; i--)
            removeWorld(m_worlds[i]);
    }
    static void registerAllClothProcesses();
    virtual const char * getType() { return "cloth"; }
    void addWorld(hclWorld *);
    void removeWorld(hclWorld *);
    int getNumWorlds() { return m_worlds.getSize(); }
    hclWorld * getWorld(int);
    void addContextWorldListener(hclClothContextWorldListener *);
    void removeContextWorldListener(hclClothContextWorldListener *);
protected:
    hkArray<hclWorld *, hkContainerHeapAllocator> m_worlds;  // 0xa0
    hkArray<hclClothContextWorldListener *, hkContainerHeapAllocator> m_activeListeners;  // 0xb0
};
