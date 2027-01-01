#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"

void TESFullName::ClearDataComponent() {}

void TESFullName::LoadFullNameChunk(TESFullName *apFullName, TESFile *apFile) {
    if (apFile) {
        if (apFullName) {
            if (apFile->GetTESChunk() == FULL_ID)
                apFullName->strFullName.LoadChunk(*apFile);
        }
    }
}
