#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/staggereffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formulas/combatformulas.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace {

ActiveEffectFactory::AutoAERegistrar staggerRegistrar(EffectArchetypes::STAGGER, StaggerEffect::Instantiate, 0, StaggerEffect::CheckTarget);

}  // namespace

StaggerEffect::StaggerEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

void StaggerEffect::Start() {
    Actor *pactor = QTarget()->GetTargetAsActor();
    if (pactor) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcaster(QCaster());
        pactor->Stagger(CombatFormulas::CalcStagger(spcaster, pactor, static_cast<int>(GetMagnitude())),
            static_cast<BGSAction *>(BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_STAGGER_START)), 0);
    }
}

ActiveEffect *StaggerEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new StaggerEffect(apCaster, apSpell, apEffect);
}
