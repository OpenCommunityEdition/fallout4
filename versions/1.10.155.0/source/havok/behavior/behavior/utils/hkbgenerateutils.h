#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

class hkJobQueue;
class hkThreadPool;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbSceneModifier;
struct hkContainerHeapAllocator;
struct hkbSceneCharacters;

struct hkbSceneCharacters {
    struct SceneCharacterInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkbCharacter * m_character;  // 0x0
        hkbGeneratorOutput * m_generatorOutput;  // 0x8
        hkbContext * m_context;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbSceneCharacters();
    hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> m_characterOutputs;  // 0x0
    hkArray<hkbSceneCharacters::SceneCharacterInfo *, hkContainerHeapAllocator> m_characterInfos;  // 0x10
    bool m_isPhysicsUpdated;  // 0x20
};

class hkbGenerateUtils {
public:
    static void generateMultiThreaded(hkbSceneCharacters &, hkJobQueue &, hkThreadPool &, bool);
    static void generateWithSceneModifiers(hkbSceneCharacters &, hkbSceneModifier **, int, float);
    static void generateMultiThreadedWithSceneModifiers(hkbSceneCharacters &, hkJobQueue &, hkThreadPool &, hkbSceneModifier **, int, float);
};
