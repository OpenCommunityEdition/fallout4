#include "bsmain/setting.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatHitConeAngle;

AttackData::AttackData() : fDamageMult(1.0f), fAttackChance(1.0f), pAttackSpell(0), uiFlags(0), fAttackAngle(0.0f), fStrikeAngle(fCombatHitConeAngle.Float()), iStaggerOffset(0), pAttackType(0), fKnockdown(0.0f), fRecoveryTime(0.0f), fActionPointsMult(1.0f) {}
