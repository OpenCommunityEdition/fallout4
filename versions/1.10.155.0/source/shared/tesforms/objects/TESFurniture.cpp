#include "bscore/bstarray.h"
#include "bsmain/bsfurnituremarker.h"
#include "bsmain/xinisetting.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsnavmeshableobject.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesfurniture.local.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/teswaterform.h"
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif

namespace { extern BGSDefaultObject IsSleepFurnitureKeyword_S; }
extern NiPointer<PlayerCharacter> pPlayer;
namespace { extern BGSDefaultObject IgnoreWorkbenchData_DO; }
namespace { extern BGSDefaultObject KeywordFurnitureThirdPersonOnlyDO_SC; }
namespace { extern BGSDefaultObject KeywordPlayerShouldPathToFurnitureDO_SC; }
namespace { extern BGSDefaultObject KeywordCanUseThisFurnitureForCombatDO_SC; }

SettingT<INISettingCollection> bSkipFurnitureMarkerVisualization("bSkipFurnitureMarkerVisualization", false);
SettingT<INISettingCollection> bShowFurnitureEntryMarker("bShowFurnitureEntryMarkers:AI", true);
SettingT<INISettingCollection> bShowFurnitureExitMarker("bShowFurnitureExitMarkers:AI", true);

namespace FurnitureStaticData {

const BGSKeyword *GetSleepKeyword() {
    if (IsSleepFurnitureKeyword_S.QForm() && IsSleepFurnitureKeyword_S.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<const BGSKeyword *>(IsSleepFurnitureKeyword_S.QForm());
    return 0;
}

}  // namespace FurnitureStaticData

OLD_WorkbenchData::OLD_WorkbenchData() : cType(0), cSkill(0) {}

bool TESFurniture::Load(TESFile *apFile) {
    LoadForm(apFile);
    SetInitialized(false);
    while (apFile->GetTESChunk()) {
        LoadFurnitureData(apFile);
        LoadEmbeddedNavmesh(apFile);
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

void TESFurniture::VerifyMarkers(bool abOnModelChanged) {}

void TESFurniture::Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d) {
    TESBoundObject::Clone3D(apRequester, arsp3d);
}

#ifdef BETAVERSION
static BSFixedString FurnitureMarkerVis("FurnitureMarkerVis");
#endif

bool TESFurniture::CanSitOn() const {
    return (iFurnFlags & 0x40000000) > 0;
}

void TESFurniture::SetCanSitOn(bool abVal) {
    if (abVal)
        iFurnFlags |= 0x40000000;
    else
        iFurnFlags &= ~0x40000000;
}

bool TESFurniture::CanSleepOn() const {
    return (iFurnFlags & ~0x7FFFFFFF) > 0;
}

void TESFurniture::SetCanSleepOn(bool abVal) {
    if (abVal)
        iFurnFlags |= 0x80000000;
    else
        iFurnFlags &= ~0x80000000;
}

bool TESFurniture::IsSpecial() const {
    return (iFurnFlags & 0x20000000) > 0;
}

bool TESFurniture::QMustExitToTalk() const {
    return (iFurnFlags & 0x8000000) > 0;
}

void TESFurniture::SetMustExitToTalk(bool abVal) {
    if (abVal)
        iFurnFlags |= 0x8000000;
    else
        iFurnFlags &= ~0x8000000;
}

bool TESFurniture::GetMarkerEnabled(unsigned int aiMarkerIndex) const {
    bool bResult = false;
    if (aiMarkerIndex < 22 && (iFurnFlags & (1 << aiMarkerIndex)) != 0)
        bResult = true;
    return bResult;
}

void TESFurniture::SetMarkerEnabled(unsigned int aiMarkerIndex, bool abVal) {
    if (aiMarkerIndex < 22) {
        if (abVal)
            iFurnFlags |= 1 << aiMarkerIndex;
        else
            iFurnFlags &= ~(1 << aiMarkerIndex);
    }
}

bool TESFurniture::IsThirdOnly(const TESObjectREFR &arRefrC) {
    return arRefrC.HasKeyword(static_cast<const BGSKeyword *>(!KeywordFurnitureThirdPersonOnlyDO_SC.QForm() ||
        KeywordFurnitureThirdPersonOnlyDO_SC.QForm()->GetFormTypeAsChar() != 4 ? 0 : KeywordFurnitureThirdPersonOnlyDO_SC.QForm()), 0);
}

bool TESFurniture::ShouldPlayerPathTo(const TESObjectREFR &arRefrC) {
    return arRefrC.HasKeyword(static_cast<const BGSKeyword *>(!KeywordPlayerShouldPathToFurnitureDO_SC.QForm() ||
        KeywordPlayerShouldPathToFurnitureDO_SC.QForm()->GetFormTypeAsChar() != 4 ? 0 : KeywordPlayerShouldPathToFurnitureDO_SC.QForm()),
        0);
}

bool TESFurniture::CanUseForCombat(const TESObjectREFR &arRefrC) {
    return arRefrC.HasKeyword(static_cast<const BGSKeyword *>(!KeywordCanUseThisFurnitureForCombatDO_SC.QForm() ||
        KeywordCanUseThisFurnitureForCombatDO_SC.QForm()->GetFormTypeAsChar() != 4 ? 0 : KeywordCanUseThisFurnitureForCombatDO_SC.QForm()),
        0);
}

BGSKeyword *TESFurniture::GetIgnoreWorkbenchDataKeyword() {
    return static_cast<BGSKeyword *>(IgnoreWorkbenchData_DO.QForm());
}

const BSFurnitureMarker *TESFurniture::GetMarker(unsigned int aiMarkerIndex) {
    if (aiMarkerIndex < MarkersArray.QSize())
        return &MarkersArray[aiMarkerIndex];
    return 0;
}

namespace {

void ServeJailTimeCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        pPlayer->ServePrisonTime();
}

}  // namespace

bool TESFurniture::LoopingActivate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef) {
    if (pWaterForm)
        pWaterForm->Activate(apItemActivated, apActionRef, 0, 1);
    return true;
}

void TESFurniture::ServeTime(char acButtonPressed) {
    if (acButtonPressed == 1)
        pPlayer->ServePrisonTime();
}

BGSKeyword *TESFurniture::GetMarkerActorMustHaveKeyword(unsigned int auiMarkerIndex) {
    if (auiMarkerIndex < MarkersArray.QSize())
        return MarkersArray[auiMarkerIndex].QActorMustHaveKeyword();
    return 0;
}

void TESFurniture::SetMarkerActorMustHaveKeyword(unsigned int auiMarkerIndex, BGSKeyword *apKeyword) {
    (&MarkersArray.GetFirst())[auiMarkerIndex].SetActorMustHaveKeyword(apKeyword);
}

void TESFurniture::SetDropStaticAvoidNode(bool aFlagValue) {
    if (aFlagValue)
        iFurnFlags |= 0x10000000;
    else
        iFurnFlags &= ~0x10000000;
}
