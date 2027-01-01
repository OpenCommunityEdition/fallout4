#include <intrin.h>
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/actorcause.h"

void ActorCause::DecRefCount() {
    if (!BSAtomicDecrement(iRefCount) && this) {
        this->~ActorCause();
        MemoryManager::Instance().Deallocate(this);
    }
}

void ActorCause::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&kOrigin), 12);
    apLoadGameBuffer->LoadData(&iActorCauseID, 4);
    apLoadGameBuffer->LoadFormID<Actor, BSUntypedPointerHandle<21, 5>>(hActor);
}
