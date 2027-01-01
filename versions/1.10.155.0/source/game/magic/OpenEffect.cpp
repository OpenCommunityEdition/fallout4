#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magictarget.h"
#include "game/magic/openeffect.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace { bool CheckOpenEffectTarget(ActiveEffectFactory::CheckTargetArgs &); }

namespace {

bool CheckOpenEffectTarget(ActiveEffectFactory::CheckTargetArgs &arArgs) {
    return arArgs.pTarget && arArgs.pTarget->GetTargetStatsObject() && !arArgs.pTarget->MagicTargetIsActor() &&
        (TESObjectREFR::IsReferenceFormType(DOOR_ID) || TESObjectREFR::IsReferenceFormType(CONT_ID));
}

ActiveEffectFactory::AutoAERegistrar openRegistrar(EffectArchetypes::OPEN, OpenEffect::Instantiate, 0, CheckOpenEffectTarget);

}  // namespace

OpenEffect::OpenEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) : ActiveEffect(apCaster, apSpell, apEffect) {}

void OpenEffect::Start() {
    TESObjectREFR *pTargetStatsObject = QTarget()->GetTargetStatsObject();
    if (pTargetStatsObject && !QTarget()->MagicTargetIsActor()) {
        REFR_LOCK *pLock = pTargetStatsObject->GetLock();
        LOCK_LEVEL eNumericValueToEnum = REFR_LOCK::NumericValueToEnum(static_cast<int>(GetMagnitude()));
        LOCK_LEVEL eNumericValueToEnum2 = REFR_LOCK::NumericValueToEnum(pTargetStatsObject->GetLockLevel());
        if (pLock && eNumericValueToEnum >= eNumericValueToEnum2)
            pTargetStatsObject->UnLock();
    }
}

ActiveEffect *OpenEffect::Instantiate(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect) {
    AutoMemContext memContext(MC_GAME_EFFECTS, true, __FILE__, __LINE__);
    return new OpenEffect(apCaster, apSpell, apEffect);
}
