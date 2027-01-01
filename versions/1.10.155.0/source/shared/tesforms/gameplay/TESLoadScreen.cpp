#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/tesforms/gameplay/tesloadscreen.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern NiPointer<PlayerCharacter> pPlayer;

TESLoadScreen::~TESLoadScreen() {
    TESLoadScreen::ClearData();
}

void TESLoadScreen::InitializeData() {}

const char *TESLoadScreen::GetLoadingText() const {
    return LoadingText.QString();
}

bool TESLoadScreen::CanDisplay() const {
    return Conditions.IsTrue(pPlayer, pPlayer);
}

bool TESLoadScreen::IsDefaultLoadScreen() const {
    return !Conditions.GetConditionItems();
}

void TESLoadScreen::SetDisplaysOnMainMenu(bool abVal) {
    SetFormFlags(0x400, abVal);
}
