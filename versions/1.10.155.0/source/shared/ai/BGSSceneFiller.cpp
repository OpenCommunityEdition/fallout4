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
