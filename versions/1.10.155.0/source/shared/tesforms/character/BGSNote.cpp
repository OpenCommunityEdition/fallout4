#include "bssystem/bsfixedstring.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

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
