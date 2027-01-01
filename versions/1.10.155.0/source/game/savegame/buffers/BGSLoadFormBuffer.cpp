#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"

BGSLoadFormData::BGSLoadFormData() : iFormID(0), uiDataSize(0), uiUncompressedSize(0), pForm(0), usFlags(0) {
    FormInfo.cData = 0;
}

unsigned char BGSLoadFormBuffer::GetVersion() {
    return cVersion;
}
