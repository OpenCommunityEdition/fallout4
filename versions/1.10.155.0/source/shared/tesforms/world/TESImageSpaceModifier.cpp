#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

namespace { extern BGSDefaultObject ConcussionEffect; }
namespace { extern BGSDefaultObject PowerArmorHudRainEffect; }
namespace InterfaceStrings { const BSFixedString &QPowerArmorModMenu(); }
bool operator==(const char *, const BSFixedString &);
extern BGSDefaultObject InspectImageSpace_DO;
extern BGSDefaultObject InspectImageSpacePowerArmor_DO;

SettingT<INISettingCollection> bShouldUseDialogueImageSpace("bShouldUseDialogueImageSpace:Imagespace", true);

namespace {

TESImageSpaceModifier *QConcussionEffect() {
    return static_cast<TESImageSpaceModifier *>(ConcussionEffect.QForm());
}

TESImageSpaceModifier *QPowerArmorHudRainEffect() {
    return static_cast<TESImageSpaceModifier *>(PowerArmorHudRainEffect.QForm());
}

}  // namespace

TESImageSpaceModifier *TESImageSpaceModifier::GetConcussion() {
    if (bAllowGetHit) {
        if (!pConcussion) {
            TESForm *pForm = ConcussionEffect.QForm();
            pConcussion = static_cast<TESImageSpaceModifier *>(pForm);
            return static_cast<TESImageSpaceModifier *>(pForm);
        }
        return pConcussion;
    }
    pConcussion = 0;
    return 0;
}

TESImageSpaceModifier *TESImageSpaceModifier::GetPowerArmorHudRain() {
    TESForm *pForm = !pPowerArmorHudRain ? PowerArmorHudRainEffect.QForm() : pPowerArmorHudRain;
    pPowerArmorHudRain = static_cast<TESImageSpaceModifier *>(pForm);
    return static_cast<TESImageSpaceModifier *>(pForm);
}

void TESImageSpaceModifier::MakeDefaultGetHit() {
    InitializeData();
    Data.bAnimatable = true;
}

TESImageSpaceModifier *TESImageSpaceModifier::GetInspectIMod(const char *apMenuName) {
    return static_cast<TESImageSpaceModifier *>(apMenuName == InterfaceStrings::QPowerArmorModMenu() ?
        InspectImageSpacePowerArmor_DO.QForm() : InspectImageSpace_DO.QForm());
}
