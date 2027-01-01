#include "bscore/bsstring.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/tesscriptvariable.h"

ScriptVariable::ScriptVariable() {
}

void ScriptVariable::Load(TESFile *apFile) {
    if (apFile && apFile->GetTESChunk() == SLSD_ID)
        apFile->GetChunkData(this, 12);
}
