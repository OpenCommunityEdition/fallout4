#include "shared/magic/spellitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/gameplay/teswordofpower.h"

SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV1("fShoutRumbleBigMotorFrequencyV1", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV1("fShoutRumbleBigMotorDurationV1", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV2("fShoutRumbleBigMotorFrequencyV2", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV2("fShoutRumbleBigMotorDurationV2", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV3("fShoutRumbleBigMotorFrequencyV3", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV3("fShoutRumbleBigMotorDurationV3", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV1("fShoutRumbleSmallMotorFrequencyV1", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV1("fShoutRumbleSmallMotorDurationV1", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV2("fShoutRumbleSmallMotorFrequencyV2", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV2("fShoutRumbleSmallMotorDurationV2", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV3("fShoutRumbleSmallMotorFrequencyV3", 0.0f);
SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV3("fShoutRumbleSmallMotorDurationV3", 0.0f);

TESShout::~TESShout() {}

SpellItem *TESShout::GetSpell(TESWordOfPower *apWord) const {
    if (apWord) {
        for (unsigned int i = 0; i < 3; ++i) {
            if (pVariationsA[i].pWord == apWord)
                return pVariationsA[i].pSpell;
        }
    }
    return 0;
}

void TESShout::SetEquipSlot(BGSEquipSlot *apEquipSlot) {}

bool TESShout::HasSpell(SpellItem *apSpell) const {
    return pVariationsA[0].pSpell == apSpell || pVariationsA[1].pSpell == apSpell || pVariationsA[2].pSpell == apSpell;
}

void TESShout::Preload() {
    for (unsigned int i = 0; i < 3; ++i) {
        if (pVariationsA[i].pSpell)
            pVariationsA[i].pSpell->Preload();
    }
}

void TESShout::Unload() {
    for (unsigned int i = 0; i < 3; ++i) {
        if (pVariationsA[i].pSpell)
            pVariationsA[i].pSpell->Unload(true);
    }
}
