#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/commandsummonedeffect.local.h"
#include "game/magic/magictarget.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/handlemanager.h"

namespace ActiveEffectFactory { bool CheckTargetLevelMagnitude(int aiTargetLevel, ActiveEffectFactory::CheckTargetArgs &arArgs); }
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace { bool CheckCommandSummonedTarget(ActiveEffectFactory::CheckTargetArgs &); }

namespace {

bool CheckCommandSummonedTarget(ActiveEffectFactory::CheckTargetArgs &arArgs) {
    if (arArgs.pTarget) {
        Actor *ptargetActor = arArgs.pTarget->GetTargetAsActor();
        if (ptargetActor && ActiveEffectFactory::CheckTargetLevelMagnitude(ptargetActor->GetLevel(), arArgs)) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,
                HandleManager> > spcommander(ptargetActor->GetCommandingActor());
            return spcommander && spcommander != arArgs.pCaster;
        }
    }
    return false;
}

ActiveEffectFactory::AutoAERegistrar commandSummonedRegistrar(EffectArchetypes::COMMAND_SUMMONED, CommandSummonedEffect::Instantiate, 0,
    CheckCommandSummonedTarget);

}  // namespace

CommandSummonedEffect::CommandSummonedEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell,
                                             apEffect) {}

ActiveEffect *CommandSummonedEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new CommandSummonedEffect(apCaster, apSpell, apEffect);
}
