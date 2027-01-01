#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "shared/ai/bgsscenefiller.h"

bool BGSSceneFillerData::MatchFunctor::operator()(const BGSSceneFillerData &arData, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahHandle) const {
    return arData.hActor == ahHandle;
}
