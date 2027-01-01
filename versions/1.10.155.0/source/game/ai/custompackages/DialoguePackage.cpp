#include <intrin.h>
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "game/ai/actor.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/custompackages/dialoguepackage.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/package.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

DialoguePackage::~DialoguePackage() {
    if (this == pPlayer->pClosestConversation)
        pPlayer->pClosestConversation = 0;
    if (this == pPlayer->GetImportantConversationRunning())
        pPlayer->SetImportantConversationRunning(0);
    hActor = 0;
    hTargetActor = 0;
}

void DialoguePackage::Copy(TESForm *apCopy) {
    TESForm::Copy(apCopy);
}

void DialoguePackage::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESPackage::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hActor, 0);
    apSaveGameBuffer->SaveFormID(hTargetActor, 0);
    apSaveGameBuffer->SaveFormID(hGenericSecondLoc, 0);
    apSaveGameBuffer->SaveData(&bActorHeadTrack, sizeof(bActorHeadTrack), 0);
    apSaveGameBuffer->SaveData(&bCreatedPack, sizeof(bCreatedPack), 0);
}

void DialoguePackage::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESPackage::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadFormID(hTargetActor);
    apLoadGameBuffer->LoadFormID(hGenericSecondLoc);
    apLoadGameBuffer->LoadData(&bActorHeadTrack, 1);
    apLoadGameBuffer->LoadData(&bCreatedPack, 1);
}

void DialoguePackage::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::InitLoadGame(apLoadGameBuffer);
}

bool DialoguePackage::IsPackageOwner(Actor *apOwner) {
    Actor *resolved = 0;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, *reinterpret_cast<NiPointer<Actor> *>(&resolved));
    bool matches = resolved == apOwner;
    if (resolved)
        resolved->DecRefCount();
    return matches;
}
