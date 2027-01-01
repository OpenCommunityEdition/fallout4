#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkStringBuf;
class hkbAnimationBindingSet;
class hkbAssetLoader;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbPhysicsInterface;
class hkbProjectData;
class hkbRagdollInterface;
class hkbScriptAssetLoader;
class hkbSymbolLinker;
class hkbWorld;
class hkpWorld;
struct hkContainerHeapAllocator;
template <class T, class U> class hkStringMap;
template <class T> class hkArrayBase;

class hkbProjectAssetManager : public hkReferencedObject {
public:
    enum AssetManagementMode {
        ASSET_MANAGEMENT_AUTO,
        ASSET_MANAGEMENT_MANUAL,
        ASSET_MANAGEMENT_DEFAULT = 0,
    };
    struct CharacterInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        CharacterInfo();
        hkRefPtr<hkbCharacterSetup> m_characterSetup;  // 0x0
        hkRefPtr<hkbRagdollInterface> m_ragdollInterface;  // 0x8
        hkStringPtr m_projectName;  // 0x10
    };
    struct AnimationBindingSetInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkArray<hkbCharacter *, hkContainerHeapAllocator> m_characters;  // 0x0
        hkbProjectAssetManager::CharacterInfo * m_characterInfo;  // 0x10
    };
    struct ProjectDependencies {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkArray<hkStringPtr, hkContainerHeapAllocator> m_dependentFiles;  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbProjectAssetManager(hkbAssetLoader *, hkpWorld *, hkbProjectAssetManager::AssetManagementMode);
    hkbProjectAssetManager(hkbAssetLoader *, hkbPhysicsInterface *, hkbProjectAssetManager::AssetManagementMode);
    virtual ~hkbProjectAssetManager();
    hkBool loadProject(const char *);
    void linkCharacter(const char *, hkbWorld *);
    void linkBehavior(const char *, hkbWorld *);
    void linkAll(hkbWorld *);
    void linkAll(hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *, hkbSymbolLinker *);
    hkbCharacter * createCharacter(const char *, hkbWorld *, int, const hkStringMap<int, hkContainerHeapAllocator> *, const hkStringMap<int, hkContainerHeapAllocator> *, const hkArrayBase<const char *> *, hkbAnimationBindingSet *);
    hkbCharacter * createCharacter(const char *, const char *, const char *, hkbWorld *, int, const hkStringMap<int, hkContainerHeapAllocator> *, const hkStringMap<int, hkContainerHeapAllocator> *, const hkArrayBase<const char *> *, hkbAnimationBindingSet *);
    hkbProjectData * findProjectData(const char *) const;
    const hkbCharacterData * findCharacterData(const char *) const;
    const hkbCharacterSetup * findCharacterSetup(const char *) const;
    hkbBehaviorGraph * findBehavior(const char *) const;
    void getDependentResources(const char *, hkArray<hkStringPtr, hkContainerHeapAllocator> &) const;
    hkbAssetLoader * accessAssetLoader() const;
    void setAssetLoader(hkbAssetLoader *);
    hkbScriptAssetLoader * accessScriptAssetLoader() const;
    void setScriptAssetLoader(hkbScriptAssetLoader *);
    void loadAnimations(hkbCharacter &, const hkArrayBase<const char *> *, const hkStringMap<int, hkContainerHeapAllocator> *, const hkArrayBase<hkbCharacter *> *);
    void loadAnimations(const char *, const hkArrayBase<const char *> *, const hkStringMap<int, hkContainerHeapAllocator> *, const hkArrayBase<hkbCharacter *> *);
    void unloadAnimations(hkbCharacter &, const hkArrayBase<const char *> *, const hkArrayBase<hkbCharacter *> *);
    void unloadAnimations(const char *, const hkArrayBase<const char *> *, const hkArrayBase<hkbCharacter *> *);
    void clearAssets();
    static void getFullNormalizedPath(const char *, const char *, hkStringBuf &);
    static bool isPathAbsolute(const char *);
    hkbPhysicsInterface * getPhysicsInterface() const;
    void setPhysicsInterface(hkbPhysicsInterface *);
private:
    void init(hkbAssetLoader *, hkbPhysicsInterface *, hkbProjectAssetManager::AssetManagementMode);
    void loadOrUnloadAnimationsInternal(hkBool, const hkbProjectData *, const hkbCharacterSetup *, hkbAnimationBindingSet *, const hkArrayBase<const char *> *, const hkStringMap<int, hkContainerHeapAllocator> *, const hkArrayBase<hkbCharacter *> *);
    void unloadCharacterInstanceInternal(hkbCharacter *);
    hkbProjectAssetManager::AnimationBindingSetInfo * getAnimationBindingSetInfo(hkbAnimationBindingSet *);
    hkbProjectAssetManager::AnimationBindingSetInfo * accessAnimationBindingSetInfo(hkbAnimationBindingSet *, hkbProjectAssetManager::CharacterInfo *);
    void unlinkBehavior(hkbBehaviorGraph *);
    hkStorageStringMap<hkbProjectData *, hkContainerHeapAllocator> m_projectDatas;  // 0x10
    hkStorageStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> m_behaviorGraphs;  // 0x28
    hkStorageStringMap<hkbProjectAssetManager::CharacterInfo *, hkContainerHeapAllocator> m_characterInfos;  // 0x40
    hkPointerMap<const hkbAnimationBindingSet *, hkbProjectAssetManager::AnimationBindingSetInfo *, hkContainerHeapAllocator> m_animationBindingSetInfos;  // 0x58
    hkRefPtr<hkbAssetLoader> m_behaviorAssetLoader;  // 0x68
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;  // 0x70
    hkPointerMap<void *, int, hkContainerHeapAllocator> m_animationAssetsToLoadCountMap;  // 0x78
    hkEnum<hkbProjectAssetManager::AssetManagementMode, signed char> m_managementMode;  // 0x88
    hkStorageStringMap<hkbProjectAssetManager::ProjectDependencies *, hkContainerHeapAllocator> m_projectDependencies;  // 0x90
    hkRefPtr<hkbScriptAssetLoader> m_scriptLoader;  // 0xa8
};
