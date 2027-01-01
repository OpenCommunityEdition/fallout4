#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesfaction.h"

SettingT<GameSettingCollection> TESActorBaseData::iBaseDisposition("iBaseDisposition", 35);
SettingT<GameSettingCollection> TESActorBaseData::fAlignEvilMaxKarma("fAlignEvilMaxKarma", -250.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignGoodMinKarma("fAlignGoodMinKarma", 250.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignVeryEvilMaxKarma("fAlignVeryEvilMaxKarma", -750.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignVeryGoodMinKarma("fAlignVeryGoodMinKarma", 750.0f);
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);

TESActorBaseData::TESActorBaseData() {
    actorData.iActorBaseFlags = 0;
    actorData.sXPValueOffset = 0;
    actorData.sLevel = 1;
    actorData.usCalcLevelMin = 0;
    actorData.usCalcLevelMax = 0;
    actorData.usBaseDisposition = iBaseDisposition.Bool();
    pVoiceType = 0;
    pDeathItem = 0;
    pBaseTemplateForm = 0;
    ppTemplateFormA = 0;
    pLegendTemplate = 0;
    pLegendChance = 0;
    actorData.sTemplateUseFlags = 0;
    actorData.sBleedoutOverride = 0;
    iChangeFlags = 0;
}

bool TESActorBaseData::QCopiedTemplate() {
    return actorData.sTemplateUseFlags >> 15 != 0;
}

void TESActorBaseData::SetCopiedTemplate(bool abVal) {
    if (abVal)
        actorData.sTemplateUseFlags |= 0x8000;
    else
        actorData.sTemplateUseFlags &= 0x7FFF;
}

void TESActorBaseData::SetTemplateUseFlag(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag, bool abVal) {
    if (aeFlag >= TU_TRAITS) {
        if (abVal)
            actorData.sTemplateUseFlags |= 1 << aeFlag;
        else
            actorData.sTemplateUseFlags &= ~(1 << aeFlag);
    }
}

TESForm *TESActorBaseData::QBaseTemplateForm() const {
    return pBaseTemplateForm;
}

void TESActorBaseData::SetBaseTemplateForm(TESForm *apTemplate) {
    pBaseTemplateForm = apTemplate;
}

unsigned short TESActorBaseData::QTemplateUseFlags() {
    return actorData.sTemplateUseFlags;
}

void TESActorBaseData::SetTemplateUseFlags(unsigned short asVal) {
    actorData.sTemplateUseFlags = asVal;
}

void TESActorBaseData::AddChangeFlags(int aiChangeFlags) {
    iChangeFlags |= aiChangeFlags;
}

void TESActorBaseData::RemoveChangeFlags(int aiChangeFlags) {
    iChangeFlags &= ~aiChangeFlags;
}

namespace {

void SetFactionPCAnEnemy(TESFaction *apfac) {
    apfac->SetPCAnEnemy(true, true);
}

}  // namespace

void TESActorBaseData::SetVoiceType(BGSVoiceType *apVoiceType) {
    pVoiceType = apVoiceType;
}
