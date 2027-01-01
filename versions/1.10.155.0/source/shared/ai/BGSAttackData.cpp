#include <intrin.h>
#include <string.h>
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatHitConeAngle;

AttackData::AttackData() : fDamageMult(1.0f), fAttackChance(1.0f), pAttackSpell(0), uiFlags(0), fAttackAngle(0.0f),
                       fStrikeAngle(fCombatHitConeAngle.Float()), iStaggerOffset(0), pAttackType(0), fKnockdown(0.0f), fRecoveryTime(0.0f),
                       fActionPointsMult(1.0f) {}

void BGSAttackData::Copy(BGSAttackData *apCopy, TESForm *apOwner) {
    Event = apCopy->Event;
    BSmemcpy(&Data, 56, &apCopy->Data, 56);
    pWeaponEquipSlot = apCopy->pWeaponEquipSlot;
    pRequiredEquipSlot = apCopy->pRequiredEquipSlot;
}

bool BGSAttackData::Compare(BGSAttackData *apCompare) {
    bool bdifferent = false;
    if (operator!=(Event, apCompare->Event)) {
        bdifferent = true;
    } else if (memcmp(&Data, &apCompare->Data, 56)) {
        bdifferent = true;
    } else if (pWeaponEquipSlot != apCompare->pWeaponEquipSlot) {
        bdifferent = true;
    } else if (pRequiredEquipSlot != apCompare->pRequiredEquipSlot)
        bdifferent = true;
    return bdifferent;
}

BGSAttackDataMap::BGSAttackDataMap() : pDefaultDataRace(0) {}

BGSAttackDataMap::~BGSAttackDataMap() {
    Clear();
}

#ifdef BETAVERSION
BGSAttackDataMap::ATTACK_TYPE BGSAttackDataMap::CheckAttackEvent(const char *apEvent) {
    if (!BSstrnicmp(apEvent, "melee", 5))
        return ATTACK;
    return static_cast<BGSAttackDataMap::ATTACK_TYPE>(!BSstrnicmp(apEvent, "syncAttack", 10) ? 5 : 0);
}
#endif

namespace BGSAttackDataUtils {

#ifdef BETAVERSION
bool IsCombatEvent(const char *apEventName) {
    int iValue;
    if (!BSstrnicmp(apEventName, "melee", 5)) {
        iValue = 1;
    } else if (!BSstrnicmp(apEventName, "syncAttack", 10))
        iValue = 5;
    else
        iValue = 0;
    return iValue != 0;
}
#endif

}  // namespace BGSAttackDataUtils
