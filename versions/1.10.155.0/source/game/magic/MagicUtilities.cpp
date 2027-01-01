#include "bsmain/setting.h"
#include "game/magic/magicutilities.h"
#include "game/magic/magicutilities.local.h"
#include "game/misc/calendar.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"

extern SettingT<GameSettingCollection> fMagicLesserPowerCooldownTimer;

namespace {

CountActorValueEffects::CountActorValueEffects(const ActorValueInfo &arInfo) : pActorValue(&arInfo), bFound(false) {}

}  // namespace

MagicItemDataCollector::MagicItemDataCollector(MagicItem &arSpell) {
    fHighestArea = 0.0f;
    uiFlags = 0;
    pCostliestEffect = 0;
    pLargestAreaEffect = 0;
    bSummonsExtraLargeCreature = false;
    iHighestCost = -1;
    uiFlags = arSpell.GetFormTypeAsChar() == 33 ? 8 : 0;
}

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
