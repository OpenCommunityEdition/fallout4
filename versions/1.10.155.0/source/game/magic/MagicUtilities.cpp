#include "bsmain/setting.h"
#include "game/magic/magicutilities.local.h"
#include "game/misc/calendar.h"
#include "shared/ai/actorvalue.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fMagicLesserPowerCooldownTimer;

namespace {

CountActorValueEffects::CountActorValueEffects(const ActorValueInfo &arInfo) : pActorValue(&arInfo), bFound(false) {}

}  // namespace

namespace MagicUtilities {

float GetCooldownTimer(const MagicItem *apSpell) {
    if (apSpell) {
        MagicSystem::SpellType eSpellType = apSpell->GetSpellType();
        switch (eSpellType) {
        case MagicSystem::LESSER_POWER:
            return fMagicLesserPowerCooldownTimer.Float();
        case MagicSystem::POWER:
            return 3600.0f / Calendar::QInstance().GetTimeScale() * 24.0f;
        }
        return 0.0f;
    } else {
        return 0.0f;
    }
}

float GetImmunityThreshold() {
    return 1000000.0f;
}

}  // namespace MagicUtilities
