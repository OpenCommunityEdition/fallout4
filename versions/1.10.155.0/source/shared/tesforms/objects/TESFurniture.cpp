#include "bsmain/xinisetting.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesfurniture.local.h"

namespace { extern BGSDefaultObject IsSleepFurnitureKeyword_S; }
extern NiPointer<PlayerCharacter> pPlayer;
namespace { extern BGSDefaultObject IgnoreWorkbenchData_DO; }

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

void TESFurniture::VerifyMarkers(bool abOnModelChanged) {}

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

BGSKeyword *TESFurniture::GetIgnoreWorkbenchDataKeyword() {
    return static_cast<BGSKeyword *>(IgnoreWorkbenchData_DO.QForm());
}

void TESFurniture::ServeTime(char acButtonPressed) {
    if (acButtonPressed == 1)
        pPlayer->ServePrisonTime();
}

void TESFurniture::SetDropStaticAvoidNode(bool aFlagValue) {
    if (aFlagValue)
        iFurnFlags |= 0x10000000;
    else
        iFurnFlags &= ~0x10000000;
}
