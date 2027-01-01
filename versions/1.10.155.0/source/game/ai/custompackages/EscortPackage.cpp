#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/custompackages/escortpackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/ai/package.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"

EscortActorPackageData::EscortActorPackageData() {
    hActor = BSUntypedPointerHandle<21, 5>::hNull;
    pPackage = 0;
    pPackageData = 0;
}

void EscortActorPackageData::RemoveEscortedActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) {
    EscortedActors.Remove(ahActor, 0, 0);
}

void EscortActorPackageData::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveFormID(pPackage, 0);
}

void EscortActorPackageData::LoadGame(ActorPackageLoadFormBuffer *apCustomLoadGameBuffer) {
    BGSLoadFormBuffer *apLoadGameBuffer = apCustomLoadGameBuffer->pBuffer;
    apLoadGameBuffer->LoadFormID(pPackage);
    pPackageData = pPackage ? pPackage->GetEscortPackageData() : 0;
    Actor *reference = apLoadGameBuffer->GetActor();
    if (reference && !reference->QRefCount()) {
        hActor = BSUntypedPointerHandle<21, 5>::hNull;
    } else {
        BSPointerHandle<Actor> handle = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(reference);
        hActor = handle;
    }
}
