#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclClothContextWorldListener;
class hclWorld;
struct hkContainerHeapAllocator;

class hclClothContextWorldListener {
public:
    virtual ~hclClothContextWorldListener();
    virtual void worldAddedCallback(hclWorld *) = 0;
    virtual void worldRemovedCallback(hclWorld *) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hclClothContext : public hkReferencedObject, public hkProcessContext {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclClothContext();
    virtual ~hclClothContext();
    static void registerAllClothProcesses();
    virtual const char * getType();
    void addWorld(hclWorld *);
    void removeWorld(hclWorld *);
    int getNumWorlds();
    hclWorld * getWorld(int);
    void addContextWorldListener(hclClothContextWorldListener *);
    void removeContextWorldListener(hclClothContextWorldListener *);
protected:
    hkArray<hclWorld *, hkContainerHeapAllocator> m_worlds;  // 0xa0
    hkArray<hclClothContextWorldListener *, hkContainerHeapAllocator> m_activeListeners;  // 0xb0
};
