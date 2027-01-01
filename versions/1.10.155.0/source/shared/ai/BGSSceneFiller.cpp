#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsscenefiller.h"

void BGSSceneFillerData::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID<Actor, BSUntypedPointerHandle<21, 5>>(hActor);
    LastOnScreenTime.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&bSuspended, 1);
}

bool BGSSceneFillerData::MatchFunctor::operator()(const BGSSceneFillerData &arData,
                                                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahHandle) const {
    return arData.hActor == ahHandle;
}

void BGSSceneFillerSingleton::RegisterSceneFiller(Actor &arActor) {
}

void BGSSceneFillerSingleton::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    unsigned int saveGameArrayCount = apLoadGameBuffer->LoadVariableSizedValue();
    SceneFillers.SetSize(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop)
        SceneFillers[arrayLoop].LoadGame(apLoadGameBuffer);
    SceneFillers.Clear(true);
}

void BGSSceneFillerSingleton::Revert(BGSLoadGameBuffer *) {
    SceneFillers.Clear(true);
}
