#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern NiPointer<PlayerCharacter> pPlayer;

void BGSNote::InitializeData() {
    cType = 1;
    bHasBeenRead = false;
    pNoteSound = 0;
}

void BGSNote::InitItemImpl() {}

void BGSNote::SetNoteType(NOTE_TYPE aeVal) {
    AutoMemContext memContext(MC_GAME_FORMS, true, __FILE__, __LINE__);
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

void BGSNote::SetNoteProgram(const BSFixedString &arName) {
    if (cType == 2)
        ProgramFile = arName;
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
