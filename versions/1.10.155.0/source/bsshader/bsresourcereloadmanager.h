#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstlist.h"
#include "bscore/bstsingleton.h"
#include "bsresource/bsresourceid.h"
#include "bsshader/bsdirectorymonitor.h"
#include "bssystem/bsfixedstring.h"

class BSResourceReloadManager;
class BSShaderData;
class NiAVObject;
template <class T> class BSTListHeapAllocator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BSResourceReloadManager : public BSTSingletonSDM<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct MaterialReloadData {
        MaterialReloadData(const BSFixedString & aMaterialPath);
        MaterialReloadData();
        BSFixedString MaterialPath;  // 0x0
        BSResource::ID MaterialResID;  // 0x8
        BSShaderData * pShaderData;  // 0x18
    };
    BSResourceReloadManager();
    ~BSResourceReloadManager();
    void Initialize();
    void Shutdown();
    void Update(NiAVObject * apWorldRoot);
private:
    void RegisterTextureForReload(const char * apTexturePath);
    void RegisterMaterialForReload(const char * apMaterialPath);
    void ApplyMaterial(NiAVObject * apObject);
    BSTList<BSFixedString, BSTListHeapAllocator> PendingTextures;  // 0x8
    BSTList<BSResourceReloadManager::MaterialReloadData, BSTListHeapAllocator> PendingMaterials;  // 0x10
    BSDirectoryMonitor TextureDirectoryMonitor;  // 0x18
    BSDirectoryMonitor MaterialDirectoryMonitor;  // 0x20
    BSSpinLock ListLock;  // 0x28
};
