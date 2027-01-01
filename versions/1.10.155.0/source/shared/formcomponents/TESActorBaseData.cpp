#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsvoicetype.h"

SettingT<GameSettingCollection> TESActorBaseData::iBaseDisposition("iBaseDisposition", 35);
SettingT<GameSettingCollection> TESActorBaseData::fAlignEvilMaxKarma("fAlignEvilMaxKarma", -250.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignGoodMinKarma("fAlignGoodMinKarma", 250.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignVeryEvilMaxKarma("fAlignVeryEvilMaxKarma", -750.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignVeryGoodMinKarma("fAlignVeryGoodMinKarma", 750.0f);
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);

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

TESForm * TESActorBaseData::QBaseTemplateForm() const {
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

void TESActorBaseData::SetVoiceType(BGSVoiceType *apVoiceType) {
    pVoiceType = apVoiceType;
}
