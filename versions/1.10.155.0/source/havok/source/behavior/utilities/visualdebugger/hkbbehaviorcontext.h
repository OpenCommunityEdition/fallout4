#pragma once
#include "havok/behavior/behavior/world/hkbworldlistener.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkVisualDebugger;
class hkbAssetLoader;
class hkbBehaviorContextWorldListener;
class hkbCharacter;
class hkbCharacterDebugData;
class hkbSkinLoader;
class hkbWorld;
struct hkContainerHeapAllocator;

class hkbBehaviorContextWorldListener {
public:
    virtual ~hkbBehaviorContextWorldListener();
    virtual void worldAddedCallback(hkbWorld *);
    virtual void worldRemovedCallback(hkbWorld *);
    virtual void characterAddedToContextCallback(hkbCharacter *);
    virtual void characterRemovedFromContextCallback(hkbCharacter *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkbBehaviorContext : public hkReferencedObject, public hkbWorldListener, public hkProcessContext {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbBehaviorContext(hkbAssetLoader *, hkbSkinLoader *);
    virtual ~hkbBehaviorContext();
    static void registerAllBehaviorViewers();
    static void addDefaultViewers(hkVisualDebugger *);
    virtual const char * getType();
    void addWorld(hkbWorld *);
    void removeWorld(hkbWorld *);
    const hkArray<hkbWorld *, hkContainerHeapAllocator> & getWorlds() const;
    hkbCharacterDebugData * getDebugData(hkbCharacter *) const;
    void discardDebugData(hkbCharacter *);
    hkbAssetLoader * getAssetLoader();
    hkbSkinLoader * getSkinLoader();
    virtual void characterAddedCallback(hkbCharacter *);
    virtual void characterRemovedCallback(hkbCharacter *);
    virtual void worldDeletedCallback(hkbWorld *);
    void addWorldListener(hkbBehaviorContextWorldListener *);
    void removeWorldListener(hkbBehaviorContextWorldListener *);
    hkbCharacter * findCharacter(unsigned __int64);
    static const unsigned int Purple;
    static const unsigned int Red;
    static const unsigned int Blue;
    static const unsigned int Brown;
    static const unsigned int Orange;
    static const unsigned int Green;
    static const unsigned int Black;
    static const unsigned int Gray;
protected:
    hkArray<hkbWorld *, hkContainerHeapAllocator> m_worlds;  // 0xa8
    hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator> m_characterDebugData;  // 0xb8
    hkArray<hkbBehaviorContextWorldListener *, hkContainerHeapAllocator> m_listeners;  // 0xc8
    hkRefPtr<hkbAssetLoader> m_assetLoader;  // 0xd8
    hkRefPtr<hkbSkinLoader> m_skinLoader;  // 0xe0
};
