#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.inl"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nianimation/nicolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nianimation/nifloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nilincolorkey.h"
#include "gamebryo/corelibs/nianimation/nilinfloatkey.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\TESImageSpaceModifier.cpp"
namespace  {
extern BGSDefaultObject ConcussionEffect;
}
namespace  {
extern BGSDefaultObject PowerArmorHudRainEffect;
}
namespace { extern BGSDefaultObject ConcussionEffect; }
namespace { extern BGSDefaultObject PowerArmorHudRainEffect; }
namespace InterfaceStrings { const BSFixedString &QPowerArmorModMenu(); }
bool operator==(const char *, const BSFixedString &);
extern BGSDefaultObject InspectImageSpace_DO;
extern BGSDefaultObject InspectImageSpacePowerArmor_DO;

SettingT<INISettingCollection> bShouldUseDialogueImageSpace("bShouldUseDialogueImageSpace:Imagespace", true);

namespace {

TESImageSpaceModifier *QConcussionEffect() {
    return ConcussionEffect.QFormT<TESImageSpaceModifier>();
}

TESImageSpaceModifier *QPowerArmorHudRainEffect() {
    return PowerArmorHudRainEffect.QFormT<TESImageSpaceModifier>();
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

TESImageSpaceModifier::TESImageSpaceModifier() {
    AutoMemContext tempMemContext(MC_RENDER_IMAGESPACE, true, BS_FILE, 119);
    SetFormType(IMAD_ID);
    memset(&Data, 0, 252);
    Data.bAnimatable = false;
    Data.fDuration = 1.0f;
    Data.RadialBlurCenter = NiPoint2(0.5f, 0.5f);
    Data.bUseTargetForRadialBlur = false;
    Data.bUseTargetForDepthOfField = false;
    Data.ucDepthOfFieldMode = 0;
    if (this == &sDefault)
        SetTemporary();
}

void TESImageSpaceModifier::InitializeData() {
    ourMemset(&Data, 0, 252);
    NiPoint2 half(0.5f, 0.5f);
    Data.bAnimatable = false;
    Data.fDuration = 1.0f;
    Data.bUseTargetForRadialBlur = false;
    Data.bUseTargetForDepthOfField = false;
    Data.ucDepthOfFieldMode = 0;
    Data.RadialBlurCenter = half;
}

void TESImageSpaceModifier::MakeDefaultGetHit() {
    InitializeData();
    Data.bAnimatable = true;
}

TESImageSpaceModifier *TESImageSpaceModifier::GetInspectIMod(const char *apMenuName) {
    return static_cast<TESImageSpaceModifier *>(apMenuName == InterfaceStrings::QPowerArmorModMenu() ?
        InspectImageSpacePowerArmor_DO.QForm() : InspectImageSpace_DO.QForm());
}
