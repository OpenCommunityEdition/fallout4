#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/xprefsettings.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/testexture.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Character\\BGSNote.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern NiPointer<PlayerCharacter> pPlayer;

BGSDefaultObject FutureRetroHolotapes_DO("FutureRetroHolotapes_DO", 94, "A list of holotapes that satisfy the future retro achievement.");

BGSNote::BGSNote() {
    SetFormType(NOTE_ID);
    cType = 1;
    bHasBeenRead = false;
    uiNoteFormID = 0;
}

BGSNote::~BGSNote() {
    TESForm::ClearData();
}

void BGSNote::InitializeData() {
    cType = 1;
    bHasBeenRead = false;
    pNoteSound = 0;
}

void BGSNote::InitItemImpl() {}

void BGSNote::SetNoteType(NOTE_TYPE aeVal) {
    AutoMemContext memContext(MC_GAME_FORMS, true, BS_FILE, 232);
    if (aeVal != cType)
        cType = aeVal;
    if (cType != 2)
        ProgramFile << "";
}

BGSSoundDescriptorForm *BGSNote::GetNoteSound() const {
    if (cType == 0)
        return pNoteSound;
    return 0;
}

void BGSNote::SetNoteSound(BGSSoundDescriptorForm *apSound) {
    if (cType == 0)
        pNoteSound = apSound;
}

BGSScene *BGSNote::GetNoteScene() const {
    if (cType == 1)
        return static_cast<BGSScene *>(GetFormByNumericID(uiNoteFormID));
    return 0;
}

const BSFixedString &BGSNote::GetNoteProgram() const {
    if (cType == 2)
        return ProgramFile;
    return BSFixedString::QEmptyString();
}

void BGSNote::SetNoteProgram(const BSFixedString &arName) {
    if (cType == 2)
        ProgramFile = arName;
}

BGSTerminal *BGSNote::GetNoteTerminal() const {
    if (cType == 3)
        return static_cast<BGSTerminal *>(GetFormByNumericID(uiNoteFormID));
    return 0;
}

void BGSNote::SetHasBeenRead(bool abRead) {
    if (bHasBeenRead != abRead) {
        bHasBeenRead = abRead;
        if (abRead)
            AddChange(-2147483648);
        else
            RemoveChange(-2147483648);
    }
}

bool BGSNote::Activate(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, TESBoundObject *apBoundObject, int aiValue) {
    if (apREFR2 == pPlayer) {
        pPlayer->AddNote(apREFR);
        return true;
    }
    return false;
}

void BGSNote::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->GetChangeFlags().CheckFlags(0x80000000))
        bHasBeenRead = true;
}

void BGSNote::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
    if (apLoadGameBuffer->GetOldChangeFlags().CheckFlags(0x80000000))
        bHasBeenRead = false;
}
