#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/ai/detection/detectionlistener.h"
#include "game/ai/playercharacter.h"
#include "game/magic/activeeffect.h"
#include "game/magic/disguiseeffect.local.h"
#include "game/magic/magictarget.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"

extern NiPointer<PlayerCharacter> pPlayer;
extern __declspec(thread) MEM_CONTEXT etMemContextS;

DisguiseEffect::DisguiseEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect),
                               eState(DES_INITIATE) {}

void DisguiseEffect::DetectionChecker::InvalidateStoredEffect() {
    pDisguiseEffect = 0;
}

DisguiseEffect::InitiatePlayerDetectionFunctor::InitiatePlayerDetectionFunctor(DetectionListener *apListener) : pListener(apListener) {}

namespace {

ActiveEffectFactory::AutoAERegistrar disguiseRegistrar(EffectArchetypes::DISGUISE, DisguiseEffect::Instantiate, 0,
    DisguiseEffect::CheckTarget);

}  // namespace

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

ActiveEffect *DisguiseEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    DisguiseEffect *pDisguiseEffect = new DisguiseEffect(apCaster, apSpell, apEffect);
    pDisguiseEffect->InitiateDetectionCheck();
    return pDisguiseEffect;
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
