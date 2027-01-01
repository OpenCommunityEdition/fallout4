#include "game/ai/actor.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/playercharacter.h"
#include "game/magic/activeeffect.h"
#include "game/magic/disguiseeffect.local.h"
#include "game/magic/magictarget.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern NiPointer<PlayerCharacter> pPlayer;

DisguiseEffect::DisguiseEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect),
                               eState(DES_INITIATE) {}

void DisguiseEffect::DetectionChecker::InvalidateStoredEffect() {
    pDisguiseEffect = 0;
}

DisguiseEffect::InitiatePlayerDetectionFunctor::InitiatePlayerDetectionFunctor(DetectionListener *apListener) : pListener(apListener) {}

void DisguiseEffect::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    ActiveEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
}

void DisguiseEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ActiveEffect::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&eState, 4, 4);
}

void DisguiseEffect::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ActiveEffect::FinishLoadGame(apLoadGameBuffer);
    if (eState >= DES_INITIATE && eState <= DES_WAITING)
        InitiateDetectionCheck();
}

void DisguiseEffect::Start() {
    if (QTarget()) {
        Actor *pTargetAsActor = QTarget()->GetTargetAsActor();
        if (pTargetAsActor) {
            pPlayer->SetAssumedIdentity(pTargetAsActor);
            if (pTargetAsActor->IsInCombatWithActor(pPlayer))
                pTargetAsActor->StopCombat();
        }
    }
}

void DisguiseEffect::Finish() {
    if (QTarget())
        pPlayer->ClearAssumedIdentity(QTarget()->GetTargetAsActor());
}
