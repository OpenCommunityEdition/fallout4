#include "bscore/bscoremath.h"
#include "bsmain/setting.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "game/magic/scripteffect.h"
#include "game/magic/slowtimeeffect.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> sMagicSlowTimeNoRecast;
namespace { bool TimeNotAlreadySlowed(MagicCaster *, MagicItem *, EffectItem *, unsigned int &); }
namespace { bool TargetIsPlayer(ActiveEffectFactory::CheckTargetArgs &); }

namespace {

bool TargetIsPlayer(ActiveEffectFactory::CheckTargetArgs &arArgs) {
    MagicTarget *pMagicTarget = arArgs.pTarget;
    if (pMagicTarget) {
        if (pMagicTarget->GetTargetAsActor()) {
            if (arArgs.pTarget->GetTargetAsActor()->QIsPlayer())
                return true;
        }
    }
    return false;
}

ActiveEffectFactory::AutoAERegistrar slowtimeRegistrar(EffectArchetypes::SLOW_TIME, SlowTimeEffect::Instantiate, TimeNotAlreadySlowed,
    TargetIsPlayer);

}  // namespace

const char *SlowTimeEffect::GetNoRecastString() {
    return sMagicSlowTimeNoRecast.String();
}

void SlowTimeEffect::EvaluateConditions(float afTimeDelta, bool abForceUpdate) {
    if (ShouldBlockEffect) {
        SetConditionStatus(COND_FALSE);
        return;
    }
    ActiveEffect::EvaluateConditions(afTimeDelta, abForceUpdate);
}

void SlowTimeEffect::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ScriptEffect::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->GetVersion() >= 12) {
        int iValue = 0;
        apLoadGameBuffer->LoadDataEndian(&iValue, 4, 4);
        CurrUpdateStatus = iValue;
    }
}
