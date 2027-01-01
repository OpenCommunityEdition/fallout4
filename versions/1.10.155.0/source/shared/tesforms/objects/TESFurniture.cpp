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

void TESFurniture::SetMustExitToTalk(bool abVal) {
    if (abVal)
        iFurnFlags |= 0x8000000;
    else
        iFurnFlags &= ~0x8000000;
}

void TESFurniture::ServeTime(char acButtonPressed) {
    if (acButtonPressed == 1)
        pPlayer->ServePrisonTime();
}
