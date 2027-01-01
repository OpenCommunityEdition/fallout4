#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/magic/activeeffect.h"
#include "game/magic/lighteffect.h"
#include "game/magic/lighteffect.local.h"
#include "game/magic/magictarget.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"

extern NiPointer<PlayerCharacter> pPlayer;
extern __declspec(thread) MEM_CONTEXT etMemContextS;

LightEffect::LightEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {
    spPointLight = 0;
}

void LightEffect::Start() {}

void LightEffect::Finish() {
    DetachLight();
    if (QTarget()) {
        Actor *pTargetAsActor = QTarget()->GetTargetAsActor();
        if (pTargetAsActor)
            AttachBestLightEffect(pTargetAsActor);
    }
    if (QSpell()->GetDelivery() != MagicSystem::SELF)
        pPlayer->SetLightTarget(0);
}

namespace {

AttachLightHitEffectVisitor::AttachLightHitEffectVisitor(NiAVObject *apRoot) : pRoot(apRoot), pNode(0), bAllAttached(true) {}

NiAVObject *AttachLightHitEffectVisitor::QNode() {
    return pNode;
}

bool AttachLightHitEffectVisitor::QAllAttached() const {
    return bAllAttached;
}

}  // namespace

ActiveEffect *LightEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new LightEffect(apCaster, apSpell, apEffect);
}

void LightEffect::FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ActiveEffect::FinishLoadGame(apLoadGameBuffer);
    Start();
}

void LightEffect::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    ActiveEffect::Revert(apLoadGameBuffer);
    DetachLight();
}
