#include "bsmain/bspointerhandle.h"
#include "bsmenu/bsmenuenums.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace InterfaceStrings { const BSFixedString &QTerminalMenu(); }
void SendUIRefHandleMessage(const BSFixedString &, UI_MESSAGE_TYPE, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
void SendUITESFormMessage(const BSFixedString &, UI_MESSAGE_TYPE, TESForm *);

SettingT<GameSettingCollection> fHackLevelMult("fHackLevelMult", 0.25f);
SettingT<GameSettingCollection> sTerminalHeader("sTerminalHeader", "Welcome to ROBCO Industries");
SettingT<GameSettingCollection> sHackIneligible("sHackIneligible", "A %s skill of %d is required to hack this terminal.");
SettingT<GameSettingCollection> sTerminalActivateText("sTerminalActivateText", "$Use");

namespace {

BaseFormComponent *GetComponentsTERM(TESForm *apForm, unsigned int auiType) {
    if (apForm && apForm->GetFormTypeAsChar() == 55 && auiType != 0x43534443)
        return TESForm::GetFormComponentFromForm(apForm, 42, auiType);
    return 0;
}

}  // namespace

void BGSTerminal::InitializeData() {
    TESFurniture::InitializeData();
}

void BGSTerminal::Show(TESObjectREFR *apTerminalRef) {
    if (apTerminalRef)
        SendUIRefHandleMessage(InterfaceStrings::QTerminalMenu(), UIMT_SHOW, apTerminalRef->GetHandle());
    else
        SendUITESFormMessage(InterfaceStrings::QTerminalMenu(), UIMT_SHOW, this);
}

void BGSTerminal::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESObjectACTI::SaveGame(apSaveGameBuffer);
}

void BGSTerminal::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESObjectACTI::LoadGame(apLoadGameBuffer);
}

void BGSTerminal::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
}

BGSTerminal::MenuItem::MenuItem() : usID(0xFFFF), ucFlags(4) {
    unSelectionResult.pSubMenu = 0;
}

BGSTerminal::MenuItem::~MenuItem() {
    ClearExistingResult();
}

BGSTerminal::MenuItem::Flag BGSTerminal::MenuItem::GetResultType(bool abSilent) const {
    if ((ucFlags & TMIFLAG_IMAGE) != 0)
        return TMIFLAG_SUBMENU;
    if ((ucFlags & 8) != 0)
        return TMIFLAG_TEXT;
    if ((ucFlags & 0x10) != 0)
        return TMIFLAG_IMAGE;
    return (ucFlags & 0x20) != 0 ? TMIFLAG_HOLOTAPE : static_cast<BGSTerminal::MenuItem::Flag>(-1);
}
