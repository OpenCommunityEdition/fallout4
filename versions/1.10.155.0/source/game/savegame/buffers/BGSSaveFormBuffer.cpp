#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesformdef.h"

void BGSSaveFormBuffer::SetHeader(unsigned int aiFormID, BGSChangeFlags aiChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion) {
    Header.FormIDIndex.SetNumericID(aiFormID);
    Header.iChangeFlags = aiChangeFlags;
    Header.FormInfo.SetFormType(aeFormType);
    Header.cVersion = acVersion;
}
