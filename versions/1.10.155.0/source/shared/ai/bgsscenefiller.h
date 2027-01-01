#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSSceneFillerData;
class BGSSceneFillerSingleton;
class BSTArrayHeapAllocator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;

class BGSSceneFillerData {
public:
    struct MatchFunctor {
        bool operator()(const BGSSceneFillerData & arData, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahHandle) const;
    };
    BGSSceneFillerData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float, bool);
    BGSSceneFillerData() : hActor(BSUntypedPointerHandle<21, 5>::hNull), LastOnScreenTime(0.0f), bSuspended(false) {}
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    AITimeStamp LastOnScreenTime;  // 0x4
    bool bSuspended;  // 0x8
};

class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    void RegisterSceneFiller(Actor & arActor);
    void UnRegisterSceneFiller(Actor & arActor);
    void UpdateSceneFillers();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
private:
    BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator> SceneFillers;  // 0x8
};
