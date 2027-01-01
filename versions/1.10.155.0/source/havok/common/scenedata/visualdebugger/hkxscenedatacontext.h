#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkprocesscontext.h"

class hkxScene;
struct hkContainerHeapAllocator;

class hkxSceneDataContextListener {
public:
    virtual ~hkxSceneDataContextListener();
    virtual void sceneAddedCallback(hkxScene *);
    virtual void sceneRemovedCallback(hkxScene *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkxSceneDataContextListener);
};

class hkxSceneDataContext : public hkReferencedObject, public hkProcessContext {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxSceneDataContext);
    hkxSceneDataContext();
    virtual ~hkxSceneDataContext();
    static void registerAllSceneDataViewers();
    virtual const char *getType();
    void addScene(hkxScene *);
    void removeScene(hkxScene *);
    const hkArray<hkxScene *, hkContainerHeapAllocator> &getScenes() const;
    void addListener(hkxSceneDataContextListener *);
    void removeListener(hkxSceneDataContextListener *);
    void addTextureSearchPath(const char *);
    void clearTextureSearchPaths();
    const hkArray<const char *, hkContainerHeapAllocator> &getTextureSearchPaths() const;
    void setAllowTextureMipmap(hkBool);
    bool getAllowTextureMipmap();
protected:
    hkArray<hkxScene *, hkContainerHeapAllocator> m_scenes;
    hkArray<hkxSceneDataContextListener *, hkContainerHeapAllocator> m_listeners;
    hkArray<const char *, hkContainerHeapAllocator> m_searchPaths;
    hkBool m_allowMipmap;
};
