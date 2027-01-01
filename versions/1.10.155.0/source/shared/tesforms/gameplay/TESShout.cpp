#include <string.h>
#include "bscore/bstsingleton.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsrumble.h"
#include "bsmain/setting.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/gameplay/teswordofpower.h"
#include "shared/tesforms/objects/tesobject.h"

extern SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV1;
extern SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV2;
extern SettingT<GameSettingCollection> fShoutRumbleBigMotorDurationV3;
extern SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV1;
extern SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV2;
extern SettingT<GameSettingCollection> fShoutRumbleBigMotorFrequencyV3;
extern SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV1;
extern SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV2;
extern SettingT<GameSettingCollection> fShoutRumbleSmallMotorDurationV3;
extern SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV1;
extern SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV2;
extern SettingT<GameSettingCollection> fShoutRumbleSmallMotorFrequencyV3;
namespace Rumble { void AddDiscreteRumble(Rumble::RUMBLE_TYPE aeType, float afIntensity, float afTime); }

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

TESShout::TESShout() {
    SetFormType(SHOU_ID);
}

TESShout::~TESShout() {}

TESShout::VariationID TESShout::GetHighestUnlockedVariation() const {
    int ivariation = 0;
    for (; ivariation < 3; ++ivariation) {
        if (pVariationsA[ivariation].pWord && !pVariationsA[ivariation].pWord->GetUnlocked())
            break;
    }
    return static_cast<TESShout::VariationID>(ivariation - 1);
}

TESShout::VariationID TESShout::GetHighestVariation() const {
    for (int i = 2; i >= 0; --i) {
        if (pVariationsA[i].IsValid())
            return static_cast<VariationID>(i);
    }
    return SHOUT_VARIATION_ONE;
}

TESShout::VariationID TESShout::GetLowestVariation() const {
    VariationID eresult = SHOUT_VARIATION_ONE;
    for (int i = 0; i < 3; ++i) {
        if (pVariationsA[i].IsValid())
            break;
        ++eresult;
    }
    return eresult;
}

bool TESShout::GetKnown() const {
    for (unsigned int i = 0; i < 3; ++i) {
        if (pVariationsA[i].pWord)
            return ((pVariationsA[i].pWord->GetFormFlags() & 0x10000)) ? true : false;
    }
    return false;
}

SpellItem *TESShout::GetSpell(TESWordOfPower *apWord) const {
    if (apWord) {
        for (unsigned int i = 0; i < 3; ++i) {
            if (pVariationsA[i].pWord == apWord)
                return pVariationsA[i].pSpell;
        }
    }
    return 0;
}

BGSEquipSlot *TESShout::GetEquipSlot(const TBO_InstanceData *) const {
    return static_cast<BGSEquipSlot *>(BGSDefaultObjectManager::GetDefaultObject(DO_EQUIP_VOICE));
}

void TESShout::SetEquipSlot(BGSEquipSlot *apEquipSlot) {}

const char *TESShout::GetWordText(TESShout::VariationID aeVariation, unsigned int *apStringLength) const {
    if (pVariationsA[aeVariation].pWord) {
        if (apStringLength)
            *apStringLength = pVariationsA[aeVariation].pWord->GetTranslationLength();
        return pVariationsA[aeVariation].pWord->GetTranslation();
    }
    return 0;
}

bool TESShout::BuildWordDisplayString(char *apDisplayString, unsigned int uiLength) {
    bool bretVal = false;
    bool baddSpace = false;
    *apDisplayString = '\0';
    int wordCount = 0;
    for (__int64 i = 0; i < 3; ++i) {
        TESWordOfPower *word = pVariationsA[i].pWord;
        if (word && !word->GetKnown())
            break;
        ++wordCount;
    }
    for (int j = 0; j <= wordCount - 1; ++j) {
        if (baddSpace)
            BSstrcat(apDisplayString, uiLength, " ");
        TESWordOfPower *pWordOfPower = pVariationsA[j].pWord;
        if (pWordOfPower) {
            const char *ptext = pWordOfPower->GetTranslation();
            if (ptext) {
                BSstrcat(apDisplayString, uiLength, ptext);
                baddSpace = true;
                bretVal = true;
            }
        }
    }
    return bretVal;
}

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

void TESShout::Rumble(TESShout::VariationID aeVariation) {
    float fbigMotorFrequency = 0.0f;
    float fsmallMotorFrequency = 0.0f;
    float fsmallMotorDuration = 0.0f;
    float fbigMotorDuration = 0.0f;
    switch (aeVariation) {
    case SHOUT_VARIATION_ONE:
        fbigMotorFrequency = fShoutRumbleBigMotorFrequencyV1.uValue.f;
        fsmallMotorFrequency = fShoutRumbleBigMotorDurationV1.uValue.f;
        fsmallMotorDuration = fShoutRumbleSmallMotorFrequencyV1.uValue.f;
        fbigMotorDuration = fShoutRumbleSmallMotorDurationV1.uValue.f;
        break;
    case SHOUT_VARIATION_TWO:
        fbigMotorFrequency = fShoutRumbleBigMotorFrequencyV2.uValue.f;
        fsmallMotorFrequency = fShoutRumbleBigMotorDurationV2.uValue.f;
        fsmallMotorDuration = fShoutRumbleSmallMotorFrequencyV2.uValue.f;
        fbigMotorDuration = fShoutRumbleSmallMotorDurationV2.uValue.f;
        break;
    case SHOUT_VARIATION_THREE:
        fbigMotorFrequency = fShoutRumbleBigMotorFrequencyV3.uValue.f;
        fsmallMotorFrequency = fShoutRumbleBigMotorDurationV3.uValue.f;
        fsmallMotorDuration = fShoutRumbleSmallMotorFrequencyV3.uValue.f;
        fbigMotorDuration = fShoutRumbleSmallMotorDurationV3.uValue.f;
        break;
    }
    fbigMotorFrequency = fbigMotorFrequency > 1.0f ? 1.0f : 0.0f <= fbigMotorFrequency ? fbigMotorFrequency : 0.0f;
    fsmallMotorDuration = fsmallMotorDuration > 1.0f ? 1.0f : 0.0f <= fsmallMotorDuration ? fsmallMotorDuration : 0.0f;
    if (fbigMotorFrequency > 0.0f && fsmallMotorFrequency > 0.0f)
        Rumble::AddDiscreteRumble(Rumble::BIG_MOTOR, fbigMotorFrequency, fsmallMotorFrequency);
    if (fsmallMotorDuration > 0.0f && fbigMotorDuration > 0.0f)
        Rumble::AddDiscreteRumble(Rumble::SMALL_MOTOR, fsmallMotorDuration, fbigMotorDuration);
}
